// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

extern "C" byte* g_WeaponGlobals_14D4EC368;
#include <intrin.h>

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

static FORCEINLINE void Changed(byte* self)
{
    short index = Field<short>(self, 0x58);
    if (index != -1)
        _InterlockedOr16(Field<short*>(g_WeaponGlobals_14D4EC368, 0x78) + 0x20 + index, 0x200);
}

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entries_14241F1A8[];
static FORCEINLINE byte* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[int((u16)handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

extern "C" void Prepare_140BF1500(byte*);
extern "C" byte* Header_140B38A40(byte*);
extern "C" int Transition_140B41910(byte*, int, int, int*);
extern "C" void Play_140B470B0(byte*, int, float, bool);
extern "C" void Refresh_140F93800(byte*);
extern "C" int FindBodygroup_140B4F470(byte*, const char*);
extern "C" void SetBodygroup_140B4F520(byte*, int, int);
extern "C" void Attach_140BF55E0(byte*, byte*);

// @decomp va=0x140f9c840 symbol=GloveSequence_140F9C840 status=cleaned name=GloveSequence subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void GloveSequence_140F9C840(byte* self, int sequence, int next)
{
    Prepare_140BF1500(self);
    byte* model = Resolve(Field<unsigned>(self, 0x633c));
    Field<void(**)(byte*, int, int)>(model, 0)[0xf8/8](model, 0, -1);
    int current = Field<int>(model, 0xfe0);
    int direction = 1;
    byte* hdr = Header_140B38A40(model);
    int play;
    if (!hdr)
        play = _mm_cvtsi128_si32(_mm_cvtsi32_si128(sequence));
    else
    {
        play = Transition_140B41910(hdr, current, sequence, &direction);
        if (direction != 1)
            {
            _ReadWriteBarrier();
            play = -1;
        }
    }
    if (play != sequence && play != -1)
    {
        Play_140B470B0(model, play, 0.f, true);
        Changed(self);
        Field<int>(self, 0x691c) = sequence;
    }
    else
    {
        Play_140B470B0(model, sequence, 0.f, true);
        Changed(self);
        Field<int>(self, 0x691c) = -1;
    }
    int cycle = (Field<int>(model, 0xda4) + 1) & 15;
    if (Field<int>(model, 0xda4) != cycle)
    {
        Changed(model);
        Field<int>(model, 0xda4) = cycle;
    }
    if (Field<byte>(model, 0xfc) != 1)
    {
        Changed(model);
        Field<byte>(model, 0xfc) = 1;
    }
    Refresh_140F93800(model);
    int standard = FindBodygroup_140B4F470(model, "glove_default");
    if (standard >= 0)
    {
        int animated = FindBodygroup_140B4F470(model, "glove_animated");
        if (animated >= 0)
        {
            SetBodygroup_140B4F520(model, standard, 0);
            SetBodygroup_140B4F520(model, animated, 1);
        }
    }
    Attach_140BF55E0(self, model);
    if (Field<float>(self, 0x687c) != 0.f)
    {
        Field<void(**)(byte*, byte*)>(self, 0x6870)[0](self + 0x6870, self + 0x687c);
        Field<float>(self, 0x687c) = 0.f;
    }
    Changed(self);
    Field<int>(self, 0x6914) = 5;
    _ReadWriteBarrier();
    Changed(self);
    Field<byte>(self, 0x6918) = 0;
    _ReadWriteBarrier();
    if (Field<int>(self, 0x691c) == -1)
    {
        Changed(self);
        Field<int>(self, 0x691c) = next;
        _ReadWriteBarrier();
        Changed(self);
        Field<int>(self, 0x6920) = -1;
    }
    else
    {
        Changed(self);
        Field<int>(self, 0x6920) = next;
    }
}



