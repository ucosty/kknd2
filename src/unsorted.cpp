//
// Created by matthew on 21/02/2026.
//
#include <cstdlib>
#include <stdio.h>

#include "logger.h"
#include "types.h"

struct astruct_7 {
    int a;
    int b;
    int c;
    int d;
    short e;
    unsigned short e2;
    short f;
    short g;
    short h;
    short h2;
    int i;

    void (*handler)();
};

IMPORT_KKND(namespace Game, FUN_00405ac0, 0x405ac0, void (__attribute__((stdcall)) *)())
IMPORT_KKND(namespace Game, FUN_0043cc90, 0x43cc90, void (__attribute__((fastcall)) *)(undefined4 param_1, undefined4 param_2, undefined4 param_3, int param_4))
IMPORT_KKND(namespace Game, FUN_004209a0, 0x4209a0, void (__attribute__((fastcall)) *)(astruct_7 *param_1))
IMPORT_KKND(namespace Game, FUN_00407660, 0x407660, void (__attribute__((fastcall)) *)(astruct_7 *param_1, short param_2))
IMPORT_KKND(namespace Game, FUN_00420780, 0x420780, void (__attribute__((fastcall)) *)(astruct_7 *ptr, int param_2))
IMPORT_KKND(namespace Game, FUN_004053a0, 0x4053a0, int (__attribute__((fastcall)) *)(ushort param_1, int param_2, int param_3))
IMPORT_KKND(namespace Game, FUN_00407fe0, 0x407fe0, int (__attribute__((fastcall)) *)(int param_1))
IMPORT_KKND(namespace Game, FUN_00405bf0, 0x405bf0, void (__attribute__((fastcall)) *)(short param_1, short param_2))

IMPORT_KKND(namespace Game, ExitGame, 0x438f80, int (__attribute__((stdcall)) *)())

IMPORT_GAME_VAR(namespace, DAT_004e0e20, 0x4e0e20, astruct_7*)
IMPORT_GAME_VAR(namespace, DAT_004e0e24, 0x4e0e24, int)
IMPORT_GAME_VAR(namespace, DAT_004f6ff0, 0x4f6ff0, int)
IMPORT_GAME_VAR(namespace, SHORT_004f6e78, 0x4f6e78, unsigned short)
IMPORT_GAME_VAR(namespace, DAT_004e1ec0, 0x4e1ec0, int)
IMPORT_GAME_VAR(namespace, DAT_004f6808, 0x4f6808, int)


void __fastcall wchar_to_ascii(char *param_1, const wchar_t *param_2) {
    int iVar2 = 0;
    wchar_t wVar1 = *param_2;
    while (wVar1 != L'\0') {
        wVar1 = *param_2;
        param_2 = param_2 + 1;
        param_1[iVar2] = (char) wVar1;
        iVar2 += 1;
        wVar1 = *param_2;
    }
    param_1[iVar2] = '\0';
}

EXPORT __fastcall void ExitGameWithReason(const wchar_t *reason, const int code) {
    char reason_ascii[256];
    wchar_to_ascii(reason_ascii, reason);
    Logger::Log(LogLevel::Info, "Exiting game: reason = %s, code = %d", reason_ascii, code);
    Game::ExitGame();
    exit(0);
}


/**
 * @address 0x407690
 */
void FUN_00407690() {
    DAT_004e0e20 = nullptr;
    DAT_004e0e24 = 0;
}

/**
 * @address 0x406640
 * @param param_1
 */
void FUN_00406640(astruct_7 *param_1) {
    if ((param_1->e & 0x20000) != 0) {
        param_1->handler();
        return;
    }
    Game::FUN_00405ac0::Call();
    Game::FUN_0043cc90::Call(0, 0x17, 0, DAT_004f6ff0);
    Game::FUN_004209a0::Call(param_1);
    Game::FUN_00407660::Call(param_1, 1);
}

/**
 * @address 0x440280
 */
void FUN_00440280() {
    SHORT_004f6e78 &= 0xfffb;
}

/**
 * @address 0x4209b0
 * @param param_1
 */
