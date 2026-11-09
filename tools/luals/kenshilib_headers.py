"""Compatibility shim: the shared SDK header tooling moved to ``sdk_headers.py``.

Kept for one release so external scripts that import ``kenshilib_headers`` keep
working. New code imports ``sdk_headers`` directly.
"""

import sys as _sys

import sdk_headers as _sdk_headers
from sdk_headers import *  # noqa: F401,F403

# Re-export the module-level constants and private-looking helpers the star
# import leaves out, so attribute access through this name keeps working.
for _name in dir(_sdk_headers):
    if _name.startswith("__"):
        continue
    globals().setdefault(_name, getattr(_sdk_headers, _name))

_sys.modules[__name__].__doc__ = __doc__
