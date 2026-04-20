//
// Created by matthew on 20/02/2026.
//

#ifdef __WIN32__
#include <windows.h>
#include <mmsystem.h>
#endif

#include <cstdint>
#include <cwchar>

#include "types.h"
#include "level.h"
#include "logger.h"
#include "unsorted.h"

#ifdef __WIN32__
IMPORT_KKND(namespace Game, Init_GetTime, 0x491020, int (__attribute__((stdcall)) *)())
IMPORT_KKND(namespace Game, get_installation_paths, 0x41cc60, int (__attribute__((stdcall)) *)())
IMPORT_KKND(namespace Game, Init_LoadOptions, 0x4910d0, void (__attribute__((stdcall)) *)())
IMPORT_KKND(namespace Game, Init_GetCounterFrequency, 0x4910d0, int (__attribute__((stdcall)) *)())
IMPORT_KKND(namespace Game, Init_Subsystems, 0x438e20, int (__attribute__((fastcall)) *)(int argc, wchar_t *argv[]))
IMPORT_KKND(namespace Game, LVL_SysInit, 0x4322c0, int (__attribute__((fastcall)) *)(int, int))
IMPORT_KKND(namespace Game, RunGameState, 0x4394a0, int (__attribute__((fastcall)) *)(int, int))
IMPORT_KKND(namespace Game, Mission_Session_Manager, 0x439c10, int (__attribute__((stdcall)) *)())
IMPORT_KKND(namespace Game, FUN_00433a10, 0x433a10, void (__attribute__((stdcall)) *)())
IMPORT_KKND(namespace Game, FUN_00421fb0, 0x421fb0, void (__attribute__((stdcall)) *)())
IMPORT_KKND(namespace Game, ExitGame, 0x438ef0, void (__attribute__((fastcall)) *)(const wchar_t*, int))
IMPORT_KKND(namespace Game, FUN_00421ea0, 0x421ea0, void (__attribute__((stdcall)) *)())
IMPORT_KKND(namespace Game, FUN_0041bf70, 0x41bf70, void (__attribute__((fastcall)) *)(int, LPWSTR *))
IMPORT_KKND(namespace Game, GetDataPath, 0x4334e0, char* (__attribute__((fastcall)) *)(int))
IMPORT_KKND(namespace Game, FUN_0041d010, 0x41d010, bool (__attribute__((fastcall)) *)(wchar_t*))
IMPORT_KKND(namespace Game, FUN_00438f00, 0x438f00, bool (__attribute__((stdcall)) *)())
IMPORT_KKND(namespace Game, ProcessSystemMessages, 0x490f40, bool (__attribute__((stdcall)) *)())
IMPORT_KKND(namespace Game, FUN_004468b0, 0x4468b0, int (__attribute__((stdcall)) *)())
IMPORT_KKND(namespace Game, FUN_0045d460, 0x45d460, void (__attribute__((stdcall)) *)())
IMPORT_KKND(namespace Game, GetConfigVar, 0x420a60, int (__attribute__((fastcall)) *)(int id))
IMPORT_KKND(namespace Game, FUN_004340d0, 0x4340d0, void (__attribute__((stdcall)) *)())
IMPORT_KKND(namespace Game, FUN_00439000, 0x439000, int (__attribute__((stdcall)) *)())
IMPORT_KKND(namespace Game, FUN_00408960, 0x408960, void (__attribute__((stdcall)) *)())
IMPORT_KKND(namespace Game, FUN_0045f8a0, 0x45f8a0, int (__attribute__((stdcall)) *)())
IMPORT_KKND(namespace Game, LoadOptions, 0x420a80, void (__attribute__((fastcall)) *)(wchar_t*))
IMPORT_KKND(namespace Game, SaveOptions, 0x420ad0, void (__attribute__((fastcall)) *)(wchar_t*))
IMPORT_KKND(namespace Game, set_DAT_004f0684, 0x4276d0, void (__attribute__((fastcall)) *)(int))
IMPORT_KKND(namespace Game, get_DAT_004f680c, 0x436bc0, bool (__attribute__((stdcall)) *)())
IMPORT_KKND(namespace Game, ParseGameOptions, 0x421750,
            int (__attribute__((fastcall)) *)(wchar_t *filename, void* options))
