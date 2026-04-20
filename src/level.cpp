#ifdef __WIN32__
#include <windows.h>
#endif


#include "types.h"
#include "level.h"

#include <cstdio>
#include <string_view>

#include "heap.h"
#include "logger.h"

namespace Game::Vars {
    IMPORT_GAME_VAR(namespace, MaybeActiveLevel, 0x4f113c, DataMapdItem*)
    IMPORT_GAME_VAR(namespace, InitFlag, 0x4f1158, uint32_t)
    IMPORT_GAME_VAR(namespace, g_mapdSection, 0x54ec94, uint32_t *)
    IMPORT_GAME_VAR(namespace, g_currentMapdValid, 0x54ec8c, uint32_t)
    IMPORT_GAME_VAR(namespace, MapdCount, 0x54ec7c, uint32_t)
    IMPORT_GAME_VAR(namespace, g_bitmap_list, 0x54ec98, Bitmap*)
    IMPORT_GAME_VAR(namespace, g_bitmap_list_free_pool, 0x54ec70, Bitmap*)
    IMPORT_GAME_VAR(namespace, g_bitmap_list_a, 0x54ec64, Bitmap*)
    IMPORT_GAME_VAR(namespace, g_bitmap_list_b, 0x54ec60, Bitmap*)
    IMPORT_GAME_VAR(namespace, g_maybe_camera_x, 0x54ec7c, int)
    IMPORT_GAME_VAR(namespace, g_maybe_camera_y, 0x54ec84, int)
    IMPORT_GAME_VAR(namespace, g_maybe_camera_z, 0x54ec88, int)
    IMPORT_GAME_VAR(namespace, DAT_0054ec90, 0x54ec90, int)
    IMPORT_GAME_VAR(namespace, g_ProjectionFunc, 0x54ec68, void*)
    IMPORT_GAME_VAR(namespace, g_drawJobUpdateHandler, 0x54ec78, void*)

    IMPORT_GAME_VAR(namespace, g_did_init_h, 0x4f115c, int);
    IMPORT_GAME_VAR(namespace, g_did_init_i, 0x4f1154, int);
    IMPORT_GAME_VAR(namespace, g_did_init_j, 0x4f114c, int);
    IMPORT_GAME_VAR(namespace, DAT_004f1158, 0x4f1158, int);
    IMPORT_GAME_VAR(namespace, g_did_init_d, 0x4f1160, int);
    IMPORT_GAME_VAR(namespace, g_did_init_e, 0x4f1138, int);
    IMPORT_GAME_VAR(namespace, g_did_init_f, 0x4f1164, int);
    IMPORT_GAME_VAR(namespace, g_did_init_g, 0x4f1144, int);
    IMPORT_GAME_VAR(namespace, g_did_init_a, 0x4f1130, int);
    IMPORT_GAME_VAR(namespace, g_did_init_b, 0x4f1148, int);
    IMPORT_GAME_VAR(namespace, g_did_init_c, 0x4f1134, int);
    IMPORT_GAME_VAR(namespace, g_CurrentLevelData, 0x4f6848, void*);
    IMPORT_GAME_VAR(namespace, g_maybe_active_level, 0x4f113c, ResourceHandle*);
}

BOOL LVL_InitMapd_Wrapper();

