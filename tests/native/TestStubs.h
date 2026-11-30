#pragma once

#include "Logger.h"
#include "Hooks/Hooks_Common.h"

#include <string>
#include <vector>

namespace TestStubs
{
    struct CapturedLog
    {
        KenshiLua::LogLevel level;
        std::string message;
    };

    void resetAll();
    void setPluginState(bool initialized, bool onLuaThread);
    void registerEvent(const std::string& name, bool workerDispatch = false);
    void registerLegacyEventAlias(const std::string& oldName, const std::string& canonicalName);

    const std::vector<CapturedLog>& getLogs();
    bool hasLogContaining(KenshiLua::LogLevel level, const std::string& substring);
    const std::vector<std::string>& getInstalledHooks();
    KenshiLua::EventDispatchState* getEventState(const std::string& name);
}