IMPORT_KKND(namespace Game, FUN_004390c0, 0x4390c0, void (__attribute__((stdcall)) *)())
IMPORT_KKND(namespace Game, FUN_004393e0, 0x4393e0, void (__attribute__((fastcall)) *)())
IMPORT_KKND(namespace Game, FUN_004302c0, 0x4302c0, int (__attribute__((fastcall)) *)())
IMPORT_KKND(namespace Game, FUN_00439420, 0x439420, void (__attribute__((fastcall)) *)())
IMPORT_KKND(namespace Game, FUN_00436be0, 0x436be0, char (__attribute__((stdcall)) *)())
IMPORT_KKND(namespace Game, UpdateCurrentLevel, 0x433ba0, char (__attribute__((fastcall)) *)(byte, int))
IMPORT_KKND(namespace Game, FUN_00436bf0, 0x436bf0, int (__attribute__((stdcall)) *)())
IMPORT_KKND(namespace Game, UpdateCurrentFaction, 0x433af0, void (__attribute__((fastcall)) *)(int))
IMPORT_KKND(namespace Game, FUN_004378a0, 0x4378a0, void (__attribute__((fastcall)) *)())

namespace Game::Vars {
    IMPORT_GAME_VAR(namespace, GameShouldExit, 0x55546c, bool)
    IMPORT_GAME_VAR(namespace, Flags, 0x4e4c28, volatile uint32_t)
    IMPORT_GAME_VAR(namespace, PerfFrequency, 0x555460, LARGE_INTEGER)
    IMPORT_GAME_VAR(namespace, SupportsHighResCounter, 0x555468, uint32_t)
    IMPORT_GAME_VAR(namespace, RunGameState, 0x4b7b50, uint32_t)
    IMPORT_GAME_VAR(namespace, CDROMPath, 0x4b6da0, wchar_t*)
    IMPORT_GAME_VAR(namespace, LocalInstallPath, 0x4b6e90, wchar_t*)
    IMPORT_GAME_VAR(namespace, DAT_0054ebfc, 0x54ebfc, DWORD)
    IMPORT_GAME_VAR(namespace, ScreenModes, 0x4b2420, tagPOINT*)
    IMPORT_GAME_VAR(namespace, Config, 0x04e4910, int*)
    IMPORT_GAME_VAR(namespace, GameOptions, 0x4b2438, int[32])
    IMPORT_GAME_VAR(namespace, DAT_004f2540, 0x4f2540, volatile uint16_t)
    IMPORT_GAME_VAR(namespace, BYTE_004b6d60, 0x4b6d60, uint8_t)
    IMPORT_GAME_VAR(namespace, DAT_004f125c, 0x4f125c, uint32_t)
    IMPORT_GAME_VAR(namespace, DAT_004f1260, 0x4f1260, uint32_t)
    IMPORT_GAME_VAR(namespace, DAT_004f1268, 0x4f1268, uint8_t)
    IMPORT_GAME_VAR(namespace, DAT_004f1274, 0x4f1274, uint8_t)
    IMPORT_GAME_VAR(namespace, DAT_004f127c, 0x4f127c, uint32_t)
    IMPORT_GAME_VAR(namespace, g_campaign_id, 0x004f63e8, uint32_t)
    IMPORT_GAME_VAR(namespace, g_current_faction, 0x004f2638, uint32_t)
    IMPORT_GAME_VAR(namespace, g_current_level, 0x004f1270, uint8_t)
    IMPORT_GAME_VAR(namespace, g_current_level_or_ff, 0x004f1278, uint8_t)
    IMPORT_GAME_VAR(namespace, g_level_type, 0x004f263c, uint32_t)
    IMPORT_GAME_VAR(namespace, g_mission_map, 0x004f1258, uint32_t)
    IMPORT_GAME_VAR(namespace, DAT_004f0654, 0x4f0654, uint32_t)
    IMPORT_GAME_VAR(namespace, GameRunning, 0x4b7b50, uint32_t)
    IMPORT_GAME_VAR(namespace, DAT_004f680c, 0x4f680c, volatile uint32_t)
    IMPORT_GAME_VAR(namespace, DAT_004e1ed0, 0x4e1ed0, uint8_t)
    IMPORT_GAME_VAR(namespace, MaybeKeyboardBuffer, 0x4f0e44, uint64_t*)
}
#endif

