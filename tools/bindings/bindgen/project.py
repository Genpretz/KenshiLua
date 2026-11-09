"""KenshiLua.vcxproj and .filters item maintenance for managed libraries (plan 3.1).

The project lists files explicitly. ``ensure_items`` inserts missing
``<ClCompile Include="..." />`` / ``<ClInclude Include="..." />`` lines in sorted
order among the items of the same directory (the project is not globally sorted),
or after the last item of that kind when the directory is new; ``remove_items``
drops lines for files that are no longer produced. Both work on text so they can
be unit-tested on a copy of the project.
"""

import pathlib
import re

ITEM_RE = re.compile(r'^(?P<indent>[ \t]*)<(?P<kind>ClCompile|ClInclude) Include="(?P<path>[^"]+)" />[ \t]*$')


def _eol(text):
    return "\r\n" if "\r\n" in text else "\n"


def _items(lines):
    """Yield (line index, kind, include path) for every one-line item."""
    for index, line in enumerate(lines):
        match = ITEM_RE.match(line)
        if match:
            yield index, match.group("kind"), match.group("path")


def ensure_items(text, items):
    """Return (new_text, added) with every (kind, include path) present exactly once."""
    eol = _eol(text)
    lines = text.split(eol)
    added = []
    for kind, path in sorted(items, key=lambda item: (item[0], item[1].lower())):
        existing = [(i, k, p) for i, k, p in _items(lines)]
        if any(k == kind and p.lower() == path.lower() for _, k, p in existing):
            continue
        same_kind = [(i, p) for i, k, p in existing if k == kind]
        if not same_kind:
            raise ValueError("project has no %s items to insert beside" % kind)
        directory = path.rsplit("\\", 1)[0].lower() if "\\" in path else ""
        siblings = [(i, p) for i, p in same_kind if (p.rsplit("\\", 1)[0].lower() if "\\" in p else "") == directory]
        indent = re.match(r"^[ \t]*", lines[same_kind[0][0]]).group(0)
        new_line = '%s<%s Include="%s" />' % (indent, kind, path)
        if siblings:
            insert_at = None
            for index, existing_path in siblings:
                if existing_path.lower() > path.lower():
                    insert_at = index
                    break
            if insert_at is None:
                insert_at = siblings[-1][0] + 1
        else:
            insert_at = same_kind[-1][0] + 1
        lines.insert(insert_at, new_line)
        added.append((kind, path))
    return eol.join(lines), added


def remove_items(text, items):
    """Return (new_text, removed) without the given (kind, include path) lines."""
    eol = _eol(text)
    lines = text.split(eol)
    wanted = {(kind, path.lower()) for kind, path in items}
    removed = []
    kept = []
    for line in lines:
        match = ITEM_RE.match(line)
        if match and (match.group("kind"), match.group("path").lower()) in wanted:
            removed.append((match.group("kind"), match.group("path")))
            continue
        kept.append(line)
    return eol.join(kept), removed


def listed_items(text):
    return {(kind, path) for _, kind, path in _items(text.split(_eol(text)))}


def library_items(config, file_names):
    """(kind, include path) pairs for the given generated file names of a library."""
    directory = config.source_dir_relative.replace("/", "\\")
    items = set()
    for name in file_names:
        if name.endswith(".cpp"):
            items.add(("ClCompile", "%s\\%s" % (directory, name)))
        elif name.endswith(".h"):
            items.add(("ClInclude", "%s\\%s" % (directory, name)))
    return items


def project_paths(project_root):
    project_root = pathlib.Path(project_root)
    return project_root / "KenshiLua.vcxproj", project_root / "KenshiLua.vcxproj.filters"


def sync_project_items(project_root, config, expected_names):
    """Insert items for expected files and remove items for managed files that vanished."""
    notes = []
    items = library_items(config, expected_names)
    directory = config.source_dir_relative.replace("/", "\\").lower() + "\\"
    for path in project_paths(project_root):
        if not path.is_file():
            notes.append("project file missing: %s" % path)
            continue
        text = path.read_text(encoding="utf-8")
        text, added = ensure_items(text, items)
        stale = []
        for kind, include in listed_items(text):
            if include.lower().startswith(directory) and (kind, include) not in items:
                on_disk = pathlib.Path(project_root) / include.replace("\\", "/")
                if not on_disk.exists():
                    stale.append((kind, include))
        text, removed = remove_items(text, stale)
        if added or removed:
            path.write_text(text, encoding="utf-8", newline="")
            notes.append("%s: added %d item(s), removed %d" % (path.name, len(added), len(removed)))
    return notes


def missing_project_items(project_root, config, expected_names):
    problems = []
    items = library_items(config, expected_names)
    for path in project_paths(project_root):
        if not path.is_file():
            problems.append("project file missing: %s" % path)
            continue
        listed = {(kind, include.lower()) for kind, include in listed_items(path.read_text(encoding="utf-8"))}
        for kind, include in sorted(items):
            if (kind, include.lower()) not in listed:
                problems.append("%s lacks <%s Include=\"%s\" />" % (path.name, kind, include))
    return problems