void FUN_004209b0(astruct_7 *param_1) {
    param_1->e2 = param_1->e2 & 0xfffd;
    Game::FUN_00420780::Call(param_1, 0);
}

/**
 * @address 0x406980
 * @param param_1
 */
void FUN_00406980(astruct_7 *param_1) {
    FUN_00440280();
    FUN_004209b0(param_1);
    FUN_00407690();
}

/**
 * @address 0x405490
 * @param param_1
 * @param param_2
 * @return
 */
int FUN_00405490(ushort param_1, int param_2) {
    return Game::FUN_004053a0::Call(param_1, param_2, 1);
}

/**
 * @address 0x407610
 */
void FUN_00407610() {
    if (DAT_004e0e20 != nullptr) {
        int iVar1 = FUN_00405490(DAT_004e0e20->g, 1);
        if (iVar1 == 0) {
            DAT_004e0e20->handler();
        }
        DAT_004e0e20 = nullptr;
    }
}

/**
 * @address 0x407640
 */
void FUN_00407640() {
    if (DAT_004e0e20 != nullptr) {
        DAT_004e0e20->handler();
        DAT_004e0e20 = nullptr;
    }
}

/**
 * @address 0x407660
 * @param param_1
 * @param param_2
 */
void FUN_00407660(astruct_7 *param_1, short param_2) {
    if (DAT_004e0e20 != nullptr) {
        (*DAT_004e0e20->handler)();
    }
    DAT_004e0e20 = param_1;
    DAT_004e0e24 = static_cast<int>(param_2);
}

/**
 * @address 0x4076a0
 * @return
 */
astruct_7 *FUN_004076a0() {
    return DAT_004e0e20;
}

/**
 * @address 0x4076b0
 * @param param_1
 */
void FUN_004076b0(astruct_7 *param_1) {
    int iVar1 = FUN_00405490(param_1->g, 1);
    if (iVar1 == 0) {
        FUN_00406980(param_1);
    }
}

/**
 * @address 0x407800
 * @param param_1
 * @param param_2
 */
void FUN_00407800(int param_1, int param_2) {
    // int *piVar1;
    //
    // if ((*(int *) (param_1 + 0x44) != 0) &&
    //     (piVar1 = *(int **) (*(int *) (param_1 + 0x44) + 0x20), piVar1 != nullptr)) {
    //     if (param_2 != 0) {
    //         *(int *) (piVar1[1] + 0x38) = param_2 * 0x20 + *(int *) (*piVar1 + 0xc);
    //         return;
    //     }
    //     *(undefined4 *) (piVar1[1] + 0x38) = 0;
    // }
}

/**
 * @address 0x407830
 */
void FUN_00407830() {
    if (DAT_004e1ec0 != 0) {
        Game::FUN_00407fe0::Call(DAT_004e1ec0);
        DAT_004e1ec0 = 0;
    }
}

void dump_astruct_7(astruct_7 *param_1, const char *caller) {
    Logger::Log(LogLevel::Info, "From %s, dumping astruct_7 parameter:", caller);
    Logger::Log(LogLevel::Info, "a: %x", param_1->a);
    Logger::Log(LogLevel::Info, "b: %x", param_1->b);
    Logger::Log(LogLevel::Info, "c: %x", param_1->c);
    Logger::Log(LogLevel::Info, "d: %x", param_1->d);
    Logger::Log(LogLevel::Info, "e: %x", param_1->e);
    Logger::Log(LogLevel::Info, "e2: %x", param_1->e2);
    Logger::Log(LogLevel::Info, "f: %x", param_1->f);
    Logger::Log(LogLevel::Info, "g: %x", param_1->g);
    Logger::Log(LogLevel::Info, "h: %x", param_1->h);
    Logger::Log(LogLevel::Info, "h2: %x", param_1->h2);
    Logger::Log(LogLevel::Info, "i: %x", param_1->i);
    // Logger::Log(LogLevel::Info, "handler: {:p}", param_1->handler);
}

/**
 * @address 0x405d50
 * @param param_1
 */