/*
 *  004f1268 DAT_004f1268 = 1;
 *  004f1270 g_current_level = 0;
 *  004f1274 DAT_004f1274 = 0;
 *  004f1278 g_current_level_or_ff = 0xff;
 *  004f127c DAT_004f127c = 0;
 *
 *  004f2540 _DAT_004f2540 = 0;
 *
 *  004f2638 _g_current_faction = 0;
 *  004f263c g_level_type = SINGLE_PLAYER;
 *
 *  004b6d60 BYTE_004b6d60 = 0xff;
 *  004f63e8 g_campaign_id = 0;
*/

struct ScreenMode {
    int width, height;
};

ScreenMode SCREEN_MODES[] = {
    {640, 480},
    {800, 600},
    {1024, 768},
};

enum class LevelType {
    SinglePlayer = 0,
    Multiplayer = 1,
    Custom = 2,
    SinglePlayerAlias = 3,
    CustomAlias = 4,
    TestLps = 5
};

/**
 * This was originally a DirectX version check, but we can safely patch this out
 *
 * @address 0x490e00
 */
EXPORT __stdcall BOOL has_valid_directx_version() {
    return 1;
}

/***
 * @address 0x41cc60
 */
void get_installation_paths() {
    lstrcpynW(Game::Vars::CDROMPath, L".", 120);
    lstrcpynW(Game::Vars::LocalInstallPath, L".", 120);
}

int get_config_var(GameConfig id) {
    return Game::Vars::Config[static_cast<size_t>(id)];
}

/***
 *  @address 0x420a80
 */
void Init_LoadOptions(const wchar_t *filename) {
    wchar_t path[120];
    char ascii_path[120];

    char *basePath = Game::GetDataPath::Call(0);
    if (filename == nullptr) {
        swprintf(path, L"%hs\\Options.cfg", basePath);
        Game::ParseGameOptions::Call(path, Game::Vars::GameOptions);
        return;
    }
    swprintf(path, L"%hs\\%s", basePath, filename);
    Game::ParseGameOptions::Call(path, Game::Vars::GameOptions);

    wchar_to_ascii(ascii_path, path);
    Logger::Log(LogLevel::Info, "load_options from path {}", ascii_path);
}

/***
 *  @address 0x4340d0
 */
void FUN_004340d0() {
    Game::Vars::g_mission_map = 0;
    Game::Vars::DAT_004f125c = 0;
    Game::Vars::DAT_004f1260 = 0;
}

/***
 *  @address 0x433a10
 */
void FUN_00433a10() {
    Game::Vars::DAT_004f2540 = 0;
    Game::Vars::DAT_004f1268 = 1;
    Game::Vars::g_current_level = 0;
    Game::Vars::g_current_level_or_ff = 0xff;
    Game::Vars::DAT_004f127c = 0;
    Game::Vars::g_level_type = static_cast<int>(LevelType::SinglePlayer);
    Game::Vars::g_current_faction = 0;
    Game::Vars::DAT_004f1274 = 0;
    Game::Vars::BYTE_004b6d60 = 0xff;
    Game::Vars::g_campaign_id = 0;
    Init_LoadOptions(nullptr);
    FUN_004340d0();
}

