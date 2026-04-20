//
// Created by matthew on 21/02/2026.
//

#ifdef __WIN32__
#include <windows.h>
#endif

#include <cstdlib>


#include "logger.h"
#include "types.h"
#include "heap.h"

IMPORT_GAME_VAR(namespace, g_lock_counter, 0x4dff4c, int)
IMPORT_GAME_VAR(namespace, DAT_005514c8, 0x4dff4c, int)
IMPORT_GAME_VAR(namespace, DAT_005514bc, 0x4dff4c, int)

EXPORT __cdecl void *Heap_Malloc(const size_t size) {
    return malloc(size);
}

EXPORT __cdecl BOOL Heap_Free(void *ptr) {
    if (ptr == nullptr) return FALSE;
    free(ptr);
    return TRUE;
}

EXPORT __fastcall void *Mem_Allocate(size_t size) {
    Logger::Log(LogLevel::Info, "Mem_Allocate() called, size = %d", size);
    if (DAT_005514c8 != DAT_005514bc && (g_lock_counter++, g_lock_counter == 1)) {
        Logger::Log(LogLevel::Error, "Mem_Allocate(): reached that condition??");
    }
    if (const auto ptr = Heap_Malloc(size); ptr != nullptr) {
        if (DAT_005514c8 != DAT_005514bc) {
            g_lock_counter--;
        }
        return ptr;
    }

    Logger::Log(LogLevel::Error, "INFO: Allocate() failed");
    return nullptr;
}

EXPORT __fastcall void Mem_Deallocate(void *ptr) {
    Logger::Log(LogLevel::Info, "Mem_Deallocate() called, ptr = %p", ptr);
    if (DAT_005514c8 != DAT_005514bc && (g_lock_counter++, g_lock_counter == 1)) {
        Logger::Log(LogLevel::Error, "Mem_Deallocate(): reached that condition??");
    }
    Heap_Free(ptr);
    if (DAT_005514c8 != DAT_005514bc) {
        g_lock_counter--;
    }
}
