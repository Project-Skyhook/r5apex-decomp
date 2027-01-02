// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <intrin.h>

using Byte = unsigned char;

struct EntitySlot
{
    Byte* entity;
    unsigned serial;
    char padding[36];
};

extern "C" EntitySlot g_EntityList_14241F1A8[];
extern "C" Byte* g_ServerState_14D4EC368;
extern "C" const char g_EmptyString_141324120[];
extern "C" short g_CopyTag_142371A50;

template<class T>
static __forceinline T& At(Byte* base, int offset)
{
    return *reinterpret_cast<T*>(base + offset);
}

template<class T>
static __forceinline T Method(Byte* self, unsigned slot)
{
    return (*reinterpret_cast<T**>(self))[slot];
}

static __forceinline Byte* ResolveEntity(unsigned handle)
{
    if (handle != ~0u)
    {
        const EntitySlot& slot = g_EntityList_14241F1A8[static_cast<unsigned short>(handle)];
        if (slot.serial == (handle >> 16))
            return slot.entity;
    }
    return nullptr;
}

static __forceinline void MarkDirty(Byte* self)
{
    const short index = At<short>(self, 88);
    if (index != -1)
        _InterlockedOr16(At<volatile short*>(g_ServerState_14D4EC368, 120) + 32 + index, 0x200);
}

template<class T>
static __forceinline void SetReplicated(Byte* self, int offset, T value)
{
    if (At<T>(self, offset) != value)
    {
        MarkDirty(self);
        At<T>(self, offset) = value;
    }
}

extern "C" void SetModel_140B62290(Byte*, const void*);
extern "C" void SetEntityName_140B61AB0(Byte*, const char*);
extern "C" void SetCamo_140CCB730(Byte*, int);
extern "C" const char* InternString_140FB3590(const char*);
extern "C" void UpdateTransform_140D00790(Byte*);
extern "C" void SetPosition_140D01340(Byte*, const Vector*);
extern "C" void SetAngles_140D018F0(Byte*, const Vector*);
extern "C" void CopyAnimState_140BD9860(Byte*, Byte*);
extern "C" float GetPlayerFraction_140BEE700(Byte*);

// @decomp va=0x140bd6660 symbol=CopyEntityAppearance_140BD6660 status=cleaned name=CopyEntityAppearance subsys=server_and_world
extern "C" DECOMP_NOINLINE void CopyEntityAppearance_140BD6660(
    void*, Byte* self, Byte* source, const char* overrideTag, const char* name,
    int appearanceOverride, int camoOverride)
{
    SetModel_140B62290(self, At<const void*>(source, 2792));
    if (ResolveEntity(At<unsigned>(self, 1568)) != source)
    {
        MarkDirty(self);
        At<unsigned>(self, 1568) = At<unsigned>(source, 8);
    }

    if (!*name)
    {
        name = At<const char*>(source, 104);
        if (!name)
            name = g_EmptyString_141324120;
    }
    SetEntityName_140B61AB0(self, name);
    const int appearance = appearanceOverride < 0 ? At<int>(source, 2860) : appearanceOverride;
    SetReplicated(self, 2860, appearance);
    SetReplicated(self, 2864, At<short>(source, 2864));
    SetCamo_140CCB730(self, camoOverride < 0 ? At<int>(source, 2872) : camoOverride);

    if (*overrideTag)
        SetReplicated(self, 4608, InternString_140FB3590(overrideTag));
    else
        SetReplicated(self, 4608, At<const char*>(source, 24048));

    if (static_cast<Byte>(At<unsigned>(source, 560) >> 11) & 1)
        UpdateTransform_140D00790(source);
    SetPosition_140D01340(self, &At<Vector>(source, 1104));
    if (static_cast<Byte>(At<unsigned>(source, 560) >> 11) & 1)
        UpdateTransform_140D00790(source);
    SetAngles_140D018F0(self, &At<Vector>(source, 1116));
    Method<void(*)(Byte*, unsigned)>(self, 123)(self, At<unsigned>(source, 1428));

    const Vector direction = At<Vector>(source, 26156);
    Vector& projected = At<Vector>(self, 4704);
    projected.x = direction.x;
    projected.y = direction.y;
    projected.z = direction.z;
    At<float>(self, 4692) = At<float>(source, 844) - At<float>(source, 832);
    CopyAnimState_140BD9860(self, source);
    if (GetPlayerFraction_140BEE700(source) > 0.9f)
    {
        const long long count = At<long long>(self, 4840);
        // Fresh player decoys start with an empty tag list. CopyAnimState
        // adds at most one tag before this append.
        auto& tags = At<short[40]>(self, 4760);
        long long found = -1;
        for (long long i = 0; i < count; ++i)
        {
            if (tags[i] == g_CopyTag_142371A50)
            {
                found = i;
                break;
            }
        }
        if (found >= 0) return;
        At<long long>(self, 4840) = count + 1;
        tags[count] = g_CopyTag_142371A50;
    }
}
