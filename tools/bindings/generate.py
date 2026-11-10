"""KenshiLua binding generator command line (OgreBindingsPlan.md section 6.7).

    python tools/bindings/generate.py parse   --library Ogre [--lenient] [--libclang PATH]
    python tools/bindings/generate.py emit    --library Ogre --class SceneNode [--class Node ...] | --all [--out DIR]
    python tools/bindings/generate.py emit    --library Kenshi --class FarmBuilding [--out tools/generated/]
    python tools/bindings/generate.py check   --library Ogre | --all
    python tools/bindings/generate.py explain --library Ogre --class SceneNode [--method translate]

Only ``parse`` needs libclang (tools/bindings/requirements.txt). The other commands
read the committed model under tools/bindings/models/.
"""

import argparse
import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))

from bindgen import PROJECT_ROOT, MODELS_DIR, BindgenError  # noqa: E402
from bindgen import registry as registry_module  # noqa: E402
from bindgen import model as model_module  # noqa: E402


def add_library_argument(parser, required=True):
    parser.add_argument("--library", required=required, help="library name from src/Bindings/*/binding.toml")


def command_parse(args, registry):
    from bindgen import parser as parser_module

    config = registry.get(args.library)
    if config.mode == "legacy" and not args.force_legacy:
        print("library %s is legacy (registry metadata only); pass --force-legacy to parse it anyway" % config.name)
        return 2
    model, parser = parser_module.parse_library(config, PROJECT_ROOT, lenient=args.lenient,
                                                libclang_path=args.libclang)
    path = model_module.model_path(config.name, args.models_dir)
    model_module.write_model(model, path)
    diagnostics = model["diagnostics"]
    print("parsed %s in %.1fs: %d classes, %d enums, %d typedefs, %d free operators"
          % (config.name, parser.parse_seconds, len(model["classes"]), len(model["enums"]),
             len(model["typedefs"]), len(model["free_functions"])))
    print("diagnostics: %d error(s), %d fatal(s), %d warning(s)"
          % (diagnostics["errors"], diagnostics["fatals"], diagnostics["warnings"]))
    for key, count in sorted(diagnostics.get("by_category", {}).items()):
        print("  %-24s %d" % (key, count))
    shown = 0
    for entry in parser.diagnostics:
        if entry["severity"] in ("error", "fatal") and shown < args.show_errors:
            shown += 1
            print("  %s:%d: %s" % (entry["file"], entry["line"], entry["message"]))
    print("model written to %s (%d input files hashed)" % (path, len(model["inputs"])))
    return 0


def command_emit(args, registry):
    from bindgen import emitter

    config = registry.get(args.library)
    if config.mode == "legacy":
        raise BindgenError("library %s is legacy; nothing is generated for it" % config.name)
    if not args.classes and not args.all:
        raise BindgenError("emit needs --class NAME (repeatable) or --all")
    model = model_module.load_model(config.name, args.models_dir)
    model_module.require_fresh(model, PROJECT_ROOT)
    out_dir = pathlib.Path(args.out) if args.out else None
    result = emitter.emit_library(config, model, PROJECT_ROOT, classes=args.classes or None, all_classes=args.all,
                                  out_dir=out_dir, models_dir=args.models_dir, update_project=args.all and out_dir is None)
    for path in result.written:
        print("wrote %s" % path)
    for path in result.deleted:
        print("deleted %s" % path)
    if result.unchanged:
        print("%d file(s) unchanged" % len(result.unchanged))
    for message in result.notes:
        print(message)
    return 0


def command_check(args, registry):
    from bindgen import emitter

    libraries = registry.managed() if args.all else [registry.get(args.library)]
    if not args.all and libraries[0].mode != "managed":
        print("library %s is %s; check applies to managed libraries only" % (libraries[0].name, libraries[0].mode))
        return 0
    failures = 0
    for config in libraries:
        model = model_module.load_model(config.name, args.models_dir)
        reason = model_module.staleness(model, PROJECT_ROOT)
        if reason:
            print("%s: model is stale: %s" % (config.name, reason))
            failures += 1
            continue
        problems = emitter.check_library(config, model, PROJECT_ROOT, models_dir=args.models_dir)
        for problem in problems:
            print("%s: %s" % (config.name, problem))
        failures += len(problems)
        if not problems:
            print("%s: generated files are current" % config.name)
    return 1 if failures else 0


def command_explain(args, registry):
    from bindgen import explain

    config = registry.get(args.library)
    model = model_module.load_model(config.name, args.models_dir)
    stale = model_module.staleness(model, PROJECT_ROOT)
    if stale:
        print("note: model is stale (%s)" % stale)
    text = explain.explain_class(config, model, PROJECT_ROOT, args.class_name, method=args.method)
    print(text)
    return 0


def build_parser():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--models-dir", default=str(MODELS_DIR), help=argparse.SUPPRESS)
    subparsers = parser.add_subparsers(dest="command", required=True)

    parse_cmd = subparsers.add_parser("parse", help="parse the configured headers with libclang into the model")
    add_library_argument(parse_cmd)
    parse_cmd.add_argument("--lenient", action="store_true", help="continue despite errors inside the configured headers")
    parse_cmd.add_argument("--libclang", default=None, help="path to libclang.dll (default: the libclang wheel or KENSHILUA_LIBCLANG)")
    parse_cmd.add_argument("--show-errors", type=int, default=20, help=argparse.SUPPRESS)
    parse_cmd.add_argument("--force-legacy", action="store_true", help=argparse.SUPPRESS)
    parse_cmd.set_defaults(func=command_parse)

    emit_cmd = subparsers.add_parser("emit", help="emit binding files from the model")
    add_library_argument(emit_cmd)
    emit_cmd.add_argument("--class", dest="classes", action="append", default=[], help="class to emit (repeatable)")
    emit_cmd.add_argument("--all", action="store_true", help="emit every configured class, Register.cpp and the enum file")
    emit_cmd.add_argument("--out", default=None, help="output directory (default: the library source dir, or tools/generated/ for scaffold mode)")
    emit_cmd.set_defaults(func=command_emit)

    check_cmd = subparsers.add_parser("check", help="verify managed files match a fresh emit and are in the project")
    add_library_argument(check_cmd, required=False)
    check_cmd.add_argument("--all", action="store_true", help="check every managed library")
    check_cmd.set_defaults(func=command_check)

    explain_cmd = subparsers.add_parser("explain", help="print each member's decision, reason and link evidence")
    add_library_argument(explain_cmd)
    explain_cmd.add_argument("--class", dest="class_name", required=True)
    explain_cmd.add_argument("--method", default=None)
    explain_cmd.set_defaults(func=command_explain)
    return parser


def main(argv=None):
    parser = build_parser()
    args = parser.parse_args(argv)
    if args.command == "check" and not args.all and not args.library:
        parser.error("check needs --library NAME or --all")
    try:
        registry = registry_module.discover(PROJECT_ROOT)
        return args.func(args, registry)
    except BindgenError as error:
        print("error: %s" % error, file=sys.stderr)
        return 1


if __name__ == "__main__":
    sys.exit(main())
