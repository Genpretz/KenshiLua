"""Structure check for binding sources (OgreBindingsPlan.md section 6.5).

    python tools/bindings/check_binding_structure.py [--library NAME ...] [--no-emit-check]

Classifies every *Binding.cpp/.h, Register.cpp and *EnumBinding.cpp under
src/Bindings/** as managed (generated banner), manual (.manual.cpp companion) or
legacy (hand-written), and reports ``path:line: rule message``. Legacy files get
the shape rules in report-only mode; the exit code is non-zero only for managed
and manual violations.
"""

import argparse
import collections
import pathlib
import re
import sys

PROJECT_ROOT = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(PROJECT_ROOT / "tools" / "bindings"))
sys.path.insert(0, str(PROJECT_ROOT / "tools" / "luals"))

from bindgen import BindgenError  # noqa: E402
from bindgen import registry as registry_module  # noqa: E402
from bindgen.emitter import SKIP_REASONS  # noqa: E402

# Free-text reasons declared as deny entries in the libraries' binding.toml files; filled by run().
CONFIG_DENY_REASONS = set()

MANAGED_BANNER = "GENERATED FILE - do not edit"
SKIP_METHOD_LINE = re.compile(r"^\s+line\s+\d+:\s+.+?\s+\w+\(\.\.\.\)\s+-\s+(.+)$")
SKIP_PROPERTY_LINE = re.compile(r"^\s+line\s+\d+:\s+\w+\s+\(.+\)\s+-\s+(.+)$")
METATABLE_LITERAL = re.compile(r'getMetatableName\s*\(\)\s*\{?\s*return\s*"([^"]+)"')
GET_INSTANCE = re.compile(r"\bgetInstance\s*\(\s*lua_State\s*\*\s*\w+\s*,\s*int\s+\w+\s*\)\s*\{", re.MULTILINE)
NO_GET_INSTANCE = re.compile(r"//\s*structure:\s*no getInstance\s*\(([^)]*)\)")
NO_METATABLE = re.compile(r"//\s*structure:\s*no metatable\s*\(([^)]*)\)")
METHODS_TABLE = re.compile(r"static\s+const\s+luaL_Reg\s+methods\s*\[\]")
REGISTER_CLASS = re.compile(r"\bregisterClass\s*\(")
SET_PARENT = re.compile(r"\bsetMetatableParent\s*\(")
REGISTER_MANUAL_DEF = re.compile(r"\bvoid\s+registerManual_(\w+)\s*\(\s*lua_State\s*\*\s*\w+\s*\)\s*\{")
REGISTER_MANUAL_DECL = re.compile(r"\bvoid\s+registerManual_(\w+)\s*\(\s*lua_State\s*\*\s*\w*\s*\)\s*;")
REGISTER_MANUAL_CALL = re.compile(r"\bregisterManual_(\w+)\s*\(\s*L\s*\)\s*;")
LUA_COMMENT = re.compile(r"^\s*//\s*lua:\s*(\w+)\s*\(", re.MULTILINE)
REG_ENTRY = re.compile(r'\{\s*"([^"]+)"\s*,\s*[A-Za-z_][\w:<>]*\s*\}')
REGISTER_HELPER = re.compile(r'\bregister(?:Getter|Setter|StaticMethod)\s*\(\s*L\s*,\s*"([^"]+)"')

POST_CPP03 = [
    (re.compile(r"\bauto\b(?!\s*\()"), "auto"),
    (re.compile(r"\bfor\s*\([^;()]*:\s*[^;()]*\)"), "range-for"),
    (re.compile(r"\benum\s+class\b"), "enum class"),
    (re.compile(r"\bconstexpr\b"), "constexpr"),
    (re.compile(r"=\s*default\s*;"), "defaulted function"),
    (re.compile(r"=\s*delete\s*;"), "deleted function"),
    (re.compile(r"\bnoexcept\b"), "noexcept"),
    (re.compile(r"\busing\s+\w+\s*="), "alias template or alias declaration"),
    (re.compile(r"\bthread_local\b"), "thread_local"),
    (re.compile(r"\bstd::(?:unique_ptr|make_unique|make_shared|tuple|array|initializer_list)\b"), "C++11 library type"),
    (re.compile(r"\btemplate\s*<[^>]*\.\.\."), "variadic template"),
]


