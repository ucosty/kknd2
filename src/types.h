//
// Created by matthew on 20/02/2026.
//

#ifndef KKND2_LOGIC_BITMAP_H
#define KKND2_LOGIC_BITMAP_H

#include <cstdint>

// -------------------------- KKND Import System -----------------------------

#ifndef __WIN32__
#define EXPORT

#define __cdecl
#define __fastcall
#define __stdcall

#define IMPORT_GAME_VAR(namespace_path, name, address, type) \
namespace_path { \
type name; \
}

#define FALSE false
#define TRUE true

#endif

#ifdef __WIN32__

#define EXPORT extern "C" __declspec(dllexport)

namespace Game {
    template<uintptr_t Addr, typename T>
    struct Function;

    // Specialization for __fastcall
    template<uintptr_t Addr, typename Ret, typename... Args>
    struct Function<Addr, Ret(__attribute__((fastcall)) *)(Args...)> {
        using Type = Ret(__attribute__((fastcall)) *)(Args...);
        static inline Type Call = reinterpret_cast<Type>(Addr);
    };

    // Specialization for __stdcall
    template<uintptr_t Addr, typename Ret, typename... Args>
    struct Function<Addr, Ret(__attribute__((stdcall)) *)(Args...)> {
        using Type = Ret(__attribute__((stdcall)) *)(Args...);
        static inline Type Call = reinterpret_cast<__attribute__((stdcall)) Type>(Addr);
    };

    template<uintptr_t Addr, typename T>
    struct Variable {
        static T &Get() {
            return *reinterpret_cast<T *>(Addr);
        }

        static T *Ptr() {
            return reinterpret_cast<T *>(Addr);
        }
    };
}

#define IMPORT_KKND(namespace_path, name, address, signature) \
namespace_path { using name = Game::Function<address, signature>; }

#define CALL_KKND(name, ...) Game::name::call(__VA_ARGS__)

#define IMPORT_GAME_VAR(namespace_path, name, address, type) \
namespace_path { \
using type_alias_##name = type; \
inline type_alias_##name& name = Game::Variable<address, type_alias_##name>::Get(); \
}

#endif


// ------------------------------ Ghidra Types  ------------------------------

typedef uint8_t byte;
typedef uint32_t undefined4;
typedef uint16_t undefined2;
typedef uint64_t undefined8;
typedef uint16_t ushort;
typedef int BOOL;
typedef const char * LPCSTR;

// ------------------------------- Game Types --------------------------------

struct GameOption {
    void *ptr1;
    void *ptr2;
    void *ptr3;
    int a;
    int b;
    int c;
    int d;
    int e;
    int f;
};

enum class GameConfig {
    GameSpeed = 0,
    MusicVolume = 1,
    SoundVolume = 2,
    ScrollSpeed = 3,
    FScrollSpeed = 4,
    MinimapWidth = 5,
    MinimapHeight = 6,
    MaxUnits = 7,
    MaxBullets = 8,
    MaxExplosions = 9,
    MaxFluff = 10,
    MaxShadows = 11,
    MaxSync = 12,
    MaxDefenders = 13,
    MaxCows = 14,
    MaxShrapnel = 15,
    MaxCraters = 16,
    HintCount = 17,
    Protocol = 18,
    Username = 19,
    TcpIpName = 20,
    PhoneName = 21,
    Comport = 22,
    BaudRate = 23,
    ModemName = 24,
    FogOfWar = 25,
    UpgradeCost = 26,
    UpgradeTime = 27,
    AiFactor1 = 28,
    AiFactor2 = 29,
    ScreenMode = 30,
    SmartSelect = 31,
};

struct Bitmap {
    Bitmap *next;
    Bitmap *prev;
    void *draw_job;
    void *draw_job_scrl;
    int z_index;
};
#ifdef __WIN32__
static_assert(sizeof(Bitmap) == 0x14);
#endif

struct DataCplcScriptableRef {
    int script_id;
    int x;
    int y;
    int z_index;
    DataCplcScriptableRef *next1;
    DataCplcScriptableRef *prev1;
    DataCplcScriptableRef *next2;
    DataCplcScriptableRef *prev2;
};

struct DataCplcItem {
    int size;
    DataCplcScriptableRef *head1;
    DataCplcScriptableRef *tail1;
    DataCplcScriptableRef *head2;
    DataCplcScriptableRef *tail2;
};

struct DataCplc {
    DataCplcItem *items;
};

struct DataMapdItem {
    int a;
    int b;
};

struct DataMapd {
    int a;
    DataMapdItem *items;
};

#endif //KKND2_LOGIC_BITMAP_H