EXPORT __fastcall int LVL_RunLevel(DataMapd *level, const int max_entities, const int param_3, const int max_entities_2, const int param_5, const int param_6) {
    Logger::Log(LogLevel::Info, "LVL_RunLevel() started, level = {:p}", static_cast<void *>(level));
    Game::Vars::g_did_init_h = 0;
    Game::Vars::g_did_init_i = 0;
    Game::Vars::g_did_init_j = 0;
    Game::Vars::DAT_004f1158 = 0;
    Game::Vars::g_did_init_d = 0;
    Game::Vars::g_did_init_e = 0;
    Game::Vars::g_did_init_f = 0;
    Game::Vars::g_did_init_g = 0;
    Game::Vars::g_did_init_a = 0;
    Game::Vars::g_did_init_b = 0;
    Game::Vars::g_did_init_c = 0;

    if (!Game::init_entities::Call(max_entities, param_3)) {
        Logger::Log(LogLevel::Error, "LVL_RunLevel() init_entities failed");
        return 0;
    }
    Game::Vars::g_did_init_a = 1;

    if (!Game::LVL_RunLevel_set_framerate_limit::Call(0x1e)) {
        Logger::Log(LogLevel::Error, "LVL_RunLevel() LVL_RunLevel_set_framerate_limit failed");
        return 0;
    }
    Game::Vars::g_did_init_b = 1;

    if (!Game::LVL_RunLevel_maybe_init_script_table::Call()) {
        Logger::Log(LogLevel::Error, "LVL_RunLevel() LVL_RunLevel_set_framerate_limit failed");

        return 0;
    }
    Game::Vars::g_did_init_c = 1;

    if (!Game::LVL_RunLevel_RunModularInitCallbacks::Call()) {
        Logger::Log(LogLevel::Error, "LVL_RunLevel() LVL_RunLevel_RunModularInitCallbacks failed");
        return 0;
    }
    Game::Vars::g_did_init_d = 1;

    if (!Game::LVL_RunLevel_InitVoicePool::Call(param_6)) {
        Logger::Log(LogLevel::Error, "LVL_RunLevel() LVL_RunLevel_InitVoicePool failed");
        return 0;
    }
    Game::Vars::g_did_init_e = 1;

    if (!LVL_InitMapd()) {
        Logger::Log(LogLevel::Error, "LVL_RunLevel() LVL_InitMapd failed");
        return 0;
    }
    Game::Vars::g_did_init_f = 1;

    if (!Game::LVL_RunLevel_InitMobPool::Call(param_5)) {
        Logger::Log(LogLevel::Error, "LVL_RunLevel() LVL_RunLevel_InitMobPool failed");
        return 0;
    }
    Game::Vars::g_did_init_g = 1;

    if (!Game::BOXD_init::Call(max_entities_2)) {
        Logger::Log(LogLevel::Error, "LVL_RunLevel() BOXD_init failed");
        return 0;
    }
    Game::Vars::g_did_init_h = 1;

    if (!Game::init_anim::Call()) {
        Logger::Log(LogLevel::Error, "LVL_RunLevel() init_anim failed");
        return 0;
    }
    Game::Vars::g_did_init_i = 1;

    if (!Game::get_mouse_status::Call()) {
        Logger::Log(LogLevel::Error, "LVL_RunLevel() get_mouse_status failed");
        return 0;
    }
    Game::Vars::g_did_init_j = 1;
    return 1;
}

EXPORT __fastcall BOOL LVL_SysInit(const int width, const int height) {
    Game::Vars::MaybeActiveLevel = nullptr;
    Logger::Log(LogLevel::Info, "LVL_SysInit called with width: {}, height: {}", width, height);

    // Call the game's internal sub-initialisers
    if (!Game::FUN_0042d760::Call()) {
        return FALSE;
    }
    if (!Game::FUN_0041d3f0::Call()) {
        return FALSE;
    }
    if (!Game::FUN_0042ee40::Call(width, height)) {
        return FALSE;
    }

    Game::Vars::InitFlag = 1;

    // Call sound init
    Game::Sound_init::Call();

    Logger::Log(LogLevel::Info, "LVL_SysInit completed");
    return 1;
}

EXPORT __fastcall void *LVL_LoadLevel(const LPCSTR filename, const uint32_t magic, const int p3) {
    Logger::Log(LogLevel::Info, "LVL_LoadLevel called with filename: {}, {:x}, {:x}", filename, magic, p3);
    const auto result = LVL_LoadLevelImpl(filename, magic, p3);
    if (result == nullptr) {
        Logger::Log(LogLevel::Info, "Failed to load level file: %p", filename);
        return nullptr;
    }

    Logger::Log(LogLevel::Info, "LVL_LoadLevel successfully bypassed/executed");
    return result;
}