void Init_GetCounterFrequency();

uint32_t Init_GetTime();

/***
 *  @address 0x438e20
 */
EXPORT __fastcall bool Init_Subsystems(const int argc, wchar_t *argv[]) {
    Logger::Log(LogLevel::Info, "Init_Subsystems called with param_1: {}", argc);

    wchar_t filename[120];

    Init_GetCounterFrequency();
    Game::Vars::DAT_0054ebfc = Init_GetTime();
    Game::Vars::RunGameState = 1;
    get_installation_paths();

    Game::FUN_00433a10::Call();
    Game::FUN_00421fb0::Call();

    const int mode = Game::GetConfigVar::Call(static_cast<int>(GameConfig::ScreenMode));
    if (!Game::LVL_SysInit::Call(SCREEN_MODES[mode].width, SCREEN_MODES[mode].height)) {
        Logger::Log(LogLevel::Info, "ERROR: LVL_SysInit() failed");
        return false;
    }

    Game::FUN_00421ea0::Call();
    Game::FUN_0041bf70::Call(argc, argv);
    char *basePath = Game::GetDataPath::Call(0);
    wsprintfW(filename, L"%s\\message.txt", basePath);
    Game::FUN_0041d010::Call(filename);
    Game::FUN_00438f00::Call();
    Game::ProcessSystemMessages::Call();
    Game::FUN_004468b0::Call();
    Game::FUN_0045d460::Call();
    Game::ProcessSystemMessages::Call();

    return true;
}

bool isFlagSet(const uint32_t flag) {
    return Game::Vars::Flags & flag;
}

uint32_t unsetFlag(const uint32_t flag) {
    Game::Vars::Flags &= ~flag;
    return Game::Vars::Flags;
}

uint32_t get_DAT_004f680c() {
    return Game::Vars::DAT_004f680c;
}


IMPORT_KKND(namespace Game, FUN_0043e820, 0x43e820, void (__attribute__((fastcall)) *)(int))
IMPORT_KKND(namespace Game, FUN_0043e180, 0x43e180, void (__attribute__((fastcall)) *)(int))
IMPORT_KKND(namespace Game, UpdateKeyboardInput, 0x4317b0, void (__attribute__((stdcall)) *)())
IMPORT_KKND(namespace Game, UpdateMouseInput, 0x43f690, void (__attribute__((stdcall)) *)())
IMPORT_KKND(namespace Game, UpdateActiveVoices, 0x465090, void (__attribute__((stdcall)) *)())
IMPORT_KKND(namespace Game, UpdateInterpolatedFade, 0x411880, void (__attribute__((stdcall)) *)())
IMPORT_KKND(namespace Game, FUN_00446bd0, 0x446bd0, void (__attribute__((fastcall)) *)()) // maybe fastcall?
IMPORT_KKND(namespace Game, FUN_0046ea90, 0x46ea90, void (__attribute__((fastcall)) *)(int))
IMPORT_KKND(namespace Game, FUN_00448ca0, 0x448ca0, void (__attribute__((stdcall)) *)())
IMPORT_KKND(namespace Game, Render_ExecuteCurrentHAL, 0x463b60, void (__attribute__((fastcall)) *)())
IMPORT_KKND(namespace Game, FUN_0041f2d0, 0x41f2d0, void (__attribute__((stdcall)) *)())
IMPORT_KKND(namespace Game, FUN_004656b0, 0x4656b0, void (__attribute__((stdcall)) *)())
IMPORT_KKND(namespace Game, SyncFrameRate, 0x4203e0, void (__attribute__((stdcall)) *)())


