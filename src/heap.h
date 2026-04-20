//
// Created by matthew on 21/02/2026.
//

#ifndef KKND2_LOGIC_HEAP_H
#define KKND2_LOGIC_HEAP_H

#include "types.h"

EXPORT __cdecl void *Heap_Malloc(const size_t size);
EXPORT __cdecl int Heap_Free(void *ptr);

#endif //KKND2_LOGIC_HEAP_H