EXPORT __fastcall BOOL LVL_SubstHunk(int *dest, int *source, const char *type) {
    Logger::Log(LogLevel::Info, "LVL_SubstHunk called with dest: {:p}, source: {:p}, type: {}", static_cast<void *>(dest), static_cast<void *>(source), type);
    char *_Str2;
    int *value = (int *) *source;
    int iVar3 = value[1];
    char *pcVar1 = (char *) *dest;
    int iVar4 = 0;
    int local_8 = 0;
    int *piVar2 = value + 1;
    while (iVar3 != 0) {
        iVar3 = strncmp(type, (char *) value, 4);
        if (iVar3 == 0) {
            local_8 = *piVar2;
        }
        value = piVar2 + 1;
        iVar3 = piVar2[2];
        piVar2 = piVar2 + 2;
    }
    if ((local_8 != 0) && (_Str2 = pcVar1, *(int *) (pcVar1 + 4) != 0)) {
        do {
            iVar3 = strncmp(type, _Str2, 4);
            if (iVar3 == 0) {
                *(int *) (pcVar1 + iVar4 * 8 + 4) = local_8;
                return 1;
            }
            value = (int *) (_Str2 + 0xc);
            iVar4 += 1;
            _Str2 = _Str2 + 8;
        } while (*value != 0);
        return 0;
    }
    return 0;
}

void *LVL_FindArchiveSection(const ResourceHandle *toc, const uint32_t targetKind) {
    if (!toc) return nullptr;

    for (int i = 0; i < 256; i++) {
        if (toc[i].kind == 0) break;

        if (toc[i].kind == targetKind) {
            return reinterpret_cast<void *>(toc[i].offset);
        }
    }

    return nullptr;
}

EXPORT __fastcall void *LVL_FindSectionInActiveMap(const char *search) {
    const auto fourcc = *reinterpret_cast<const uint32_t *>(search);
    return LVL_FindArchiveSection(Game::Vars::g_maybe_active_level, fourcc);
}

// BOOL LVL_InitMapd_Wrapper() {
//     Logger::Log(LogLevel::Info, "LVL_InitMapd_Wrapper called");
//     // auto result = Game::LVL_InitMapd::Call();
//     auto result = LVL_InitMapd();
//     Logger::Log(LogLevel::Info, "LVL_InitMapd_Wrapper done");
//
//     Logger("MAPD variables:");
//     Logger("          g_mapdSection = {:p}", Game::Vars::g_mapdSection);
//     Logger("     g_currentMapdValid = {}", Game::Vars::g_currentMapdValid);
//     Logger("              MapdCount = {}", Game::Vars::MapdCount);
//     Logger("Bitmap variables:");
//     Logger("          g_bitmap_list = {:#x}", Game::Vars::g_bitmap_list);
//     Logger("g_bitmap_list_free_pool = {:#x}", Game::Vars::g_bitmap_list_free_pool);
//     Logger("        g_bitmap_list_a = {:#x}", Game::Vars::g_bitmap_list_a);
//     Logger("        g_bitmap_list_b = {:#x}", Game::Vars::g_bitmap_list_b);
//     Logger("           DAT_0054ec90 = {:#x}", Game::Vars::DAT_0054ec90);
//     Logger("       g_maybe_camera_z = {:#x}", Game::Vars::g_maybe_camera_z);
//     Logger("       g_maybe_camera_y = {:#x}", Game::Vars::g_maybe_camera_y);
//     Logger("       g_maybe_camera_x = {:#x}", Game::Vars::g_maybe_camera_x);
//     Logger("       g_ProjectionFunc = {:#x}", Game::Vars::g_ProjectionFunc);
//     Logger(" g_drawJobUpdateHandler = {:#x}", Game::Vars::g_drawJobUpdateHandler);
//
//     return result;
// }

EXPORT BOOL LVL_InitMapd_Sentinel() {
    Logger::Log(LogLevel::Error, "LVL_InitMapd_Sentinel called");
    return FALSE;
}

