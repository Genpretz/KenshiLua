"""KenshiLua binding generator package.

Modules:
    registry   discovers src/Bindings/*/binding.toml
    config     validates a binding.toml into a LibraryConfig
    parser     libclang front-end (imported lazily; only ``parse`` needs it)
    model      binding model schema, deterministic JSON, input hashing
    linkcheck  .def export lookup, KenshiLib.lib symbol index, RVA fallback
    emitter    C++ emitter for class bindings in the house style
    register   Register.cpp and <Library>EnumBinding.cpp/.h
    project    KenshiLua.vcxproj and .filters item maintenance
    explain    per-member decision report
"""

import pathlib

PROJECT_ROOT = pathlib.Path(__file__).resolve().parents[3]
MODELS_DIR = PROJECT_ROOT / "tools" / "bindings" / "models"


class BindgenError(Exception):
    """Base error for generator failures that should be reported, not traced."""
