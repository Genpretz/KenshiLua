"""Discovers the binding libraries: every src/Bindings/*/binding.toml."""

import pathlib

from . import PROJECT_ROOT, BindgenError
from .config import load_config


class RegistryError(BindgenError):
    pass


class Registry:
    def __init__(self, libraries):
        self.libraries = libraries

    def names(self):
        return [library.name for library in self.libraries]

    def get(self, name):
        for library in self.libraries:
            if library.name.lower() == name.lower():
                return library
        raise RegistryError("unknown library '%s' (known: %s)" % (name, ", ".join(self.names()) or "none"))

    def __iter__(self):
        return iter(self.libraries)

    def managed(self):
        return [library for library in self.libraries if library.mode == "managed"]


def discover(project_root=PROJECT_ROOT, bindings_dir=None):
    """Load every src/Bindings/*/binding.toml in directory order."""
    project_root = pathlib.Path(project_root)
    bindings_dir = pathlib.Path(bindings_dir) if bindings_dir else project_root / "src" / "Bindings"
    libraries = []
    seen = {}
    for path in sorted(bindings_dir.glob("*/binding.toml")):
        config = load_config(path, project_root)
        if config.name in seen:
            raise RegistryError("library name '%s' used by both %s and %s" % (config.name, seen[config.name], path))
        seen[config.name] = path
        libraries.append(config)
    return Registry(libraries)
