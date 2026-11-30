#include "pch.h"
#include "TestStubs.h"
#include "Plugin.h"
#include "Compatibility/LegacyCompat.h"

#include <kenshi/Globals.h>
#include <kenshi/InputHandler.h>

#include <map>

// Global pointer referenced by src/Util/KeyCodes.cpp when falling back to Kenshi's InputHandler.
InputHandler* key = NULL;

int InputHandler::parseKey(const std::string&)
{
    return (int)OIS::KC_UNASSIGNED;
}

std::string InputHandler::keyString(int, bool)
{
    return "";
}

namespace TestStubs
{
    namespace
    {
        std::vector<CapturedLog> g_logs;
        std::vector<std::string> g_installedHooks;
        std::map<std::string, KenshiLua::EventDispatchState> g_events;
        std::map<std::string, std::string> g_legacyAliases;
        bool g_onLuaThread = true;
    }

    void resetAll()
    {
        g_logs.clear();
        g_installedHooks.clear();
        g_events.clear();
        g_legacyAliases.clear();
        setPluginState(true, true);
    }

    void setPluginState(bool initialized, bool onLuaThread)
    {
        g_onLuaThread = onLuaThread;
        if (initialized)
            KenshiLua::Plugin::get().initialize(NULL);
        else
            KenshiLua::Plugin::get().shutdown();
    }

    void registerEvent(const std::string& name, bool workerDispatch)
    {
        KenshiLua::EventDispatchState state;
        state.workerDispatch = workerDispatch;
        state.handlerCount = 0;
        state.workerHandlerCount = 0;
        state.workerSkipLogged = 0;
        g_events[name] = state;
    }

    void registerLegacyEventAlias(const std::string& oldName, const std::string& canonicalName)
    {
        g_legacyAliases[oldName] = canonicalName;
    }

    const std::vector<CapturedLog>& getLogs()
    {
        return g_logs;
    }

    bool hasLogContaining(KenshiLua::LogLevel level, const std::string& substring)
    {
        for (size_t i = 0; i < g_logs.size(); ++i)
        {
            if (g_logs[i].level == level && g_logs[i].message.find(substring) != std::string::npos)
                return true;
        }
        return false;
    }

    const std::vector<std::string>& getInstalledHooks()
    {
        return g_installedHooks;
    }

    KenshiLua::EventDispatchState* getEventState(const std::string& name)
    {
        std::map<std::string, KenshiLua::EventDispatchState>::iterator it = g_events.find(name);
        if (it == g_events.end())
            return NULL;
        return &it->second;
    }

    void recordLog(KenshiLua::LogLevel level, const std::string& message)
    {
        CapturedLog entry;
        entry.level = level;
        entry.message = message;
        g_logs.push_back(entry);
    }

    bool isKnownEventImpl(const char* eventName)
    {
        if (!eventName) return false;
        return g_events.find(eventName) != g_events.end();
    }

    bool installHookImpl(const std::string& eventName)
    {
        g_installedHooks.push_back(eventName);
        return true;
    }

    const char* resolveAliasImpl(const char* rawEventName)
    {
        if (!rawEventName) return "";
        std::map<std::string, std::string>::const_iterator it = g_legacyAliases.find(rawEventName);
        if (it != g_legacyAliases.end())
            return it->second.c_str();
        return rawEventName;
    }

    bool isLuaThreadImpl()
    {
        return g_onLuaThread;
    }
}

namespace KenshiLua
{
    Plugin::Plugin()
        : m_dllModule(NULL)
        , m_initialized(true)
        , m_isInitialStartup(true)
        , m_luaThreadId(0)
    {
    }

    Plugin::~Plugin()
    {
    }

    Plugin& Plugin::get()
    {
        static Plugin instance;
        return instance;
    }

    bool Plugin::initialize(void* hModule)
    {
        m_dllModule = hModule;
        m_initialized = true;
        m_luaThreadId = GetCurrentThreadId();
        return true;
    }

    void Plugin::shutdown()
    {
        m_initialized = false;
    }

    bool Plugin::isLuaThread() const
    {
        return TestStubs::isLuaThreadImpl();
    }

    void logToFile(const std::string& message)
    {
        TestStubs::recordLog(LogLevel_Log, message);
    }

    void logToFile(LogLevel level, const std::string& message)
    {
        TestStubs::recordLog(level, message);
    }

    void logToFileWarn(const std::string& message)
    {
        TestStubs::recordLog(LogLevel_Warn, message);
    }

    void logToFileError(const std::string& message)
    {
        TestStubs::recordLog(LogLevel_Error, message);
    }

    void logToFileDebug(const std::string& message)
    {
        TestStubs::recordLog(LogLevel_Debug, message);
    }

    bool IsKnownEvent(const char* eventName)
    {
        return TestStubs::isKnownEventImpl(eventName);
    }

    bool InstallHookForEvent(const std::string& eventName)
    {
        return TestStubs::installHookImpl(eventName);
    }

    EventDispatchState* FindEventDispatchState(const char* eventName)
    {
        if (!eventName) return NULL;
        return TestStubs::getEventState(eventName);
    }

    namespace LegacyCompat
    {
        const char* ResolveEventName(const char* rawEventName, const char*)
        {
            return TestStubs::resolveAliasImpl(rawEventName);
        }
    }
}
