// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: InitVortexSphere implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct GlobalState
{
    byte pad[0x10];
    float time;
    byte unused[0x30];
    float interval;
    byte gap[0x30];
    short* flags;
};
}

extern "C" GlobalState* g_ThinkGlobals_14D4EC368;
template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

static FORCEINLINE void MarkChanged(byte* self)
{
    short index = Field<short>(self, 0x58);
    if (index != -1)
        _InterlockedOr16(g_ThinkGlobals_14D4EC368->flags + index + 32, 0x200);
}

struct Entity
{
    void* methods;
    u32 handle;
};

struct EntityEntry
{
    Entity* entity;
    u32 serial;
    byte pad[36];
};

extern "C" EntityEntry g_Entries_14241F1A8[];

static FORCEINLINE Entity* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntityEntry& entry = g_Entries_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

extern "C" void BaseInit_140CE3770(byte*, bool);
extern "C" void* g_VortexTable_1415A6B08[];
extern "C" byte* g_VortexHead_14D4EDC08;
extern "C" void VortexTouch_140FC1410(byte*, byte*);

template<class T>
static FORCEINLINE void ClearField(byte* self, int offset)
{
    if (Field<T>(self, offset) != T())
    {
        MarkChanged(self);
        Field<T>(self, offset) = T();
    }
}

static FORCEINLINE void ClearTarget(byte* self, int offset)
{
    if (Resolve(Field<u32>(self, offset)))
    {
        MarkChanged(self);
        Field<u32>(self, offset) = ~0u;
    }
}

// @decomp va=0x140fbf470 symbol=InitVortexSphere_140FBF470 status=cleaned name=InitVortexSphere subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE byte* InitVortexSphere_140FBF470(byte* self)
{
    BaseInit_140CE3770(self, false);
    Field<void**>(self, 0) = g_VortexTable_1415A6B08;
    Field<u64 volatile>(self, 0xb14) = 0;
    Field<int volatile>(self, 0xb1c) = 0;
    Field<u64 volatile>(self, 0xb28) = ~0ull;
    Field<u64 volatile>(self, 0xb34) = 0;
    Field<int volatile>(self, 0xb30) = 0;
    Field<decltype(&VortexTouch_140FC1410) volatile>(self, 0x490) = VortexTouch_140FC1410;

    byte* head = g_VortexHead_14D4EDC08;
    Field<byte* volatile>(self, 0xb48) = nullptr;
    Field<byte* volatile>(self, 0xb50) = head;
    if (head)
        Field<byte*>(head, 0xb48) = self;
    g_VortexHead_14D4EDC08 = self;

    ClearField<int>(self, 0xb20);
    ClearField<int>(self, 0xb24);
    ClearTarget(self, 0xb28);
    ClearTarget(self, 0xb2c);
    ClearField<void*>(self, 0xb40);
    ClearField<float>(self, 0xb14);
    ClearField<float>(self, 0xb18);
    Field<float>(self, 0xb5c) = -1.f;
    Field<float>(self, 0xb60) = -1.f;
    return self;
}