void FUN_004378a0() {
    Logger::Log(LogLevel::Info, "FUN_004378a0() called");

    Logger::Log(LogLevel::Info, "FUN_004378a0(): calling FUN_0043e820");
    Game::FUN_0043e820::Call(0);

    Logger::Log(LogLevel::Info, "FUN_004378a0(): calling FUN_0043e180");
    Game::FUN_0043e180::Call(0);

    Logger::Log(LogLevel::Info, "FUN_004378a0(): calling UpdateKeyboardInput");
    Game::UpdateKeyboardInput::Call();

    Logger::Log(LogLevel::Info, "FUN_004378a0(): calling UpdateMouseInput");
    Game::UpdateMouseInput::Call();

    Logger::Log(LogLevel::Info, "FUN_004378a0(): calling UpdateActiveVoices");
    Game::UpdateActiveVoices::Call();

    Logger::Log(LogLevel::Info, "FUN_004378a0(): calling UpdateInterpolatedFade");
    Game::UpdateInterpolatedFade::Call();

    Logger::Log(LogLevel::Info, "FUN_004378a0(): calling FUN_00446bd0");
    Game::FUN_00446bd0::Call();

    Logger::Log(LogLevel::Info, "FUN_004378a0(): calling FUN_0046ea90");
    Game::FUN_0046ea90::Call(0);

    Logger::Log(LogLevel::Info, "FUN_004378a0(): calling FUN_00448ca0");
    Game::FUN_00448ca0::Call();

    Logger::Log(LogLevel::Info, "FUN_004378a0(): calling Render_ExecuteCurrentHAL");
    Game::Render_ExecuteCurrentHAL::Call();

    Logger::Log(LogLevel::Info, "FUN_004378a0(): calling FUN_0041f2d0");
    Game::FUN_0041f2d0::Call();

    Logger::Log(LogLevel::Info, "FUN_004378a0(): calling FUN_004656b0");
    Game::FUN_004656b0::Call();

    Logger::Log(LogLevel::Info, "FUN_004378a0(): calling SyncFrameRate");
    Game::SyncFrameRate::Call();

    Logger::Log(LogLevel::Info, "FUN_004378a0() end");
}

void FUN_004393e0() {
    Logger::Log(LogLevel::Info, "FUN_004393e0() started");
    Game::Vars::DAT_004f2540 &= 0xff80;
    FUN_004378a0();

    Logger::Log(LogLevel::Info, "FUN_004393e0() entering loop section");
    while (!Game::Vars::GameShouldExit && (Game::Vars::DAT_004f2540 & 0x7f) == 0) {
        Logger::Log(LogLevel::Info, "FUN_004393e0() loop...");
        FUN_004378a0();
    }
    Logger::Log(LogLevel::Info, "FUN_004393e0() done");
}

/***
 * @address 0x439000
 */
bool FUN_00439000() {
    const auto time = Game::FUN_0045f8a0::Call();
    char buffer[128];
    if ((time & 7) == 0) {
        GetModuleFileNameA(nullptr, buffer, 128);
        const auto cdDriveLetter = CharUpperA(reinterpret_cast<char *>(Game::Vars::CDROMPath));
        const auto installDriveLetter = CharUpperA(buffer);
        Game::Vars::DAT_004e1ed0 = (-(installDriveLetter != cdDriveLetter) & 1U) - 1;
    }

    unsetFlag(0x1);
    const auto iVar4 = Game::Vars::DAT_004f680c;
    if (!iVar4) {
        Game::FUN_004390c0::Call();
        Game::FUN_004393e0::Call();
        Game::FUN_004302c0::Call();
        Game::FUN_00439420::Call();
    }

    const auto result = Game::Vars::DAT_004f680c;
    if (result) {
        const auto level = Game::FUN_00436be0::Call();
        Game::UpdateCurrentLevel::Call(level, 1);

        const auto faction = Game::FUN_00436bf0::Call();
        Game::UpdateCurrentFaction::Call(faction);
    }

    return (Game::Vars::DAT_004f2540 & 0x41) == 0;
}

