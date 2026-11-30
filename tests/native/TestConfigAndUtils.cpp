#include "pch.h"
#include "TestFramework.h"
#include "TestStubs.h"
#include "Config.h"
#include "Util/KeyCodes.h"
#include "Util/PathUtils.h"

#include <fstream>

namespace
{
    std::string makeTempFilePath(const char* filename)
    {
        char tempDir[MAX_PATH] = { 0 };
        DWORD len = GetTempPathA(MAX_PATH, tempDir);
        CHECK(len > 0 && len < MAX_PATH);
        std::string path(tempDir);
        if (!path.empty() && path[path.size() - 1] != '\\')
            path += "\\";
        path += filename;
        return path;
    }
}

TEST_CASE(PathUtils, SlashNormalizationAndCaseInsensitiveSuffix)
{
    std::string path = "C:\\Games\\Kenshi\\mods\\KenshiLua\\lib\\ui.lua";
    KenshiLua::normalizePathSlashes(path);
    CHECK_STREQ(path, "C:/Games/Kenshi/mods/KenshiLua/lib/ui.lua");

    CHECK(KenshiLua::endsWithCaseInsensitive("Script.LUA", ".lua"));
    CHECK(KenshiLua::endsWithCaseInsensitive("Script.lua", ".LUA"));
    CHECK(!KenshiLua::endsWithCaseInsensitive("Script.txt", ".lua"));

    std::string missingPath = makeTempFilePath("kl_native_test_nonexistent_12345.tmp");
    DeleteFileA(missingPath.c_str());
    CHECK_EQ(KenshiLua::getFileLastWriteTime(missingPath), (uint64_t)0);

    {
        std::ofstream out(missingPath.c_str());
        out << "test";
    }
    CHECK(KenshiLua::getFileLastWriteTime(missingPath) != 0);
    DeleteFileA(missingPath.c_str());
}

TEST_CASE(KeyCodes, ParseFormatAndRoundTrip)
{
    CHECK_EQ((int)KenshiLua::parseKeyCode("kc_l"), (int)OIS::KC_L);
    CHECK_EQ((int)KenshiLua::parseKeyCode("l"), (int)OIS::KC_L);
    CHECK_EQ((int)KenshiLua::parseKeyCode("escape"), (int)OIS::KC_ESCAPE);
    CHECK_EQ((int)KenshiLua::parseKeyCode("kc_f12"), (int)OIS::KC_F12);
    CHECK_EQ((int)KenshiLua::parseKeyCode("not_a_real_key"), (int)OIS::KC_UNASSIGNED);

    CHECK_STREQ(KenshiLua::keyCodeToString(OIS::KC_L), "KC_L");
    CHECK_STREQ(KenshiLua::keyCodeToString(OIS::KC_F12), "KC_F12");
    CHECK_STREQ(KenshiLua::keyCodeToString(OIS::KC_UNASSIGNED), "KC_UNASSIGNED");

    // When ::key (Kenshi InputHandler) is null, formatKeybind uses fallback "L" with modifiers.
    CHECK_STREQ(KenshiLua::formatKeybind(true, true, false, OIS::KC_L), "Ctrl + Shift + L");
    CHECK_STREQ(KenshiLua::formatKeybind(false, false, true, OIS::KC_L), "Alt + L");
}

TEST_CASE(Config, LoadParseClampAndSaveRoundTrip)
{
    TestStubs::resetAll();
    KenshiLua::Config& cfg = KenshiLua::Config::get();
    cfg.resetToDefaults();

    // Verify defaults first.
    CHECK(!cfg.isBenchmarkEnabled());
    CHECK_EQ(cfg.getLogLevel(), (int)KenshiLua::LogLevel_Log);
    CHECK(cfg.isStartMinimized());
    CHECK(!cfg.isHotReloadEnabled());
    CHECK(!cfg.isKeepSessionLogsEnabled());
    CHECK_EQ(cfg.getMaxSessionLogs(), 20);
    CHECK_EQ((int)cfg.getToggleGuiKey(), (int)OIS::KC_L);
    CHECK(cfg.isToggleGuiCtrl());
    CHECK(cfg.isToggleGuiShift());
    CHECK(!cfg.isToggleGuiAlt());

    std::string tempIni = makeTempFilePath("kl_native_test_config.ini");
    {
        std::ofstream out(tempIni.c_str());
        out << "# Comment line\n";
        out << "; Semicolon comment\n";
        out << "malformed line without equals\n";
        out << "  ENABLE_BENCHMARK = true  \n";
        out << "log_level = warning\n";
        out << "start_minimized = 0\n";
        out << "hot_reload = 1\n";
        out << "keep_session_logs = true\n";
        out << "max_session_logs = -5\n";
        out << "gui_toggle_key = F8\n";
        out << "toggle_gui_ctrl = false\n";
        out << "toggle_gui_shift = false\n";
        out << "toggle_gui_alt = true\n";
    }

    CHECK(cfg.loadFromFile(tempIni));
    CHECK(cfg.isBenchmarkEnabled());
    CHECK_EQ(cfg.getLogLevel(), (int)KenshiLua::LogLevel_Warn);
    CHECK(!cfg.isStartMinimized());
    CHECK(cfg.isHotReloadEnabled());
    CHECK(cfg.isKeepSessionLogsEnabled());
    CHECK_EQ(cfg.getMaxSessionLogs(), 0); // Negative values clamp to 0.
    CHECK_EQ((int)cfg.getToggleGuiKey(), (int)OIS::KC_F8);
    CHECK(!cfg.isToggleGuiCtrl());
    CHECK(!cfg.isToggleGuiShift());
    CHECK(cfg.isToggleGuiAlt());

    // Mutate, save, reset, and reload to verify round-trip persistence.
    cfg.setLogLevel(KenshiLua::LogLevel_Debug);
    cfg.setToggleGuiKey(OIS::KC_F10);
    cfg.setToggleGuiCtrl(true);
    cfg.save();

    cfg.resetToDefaults();
    CHECK(cfg.loadFromFile(tempIni));
    CHECK_EQ(cfg.getLogLevel(), (int)KenshiLua::LogLevel_Debug);
    CHECK(cfg.isDebugLoggingEnabled());
    CHECK_EQ((int)cfg.getToggleGuiKey(), (int)OIS::KC_F10);
    CHECK(cfg.isToggleGuiCtrl());
    CHECK(cfg.isHotReloadEnabled());
    CHECK(cfg.isKeepSessionLogsEnabled());

    DeleteFileA(tempIni.c_str());
    cfg.resetToDefaults();
    CHECK(!cfg.loadFromFile(tempIni));
}