EXPORT __fastcall void menu_buildings_func_1(astruct_7 *param_1) {
    // Logger("INFO: menu_buildings_func_1() called, param_1 = %p", param_1);
    // dump_astruct_7(param_1, "menu_buildings_func_1");
    DAT_004f6808 = 0x3d;
    Game::FUN_00405bf0::Call(param_1->h, 0);
}


// void __fastcall menu_buildings_func_2(int param_1) {
//     if (PTR_004e0e20 != nullptr) {
//         (*PTR_004e0e20->handler)();
//     }
//     FUN_00407690();
//     FUN_00405a90(param_1);
//     return;
// }

IMPORT_GAME_VAR(namespace, g_GlobalSpriteArchive, 0x4f684c, void*)
IMPORT_GAME_VAR(namespace, RunGameState, 0x4b7b50, uint32_t)


__fastcall const char *get_data_path(int use_cd) {
    //     char *game_disc_letter;
    //
    //     game_disc_letter = (char *) g_cdromInstallPath;
    //     if (use_cd == 0) {
    //         game_disc_letter = (char *) g_localInstallPath;
    //     }
    //     return game_disc_letter;
    return ".";
}


const char *get_game_data_path() {
    // uint use_cd;
    // char *path;
    //
    // use_cd = is_flag_set(0x40);
    // path = get_data_path(use_cd);
    return get_data_path(false);
}

IMPORT_GAME_VAR(namespace, g_level_type, 0x4f263c, uint32_t)
IMPORT_GAME_VAR(namespace, g_level_name, 0x4f2548, wchar_t*)
IMPORT_GAME_VAR(namespace, g_current_faction, 0x004f2638, uint32_t)
IMPORT_GAME_VAR(namespace, g_current_level, 0x004f1270, uint8_t)
IMPORT_GAME_VAR(namespace, g_factions, 0x4b6d68, wchar_t**)
IMPORT_GAME_VAR(namespace, fmv_faction_list, 0x4b7b58, wchar_t**)
IMPORT_GAME_VAR(namespace, DAT_004f1280, 0x4b6d68, wchar_t**)
IMPORT_GAME_VAR(namespace, PTR_DAT_004bbf70, 0x4b6d68, wchar_t*)
IMPORT_GAME_VAR(namespace, g_FmvMobRegistry, 0x4f0420, void*)
IMPORT_GAME_VAR(namespace, DAT_004f0590, 0x4f0590, void*)
IMPORT_GAME_VAR(namespace, DAT_004af820, 0x4af820, uint32_t)
IMPORT_GAME_VAR(namespace, g_fmv_file, 0x4f6858, void*)
IMPORT_GAME_VAR(namespace, g_glue_bpk_file, 0x4f6850, void*)
IMPORT_GAME_VAR(namespace, DAT_004f1140, 0x4f1140, int)


enum LevelType {
    SINGLE_PLAYER = 0,
    MUTLI_PLAYER = 1,
    CUSTOM = 2,
    SINGLE_PLAYER_ALIAS = 3,
    CUSTOM_ALIAS = 4,
    TEST_LPS = 5,
};

EXPORT __fastcall wchar_t *format_filename(wchar_t *buffer, const wchar_t *level_name, const wchar_t *extension, int flag) {
    const char *basePath = get_game_data_path();
    if (level_name == nullptr) {
        switch (g_level_type) {
            case SINGLE_PLAYER:
            case SINGLE_PLAYER_ALIAS:
                swprintf(buffer, L"%hs%s%s_%02d.%s", basePath, L"\\LEVELS\\", g_factions[g_current_faction], g_current_level + 1, L"lps");
                return buffer;
            case MUTLI_PLAYER:
                swprintf(buffer, L"%hs%sMULTI\\%s.lpm", basePath, L"\\LEVELS\\", DAT_004f1280[g_current_level * 0x3c]);
                return buffer;
            case CUSTOM:
            case CUSTOM_ALIAS:
                swprintf(buffer, L"%hs%sCUSTOM\\%s.lpc", basePath, L"\\LEVELS\\", g_level_name);
                break;
            case TEST_LPS:
                swprintf(buffer, L"%hs%s%s.%s", basePath, L"\\LEVELS\\", L"test", L"lps");
                return buffer;
        }
        return buffer;
    }
    if (flag == 0) {
        swprintf(buffer, L"%hs%s%s.%s", basePath, L"\\LEVELS\\", level_name, extension);
        return buffer;
    }

    swprintf(buffer, L"%hs%s%s%s.%s", basePath, L"\\LEVELS\\", PTR_DAT_004bbf70, level_name, extension);
    return buffer;
}

