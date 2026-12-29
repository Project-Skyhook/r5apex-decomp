// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientGloveSequence
{
struct Weapon
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
    byte pad[0x1708];
    void* callbacks[34];
};

struct Entry
{
    Weapon* entity;
    unsigned serial;
    byte pad[20];
};
extern "C" Entry g_ClientEntries_141F33F58[];

struct Vector { float x, y, z; };
FORCEINLINE Weapon* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[int((u16)handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

extern "C" void Prepare_140866E00(Weapon*);
extern "C" void Reset_14061AE90(Weapon*, int, int, int);
extern "C" int Transition_1405F9D40(Weapon*, int, int);
// NotifyFlag ignores its first argument. Forward the XMM0 register in that unused ABI slot.
extern "C" float Play_1407C3650(Weapon*, int, float, bool);
extern "C" void NotifyFlag_1405C8440(float, u16, bool);
extern "C" void Refresh_1409CAA00(Weapon*);
extern "C" void LoadModel_1407CA870(Weapon*);
extern "C" void Warn_1408DDB70(const char*, ...);
extern "C" int FindBodygroup_140B41B10(void*, const char*);
extern "C" void SetBodygroup_1407CAC60(Weapon*, int, int);

// @decomp va=0x1409d5290 symbol=GloveSequence_1409D5290 status=cleaned name=GloveSequence subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void GloveSequence_1409D5290(Weapon* self, int sequence, int next)
{
    Prepare_140866E00(self);
    Weapon* model = Resolve(self->Field<unsigned>(0x313c));
    Reset_14061AE90(model, 0, 0, 0);
    int play = Transition_1405F9D40(model, model->Field<int>(0xf2c), sequence);
    int pending;
    if (play == sequence || play == -1)
    {
        pending = -1;
        play = sequence;
    }
    else
        pending = sequence;
    float unused = Play_1407C3650(model, play, 0.f, true);
    self->Field<int>(0x2a54) = pending;
    model->Field<int>(0xf30) = (model->Field<int>(0xf30) + 1) & 15;
    model->Field<bool>(0x440) = true;
    if (model->Field<bool>(0x741))
        NotifyFlag_1405C8440(unused, model->Field<u16>(0x742), true);
    Refresh_1409CAA00(model);
    using GetModel = void* (*)(byte*);
    if (!model->Field<void*>(0x10e0) && model->Field<GetModel*>(0x10)[11](&model->Field<byte>(0x10)))
        LoadModel_1407CA870(model);
    void* header = model->Field<void*>(0x10e0);
    if (!header)
        Warn_1408DDB70("FindBodygroupByName %s on entity with no model\n", "glove_default");
    else
    {
        int standard = FindBodygroup_140B41B10(header, "glove_default");
        if (standard >= 0)
        {
            int animated = FindBodygroup_140B41B10(header, "glove_animated");
            if (animated >= 0)
            {
                SetBodygroup_1407CAC60(model, standard, 0);
                SetBodygroup_1407CAC60(model, animated, 1);
            }
        }
    }
    self->Field<unsigned>(0x2860) = model->Field<unsigned>(8);
    _ReadWriteBarrier();
    self->Field<float>(0x2868) = 0.3f;
    self->Field<bool>(0x286c) = false;
    self->Field<float>(0x2864) = 0.f;
    self->Field<int>(0x2a4c) = 5;
    self->Field<bool>(0x2a50) = false;
    if (self->Field<int>(0x2a54) == -1)
    {
        self->Field<int>(0x2a54) = next;
        self->Field<int>(0x2a58) = -1;
    }
    else
        self->Field<int>(0x2a58) = next;
}
}
