//
// Created by matthew on 20/04/2026.
//
#include <cstdint>
#include <cstdio>
#include <windows.h>

#include "level.h"
#include "logger.h"

struct astruct_7;

void PatchFunction(const uint32_t address, FARPROC destination) {
    DWORD oldProtect;
    const auto ptr = reinterpret_cast<void *>(address);
    VirtualProtect(ptr, 5, PAGE_EXECUTE_READWRITE, &oldProtect);

    unsigned char jmp[5];
    jmp[0] = 0xE9;

    const DWORD relativeOffset = reinterpret_cast<DWORD>(destination) - (static_cast<DWORD>(address) + 5);
    memcpy(&jmp[1], &relativeOffset, 4);

    memcpy(ptr, jmp, 5);

    VirtualProtect(ptr, 5, oldProtect, &oldProtect);
    FlushInstructionCache(GetCurrentProcess(), ptr, 5);

    Logger::Log(LogLevel::Info, "Patched jump: addr = {:p}, dest = {:p}", reinterpret_cast<void *>(address),
                (void *) destination);
}

EXPORT __cdecl int Init_StartGame(int argc, wchar_t *argv[]);
EXPORT __fastcall bool Init_Subsystems(int argc, wchar_t *argv[]);
EXPORT __fastcall void *LVL_FindSectionInActiveMap(const char *search);
EXPORT __cdecl void *Heap_Malloc(size_t size);
EXPORT __cdecl BOOL Heap_Free(void *ptr);
EXPORT __fastcall byte *decompress_chunk(byte *output, uint32_t uncompressed_size, uint8_t *compressed, uint32_t compressed_size);
EXPORT __fastcall void ExitGameWithReason(const wchar_t *reason, int code);
EXPORT __fastcall void menu_buildings_func_1(astruct_7 *param_1);
EXPORT BOOL LVL_InitMapd_Sentinel();
EXPORT __stdcall BOOL has_valid_directx_version();

bool __stdcall DllMain(HANDLE hModule, DWORD ul_reason_for_call, LPVOID lpReserved) {
    switch (ul_reason_for_call) {
        case DLL_PROCESS_ATTACH: {
            PatchFunction(0x490e00, FARPROC(has_valid_directx_version));

            PatchFunction(0x438650, FARPROC(Init_StartGame));
            PatchFunction(0x438e20, FARPROC(Init_Subsystems));

            PatchFunction(0x4322c0, FARPROC(LVL_SysInit));
            PatchFunction(0x432660, FARPROC(LVL_RunLevel));
            PatchFunction(0x432910, FARPROC(LVL_SubstHunk));
            PatchFunction(0x432650, FARPROC(LVL_LoadLevel));
            PatchFunction(0x4328c0, FARPROC(LVL_FindSectionInActiveMap));

            PatchFunction(0x492a40, FARPROC(Heap_Malloc));
            PatchFunction(0x492b10, FARPROC(Heap_Free));


            PatchFunction(0x432360, FARPROC(decompress_chunk));
            PatchFunction(0x40a120, FARPROC(LZSS_Decompress));
            PatchFunction(0x45ec50, FARPROC(LVL_DoRelocations));
            PatchFunction(0x438ef0, FARPROC(ExitGameWithReason));

            PatchFunction(0x405d50, FARPROC(menu_buildings_func_1));

            // Sentinel functions
            PatchFunction(0x463950, FARPROC(LVL_InitMapd_Sentinel));
            break;
        }
        case DLL_PROCESS_DETACH:
            break;
        default:
            break;
    }

    return TRUE;
}

typedef HRESULT (__stdcall *DirectSoundCreateFunc)(GUID FAR *, void *, IUnknown FAR *);

EXPORT HRESULT __stdcall DirectSoundCreate(GUID FAR *lpGUID, void *lpDD, IUnknown FAR *pUnkOuter) {
    char systemPath[MAX_PATH];
    GetSystemDirectoryA(systemPath, MAX_PATH);
    strcat(systemPath, "\\dsound.dll");

    static HMODULE dll = nullptr;
    Logger::Log(LogLevel::Info, "DirectSoundCreate called DirectSoundCreate({:p}, {:p}, {:p})", static_cast<void *>(lpGUID),  lpDD,  static_cast<void *>(pUnkOuter));

    if (dll == nullptr) {
        dll = LoadLibraryA(systemPath);
        if (dll == nullptr) {
            Logger::Log(LogLevel::Error, "Could not load dsound.dll");
            return 0;
        }
    }

    const auto direct_sound_create = reinterpret_cast<DirectSoundCreateFunc>(GetProcAddress(dll, "DirectSoundCreate"));
    if (direct_sound_create == nullptr) {
        Logger::Log(LogLevel::Error, "Could not find DirectSoundCreate");
        return 0;
    }

    const HRESULT result = direct_sound_create(lpGUID, lpDD, pUnkOuter);
    Logger::Log(LogLevel::Info, "DirectSoundCreate result {:#x}", result);

    return result;
}

