-- GENERATED FILE - do not edit. Regenerate with: python tools/testing/generate_binding_tests.py
-- Provider tables of every library in the per-class binding test layout.

local M = {}
M.order = { "MyGUI", "Ogre" }
M.libraries = {
    MyGUI = require("kltest.providers.MyGUI"),
    Ogre = require("kltest.providers.Ogre"),
}

-- Returns the provider entry for a Lua type and the library table that owns it.
function M.find(lua_type)
    for i = 1, #M.order do
        local library = M.libraries[M.order[i]]
        local entry = library.types[lua_type]
        if entry ~= nil then
            return entry, library
        end
    end
    return nil, nil
end

return M