def strip_comments(text):
    def replace(match):
        token = match.group(0)
        if token.startswith("//") or token.startswith("/*"):
            return "".join(ch if ch in "\r\n" else " " for ch in token)
        return token
    return re.sub(r'"(?:\\.|[^"\\])*"|//[^\r\n]*|/\*.*?\*/', replace, text, flags=re.DOTALL)


def line_of(text, index):
    return text.count("\n", 0, index) + 1


class Report:
    def __init__(self):
        self.entries = []
        self.counts = collections.Counter()
        self.files = collections.Counter()

    def add(self, path, line, rule, message, classification):
        self.entries.append((str(path), line, rule, message, classification))
        self.counts[classification] += 1

    def enforced(self):
        return [e for e in self.entries if e[4] in ("managed", "manual")]

    def rules(self, classification=None):
        return sorted({e[2] for e in self.entries if classification is None or e[4] == classification})


def classify(path, text):
    if path.name.endswith(".manual.cpp"):
        return "manual"
    if MANAGED_BANNER in text[:600]:
        return "managed"
    return "legacy"


def relative(path, root):
    try:
        return pathlib.Path(path).relative_to(root).as_posix()
    except ValueError:
        return str(path)


def find_methods_table(code):
    match = METHODS_TABLE.search(code)
    if not match:
        return ""
    start = code.find("{", match.end())
    depth = 0
    for index in range(start, len(code)):
        if code[index] == "{":
            depth += 1
        elif code[index] == "}":
            depth -= 1
            if depth == 0:
                return code[start:index + 1]
    return code[start:]


def check_class_file(path, text, classification, config, report, companions, root):
    code = strip_comments(text)
    rel = relative(path, root)
    if not GET_INSTANCE.search(code) and not NO_GET_INSTANCE.search(text):
        report.add(rel, 1, "getinstance", "no getInstance(lua_State*, int) and no '// structure: no getInstance (<reason>)' waiver", classification)
    if not METHODS_TABLE.search(code):
        report.add(rel, 1, "methods-table", "no 'static const luaL_Reg methods[]' table", classification)
    register_calls = list(REGISTER_CLASS.finditer(code))
    if len(register_calls) != 1 and not (not register_calls and NO_METATABLE.search(text)):
        line = line_of(code, register_calls[1].start()) if len(register_calls) > 1 else 1
        report.add(rel, line, "register-class", "expected exactly one registerClass call in registerBinding, found %d" % len(register_calls), classification)
    header = path.with_suffix(".h")
    literal_source = header.read_text(encoding="utf-8", errors="ignore") if header.is_file() else text
    literals = METATABLE_LITERAL.findall(literal_source) or METATABLE_LITERAL.findall(text)
    for literal in literals:
        expected = "KenshiLua." + (config.lua_table + "." if config and config.lua_table else "")
        if not literal.startswith(expected):
            report.add(rel, 1, "metatable-prefix", "metatable %r does not start with %r" % (literal, expected), classification)
    check_skip_blocks(rel, text, classification, report)
    for match in SET_PARENT.finditer(code):
        report.add(rel, line_of(code, match.start()), "parent-location", "setMetatableParent belongs in Register.cpp or RegisterBindings.cpp", classification)
    if classification == "managed":
        check_cpp03(rel, code, classification, report)
    companion = companions.get(path.stem)
    if companion is not None and classification == "managed":
        generated = set(REG_ENTRY.findall(find_methods_table(code)))
        companion_code = strip_comments(companion[1])
        manual_names = set(REG_ENTRY.findall(companion_code)) | set(REGISTER_HELPER.findall(companion_code))
        for name in sorted(generated & manual_names):
            report.add(relative(companion[0], root), 1, "duplicate-registration",
                       "'%s' is registered by both the generated methods[] and the companion; add a deny entry with a reason" % name, "manual")


