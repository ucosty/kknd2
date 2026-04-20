//
// Created by matthew on 22/02/2026.
//

#ifndef __WIN32__
#error This source file only builds for WIN32 targets
#endif

#include <windows.h>
#include <ddraw.h>
#include "types.h"


IMPORT_KKND(namespace Game, FUN_0042f9f0, 0x42f9f0, void (__attribute__((stdcall)) *)())
IMPORT_KKND(namespace Game, process_system_messages, 0x490f40, void (__attribute__((stdcall)) *)())

namespace Game::Vars {
    IMPORT_GAME_VAR(namespace, g_nCmdShow, 0x555458, int);
    IMPORT_GAME_VAR(namespace, g_hInstance, 0x555108, HINSTANCE);
    IMPORT_GAME_VAR(namespace, SupportsHighResCounter, 0x555468, uint32_t)
    IMPORT_GAME_VAR(namespace, PerfFrequency, 0x555460, LARGE_INTEGER)
    IMPORT_GAME_VAR(namespace, DAT_005514c8, 0x5514c8, uint32_t)
    IMPORT_GAME_VAR(namespace, DAT_005514bc, 0x5514bc, uint32_t)
    IMPORT_GAME_VAR(namespace, DAT_004dff44, 0x4dff44, LARGE_INTEGER*)
    IMPORT_GAME_VAR(namespace, DAT_004dff4c, 0x4dff4c, uint32_t)
    IMPORT_GAME_VAR(namespace, DAT_00555464, 0x555464, uint32_t)
    IMPORT_GAME_VAR(namespace, DAT_004dff40, 0x4dff40, uint32_t)
    IMPORT_GAME_VAR(namespace, CurrentTimeStorage, 0x4dff40, uint32_t)
    IMPORT_GAME_VAR(namespace, g_window_hwnd, 0x4f0d70, HWND)
    IMPORT_GAME_VAR(namespace, g_window_rect, 0x4f0c60, RECT)
    IMPORT_GAME_VAR(namespace, g_window_dwStyle, 0x4f0c74, uint32_t)
    IMPORT_GAME_VAR(namespace, g_displayWidth, 0x4e583c, LONG)
    IMPORT_GAME_VAR(namespace, g_displayHeight, 0x4e5838, LONG)
    IMPORT_GAME_VAR(namespace, g_displayDepth, 0x4f0c98, uint32_t)
    IMPORT_GAME_VAR(namespace, g_device_context, 0x5420b8, HANDLE)
    IMPORT_GAME_VAR(namespace, g_fullscreen, 0x4f0d38, uint32_t)
    IMPORT_GAME_VAR(namespace, g_lpDirectDraw, 0x4f0d54, LPDIRECTDRAW)
    IMPORT_GAME_VAR(namespace, g_lpDDSurfaceDesc, 0x4f0ca0, LPDDSURFACEDESC)
    IMPORT_GAME_VAR(namespace, g_lpDDSurfacePrimary, 0x4f0d5c, IDirectDrawSurface*)
    IMPORT_GAME_VAR(namespace, g_ddSurface, 0x4f0d5c, IDirectDrawSurface*)
    IMPORT_GAME_VAR(namespace, g_ddSurface2, 0x4f0d34, IDirectDrawSurface*)
    IMPORT_GAME_VAR(namespace, g_lpDDPalette, 0x4f0d60, LPDDCOLORKEY)
    IMPORT_GAME_VAR(namespace, DAT_004f0d48, 0x4f0d48, uint32_t)
    IMPORT_GAME_VAR(namespace, GameShouldExit, 0x55546c, BOOL)
}

bool has_valid_directx_version() {
    return true;
}

EXPORT __cdecl int Init_StartGame(int argc, wchar_t *argv[]);

/**
 * @address 0x490f40
 */
void process_system_messages() {
    MSG msg;
    int result = PeekMessageA(&msg, nullptr, 0, 0, 1);
    while (result != 0 && Game::Vars::GameShouldExit == 0) {
        if (const BOOL is_window = IsWindow(Game::Vars::g_window_hwnd); is_window == 0 || msg.message == WM_QUIT) {
            Game::Vars::GameShouldExit = true;
        }
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
        result = PeekMessageA(&msg, nullptr, 0, 0, 1);
    }
}

/**
 * @address 0x4910d0
 */
void Init_GetCounterFrequency() {
    Game::Vars::SupportsHighResCounter = QueryPerformanceFrequency(&Game::Vars::PerfFrequency);
}

/***
 * @address 0x491020
 */
