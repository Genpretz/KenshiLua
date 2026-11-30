#include "pch.h"
#include "TestFramework.h"
#include "TestStubs.h"
#include "Lua/BindingHelpers.h"

namespace
{
    struct TestBase
    {
        int id;
        explicit TestBase(int v = 0) : id(v) {}
    };

    struct TestDerived : public TestBase
    {
        int extra;
        TestDerived(int v, int e) : TestBase(v), extra(e) {}
    };

    struct TrackedValue
    {
        static int aliveCount;
        static int destructCount;
        int value;

        explicit TrackedValue(int v = 0) : value(v) { ++aliveCount; }
        TrackedValue(const TrackedValue& other) : value(other.value) { ++aliveCount; }
        ~TrackedValue()
        {
            --aliveCount;
            ++destructCount;
        }
    };

    int TrackedValue::aliveCount = 0;
    int TrackedValue::destructCount = 0;

    void registerSimpleMetatable(lua_State* L, const char* name, const char* parentName = NULL)
    {
        luaL_newmetatable(L, name);
        lua_pushstring(L, name);
        lua_setfield(L, -2, "__name");

        if (parentName)
        {
            // Match KenshiLua inheritance layout: metatable of childMT has __index = parentMT.
            lua_newtable(L);
            luaL_getmetatable(L, parentName);
            lua_setfield(L, -2, "__index");
            lua_setmetatable(L, -2);
        }

        lua_pop(L, 1);
    }

    int luaCallCheckBase(lua_State* L)
    {
        TestBase* obj = KenshiLua::checkObject<TestBase>(L, 1, "Test.Base");
        lua_pushinteger(L, obj->id);
        return 1;
    }
}

TEST_CASE(BindingHelpers, NormalizeAndMatchSourcePaths)
{
    CHECK_STREQ(KenshiLua::normalizeSourceString("@C:\\Mods\\MyMod\\Scripts\\Init.lua"),
        "c:/mods/mymod/scripts/init.lua");
    CHECK_STREQ(KenshiLua::normalizeSourceString(""), "");

    CHECK(KenshiLua::sourceMatches("@mods/MyMod/scripts/test.lua", "C:\\Kenshi\\mods\\mymod\\scripts\\TEST.lua"));
    CHECK(!KenshiLua::sourceMatches("@mods/MyMod/scripts/a.lua", "@mods/MyMod/scripts/b.lua"));
    CHECK(!KenshiLua::sourceMatches("", "a.lua"));
    CHECK(!KenshiLua::sourceMatches("a.lua", ""));
}

TEST_CASE(BindingHelpers, PushTestCheckObjectAndInheritance)
{
    TestStubs::resetAll();
    lua_State* L = luaL_newstate();
    luaL_openlibs(L);

    registerSimpleMetatable(L, "Test.Base");
    registerSimpleMetatable(L, "Test.Derived", "Test.Base");
    registerSimpleMetatable(L, "Test.Unrelated");

    TestBase baseObj(42);
    TestDerived derivedObj(99, 7);
    int unrelatedObj = 123;

    // Null pointer pushes nil cleanly.
    CHECK_EQ(KenshiLua::pushObject<TestBase>(L, NULL, "Test.Base"), 1);
    CHECK(lua_isnil(L, -1));
    lua_pop(L, 1);

    // Missing metatable pushes nil and logs a warning without leaving stack garbage.
    int topBefore = lua_gettop(L);
    CHECK_EQ(KenshiLua::pushObject<TestBase>(L, &baseObj, "Test.Missing"), 1);
    CHECK(lua_isnil(L, -1));
    CHECK_EQ(lua_gettop(L), topBefore + 1);
    CHECK(TestStubs::hasLogContaining(KenshiLua::LogLevel_Warn, "Test.Missing"));
    lua_pop(L, 1);

    // Exact match and derived->base match (including negative index and __isa cache).
    KenshiLua::pushObject<TestBase>(L, &baseObj, "Test.Base");
    KenshiLua::pushObject<TestDerived>(L, &derivedObj, "Test.Derived");
    KenshiLua::pushObject<int>(L, &unrelatedObj, "Test.Unrelated");

    CHECK_EQ(KenshiLua::testObject<TestBase>(L, 1, "Test.Base"), &baseObj);
    CHECK_EQ(KenshiLua::testObject<TestDerived>(L, 1, "Test.Derived"), (TestDerived*)0);

    // First lookup populates __isa cache; second lookup hits cache.
    CHECK_EQ(KenshiLua::testObject<TestBase>(L, 2, "Test.Base"), (TestBase*)&derivedObj);
    CHECK_EQ(KenshiLua::testObject<TestBase>(L, -2, "Test.Base"), (TestBase*)&derivedObj);
    CHECK_EQ(KenshiLua::testObject<TestDerived>(L, 2, "Test.Derived"), &derivedObj);

    // Unrelated userdata fails testObject and raises a descriptive error from checkObject.
    CHECK_EQ(KenshiLua::testObject<TestBase>(L, 3, "Test.Base"), (TestBase*)0);

    lua_pushcfunction(L, luaCallCheckBase);
    lua_pushvalue(L, 3);
    int status = lua_pcall(L, 1, 1, 0);
    CHECK(status != 0);
    std::string errMsg = lua_tostring(L, -1);
    CHECK(errMsg.find("Test.Base expected, got Test.Unrelated") != std::string::npos);
    lua_pop(L, 1);

    // checkObject succeeds on derived instance.
    lua_pushcfunction(L, luaCallCheckBase);
    lua_pushvalue(L, 2);
    CHECK_EQ(lua_pcall(L, 1, 1, 0), 0);
    CHECK_EQ((int)lua_tointeger(L, -1), 99);
    lua_pop(L, 1);

    lua_close(L);
}