EXPORT BOOL LVL_InitMapd() {
    Logger::Log(LogLevel::Info, "LVL_InitMapd called");

    Game::Vars::g_mapdSection = static_cast<uint32_t *>(LVL_FindSectionInActiveMap("MAPD"));
    if (Game::Vars::g_mapdSection == nullptr) {
        Game::Vars::g_currentMapdValid = 0;
        Logger::Log(LogLevel::Error, "LVL_InitMapd: failed to find MAPD section in archive");
        return 1;
    }

    Game::Vars::MapdCount = 0;
    uint32_t address = Game::Vars::g_mapdSection[0];
    while (address != 0) {
        address = Game::Vars::g_mapdSection[Game::Vars::MapdCount++];
    }
    Game::Vars::g_currentMapdValid = 1;

    auto *pool = static_cast<Bitmap *>(Heap_Malloc(sizeof(Bitmap) * 16));
    Game::Vars::g_bitmap_list = pool;
    Game::Vars::g_bitmap_list_free_pool = pool;
    if (pool == nullptr) {
        Logger::Log(LogLevel::Error, "LVL_InitMapd failed, failed to create bitmap pool");
        return 0;
    }

    memset(pool, 0, sizeof(Bitmap) * 16);

    auto *sentinel = reinterpret_cast<Bitmap *>(&Game::Vars::g_bitmap_list_free_pool);
    pool->prev = sentinel;
    for (int i = 0; i < 15; i++) {
        pool[i].next = &pool[i + 1];
    }
    pool[15].next = sentinel;

    // Setup Active Lists
    auto *activeSentinel = reinterpret_cast<Bitmap *>(&Game::Vars::g_bitmap_list_b);
    Game::Vars::g_bitmap_list_a = activeSentinel;
    Game::Vars::g_bitmap_list_b = activeSentinel;

    Game::Vars::DAT_0054ec90 = 0;
    Game::Vars::g_maybe_camera_z = 0;
    Game::Vars::g_maybe_camera_y = 0;
    Game::Vars::g_maybe_camera_x = 1;
    Game::Vars::g_ProjectionFunc = reinterpret_cast<void *>(0x4638f0); // ProjectWorldToScreen;
    Game::Vars::g_drawJobUpdateHandler = reinterpret_cast<void *>(0x463920);

    Logger::Log(LogLevel::Info, "LVL_InitMapd completed");
    return 1;
}

EXPORT __fastcall byte *decompress_chunk(byte *output, const uint32_t uncompressed_size, uint8_t *compressed, const uint32_t compressed_size) {
    if (uncompressed_size == compressed_size) {
        memcpy(output, compressed, uncompressed_size);
        return output;
    }

    uint32_t size = 0;
    LZSS_Decompress(compressed, compressed_size, output, &size);
    return output;
}

EXPORT __fastcall void LZSS_Decompress(uint8_t *input, const uint32_t inputSize, uint8_t *output, size_t *decompressedSize) {
    uint8_t *inputCursor = input;
    uint8_t *outputCursor = output;

    int result = 0;
    const uint8_t *endOfInput = &input[inputSize];
    unsigned int codeBits = 0;
    while (inputCursor < endOfInput) {
        if (result == 0) {
            codeBits = codeBits & ~0xffff | *reinterpret_cast<unsigned short *>(inputCursor);
            inputCursor += 2;
            result = 16;
        }
        if ((codeBits & 1) != 0) {
            uint32_t sourceCopyCursor = 16 * *inputCursor;
            sourceCopyCursor = (sourceCopyCursor & ~0xff) | *&inputCursor[1];
            const int patternSize = (*inputCursor & 0xf) + 1;

            const uint8_t *copyCursor = outputCursor - sourceCopyCursor;
            if (copyCursor < output) {
                Logger::Log(LogLevel::Error, "Archive corruption! Copy offset {:#x} is out of bounds.", sourceCopyCursor);
                return;
            }
            for (int i = 0; i < patternSize; i++) {
                const auto value = *copyCursor++;
                *outputCursor++ = value;
            }

            inputCursor += 2;
        } else {
            *outputCursor++ = *inputCursor++;
        }
        codeBits >>= 1;
        --result;
    }
    *decompressedSize = outputCursor - output;
}