uint32_t getLevelType() {
    return g_level_type;
}

uint32_t getCurrentFaction() {
    return g_current_faction;
}

int __fastcall allocate_fmv_sprite_mobs(void *param_1, int count);

int __fastcall allocate_fmv_sprite_snaps(void *param_1, int count);
//
// EXPORT __fastcall int run_game_state(int state, int unknown) {
//     Logger("run_game_state: state: %x, unknown: %x", state, unknown);
//     uint32_t result;
//     int bVar1;
//     undefined4 *puVar1;
//     char uVar2;
//     uint32_t uVar3;
//     undefined4 uVar4;
//     int iVar5;
//     undefined4 uVar6;
//     char buffer[120];
//     wchar_t unicode_buffer[120];
//     void *gluesprt_file;
//     wchar_t *file_extension;
//
//     if (unknown == 0 && (result = getLevelType(), result != 0 || RunGameState == 0)) {
//         Logger("ERROR: run_game_state() early return because unknown == 0 && (result = getLevelType(), result != 0 || RunGameState == 0");
//         return 0;
//     }
//
//     gluesprt_file = g_GlobalSpriteArchive;
//     RunGameState = 0;
//     result = allocate_fmv_sprite_mobs(g_FmvMobRegistry, 10);
//     if (result == 0) {
//         ExitGameWithReason(L"Could not Allocate Fmv Sprite Mobs\n", 3);
//     }
//     result = allocate_fmv_sprite_snaps(DAT_004f0590, 10);
//     if (result == 0) {
//         ExitGameWithReason(L"Could not Allocate Fmv Sprite Snaps\n", 3);
//     }
//     format_filename(unicode_buffer, L"gluesprt", L"lpk", 1);
//     wchar_to_ascii(buffer, unicode_buffer);
//     g_GlobalSpriteArchive = LVL_LoadLevel(buffer, DAT_004af820, 0);
//     if (g_GlobalSpriteArchive == 0) {
//         ExitGameWithReason(L"Could not load Glue Sprites\n", 3);
//     }
//     iVar5 = 1;
//     file_extension = L"lpk";
//     result = getCurrentFaction();
//     format_filename(unicode_buffer, fmv_faction_list[result], file_extension, iVar5);
//     wchar_to_ascii(buffer, unicode_buffer);
//     g_fmv_file = LVL_LoadLevel(buffer, DAT_004af820, 0);
//     if (g_fmv_file == nullptr) {
//         ExitGameWithReason(L"Could not load Glue Map\n", 3);
//     }
//     result = LVL_SubstHunk((int*)g_fmv_file, (int*)g_GlobalSpriteArchive, "MOBD");
//     if (result == 0) {
//         ExitGameWithReason(L"LVL_SubstHunk( ) failed\n", 3);
//     }
//     format_filename(unicode_buffer, L"glue", L"bpk", 1);
//     wchar_to_ascii(buffer, unicode_buffer);
//     g_glue_bpk_file = LVL_LoadLevel(buffer, DAT_004af820, 0);
//     if (g_glue_bpk_file == nullptr) {
//         ExitGameWithReason(L"LVL_LoadLevel failed\n", 3);
//     }
//     result = LVL_SubstHunk((int*)g_fmv_file, (int*)g_glue_bpk_file, "BLIT");
//     if (result == 0) {
//         ExitGameWithReason(L"LVL_SubstHunk( ) failed\n", 3);
//     }
//     g_maybe_active_level = (ResourceHandle *) g_fmv_file;
//     g_fmv_file_ptr = g_fmv_file;
//     result = LVL_RunLevel(g_fmv_file, 200, 0x800, 200, 200, 200);
//     if (result == 0) {
//         ExitGameWithReason(L"LVL_RunLevel() failed\n", 2);
//     }
//     DAT_004f1140 = 0;
//     result = LVL_RunLevel();
//     if (result == 0) {
//         ExitGameWithReason(L"LVL_RunLevel() failed\n", 2);
//     }
//     DAT_004f1140 = 1;
//     result = KEY_Configure((int *) &DAT_004b2240);
//     if (result == 0) {
//         ExitGameWithReason(L"KEY_Configure() failed\n", 2);
//     }
//     Game::LVL_RunLevel_set_framerate_limit::Call(0x3c);
//     PTR_004f6a34 = &DAT_004b6cf0;
//     // id 9 = scroll start
//     cplc_select(0, 9);
//     g_maybe_camera_x = (0x400 - g_displayWidth) * 0x80 & 0xffffff00;
//     g_maybe_camera_y = (0x300 - g_displayHeight) * 0x80 & 0xffffff00;
//     FUN_0042f5b0();
//     switch (state) {
//         case 0:
//             maybe_request_cd(0);
//             if (g_exit_signal != 0) goto switchD_00439757_debugger_found;
//             format_fmv_path(unicode_buffer, 0x4b81c0, u_vbc_004b81c8, 0);
//             maybe_play_fmv(unicode_buffer, g_displayWidth - 0x280U >> 1, g_displayHeight - 0x1e0U >> 1, 0, 1);
//             FUN_00437850(1);
//             FUN_0042f9f0();
//         switchD_00439757_caseD_1:
//             maybe_request_cd(0);
//             if (g_exit_signal == 0) {
//                 FUN_0042f9f0();
//                 format_fmv_path(unicode_buffer, 0x4b81b4, u_vbc_004b81c8, 0);
//             LAB_00439b5f:
//                 // 0x280 == 640
//                 // 0x1e0 == 480
//                 maybe_play_fmv(unicode_buffer, g_displayWidth - 0x280U >> 1,
//                                (g_displayHeight - 0x1e0U >> 1) + 0x5c, 0, 0);
//                 FUN_00437850(1);
//             }
//         switchD_00439757_debugger_found:
//             FUN_004302c0();
//             FUN_00438fd0();
//             do_cleanup();
//             FUN_0042f9f0();
//             if (g_glue_bpk_file != NULL) {
//                 deallocate(g_glue_bpk_file);
//                 g_glue_bpk_file = NULL;
//             }
//             if (g_fmv_file != NULL) {
//                 deallocate(g_fmv_file);
//                 g_fmv_file = NULL;
//             }
//             if (g_GlobalSpriteArchive != NULL) {
//                 deallocate(g_GlobalSpriteArchive);
//             }
//             FUN_0042f5a0();
//             g_GlobalSpriteArchive = (int *) gluesprt_file;
//             do_cleanup(0x4f0590);
//             do_another_cleanup(0x4f0420);
//             return 1;
//         case 1:
//             goto switchD_00439757_caseD_1;
//         case 2:
//             result = get_current_faction();
//             if (result == 0) {
//                 bVar1 = FUN_00433460();
//                 if (bVar1 == 0) {
//                     uVar2 = 1;
//                 LAB_00439844:
//                     maybe_request_cd(uVar2);
//                 }
//             } else {
//                 result = FUN_00433460();
//                 if (result == 0) {
//                     uVar2 = 2;
//                     goto LAB_00439844;
//                 }
//             }
//             if (g_exit_signal != 0) goto switchD_00439757_debugger_found;
//             format_fmv_path(unicode_buffer, 0, u_vbc_004b81c8, 0);
//             uVar6 = 0;
//             uVar4 = 0;
//             result = get_current_faction();
//             iVar5 = *(int *) (&DAT_004b7b6c + result * 8) + (g_displayHeight - 0x1e0U >> 1);
//             result = get_current_faction();
//             result = maybe_play_fmv(unicode_buffer,
//                                     *(int *) (&DAT_004b7b68 + result * 8) + (g_displayWidth - 0x280U >> 1),
//                                     iVar5, uVar4, uVar6);
//             if (result != 1) goto switchD_00439757_debugger_found;
//             FUN_0042f9f0();
//             DAT_004f6828 = FUN_00463a20(0, 0, 1);
//             DAT_004f6828->draw_job->on_update_handler = FUN_004717e0;
//             DAT_004f6a5c = &LAB_00471980;
//             DAT_004e3bb4 = FUN_0041fbd0;
//             result = get_current_faction();
//             if (result == 0) {
//                 FUN_0041fa80((g_displayWidth - 0x280U >> 1) + 0x192, (g_displayHeight - 0x1e0U >> 1) + 0x54,
//                              0xa8, 0xf0, 0);
//                 puVar1 = FUN_0043de10(9, 0, 0, (undefined4 *) &g_FmvMobRegistry, (undefined4 *) &DAT_004f0590);
//                 if (puVar1 != NULL) {
//                     FUN_0043e560((int) puVar1, 0);
//                     puVar1[6] = ((g_displayWidth - 0x280U >> 1) + 0x192) * 0x100;
//                     uVar3 = g_displayHeight - 0x1e0;
//                     puVar1[8] = 100;
//                     puVar1[7] = ((uVar3 >> 1) + 0x22) * 0x100;
//                 }
//                 puVar1 = FUN_0043de10(10, 0, 0, (undefined4 *) &g_FmvMobRegistry, (undefined4 *) &DAT_004f0590);
//                 if (puVar1 != NULL) {
//                     FUN_0043e560((int) puVar1, 0);
//                     puVar1[6] = ((g_displayWidth - 0x280U >> 1) + 0x86) * 0x100;
//                     puVar1[7] = ((g_displayHeight - 0x1e0U >> 1) + 0x14d) * 0x100;
//                 LAB_00439aea:
//                     puVar1[8] = 100;
//                 }
//             } else {
//                 if (result == 1) {
//                     FUN_0041fa80((g_displayWidth - 0x280U >> 1) + 0x1b8, (g_displayHeight - 0x1e0U >> 1) + 0xa5,
//                                  0xa0, 0xf0, 0);
//                     FUN_0043df90(7, 0, 0x4378f0, 0, 0, (undefined4 *) &g_FmvMobRegistry, (undefined4 *) &DAT_004f0590);
//                     FUN_00437850(1);
//                     FUN_0041fb00();
//                     goto switchD_00439757_debugger_found;
//                 }
//                 if (result == 2) {
//                     FUN_0041fa80((g_displayWidth - 0x280U >> 1) + 0x1bf, (g_displayHeight - 0x1e0U >> 1) + 0x79,
//                                  0xa6, 0xf7, 0);
//                     puVar1 = FUN_0043de10(8, 0, 0, (undefined4 *) &g_FmvMobRegistry, (undefined4 *) &DAT_004f0590);
//                     if (puVar1 != NULL) {
//                         FUN_0043e560((int) puVar1, 0);
//                         puVar1[6] = ((g_displayWidth - 0x280U >> 1) + 0x195) * 0x100;
//                         puVar1[7] = ((g_displayHeight - 0x1e0U >> 1) + 0x3d) * 0x100;
//                         goto LAB_00439aea;
//                     }
//                 }
//             }
//             FUN_00437850(1);
//             FUN_0041fb00();
//             goto switchD_00439757_debugger_found;
//         case 3:
//             FUN_0042f9f0();
//             result = get_current_faction();
//             uVar2 = 1;
//             if (result != 0) {
//                 uVar2 = 2;
//             }
//             maybe_request_cd(uVar2);
//             if (g_exit_signal != 0) goto switchD_00439757_debugger_found;
//             format_fmv_path(unicode_buffer, 0, u_vbc_004b81c8, 1);
//             goto LAB_00439b5f;
//         default:
//             goto switchD_00439757_debugger_found;
//     }
// }