TEST_CASE(BindingHelpers, OwnedVsBorrowedGarbageCollection)
{
    TestStubs::resetAll();
    TrackedValue::aliveCount = 0;
    TrackedValue::destructCount = 0;

    lua_State* L = luaL_newstate();
    luaL_openlibs(L);
    registerSimpleMetatable(L, "Test.Tracked");

    // Borrowed instance must never be destroyed by Lua GC.
    TrackedValue borrowed(11);
    CHECK_EQ(TrackedValue::aliveCount, 1);
    KenshiLua::pushObject<TrackedValue>(L, &borrowed, "Test.Tracked");
    CHECK_EQ(KenshiLua::testObject<TrackedValue>(L, -1, "Test.Tracked"), &borrowed);
    lua_pop(L, 1);
    lua_gc(L, LUA_GCCOLLECT, 0);
    CHECK_EQ(TrackedValue::destructCount, 0);
    CHECK_EQ(TrackedValue::aliveCount, 1);

    // Owned copy via pushValue must be readable as Test.Tracked and destroyed by Lua GC.
    {
        TrackedValue source(55);
        CHECK_EQ(KenshiLua::pushValue<TrackedValue>(L, source, "Test.Tracked"), 1);
        TrackedValue* ud = KenshiLua::testObject<TrackedValue>(L, -1, "Test.Tracked");
        CHECK(ud != NULL);
        CHECK(ud != &source);
        CHECK_EQ(ud->value, 55);
        lua_pop(L, 1);
    }
    int destructsBeforeGc = TrackedValue::destructCount;
    lua_gc(L, LUA_GCCOLLECT, 0);
    CHECK_EQ(TrackedValue::destructCount, destructsBeforeGc + 1);
    CHECK_EQ(TrackedValue::aliveCount, 1); // Only `borrowed` remains alive.

    lua_close(L);
}

TEST_CASE(BindingHelpers, PushArgumentTypeNameFormatsAllKinds)
{
    lua_State* L = luaL_newstate();
    registerSimpleMetatable(L, "Test.Named");
    int dummy = 0;

    lua_pushinteger(L, 5);
    CHECK_STREQ(KenshiLua::pushArgumentTypeName(L, -1), "number");
    lua_pop(L, 2);

    lua_pushlightuserdata(L, &dummy);
    CHECK_STREQ(KenshiLua::pushArgumentTypeName(L, -1), "lightuserdata");
    lua_pop(L, 2);

    KenshiLua::pushObject<int>(L, &dummy, "Test.Named");
    CHECK_STREQ(KenshiLua::pushArgumentTypeName(L, -1), "Test.Named");
    lua_pop(L, 2);

    CHECK_EQ(lua_gettop(L), 0);
    lua_close(L);
}
