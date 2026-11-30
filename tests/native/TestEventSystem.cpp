#include "pch.h"
#include "TestFramework.h"
#include "TestStubs.h"
#include "EventSystem.h"
#include "Lua/LuaLock.h"
#include "Lua/LuaState.h"

namespace
{
    struct IntPairPusher : public KenshiLua::IArgPusher
    {
        int a;
        int b;
        IntPairPusher(int first, int second) : a(first), b(second) {}
        virtual int push(lua_State* L) const
        {
            lua_pushinteger(L, a);
            lua_pushinteger(L, b);
            return 2;
        }
    };

    struct EventTestFixture
    {
        KenshiLua::LuaState lua;

        EventTestFixture()
        {
            TestStubs::resetAll();
            CHECK(lua.initialize());
            KenshiLua::g_luaState = &lua;
            KenshiLua::EventSystem::get().initialize(lua.getState());
        }

        ~EventTestFixture()
        {
            KenshiLua::EventSystem::get().clear();
            KenshiLua::g_luaState = NULL;
            lua.close();
        }

        lua_State* L() { return lua.getState(); }
    };
}

TEST_CASE(LuaState, PcallWithTracebackCapturesErrorsAndPreservesStack)
{
    TestStubs::resetAll();
    KenshiLua::LuaState lua;
    CHECK(lua.initialize());
    lua_State* L = lua.getState();
    KenshiLua::ScopedLuaLock lock;

    CHECK_EQ(luaL_loadstring(L, "return 21 + 21"), 0);
    std::string err;
    CHECK(KenshiLua::LuaState::pcallWithTraceback(L, 0, 1, &err));
    CHECK(err.empty());
    CHECK_EQ((int)lua_tointeger(L, -1), 42);
    lua_pop(L, 1);

    CHECK_EQ(luaL_loadstring(L, "local function boom() error('kaboom') end boom()"), 0);
    CHECK(!KenshiLua::LuaState::pcallWithTraceback(L, 0, 0, &err));
    CHECK(err.find("kaboom") != std::string::npos);
    CHECK(err.find("stack traceback:") != std::string::npos);
    CHECK_EQ(lua_gettop(L), 0);

    lua.close();
}

TEST_CASE(LuaLock, RecursiveAcquireAndRelease)
{
    CHECK(!KenshiLua::LuaLock::heldByCurrentThread());
    KenshiLua::LuaLock::acquire();
    CHECK(KenshiLua::LuaLock::heldByCurrentThread());
    KenshiLua::LuaLock::acquire();
    CHECK(KenshiLua::LuaLock::heldByCurrentThread());
    KenshiLua::LuaLock::release();
    CHECK(KenshiLua::LuaLock::heldByCurrentThread());
    KenshiLua::LuaLock::release();
    CHECK(!KenshiLua::LuaLock::heldByCurrentThread());
}

TEST_CASE(EventSystem, DispatchConsumeErrorIsolationAndTypedReturns)
{
    EventTestFixture fx;
    TestStubs::registerEvent("Test::OnPing");
    TestStubs::registerEvent("Test::OnQuery");
    TestStubs::registerLegacyEventAlias("onLegacyPing", "Test::OnPing");

    lua_State* L = fx.L();
    const char* script =
        "calls = {}\n"
        "id1 = Events.on('onLegacyPing', function(a, b)\n"
        "    table.insert(calls, 'h1:' .. a .. ':' .. b)\n"
        "    error('boom in h1')\n"
        "end)\n"
        "id2 = Events.on('Test::OnPing', function(a, b)\n"
        "    table.insert(calls, 'h2:' .. (a + b))\n"
        "    return false\n"
        "end)\n"
        "id3 = Events.on('Test::OnPing', function(a, b)\n"
        "    table.insert(calls, 'h3_should_not_run')\n"
        "end)\n"
        "Events.on('Test::OnQuery', function() return 'hello' end)\n";

    {
        KenshiLua::ScopedLuaLock lock;
        CHECK(!luaL_dostring(L, script));
    }

    // Hook was installed for canonical event name resolved from legacy alias.
    CHECK(!TestStubs::getInstalledHooks().empty());
    CHECK_STREQ(TestStubs::getInstalledHooks()[0], "Test::OnPing");

    IntPairPusher args(3, 4);
    std::string firstError;
    int rc = KenshiLua::EventSystem::get().callHandlers("Test::OnPing", &args, &firstError);
    CHECK_EQ(rc, -1); // Handler 2 returned false (consumed), stopping handler 3.
    CHECK(firstError.find("boom in h1") != std::string::npos);

    {
        KenshiLua::ScopedLuaLock lock;
        lua_getglobal(L, "calls");
        CHECK_EQ((int)lua_objlen(L, -1), 2);
        lua_rawgeti(L, -1, 1);
        CHECK_STREQ(lua_tostring(L, -1), "h1:3:4");
        lua_pop(L, 1);
        lua_rawgeti(L, -1, 2);
        CHECK_STREQ(lua_tostring(L, -1), "h2:7");
        lua_pop(L, 2);
    }

    CHECK_STREQ(KenshiLua::EventSystem::get().callHandlersString("Test::OnQuery"), "hello");
    CHECK_EQ(KenshiLua::EventSystem::get().callHandlersBool("Test::NoHandlers", NULL, true), true);
    CHECK_EQ(KenshiLua::EventSystem::get().callHandlersNumber("Test::NoHandlers", NULL, 7.5), 7.5);
}

