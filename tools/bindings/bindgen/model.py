"""Binding model (OgreBindingsPlan.md section 6.2): JSON schema, hashing, staleness.

The model is produced by ``parser`` on developer machines and committed under
``tools/bindings/models/<Library>.json``. ``emit``, ``check`` and ``explain`` read
it and refuse a stale one (the SHA-256 of its inputs no longer matches).
"""

import hashlib
import json
import pathlib

from . import PROJECT_ROOT, MODELS_DIR, BindgenError

SCHEMA_VERSION = 1

LINK_STATUSES = ("exported", "inline", "virtual", "rva", "missing", "unknown")


class ModelError(BindgenError):
    pass


def model_path(library_name, models_dir=MODELS_DIR):
    return pathlib.Path(models_dir) / (library_name + ".json")


def dumps(model):
    """Deterministic JSON: sorted keys, two-space indent, trailing newline."""
    return json.dumps(model, indent=2, sort_keys=True, ensure_ascii=False) + "\n"


def hash_inputs(project_root, relative_paths, extra_texts=()):
    """SHA-256 over (relative path, file bytes) pairs in sorted order plus extra texts.

    CRLF is read as LF, so a Windows checkout and a Linux checkout of the same
    commit give the same hash.
    """
    digest = hashlib.sha256()
    for relative in sorted(set(relative_paths)):
        path = pathlib.Path(project_root) / relative
        if not path.is_file():
            raise ModelError("model input is missing: %s" % relative)
        digest.update(relative.encode("utf-8"))
        digest.update(b"\0")
        digest.update(path.read_bytes().replace(b"\r\n", b"\n"))
        digest.update(b"\0")
    for text in extra_texts:
        digest.update(text.encode("utf-8"))
        digest.update(b"\0")
    return digest.hexdigest()


def new_model(library_name):
    return {
        "schema_version": SCHEMA_VERSION,
        "library": library_name,
        "inputs": [],
        "inputs_sha256": "",
        "parser": {},
        "diagnostics": {},
        "typedefs": {},
        "types": {},
        "enums": {},
        "classes": {},
        "free_functions": [],
    }


def write_model(model, path):
    path = pathlib.Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(dumps(model), encoding="utf-8", newline="\n")


def load_model(library_name, models_dir=MODELS_DIR):
    path = model_path(library_name, models_dir)
    if not path.is_file():
        raise ModelError("no model for library '%s' at %s; run: python tools/bindings/generate.py parse --library %s"
                         % (library_name, path, library_name))
    try:
        model = json.loads(path.read_text(encoding="utf-8"))
    except json.JSONDecodeError as error:
        raise ModelError("%s: invalid JSON (%s)" % (path, error))
    version = model.get("schema_version")
    if version != SCHEMA_VERSION:
        raise ModelError("%s: schema_version %r, expected %d; re-run parse" % (path, version, SCHEMA_VERSION))
    if model.get("library") != library_name:
        raise ModelError("%s: model is for library %r, not %r" % (path, model.get("library"), library_name))
    return model


def staleness(model, project_root=PROJECT_ROOT):
    """Return None when the model is fresh, or a message describing why it is stale."""
    inputs = model.get("inputs") or []
    if not inputs or not model.get("inputs_sha256"):
        return "model records no inputs"
    try:
        current = hash_inputs(project_root, inputs)
    except ModelError as error:
        return str(error)
    if current != model["inputs_sha256"]:
        return "inputs changed since the model was parsed (sha256 %s, model %s)" % (
            current[:12], model["inputs_sha256"][:12])
    return None


def require_fresh(model, project_root=PROJECT_ROOT):
    reason = staleness(model, project_root)
    if reason:
        raise ModelError("model for %s is stale: %s; run: python tools/bindings/generate.py parse --library %s"
                         % (model.get("library"), reason, model.get("library")))


def class_entry(model, qualified):
    entry = model["classes"].get(qualified)
    if entry is None:
        raise ModelError("class %s is not in the %s model (not parsed, or not in the allowlist when parsed)"
                         % (qualified, model.get("library")))
    return entry


def find_class(model, name, namespace=""):
    """Resolve a user-supplied class name: qualified, namespace-relative or bare."""
    classes = model["classes"]
    if name in classes:
        return name
    if namespace and (namespace + "::" + name) in classes:
        return namespace + "::" + name
    candidates = [key for key in classes if key.split("::")[-1] == name or key.endswith("::" + name.replace("_", "::"))]
    if len(candidates) == 1:
        return candidates[0]
    if not candidates:
        raise ModelError("class '%s' is not in the %s model" % (name, model.get("library")))
    raise ModelError("class '%s' is ambiguous in the %s model: %s" % (name, model.get("library"), ", ".join(candidates)))
