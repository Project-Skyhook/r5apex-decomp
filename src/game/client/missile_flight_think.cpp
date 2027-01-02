// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/pointer_bits.h"

namespace
{
struct Vector { float x, y, z; };
struct Globals { byte reserved[0x10]; float time; };
extern "C" Globals* volatile g_Globals_14171F448;
extern "C" Vector g_Zero_167215060;
extern "C" void GetVelocity_140A055D0(byte*, Vector* , float);
extern "C" void VectorAngles_14042C5D0(const Vector& , Vector& );
extern "C" void SetAngles_14061ECA0(byte*, const Vector* );
extern "C" void SetVelocity_14061EF30(byte*, const Vector& );
extern "C" void Update_140620060(byte*);
extern "C" bool ShouldFinish_14084CE00(byte*);
extern "C" void Finish_140A04D40(byte*, void*);
extern "C" void SetNextThink_1407D7290(byte*, float, const char*);

template<class T>
static FORCEINLINE T& Field(byte* self, int offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

struct RenderEntry { u32 flags; byte reserved[12]; };
extern "C" RenderEntry g_RenderRecords_164352B64[];
extern "C" u16 g_DirtyRenderEntries_164476BE8[];
extern "C" volatile long g_DirtyRenderCount_16447ABE8;
extern "C" volatile long g_DirtyCount_142302A18;
extern "C" volatile short g_DirtyBits_142302A10;
extern "C" short g_DirtyMasks_1422FA7E0[];
extern "C" int g_DirtyHandles_1422EA3E0[];

static DECOMP_NOINLINE void SolidChanged_1407F12F0(byte* collision)
{
    byte* owner = Field<byte*>(collision, 8);
    if (!Field<int>(owner, 0x38) && !(Field<u32>(owner, 0x58) & 0x200))
        return;
    collision[0x37] = 1;
    if (!collision[0x38])
    {
        const int handle = Field<int>(owner, 8);
        if (handle != -1 && Field<short>(collision, 0x40) &&
            !_InterlockedExchange8(&Field<char>(collision, 0x36), 1))
        {
            const short mask = Field<short>(collision, 0x40);
            const u32 slot = _InterlockedExchangeAdd(&g_DirtyCount_142302A18, 1);
            g_DirtyMasks_1422FA7E0[slot] = mask;
            g_DirtyHandles_1422EA3E0[slot] = handle;
            Field<u16>(collision, 0x3a) = static_cast<u16>(slot);
            _InterlockedOr16(&g_DirtyBits_142302A10, Field<short>(collision, 0x40));
        }
    }
    owner = Field<byte*>(collision, 8);
    if (owner[0x741])
    {
        const u16 index = Field<u16>(owner, 0x742);
        auto& flags = g_RenderRecords_164352B64[index].flags;
        if (!(flags & 0x200000))
        {
            flags |= 0x200000;
            const long slot = _InterlockedExchangeAdd(&g_DirtyRenderCount_16447ABE8, 1);
            g_DirtyRenderEntries_164476BE8[slot] = index;
        }
    }
}
}

// @decomp va=0x140a05f10 symbol=MissileFlightThink_140A05F10 status=cleaned name=MissileFlightThink subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void MissileFlightThink_140A05F10(byte* self)
{
    Globals* globals = g_Globals_14171F448;
    volatile float& expire = Field<volatile float>(self, 0x2888);
    const float deadline = expire;
    float& last = Field<float>(self, 0x28ec);
    float delta = globals->time - last;
    last = globals->time;
    if (deadline != 0.f && globals->time > deadline)
    {
        byte* collision = self + 0x458;
        int& flags = Field<int>(collision, 0x28);
        const int changed = flags & ~4;
        if (changed != flags)
        {
            const int difference = changed ^ flags;
            flags = changed;
            if (difference & 0x80)
                SolidChanged_1407F12F0(collision);
        }
        expire = 0.f;
    }
    {
        Vector velocity, angles;
        GetVelocity_140A055D0(self, &velocity, delta);
        VectorAngles_14042C5D0(velocity, angles);
        SetAngles_14061ECA0(PointerOps::ThroughCarry(self), &angles);
        SetVelocity_14061EF30(self, velocity);
    }
    Update_140620060(self);

    const Vector& current = Field<Vector>(self, 0x140);
    if ((g_Zero_167215060.x == current.x && g_Zero_167215060.y == current.y &&
         g_Zero_167215060.z == current.z && !Field<void*>(self, 0x24c0) &&
         (!self[0x288c] || Field<float>(self, 0x28ac) > 0.f)) || ShouldFinish_14084CE00(self))
        return Finish_140A04D40(self, nullptr);
    SetNextThink_1407D7290(self, g_Globals_14171F448->time, nullptr);
}