uint32_t Init_GetTime() {
    LARGE_INTEGER local_c;

    if ((Game::Vars::DAT_005514c8 != Game::Vars::DAT_005514bc) && (
            Game::Vars::DAT_004dff4c += 1, Game::Vars::DAT_004dff4c == 1)) {
        Game::Vars::DAT_004dff44 = &local_c;
    }
    if (Game::Vars::SupportsHighResCounter == 0) {
        // Game::Vars::DAT_004dff40 = timeGetTime();
    } else {
        QueryPerformanceCounter(&local_c);

        const int64_t milliseconds = (local_c.QuadPart * 1000LL) / Game::Vars::PerfFrequency.QuadPart;
        Game::Vars::CurrentTimeStorage = static_cast<DWORD>(milliseconds);
    }
    if (Game::Vars::DAT_005514c8 != Game::Vars::DAT_005514bc) {
        Game::Vars::DAT_004dff4c += -1;
    }
    return Game::Vars::DAT_004dff40;
}

/**
 * @address 0x42f150
 * @return
 */

// int init_directdraw() {
//     int result;
//     if (!DirectDrawCreate(nullptr, &Game::Vars::g_lpDirectDraw, nullptr)) {
//         return 0;
//     }
//
//     if (Game::Vars::g_fullscreen == 1) {
//         SetWindowLongA(Game::Vars::g_window_hwnd, -0x10, -0x6ff80000);
//         SetWindowPos(Game::Vars::g_window_hwnd, reinterpret_cast<HWND>(0xffffffff), 0, 0, Game::Vars::g_displayWidth, Game::Vars::g_displayHeight, 0x40);
//         Game::process_system_messages::Call();
//         result = Game::Vars::g_lpDirectDraw->SetCooperativeLevel(Game::Vars::g_window_hwnd, 0x13);
//         if (result != 0) {
//             return 0;
//         }
//         Game::process_system_messages::Call();
//         result = Game::Vars::g_lpDirectDraw->SetDisplayMode(Game::Vars::g_displayWidth, Game::Vars::g_displayHeight, Game::Vars::g_displayDepth);
//         if (result != 0) {
//             return 0;
//         }
//         LPDDSURFACEDESC *puVar2 = &Game::Vars::g_lpDDSurfaceDesc;
//         for (result = 0x1b; result != 0; result += -1) {
//             *puVar2 = 0;
//             puVar2 = puVar2 + 1;
//         }
//         Game::Vars::g_lpDDSurfaceDesc = 0x6c;
//         DAT_004f0ca4 = 0x21;
//         _DAT_004f0d08 = 0x4218;
//         _DAT_004f0cb4 = 2;
//         Game::Vars::DAT_004f0d48 = 1;
//         result = Game::Vars::g_lpDirectDraw->CreateSurface(Game::Vars::g_lpDDSurfaceDesc, &Game::Vars::g_lpDDSurfacePrimary, nullptr);
//         if (result != 0) {
//             _DAT_004f0d08 = 0x4218;
//             _DAT_004f0cb4 = 1;
//             result = Game::Vars::g_lpDirectDraw->CreateSurface(Game::Vars::g_lpDDSurfaceDesc, &Game::Vars::g_lpDDSurfacePrimary, nullptr);
//             if (result != 0) {
//                 Game::Vars::DAT_004f0d48 = 0;
//                 _DAT_004f0d08 = 0x218;
//                 result = Game::Vars::g_lpDirectDraw->CreateSurface(Game::Vars::g_lpDDSurfaceDesc, &Game::Vars::g_lpDDSurfacePrimary, nullptr);
//                 if (result != 0) {
//                     return 0;
//                 }
//             }
//         }
//         undefined4 local_8 = 4;
//         result = Game::Vars::g_lpDDSurfacePrimary->GetAttachedSurface(LPDDSCAPS(local_8), &Game::Vars::g_ddSurface);
//         if (result != 0) {
//             return 0;
//         }
//     } else {
//         Game::Vars::DAT_004f0d48 = 0;
//         Game::process_system_messages::Call();
//         result = Game::Vars::g_lpDirectDraw->SetCooperativeLevel(Game::Vars::g_window_hwnd, 8);
//         if (result != 0) {
//             return 0;
//         }
//         SetWindowLongA(Game::Vars::g_window_hwnd, -0x10, Game::Vars::g_window_dwStyle);
//         UINT uFlags = 0x60;
//         int captionHeight = GetSystemMetrics(SM_CYCAPTION);
//         int frameThicknessHeight = GetSystemMetrics(SM_CYFIXEDFRAME);
//         int windowHeight = Game::Vars::g_displayHeight + captionHeight + frameThicknessHeight * 2;
//         int frameThicknessWidth = GetSystemMetrics(SM_CXDLGFRAME);
//         SetWindowPos(Game::Vars::g_window_hwnd, (HWND) 0xfffffffe, Game::Vars::g_window_rect.left, Game::Vars::g_window_rect.top,
//                      Game::Vars::g_displayWidth + frameThicknessWidth * 2, windowHeight, uFlags);
//         InvalidateRect(nullptr, nullptr, 1);
//         LPDDSURFACEDESC *puVar2 = &Game::Vars::g_lpDDSurfaceDesc;
//         for (result = 0x1b; result != 0; result += -1) {
//             *puVar2 = 0;
//             puVar2 = puVar2 + 1;
//         }
//         Game::Vars::g_lpDDSurfaceDesc = 0x6c;
//         DAT_004f0ca4 = 1;
//         _DAT_004f0d08 = 0x200;
//         int res = Game::Vars::g_lpDirectDraw->CreateSurface(Game::Vars::g_lpDDSurfaceDesc, &Game::Vars::g_lpDDSurfacePrimary, nullptr);
//         if (res != 0) {
//             return 0;
//         }
//         _DAT_004f0cac = Game::Vars::g_displayWidth;
//         DAT_004f0ca4 = 7;
//         _DAT_004f0d08 = 0x4040;
//         _DAT_004f0ca8 = Game::Vars::g_displayHeight;
//         int status = Game::Vars::g_lpDirectDraw->CreateSurface(Game::Vars::g_lpDDSurfaceDesc, &Game::Vars::g_ddSurface, nullptr);
//         if (status != 0) {
//             _DAT_004f0cac = Game::Vars::g_displayWidth;
//             DAT_004f0ca4 = 7;
//             _DAT_004f0d08 = 0x840;
//             _DAT_004f0ca8 = Game::Vars::g_displayHeight;
//             result = Game::Vars::g_lpDirectDraw->CreateSurface(Game::Vars::g_lpDDSurfaceDesc, &Game::Vars::g_ddSurface, nullptr);
//             if (result != 0) {
//                 return 0;
//             }
//         }
//     }
//     result = Game::Vars::g_lpDirectDraw->CreateClipper(0, Game::Vars::g_lpDDPalette, nullptr);
//     if (result != 0) {
//         return 0;
//     }
//     // result = Game::Vars::g_lpDDPalette->C(, 0, Game::Vars::g_window_hwnd);
//     // if (result != 0) {
//     // return 0;
//     // }
//     result = Game::Vars::g_lpDDSurfacePrimary->SetColorKey(flags ?, Game::Vars::g_lpDDPalette);
//     if (result != 0) {
//         return 0;
//     }
//     DAT_004f0ca4 = 7;
//     _DAT_004f0d08 = 0x840;
//     _DAT_004f0cac = 0x40;
//     _DAT_004f0ca8 = 0xc0;
//     result = Game::Vars::g_lpDirectDraw->CreateSurface(&Game::Vars::g_lpDDSurfaceDesc, &Game::Vars::g_ddSurface2, 0);
//     if (result == 0) {
//         result = Game::Vars::g_lpDDSurfacePrimary->GetSurfaceDesc(Game::Vars::g_lpDDSurfaceDesc);
//         if (result == 0) {
//             puVar2 = &DAT_004f0ce8;
//             undefined4 *puVar3 = &DAT_004f0c78;
//             for (result = 8; result != 0; result += -1) {
//                 *puVar3 = *puVar2;
//                 puVar2 = puVar2 + 1;
//                 puVar3 = puVar3 + 1;
//             }
//             Game::FUN_0042f9f0::Call();
//             return 1;
//         }
//         return 0;
//     }
//     return 0;
// }

