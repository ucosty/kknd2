//
// Created by matthew on 20/02/2026.
//

#ifndef KKND2_LOGIC_LEVEL_H
#define KKND2_LOGIC_LEVEL_H

#include <cstdint>
#include "types.h"

struct ResourceHandle {
    uint32_t kind;
    uint32_t offset;
};

struct ArchiveHeader {
    uint32_t magic;
    uint32_t size;
    uint32_t tocOffset;
};

struct MapdHeader {
    uint32_t magic;
    uint32_t numLayers;
};

#ifdef __WIN32__
IMPORT_KKND(namespace Game, LoadLevel, 0x4323b0, void* (__attribute__((fastcall)) *)(const char*, void*, int))
IMPORT_KKND(namespace Game, FUN_0042d760, 0x42d760, BOOL (__attribute__((stdcall)) *)())
IMPORT_KKND(namespace Game, FUN_0041d3f0, 0x41d3f0, BOOL (__attribute__((stdcall)) *)())
IMPORT_KKND(namespace Game, FUN_0042ee40, 0x42ee40, BOOL (__attribute__((fastcall)) *)(int, int))
IMPORT_KKND(namespace Game, Sound_init, 0x464090, int (__attribute__((stdcall)) *)())
IMPORT_KKND(namespace Game, find_archive_section, 0x4328c0, void* (__attribute__((fastcall)) *)(const char *section))
IMPORT_KKND(namespace Game, init_entities, 0x46e660, int(__attribute((fastcall)) *)(int, int))
IMPORT_KKND(namespace Game, LVL_RunLevel_set_framerate_limit, 0x4203c0, int(__attribute((fastcall)) *)(int))
IMPORT_KKND(namespace Game, LVL_RunLevel_maybe_init_script_table, 0x4316f0, int(__attribute((stdcall)) *)())
IMPORT_KKND(namespace Game, LVL_RunLevel_RunModularInitCallbacks, 0x42d840, int(__attribute((stdcall)) *)())
IMPORT_KKND(namespace Game, LVL_RunLevel_InitVoicePool, 0x4655f0, int(__attribute((fastcall)) *)(int))
IMPORT_KKND(namespace Game, LVL_RunLevel_InitMobPool, 0x43dce0, int(__attribute((fastcall)) *)(int))
IMPORT_KKND(namespace Game, BOXD_init, 0x409510, int(__attribute((fastcall)) *)(int))
IMPORT_KKND(namespace Game, init_anim, 0x4116b0, int(__attribute((stdcall)) *)())
IMPORT_KKND(namespace Game, get_mouse_status, 0x43f410, int(__attribute((stdcall)) *)())
IMPORT_KKND(namespace Game, FUN_0042ee40, 0x42ee40, BOOL (__attribute__((fastcall)) *)(int, int))
IMPORT_KKND(namespace Game, Sound_init, 0x464090, int (__attribute__((stdcall)) *)())
IMPORT_KKND(namespace Game, find_archive_section, 0x4328c0, void* (__attribute__((fastcall)) *)(const char *section))
IMPORT_KKND(namespace Game, LVL_InitMapd, 0x463950, int (__attribute__((stdcall)) *)())
IMPORT_KKND(namespace Game, GetResourceById, 0x42d7b0, ResourceHandle*(__attribute((fastcall)) *)(int))
IMPORT_KKND(namespace Game, FUN_004368e0, 0x4368e0, void (__attribute((stdcall)) *)())
IMPORT_KKND(namespace Game, LVL_DoRelocations, 0x45ec50, BOOL (__attribute((fastcall)) *)(uint8_t*, uint32_t*))

EXPORT int LVL_InitMapd();
EXPORT __fastcall int LVL_RunLevel(DataMapd *level, int max_entities, int param_3, int max_entities_2, int param_5, int param_6);
EXPORT __fastcall BOOL LVL_SysInit(int, int);
EXPORT __fastcall void* LVL_LoadLevel(LPCSTR filename, uint32_t magic, int p3);
EXPORT __fastcall void LZSS_Decompress(uint8_t *input, uint32_t inputSize, uint8_t *output, size_t *decompressedSize);
EXPORT __fastcall BOOL LVL_DoRelocations(uint8_t* archiveBase, uint32_t* metadata);
EXPORT __fastcall byte *LVL_LoadLevelImpl(LPCSTR filename, uint32_t magic, int p3);
EXPORT __fastcall BOOL LVL_SubstHunk(int *dest, int *source, const char *type);
#endif


#endif //KKND2_LOGIC_LEVEL_H
