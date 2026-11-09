"""Link evidence (OgreBindingsPlan.md section 6.2).

Libraries with ``[link] def`` look the exact MSVC-decorated name up in the .def
export set. Both layouts are accepted: Ogre's unindented lines with trailing
spaces and MyGUI's indented lines, some suffixed with ``DATA``. A miss records a
prefix near miss (``?name@Class@Namespace@@``) with the decoded access letter so
``explain`` can say why; a prefix hit never makes a symbol linkable.

When a def-based library also names its import library (``[link] lib``), the
import library is the authority: its COFF symbol index is loaded like
KenshiLib's, a .def line whose symbol the library does not define (a member the
SDK declares inline and never defines, such as ``Ogre::Aabb::intersection``) is
"missing" with evidence saying so, and a library symbol absent from the .def is
"exported". Without a lib the .def alone decides, as before.

Kenshi looks the name up in ``KenshiLib.lib``'s COFF archive symbol index and
falls back to the ``RVA = 0x...`` header comment.
"""

import pathlib
import struct

from . import BindgenError


class LinkError(BindgenError):
    pass


NEAR_MISS_LIMIT = 6


# Code letter following "@@" in a decorated member name.
ACCESS_LETTERS = {
    "A": "private", "B": "private",
    "C": "private static", "D": "private static",
    "E": "private virtual", "F": "private virtual",
    "I": "protected", "J": "protected",
    "K": "protected static", "L": "protected static",
    "M": "protected virtual", "N": "protected virtual",
    "Q": "public", "R": "public",
    "S": "public static", "T": "public static",
    "U": "public virtual", "V": "public virtual",
    "Y": "global function",
    "0": "private static data", "1": "protected static data", "2": "public static data",
    "3": "global data", "6": "vtable", "7": "vtable",
}


def load_def(path):
    """Return the set of export names in a module definition file."""
    names = set()
    text = pathlib.Path(path).read_text(encoding="utf-8", errors="replace")
    for line in text.splitlines():
        stripped = line.strip()
        if not stripped or stripped.startswith(";"):
            continue
        upper = stripped.upper()
        if upper.startswith("LIBRARY") or upper.startswith("EXPORTS") or upper.startswith("NAME ") \
                or upper.startswith("VERSION") or upper.startswith("HEAPSIZE") or upper.startswith("STACKSIZE"):
            continue
        name = stripped.split()[0]
        if "=" in name:
            name = name.split("=", 1)[0]
        names.add(name)
    return names


def mangled_prefix(mangled):
    """``?setPosition@Node@Ogre@@QEAAX...`` -> ``?setPosition@Node@Ogre@@``."""
    if not mangled.startswith("?"):
        return ""
    end = mangled.find("@@")
    if end < 0:
        return ""
    return mangled[:end + 2]


def decode_access(mangled):
    prefix = mangled_prefix(mangled)
    if not prefix or len(mangled) <= len(prefix):
        return ""
    return ACCESS_LETTERS.get(mangled[len(prefix)], "")


def load_lib_symbols(path):
    """Return the symbol names in a COFF import library's first linker member."""
    data = pathlib.Path(path).read_bytes()
    if not data.startswith(b"!<arch>\n"):
        raise LinkError("%s is not a COFF archive" % path)
    offset = 8
    header = data[offset:offset + 60]
    if len(header) < 60:
        raise LinkError("%s: truncated archive header" % path)
    name = header[0:16].rstrip()
    size = int(header[48:58].decode("ascii").strip() or "0")
    if name != b"/":
        raise LinkError("%s: first member is not the linker member" % path)
    body = data[offset + 60:offset + 60 + size]
    count = struct.unpack(">I", body[:4])[0]
    strings = body[4 + 4 * count:]
    names = set()
    for item in strings.split(b"\0"):
        if item:
            names.add(item.decode("ascii", errors="replace"))
    return names


class LinkIndex:
    """Export evidence for one library."""

    def __init__(self, library_name, exports=None, lib_symbols=None, rva_fallback=False, sources=()):
        self.library_name = library_name
        self.exports = exports if exports is not None else set()
        self.lib_symbols = lib_symbols if lib_symbols is not None else set()
        self.rva_fallback = rva_fallback
        self.sources = list(sources)
        self._prefix_cache = None

    @classmethod
    def from_config(cls, config):
        exports = set()
        sources = []
        for relative in config.link_defs:
            path = config.resolve(relative)
            if not path.is_file():
                raise LinkError("def file missing: %s" % path)
            exports |= load_def(path)
            sources.append(relative)
        lib_symbols = set()
        if config.link_lib:
            path = config.resolve(config.link_lib)
            if not path.is_file():
                raise LinkError("import library missing: %s" % path)
            lib_symbols = load_lib_symbols(path)
            sources.append(config.link_lib)
        return cls(config.library_name, exports, lib_symbols, config.link_fallback == "rva_comment", sources)

    @property
    def has_evidence(self):
        return bool(self.exports or self.lib_symbols or self.rva_fallback)

    def _prefixes(self):
        if self._prefix_cache is None:
            cache = {}
            for name in self.exports:
                prefix = mangled_prefix(name)
                if prefix:
                    cache.setdefault(prefix, []).append(name)
            for names in cache.values():
                names.sort()
            self._prefix_cache = cache
        return self._prefix_cache

    def near_misses(self, mangled):
        prefix = mangled_prefix(mangled)
        if not prefix:
            return []
        return [{"export": name, "access": decode_access(name)} for name in self._prefixes().get(prefix, [])]

    def in_lib(self, mangled):
        """Whether the import library defines the symbol (directly or as its ``__imp_`` thunk)."""
        return mangled in self.lib_symbols or ("__imp_" + mangled) in self.lib_symbols

    def status(self, mangled, is_inline=False, rva=None):
        """Return (status, evidence dict) following section 6.2.

        A .def lists what the game's DLL exports at run time; an import library is
        what the linker needs. With both configured a symbol is "exported" only when
        both carry it: a .def hit the library lacks cannot link, and a library symbol
        the .def lacks links but fails at load time ("The specified procedure could
        not be found"). Either case is "missing" with the evidence ``reason`` saying
        which side lacks it. A .def alone, or a library alone, decides on its own.
        """
        if is_inline:
            return "inline", {"source": "definition"}
        if not mangled:
            return "unknown", {"source": "no mangled name"}
        evidence = {}
        if self.exports:
            if mangled in self.exports:
                if not self.lib_symbols:
                    return "exported", {"source": "def"}
                if self.in_lib(mangled):
                    return "exported", {"source": "lib", "symbol": mangled, "in_def": True}
                evidence = {"source": "def", "lib_checked": True,
                            "reason": "in .def but not in the import library"}
            else:
                misses = self.near_misses(mangled)
                evidence = {"source": "def", "near_misses": misses[:NEAR_MISS_LIMIT], "near_miss_count": len(misses)}
                if self.lib_symbols:
                    evidence["lib_checked"] = True
                    if self.in_lib(mangled):
                        evidence["reason"] = "in the import library but not exported by the DLL (.def)"
                if not self.rva_fallback:
                    return "missing", evidence
        elif self.lib_symbols:
            if self.in_lib(mangled):
                return "exported", {"source": "lib", "symbol": mangled}
            evidence = {"lib_checked": True}
        if self.rva_fallback and rva:
            return "rva", dict(evidence, source="rva_comment", rva=rva)
        if not self.has_evidence:
            return "unknown", {"source": "no link configuration"}
        return "missing", evidence