def check_skip_blocks(rel, text, classification, report):
    mode = None
    for number, line in enumerate(text.split("\n"), 1):
        stripped = line.strip()
        if stripped.startswith("Skipped methods needing manual binding"):
            mode = "methods"
            continue
        if stripped.startswith("Skipped properties needing manual binding"):
            mode = "properties"
            continue
        if stripped.startswith("LIGHTUSERDATA DEPENDENCIES") or (mode and stripped.endswith(":")):
            mode = "free"
            continue
        if mode and stripped == "*/":
            mode = None
            continue
        if not mode or mode == "free" or not stripped:
            continue
        pattern = SKIP_METHOD_LINE if mode == "methods" else SKIP_PROPERTY_LINE
        match = pattern.match(line)
        if not match:
            report.add(rel, number, "skip-grammar", "skip line does not match 'line N: %s - <reason>'" % (
                "<ret> <name>(...)" if mode == "methods" else "<name> (<type>)"), classification)
            continue
        if classification == "managed":
            reason = match.group(1).strip()
            if not any(reason.startswith(prefix) for prefix in SKIP_REASONS) and reason not in CONFIG_DENY_REASONS:
                report.add(rel, number, "skip-vocabulary", "reason %r is outside the closed vocabulary" % reason, classification)


def check_cpp03(rel, code, classification, report):
    for pattern, label in POST_CPP03:
        for match in pattern.finditer(code):
            report.add(rel, line_of(code, match.start()), "cpp03", "post-C++03 construct: %s" % label, classification)


def check_companion(path, text, report, register_text, root):
    rel = relative(path, root)
    code = strip_comments(text)
    class_name = path.name[:-len("Binding.manual.cpp")]
    if class_name not in REGISTER_MANUAL_DEF.findall(code):
        report.add(rel, 1, "companion", "companion must define void registerManual_%s(lua_State* L)" % class_name, "manual")
    match = REGISTER_CLASS.search(code)
    if match:
        report.add(rel, line_of(code, match.start()), "register-class", "companions must not call registerClass", "manual")
    for match in SET_PARENT.finditer(code):
        report.add(rel, line_of(code, match.start()), "parent-location", "setMetatableParent belongs in Register.cpp", "manual")
    if register_text is not None and class_name not in REGISTER_MANUAL_CALL.findall(strip_comments(register_text)):
        report.add(rel, 1, "companion", "Register.cpp does not call registerManual_%s; re-run generate.py emit --all" % class_name, "manual")
    registered = set(REG_ENTRY.findall(code)) | set(REGISTER_HELPER.findall(code))
    documented = set(LUA_COMMENT.findall(text))
    for name in sorted(registered - documented):
        if name.startswith("__"):
            continue
        report.add(rel, 1, "lua-comment", "companion registers '%s' without a '// lua: %s(...) -> ...' comment" % (name, name), "manual")
    check_cpp03(rel, code, "manual", report)


def check_register(path, text, config, companions, report, library_dir, root):
    rel = relative(path, root)
    code = strip_comments(text)
    library_name = config.name if config else library_dir.name
    for name in sorted(set(REGISTER_MANUAL_DECL.findall(code))):
        if name == library_name:
            defined = any(
                re.search(r"\bvoid\s+registerManual_%s\s*\(" % re.escape(name), strip_comments(source.read_text(encoding="utf-8", errors="ignore")))
                for source in library_dir.glob("*.cpp") if source != path)
            if not defined:
                report.add(rel, 1, "companion", "registerManual_%s is declared but no source in %s defines it" % (name, library_dir.name), "managed")
            continue
        if name + "Binding" not in companions:
            report.add(rel, 1, "companion", "registerManual_%s is declared but %sBinding.manual.cpp does not exist" % (name, name), "managed")


_TEMPLATE_DEFINITIONS = None


def check_container_registration(path, text, classification, report, root):
    """Reuse the inventory's rule: class binding files never install container specializations."""
    global _TEMPLATE_DEFINITIONS
    try:
        import generate_binding_inventory as inventory
    except ImportError:
        return
    if _TEMPLATE_DEFINITIONS is None:
        try:
            _TEMPLATE_DEFINITIONS = inventory.find_template_definitions()
        except Exception:
            _TEMPLATE_DEFINITIONS = {}
    source = strip_comments(text)
    aliases = set(re.findall(r"typedef\s+Containers::\w+\s+(\w+Binding)\s*;", source))
    aliases |= {alias for template, _args, alias in re.findall(r"typedef\s+(\w+)\s*<([^;]*?)>\s*(\w+Binding)\s*;", source)
                if template in _TEMPLATE_DEFINITIONS}
    try:
        inventory.validate_container_registration_location(source, relative(path, root), _TEMPLATE_DEFINITIONS, aliases)
    except ValueError as error:
        report.add(relative(path, root), 1, "container-registration", str(error), classification)


