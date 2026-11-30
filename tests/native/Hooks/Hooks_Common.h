#pragma once

#include <string>

namespace KenshiLua
{
    bool IsKnownEvent(const char* eventName);
    bool InstallHookForEvent(const std::string& eventName);

    struct EventDispatchState
    {
        bool workerDispatch;
        volatile long handlerCount;
        volatile long workerHandlerCount;
        volatile long workerSkipLogged;
    };

    EventDispatchState* FindEventDispatchState(const char* eventName);
}