//
// EXPORT int __fastcall KEY_Configure(int *param_1) {
//     int *piVar1;
//     int iVar2;
//     unsigned int size;
//     int count;
//     uint64_t *piVar5;
//
//     count = 0;
//     if (Game::Vars::MaybeKeyboardBuffer != nullptr) {
//         free(Game::Vars::MaybeKeyboardBuffer);
//     }
//     iVar2 = *param_1;
//     piVar5 = param_1;
//     while (iVar2 != 0) {
//         piVar1 = piVar5 + 2;
//         piVar5 = piVar5 + 2;
//         count += 1;
//         iVar2 = *piVar1;
//     }
//     size = count * 8 + 8;
//     Game::Vars::MaybeKeyboardBuffer = static_cast<uint64_t *>(malloc(size));
//     if (Game::Vars::MaybeKeyboardBuffer == nullptr) {
//         return 0;
//     }
//     piVar5 = Game::Vars::MaybeKeyboardBuffer;
//     for (size >>= 2; size != 0; size -= 1) {
//         *piVar5 = *param_1;
//         param_1 = param_1 + 1;
//         piVar5 = piVar5 + 1;
//     }
//     for (count = 0; count != 0; count += -1) {
//         *piVar5 = static_cast<uint64_t>(*param_1);
//         param_1 = (int *)((int)param_1 + 1);
//         piVar5 = (int *)((int)piVar5 + 1);
//     }
//     return 1;
// }


EXPORT __cdecl int Init_StartGame(const int argc, wchar_t *argv[]) {
    Logger::Log(LogLevel::Info, "Init_StartGame called");

    if (!Init_Subsystems(argc, argv)) {
        Game::ExitGame::Call(L"Init_Subsystems() failed\n", 2);
    }

    Init_LoadOptions(nullptr);
    Game::SaveOptions::Call(nullptr);

    int uVar3 = isFlagSet(0x100);
    if (uVar3 == 0) {
        int res = Game::RunGameState::Call(0, 0);
        if (res == 0 || Game::Vars::GameShouldExit) {
            goto failure;
        }

        while (!FUN_00439000()) {
            if (Game::Vars::DAT_004f0654 == 0) {
                goto failure;
            }

            Game::Vars::DAT_004f0654 = 0;
            Game::Vars::GameRunning = 1;

            Game::RunGameState::Call(1, 0);
            if (Game::Vars::GameShouldExit) {
                Game::ExitGame();
                return 0;
            }
        }
    }

    if (!Game::Vars::GameShouldExit) {
        Game::FUN_00408960::Call();
        while (Game::RunGameState::Call(2, 0), !Game::Vars::GameShouldExit) {
            int res = Game::Mission_Session_Manager::Call();
            if (res == 0) {
                if (Game::Vars::GameShouldExit ||
                    (res = Game::get_DAT_004f680c::Call(), res == 0 && (uVar3 = isFlagSet(0x100), uVar3 != 0)))
                    break;

                uVar3 = Game::FUN_0045f8a0::Call();
                if ((uVar3 & 0xf) == 0) {
                    Logger::Log(LogLevel::Info, "DEBUG: Init_StartGame: FUN_0045f8a0 -> uVar3 & 0xf == 0");
                }

                while (!FUN_00439000()) {
                    if ((Game::Vars::DAT_004f2540 & 0x40) == 0) {
                        if (Game::Vars::DAT_004f0654 == 0) goto failure;
                        Game::Vars::DAT_004f0654 = 0;
                        Game::RunGameState::Call(1, 1);
                        if (Game::Vars::GameShouldExit) goto failure;
                    } else {
                        Game::RunGameState::Call(3, 0);
                        if (Game::Vars::GameShouldExit) goto failure;
                        Game::set_DAT_004f0684::Call(4);
                    }
                }

                if (Game::Vars::GameShouldExit) break;
            }
        }
    }

failure:
    Logger::Log(LogLevel::Info, "Init_StartGame(): exiting the game");
    Game::ExitGame();
    return 0;
}