/**
 * @address 0x4507d0
 */
void FUN_004507d0() {
    if (Game::Vars::g_displayDepth == 8) {
        Game::Vars::g_device_context = GetDC(Game::Vars::g_window_hwnd);
    }
}
//
//
// EXPORT int create_window() {
//     int result;
//     WNDCLASSEXA windowClass;
//     _MEMORYSTATUS memoryStatus{};
//
//     HWND hWnd = FindWindowA("KKNDKrossfireMainWindowClass", "KKND Krossfire");
//     if (hWnd != nullptr) {
//         SetForegroundWindow(hWnd);
//         return 0;
//     }
//
//     memoryStatus.dwLength = 0x20;
//     DWORD *pDVar2 = &memoryStatus.dwMemoryLoad;
//     for (result = 7; result != 0; result += -1) {
//         *pDVar2 = 0;
//         pDVar2 = pDVar2 + 1;
//     }
//
//     GlobalMemoryStatus(&memoryStatus);
//     if (memoryStatus.dwAvailPhys + memoryStatus.dwAvailPageFile < 0x1800000) {
//         return 0;
//     }
//
//     ShowCursor(0);
//     if (Game::Vars::g_window_hwnd == nullptr) {
//         windowClass.style = 0;
//         windowClass.hInstance = Game::Vars::g_hInstance;
//         windowClass.lpszClassName = "KKNDKrossfireMainWindowClass";
//         windowClass.lpfnWndProc = reinterpret_cast<WNDPROC>(0x42ead0); // main_window_proc;
//         windowClass.cbSize = 0x30;
//         windowClass.hIcon = LoadIconA(Game::Vars::g_hInstance, reinterpret_cast<LPCSTR>(0x65));
//         windowClass.hIconSm = LoadIconA(Game::Vars::g_hInstance, reinterpret_cast<LPCSTR>(0x65));
//         windowClass.cbClsExtra = 0;
//         windowClass.cbWndExtra = 0;
//         windowClass.hCursor = nullptr;
//         windowClass.lpszMenuName = nullptr;
//         windowClass.hbrBackground = static_cast<HBRUSH>(GetStockObject(4));
//
//         if (const ATOM atom = RegisterClassExA(&windowClass); atom == 0) {
//             return 0;
//         }
//
//         Game::Vars::g_window_rect.left = 0;
//         Game::Vars::g_window_rect.top = 0;
//         Game::Vars::g_window_rect.right = Game::Vars::g_displayWidth;
//         Game::Vars::g_window_rect.bottom = Game::Vars::g_displayHeight;
//         Game::Vars::g_window_dwStyle = 0x90ca0000;
//         AdjustWindowRect(&Game::Vars::g_window_rect, 0x90ca0000, 0);
//         Game::Vars::g_window_rect.bottom -= Game::Vars::g_window_rect.top;
//
//         Game::Vars::g_window_rect.right -= Game::Vars::g_window_rect.left;
//         Game::Vars::g_window_rect.top = 0;
//         Game::Vars::g_window_rect.left = 0;
//         result = GetSystemMetrics(SM_CXSCREEN);
//
//         result = (result - Game::Vars::g_window_rect.right) / 2;
//         Game::Vars::g_window_rect.left += result;
//         Game::Vars::g_window_rect.right += result;
//         result = GetSystemMetrics(SM_CYSCREEN);
//
//         result = (result - Game::Vars::g_window_rect.bottom) / 2;
//         Game::Vars::g_window_rect.top += result;
//         Game::Vars::g_window_rect.bottom += result;
//
//         Game::Vars::g_window_hwnd = CreateWindowExA(0x40000, "KKNDKrossfireMainWindowClass", "KKND Krossfire", Game::Vars::g_window_dwStyle,
//                                                     Game::Vars::g_window_rect.left, Game::Vars::g_window_rect.top,
//                                                     Game::Vars::g_window_rect.right - Game::Vars::g_window_rect.left,
//                                                     Game::Vars::g_window_rect.bottom - Game::Vars::g_window_rect.top, nullptr, nullptr, Game::Vars::g_hInstance, nullptr);
//         if (Game::Vars::g_window_hwnd == nullptr) {
//             return 0;
//         }
//     }
//
//     ShowWindow(Game::Vars::g_window_hwnd, Game::Vars::g_nCmdShow);
//     FUN_004507d0();
//     result = init_directdraw();
//     return result;
// }


