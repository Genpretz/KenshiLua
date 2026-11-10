-- Shared helpers for the generated per-class baseline suites under
-- kltest/suites/bindings/<Library>/<Class>.baseline.lua. The generator
-- (tools/testing/generate_binding_tests.py) emits a `class` table and calls
-- these functions; nothing here calls a setter or a bound method.

local M = {}

local MAX_CHAIN = 32

local function resolve_global(path)
    local cur = _G
    for part in path:gmatch("[^%.]+") do
        if type(cur) ~= "table" then
            return nil
        end
        cur = cur[part]
    end
    return cur
end

local function registry_metatable(name)
    return debug.getregistry()[name]
end

-- Name of the metatable that an instance carries, or the plain Lua type.
local function type_name(value)
    local mt = getmetatable(value)
    if type(mt) == "table" then
        local name = rawget(mt, "__name")
        if type(name) == "string" then
            return name
        end
    end
    return type(value)
end

-- Walks the metatable chain that setMetatableParent builds: each class metatable
-- has a metatable whose __index is the parent class metatable.
local function metatable_chain_reaches(value, metatable_name)
    local mt = getmetatable(value)
    local depth = 0
    while type(mt) == "table" and depth < MAX_CHAIN do
        if rawget(mt, "__name") == metatable_name then
            return true
        end
        local link = getmetatable(mt)
        mt = type(link) == "table" and rawget(link, "__index") or nil
        depth = depth + 1
    end
    return false
end

local function chain_field(value, key)
    local mt = getmetatable(value)
    local depth = 0
    while type(mt) == "table" and depth < MAX_CHAIN do
        local field = rawget(mt, key)
        if field ~= nil then
            return field
        end
        local link = getmetatable(mt)
        mt = type(link) == "table" and rawget(link, "__index") or nil
        depth = depth + 1
    end
    return nil
end

M.resolve_global = resolve_global
M.type_name = type_name
M.metatable_chain_reaches = metatable_chain_reaches