TEST_CASE(EventSystem, SelfUnregisterAndUnregisterBySource)
{
    EventTestFixture fx;
    TestStubs::registerEvent("Test::OnTick");
    lua_State* L = fx.L();

    {
        KenshiLua::ScopedLuaLock lock;
        const char* modA =
            "hits = 0\n"
            "local myId\n"
            "myId = Events.on('Test::OnTick', function()\n"
            "    hits = hits + 1\n"
            "    Events.off(myId)\n"
            "end)\n";
        CHECK_EQ(luaL_loadbuffer(L, modA, std::strlen(modA), "@mods/ModA/scripts/a.lua"), 0);
        CHECK_EQ(lua_pcall(L, 0, 0, 0), 0);

        const char* modB =
            "Events.on('Test::OnTick', function() hits = hits + 10 end)\n";
        CHECK_EQ(luaL_loadbuffer(L, modB, std::strlen(modB), "@mods/ModB/scripts/b.lua"), 0);
        CHECK_EQ(lua_pcall(L, 0, 0, 0), 0);
    }

    // First dispatch runs both ModA (which unregisters itself) and ModB.
    CHECK_EQ(KenshiLua::EventSystem::get().callHandlers("Test::OnTick"), 0);
    // Second dispatch runs only ModB.
    CHECK_EQ(KenshiLua::EventSystem::get().callHandlers("Test::OnTick"), 0);

    // Unregister ModB by source and confirm third dispatch does nothing.
    KenshiLua::EventSystem::get().unregisterHandlersBySource("mods/ModB/scripts/b.lua");
    CHECK_EQ(KenshiLua::EventSystem::get().callHandlers("Test::OnTick"), 0);

    {
        KenshiLua::ScopedLuaLock lock;
        lua_getglobal(L, "hits");
        CHECK_EQ((int)lua_tointeger(L, -1), 21);
        lua_pop(L, 1);
    }
    CHECK_EQ(KenshiLua::EventSystem::get().getRegisteredCallbacks().size(), (size_t)0);
}

TEST_CASE(EventSystem, WorkerThreadDispatchAndOptionValidation)
{
    EventTestFixture fx;
    TestStubs::registerEvent("Test::MainOnly", false);
    TestStubs::registerEvent("Test::WorkerAllowed", true);
    lua_State* L = fx.L();

    {
        KenshiLua::ScopedLuaLock lock;
        // Invalid option key and non-boolean workerThread must raise Lua errors.
        CHECK(luaL_dostring(L, "Events.on('Test::WorkerAllowed', function() end, { unknown = true })") != 0);
        lua_pop(L, 1);
        CHECK(luaL_dostring(L, "Events.on('Test::WorkerAllowed', function() end, { workerThread = 'yes' })") != 0);
        lua_pop(L, 1);

        const char* setup =
            "worker_hits = 0\n"
            "main_hits = 0\n"
            "Events.on('Test::MainOnly', function() main_hits = main_hits + 1 end, { workerThread = true })\n"
            "Events.on('Test::WorkerAllowed', function() main_hits = main_hits + 10 end)\n"
            "Events.on('Test::WorkerAllowed', function() worker_hits = worker_hits + 1 end, { workerThread = true })\n";
        CHECK(!luaL_dostring(L, setup));
    }

    // Requesting workerThread on MainOnly logs a warning and downgrades it.
    CHECK(TestStubs::hasLogContaining(KenshiLua::LogLevel_Warn, "does not run handlers on game worker threads"));

    // Simulate raising both events from a game worker thread.
    TestStubs::setPluginState(true, false);
    KenshiLua::EventSystem::get().callHandlers("Test::MainOnly");
    KenshiLua::EventSystem::get().callHandlers("Test::WorkerAllowed");
    TestStubs::setPluginState(true, true);

    {
        KenshiLua::ScopedLuaLock lock;
        lua_getglobal(L, "main_hits");
        CHECK_EQ((int)lua_tointeger(L, -1), 0);
        lua_pop(L, 1);
        lua_getglobal(L, "worker_hits");
        CHECK_EQ((int)lua_tointeger(L, -1), 1);
        lua_pop(L, 1);
    }
}