def run(libraries=None, emit_check=True, project_root=PROJECT_ROOT, out=print, models_dir=None):
    project_root = pathlib.Path(project_root)
    bindings_dir = project_root / "src" / "Bindings"
    try:
        registry = list(registry_module.discover(project_root))
    except BindgenError as error:
        out("error: %s" % error)
        return 2, None
    CONFIG_DENY_REASONS.clear()
    for library in registry:
        for rule in getattr(library, "classes", []):
            CONFIG_DENY_REASONS.update(rule.deny.values())
    report = Report()
    for library_dir in sorted(p for p in bindings_dir.iterdir() if p.is_dir()):
        config = next((l for l in registry if l.source_dir == library_dir), None)
        if libraries and library_dir.name not in libraries and not (config and config.name in libraries):
            continue
        companions = {}
        for path in sorted(library_dir.rglob("*Binding.manual.cpp")):
            companions[path.name[:-len(".manual.cpp")]] = (path, path.read_text(encoding="utf-8", errors="ignore"))
        register_path = library_dir / (config.register_file if config else "Register.cpp")
        register_text = register_path.read_text(encoding="utf-8", errors="ignore") if register_path.is_file() else None
        for path in sorted(library_dir.rglob("*.cpp")) + sorted(library_dir.rglob("*.h")):
            name = path.name
            text = path.read_text(encoding="utf-8", errors="ignore")
            if name.endswith(".manual.cpp"):
                report.files["manual"] += 1
                check_companion(path, text, report, register_text, project_root)
                continue
            classification = classify(path, text)
            report.files[classification] += 1
            if path == register_path:
                check_register(path, text, config, companions, report, library_dir, project_root)
                continue
            if name.endswith("EnumBinding.cpp") or name.endswith("EnumBinding.h") or not name.endswith("Binding.cpp"):
                if classification == "managed":
                    check_cpp03(relative(path, project_root), strip_comments(text), classification, report)
                continue
            check_class_file(path, text, classification, config, report, companions, project_root)
            check_container_registration(path, text, classification, report, project_root)
        if emit_check and config is not None and config.mode == "managed":
            try:
                from bindgen import model as model_module
                from bindgen import emitter
                from bindgen import MODELS_DIR
                models = pathlib.Path(models_dir) if models_dir else (MODELS_DIR if project_root == PROJECT_ROOT else project_root / "tools" / "bindings" / "models")
                model = model_module.load_model(config.name, models)
                stale = model_module.staleness(model, project_root)
                if stale:
                    report.add(relative(config.path, project_root), 1, "managed-current", "model is stale: %s" % stale, "managed")
                else:
                    for problem in emitter.check_library(config, model, project_root, models_dir=models):
                        report.add(config.source_dir_relative, 1, "managed-current", problem, "managed")
            except BindgenError as error:
                report.add(relative(config.path, project_root), 1, "managed-current", str(error), "managed")
    for path, line, rule, message, classification in report.entries:
        if classification != "legacy":
            out("%s:%d: %s %s" % (path, line, rule, message))
    out("files: %s" % (", ".join("%s %d" % (k, v) for k, v in sorted(report.files.items())) or "none"))
    out("violations: managed %d, manual %d, legacy %d (report only)" % (
        report.counts.get("managed", 0), report.counts.get("manual", 0), report.counts.get("legacy", 0)))
    legacy_by_rule = collections.Counter(rule for _, _, rule, _, cls in report.entries if cls == "legacy")
    if legacy_by_rule:
        out("legacy by rule: " + ", ".join("%s %d" % (k, v) for k, v in sorted(legacy_by_rule.items())))
    return (1 if report.enforced() else 0), report


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--library", action="append", default=[], help="restrict to one library directory or name (repeatable)")
    parser.add_argument("--no-emit-check", action="store_true", help="skip the fresh-emit comparison for managed libraries")
    parser.add_argument("--project-root", default=str(PROJECT_ROOT), help=argparse.SUPPRESS)
    args = parser.parse_args(argv)
    code, _ = run(set(args.library) or None, not args.no_emit_check, pathlib.Path(args.project_root))
    return code


if __name__ == "__main__":
    sys.exit(main())