EXPORT __fastcall BOOL LVL_DoRelocations(uint8_t *archiveBase, uint32_t *metadata) {
    void *local_14;

    const uint32_t entryCount = *metadata;
    if (entryCount == 0) {
        Logger::Log(LogLevel::Info, "LVL_DoRelocations completed, no relocations");
        return TRUE;
    }

    int local_8 = 0;
    for (int i = 0; i < entryCount; i++) {
        uint32_t *list = metadata + 1;

        if (const uint32_t command = *list; (command & 0x80000000) == 0) {
            if ((command & 0x40000000) == 0) {
                *reinterpret_cast<uint8_t **>(archiveBase + command) = archiveBase + *reinterpret_cast<int *>(archiveBase + command);
            } else {
                list = metadata + 2;
                i++;
                int iVar4 = metadata[2] + 1;
                int *piVar3 = reinterpret_cast<int *>((command & 0xbfffffff) + archiveBase);
                do {
                    iVar4 += -1;
                    *piVar3 = reinterpret_cast<int>(archiveBase + *piVar3);
                    piVar3 = piVar3 + 1;
                } while (iVar4 != 0);
            }
        } else {
            int *piVar3 = reinterpret_cast<int *>((command & 0x7fffffff) + archiveBase);
            int iVar4 = *piVar3;
            if (iVar4 == local_8) {
                *piVar3 = *reinterpret_cast<int *>(reinterpret_cast<int>(local_14) + 0x10);
            } else {
                local_14 = Game::GetResourceById::Call(iVar4);
                if (local_14 == nullptr) {
                    Logger::Log(LogLevel::Error, "LVL_DoRelocations failed: local_14 == nullptr");
                    return FALSE;
                }
                *piVar3 = *reinterpret_cast<int *>(reinterpret_cast<int>(local_14) + 0x10);
                local_8 = iVar4;
            }
        }

        metadata = list;
    }
    return TRUE;
}

enum class Endian {
    LittleEndian,
    BigEndian
};

size_t getFileSize(FILE *file) {
    fseek(file, 0L, SEEK_END);
    const auto size = ftell(file);
    fseek(file, 0L, SEEK_SET);
    return size;
}

uint32_t readUint32(FILE *f, const Endian endian) {
    uint32_t result;
    fread(&result, sizeof(uint32_t), 1, f);
    if (endian == Endian::BigEndian) {
        return _byteswap_ulong(result);
    }
    return result;
}

uint8_t *LVL_DecompressSection(FILE *f, const Endian endian) {
    uint32_t decompressed_bytes = 0;
    const uint32_t part_uncompressed_size = readUint32(f, endian);
    fseek(f, 4, SEEK_CUR);

    const auto buffer = static_cast<uint8_t *>(Heap_Malloc(part_uncompressed_size)); // new uint8_t[part_uncompressed_size];

    while (decompressed_bytes < part_uncompressed_size) {
        const auto chunk_uncompressed_size = readUint32(f, Endian::LittleEndian);
        const auto chunk_compressed_size = readUint32(f, Endian::LittleEndian);

        const auto chunkBuffer = new uint8_t[chunk_compressed_size];
        fread(chunkBuffer, chunk_compressed_size, 1, f);
        decompress_chunk(buffer + decompressed_bytes, chunk_uncompressed_size, chunkBuffer, chunk_compressed_size);
        decompressed_bytes += chunk_uncompressed_size;
        delete[] chunkBuffer;
    }

    return buffer;
}

EXPORT __fastcall byte *LVL_LoadLevelImpl(const LPCSTR filename, const uint32_t magic, const int p3) {
    FILE *file = fopen(filename, "rb");
    if (file == nullptr) {
        return nullptr;
    }

    if (p3 != 0) {
        Game::FUN_004368e0::Call();
    }

    if (const uint32_t header_magic = readUint32(file, Endian::LittleEndian); header_magic != magic) {
        Logger::Log(LogLevel::Error, "invalid magic, expected {:#x} and found {:#x}", magic, header_magic);
    }
    fseek(file, 4, SEEK_CUR);

    const auto content = LVL_DecompressSection(file, Endian::BigEndian);
    const auto relocations = reinterpret_cast<uint32_t *>(LVL_DecompressSection(file, Endian::LittleEndian));

    fclose(file);

    if (const int result = LVL_DoRelocations(content, relocations); result == 0) {
        Heap_Free(content);
        Heap_Free(relocations);
        return nullptr;
    }

    Heap_Free(relocations);
    return content;
}