/**
 * @address 0x490cc0
 * @param hInstance
 * @param hPrevInstance
 * @param pCmdLine
 * @param nCmdShow
 * @return
 */
int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow) {
    Game::Vars::g_nCmdShow = nCmdShow;
    Game::Vars::g_hInstance = hInstance;

    // argv = &SHORT_00555110;
    // result = runtime_FUN_004924f0(&SHORT_00555110);
    // (&SHORT_00555110)[result] = 0;
    // result += 1;
    // argc = 1;
    // psVar1 = &SHORT_00555110 + result;
    // cVar2 = (char) *pCmdLine;
    // _DAT_00555434 = psVar1;
    // if (cVar2 != '\0') {
    //     puVar3 = (undefined4 *) &DAT_00555434;
    //     do {
    //         if (cVar2 == ' ') {
    //             argc += 1;
    //             puVar3 = puVar3 + 1;
    //             *psVar1 = 0;
    //             *puVar3 = psVar1 + 1;
    //         } else {
    //             *psVar1 = (short) cVar2;
    //         }
    //         psVar1 = psVar1 + 1;
    //         result += 1;
    //         cVar2 = *(char *) ((int) pCmdLine + 1);
    //         pCmdLine = (PWSTR) ((int) pCmdLine + 1);
    //     } while (cVar2 != '\0');
    //     (&SHORT_00555110)[result] = 0;
    //     argc += 1;
    // }

    Init_StartGame(nCmdShow, &pCmdLine);
    return 0;
}