-- A generated table of functions without a metatable (an enum struct's MyGUI.Align.isLeft):
-- the table exists and every bound function, member or static, is a function on it.
function M.expect_functions(t, class)
    local tbl = resolve_global(class.class_table or "")
    t.assert_equal(type(tbl), "table", class.lua_type .. " table missing: " .. tostring(class.class_table))
    if type(tbl) ~= "table" then
        return
    end
    for i = 1, #class.methods do
        local name = class.methods[i].name
        t.assert_equal(type(rawget(tbl, name)), "function", class.lua_type .. "." .. name .. " must be a function")
    end
end

function M.expect_metatable(t, class)
    local mt = registry_metatable(class.metatable)
    t.assert_equal(type(mt), "table", class.lua_type .. " metatable missing: " .. class.metatable)
    t.assert_equal(rawget(mt, "__name"), class.metatable, class.lua_type .. " metatable __name")
    if class.class_table then
        t.assert_not_nil(resolve_global(class.class_table), class.lua_type .. " class table missing: " .. class.class_table)
    end
end

-- Every bound method resolves to a function (statics on the class table first, then
-- the metatable), and every property has its getter or setter entry. Value types with
-- a custom C indexer have no __getters table; their properties are read on an instance.
function M.expect_methods(t, class)
    local mt = registry_metatable(class.metatable)
    t.assert_not_nil(mt, class.lua_type .. " metatable missing: " .. class.metatable)
    local class_table = class.class_table and resolve_global(class.class_table) or nil
    for i = 1, #class.methods do
        local m = class.methods[i]
        local fn = nil
        if m.static and type(class_table) == "table" then
            fn = rawget(class_table, m.name)
        end
        if fn == nil then
            fn = mt[m.name]
        end
        t.assert_equal(type(fn), "function", class.lua_type .. "." .. m.name .. " must resolve to a function")
    end
    if class.custom_indexer then
        return
    end
    local getters = rawget(mt, "__getters")
    local setters = rawget(mt, "__setters")
    for i = 1, #class.properties do
        local p = class.properties[i]
        if p.readable then
            t.assert_not_nil(getters and getters[p.name], class.lua_type .. "." .. p.name .. " getter missing on " .. class.metatable)
        end
        if p.writable then
            t.assert_not_nil(setters and setters[p.name], class.lua_type .. "." .. p.name .. " setter missing on " .. class.metatable)
        end
    end
end

-- Each link of the parent chain is in place and every inherited member resolves both on
-- the declaring ancestor and through the class's own metatable.
function M.expect_inherited(t, class)
    local reg = debug.getregistry()
    local mt = reg[class.metatable]
    t.assert_not_nil(mt, class.lua_type .. " metatable missing: " .. class.metatable)
    local child_meta = class.metatable
    for i = 1, #class.chain do
        local link = class.chain[i]
        local child = reg[child_meta]
        local parent = reg[link.metatable]
        t.assert_not_nil(parent, class.lua_type .. " parent metatable missing: " .. link.metatable)
        local child_link = getmetatable(child)
        local fallback = child_link and rawget(child_link, "__index")
        t.assert_equal(fallback, parent, class.lua_type .. " inheritance link broken to " .. link.metatable)
        for j = 1, #link.methods do
            local name = link.methods[j]
            t.assert_equal(type(parent[name]), "function", link.lua_type .. "." .. name .. " must resolve to a function")
            t.assert_equal(type(mt[name]), "function", class.lua_type .. "." .. name .. " inherited from " .. link.lua_type .. " must resolve through the chain")
        end
        if not link.custom_indexer then
            local parent_getters = rawget(parent, "__getters")
            for j = 1, #link.properties do
                local name = link.properties[j]
                t.assert_not_nil(parent_getters and parent_getters[name], link.lua_type .. "." .. name .. " getter missing on " .. link.metatable)
            end
        end
        child_meta = link.metatable
    end
end

function M.expect_enum(t, class)
    for i = 1, #class.enums do
        local e = class.enums[i]
        local tbl = resolve_global(e.name)
        t.assert_not_nil(tbl, "enum table missing: " .. e.name)
        ---@cast tbl -nil
        for j = 1, #e.constants do
            local c = e.constants[j]
            t.assert_equal(tbl[c[1]], c[2], e.name .. "." .. c[1] .. " constant value")
        end
    end
end

-- tostring must come from a __tostring in the chain and name the class, either the
-- declared one or the most-derived one the instance was pushed with.
function M.expect_tostring(t, inst, class)
    t.assert_not_nil(chain_field(inst, "__tostring"), class.lua_type .. ": metatable " .. class.metatable .. " has no __tostring")
    local text = tostring(inst)
    t.assert_equal(type(text), "string", class.lua_type .. " tostring result")
    local actual = type_name(inst)
    local actual_short = actual:match("([^%.]+)$")
    local ok = text:find(class.short_name, 1, true) ~= nil
        or (actual_short ~= nil and text:find(actual_short, 1, true) ~= nil)
    t.assert_true(ok, string.format("%s tostring %q does not name the class (%s)", class.lua_type, text, actual))
end

local function describe_spec(spec)
    if spec.kind == "primitive" then
        return spec.name
    elseif spec.kind == "class" then
        return spec.name
    elseif spec.kind == "record" then
        return "table with " .. table.concat(spec.fields, ", ")
    elseif spec.kind == "union" then
        local parts = {}
        for i = 1, #spec.options do
            parts[i] = describe_spec(spec.options[i])
        end
        return table.concat(parts, " or ")
    end
    return "any"
end

local function matches_spec(value, spec)
    if spec.kind == "any" then
        return true
    elseif spec.kind == "primitive" then
        return type(value) == spec.name
    elseif spec.kind == "class" then
        return (type(value) == "userdata" or type(value) == "table") and metatable_chain_reaches(value, spec.metatable)
    elseif spec.kind == "record" then
        if type(value) ~= "table" then
            return false
        end
        for i = 1, #spec.fields do
            if value[spec.fields[i]] == nil then
                return false
            end
        end
        return true
    elseif spec.kind == "union" then
        for i = 1, #spec.options do
            if matches_spec(value, spec.options[i]) then
                return true
            end
        end
        return false
    end
    return false
end

-- A property value is nil or has its declared Lua type. spec is one of
-- { kind = "any" }, { kind = "primitive", name = ... }, { kind = "class", metatable = ... },
-- { kind = "record", fields = { ... } } or { kind = "union", options = { ... } }.
function M.expect_lua_type(t, value, spec, label)
    if value == nil then
        return
    end
    t.assert_true(matches_spec(value, spec), string.format("%s: expected %s or nil, got %s", label, describe_spec(spec), type_name(value)))
end

local function acquire(t, class)
    local providers = require("kltest.providers")
    local entry, library = providers.find(class.lua_type)
    if entry == nil or library == nil then
        t.skip("no provider")
    end
    -- t.skip raises, so neither is nil past this point.
    ---@cast entry -nil
    ---@cast library -nil
    if entry.kind == "unreachable" then
        t.skip("unreachable: " .. tostring(entry.reason))
    end
    local inst = nil
    local cleanup = nil
    if entry.kind == "steps" then
        local root = library.roots[entry.root]
        t.assert_not_nil(root, class.lua_type .. " provider root missing: " .. tostring(entry.root))
        ---@cast root -nil
        local value = root.get(t, providers)
        t.assert_not_nil(value, "provider root '" .. entry.root .. "' returned nil")
        ---@cast value -nil
        local path = entry.root
        for i = 1, #entry.steps do
            local step = entry.steps[i]
            path = path .. "." .. step.name .. (step.call and "()" or "")
            local next_value
            if step.call then
                local fn = value[step.name]
                t.assert_equal(type(fn), "function", "provider path " .. path .. " is not a function")
                next_value = fn(value)
            else
                next_value = value[step.name]
            end
            t.assert_not_nil(next_value, "provider path " .. path .. " yielded nil")
            ---@cast next_value -nil
            value = next_value
        end
        inst = value
    elseif entry.kind == "lua" or entry.kind == "construct" then
        inst = entry.get(t, providers)
        if entry.cleanup then
            cleanup = function()
                entry.cleanup(t, providers, inst)
            end
        end
    else
        error("unknown provider kind " .. tostring(entry.kind), 2)
    end
    return inst, cleanup
end

-- Obtains an instance through the provider map, runs body(inst), and runs the provider's
-- cleanup whether or not the body passed. A missing or unreachable provider skips the case.
function M.with_instance(t, class, body)
    local inst, cleanup = acquire(t, class)
    local ok, err = pcall(function()
        t.assert_not_nil(inst, "provider for " .. class.lua_type .. " returned nil")
        t.assert_true(metatable_chain_reaches(inst, class.metatable),
            "provider for " .. class.lua_type .. " returned a " .. type_name(inst) .. ", expected " .. class.metatable)
        body(inst)
    end)
    if cleanup then
        local ok_cleanup, err_cleanup = pcall(cleanup)
        if ok and not ok_cleanup then
            ok = false
            err = "provider cleanup failed: " .. tostring(err_cleanup)
        end
    end
    if not ok then
        error(err, 0)
    end
end

return M
