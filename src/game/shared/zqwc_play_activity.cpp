// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Resolves a weapon activity to a sequence (with fallback) and starts playback for the specified duration.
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

static FORCEINLINE void SetTime(byte* self, size_t offset, float time)
{
    if (Field<float>(self, offset) != time)
    {
        Changed(self);
        Field<float>(self, offset) = time;
    }
}
struct ModelSystem
{
    virtual void Reserved() = 0;
    virtual void* GetModel(int) = 0;
};
extern "C" ModelSystem* g_ModelSystem_14D4EC360;
extern "C" void LoadModel_140B4F170(byte*);
extern "C" float SequenceDuration_140CC5940(byte*, byte*, int);

template<class T>
static FORCEINLINE void SetValue(byte* self, int offset, T value)
{
    if (Field<T>(self, offset) != value)
    {
        Changed(self);
        Field<T>(self, offset) = value;
    }
}
extern "C" int FindSequence_140CC53A0(byte*, int);
extern "C" void SetSequence_140B488B0(byte*, int);
extern "C" void Invalidate_140B5DFD0(byte*, int);
extern "C" void StopSequence_140CCCCA0(byte*);
extern "C" void Refresh_140B4E700(byte*);

// @decomp va=0x140ffcd40 symbol=PlayActivity_140FFCD40 status=cleaned name=PlayActivity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void PlayActivity_140FFCD40(byte* self, int activity, float time)
{
    int index = Field<int>(self, 0x1324);
    if ((index < 0 || !Field<byte*>(self, 0x15a8)[0x578a4 + size_t(index) * 256]) && !Field<short>(self, 0x2776))
        return;
    int sequence = FindSequence_140CC53A0(self, activity);
    if (sequence == -1)
    {
        activity = 0x1d4;
        sequence = FindSequence_140CC53A0(self, activity);
        if (sequence == -1)
            return;
    }
    if (sequence >= 0)
        SetSequence_140B488B0(self, sequence);
    SetValue(self, 0x121c, activity);
    if (Field<float>(self, 0xfe4) != 0.f)
    {
        Field<float>(self, 0xfe4) = 0.f;
        Invalidate_140B5DFD0(self, 8);
        StopSequence_140CCCCA0(self);
    }
    if (time > 0.f)
    {
        if (!Field<byte*>(self, 0xfd8) && g_ModelSystem_14D4EC360->GetModel(Field<short>(self, 0xde)))
            LoadModel_140B4F170(self);
        byte* model = Field<byte*>(self, 0xfd8);
        if (!model || !Field<void*>(model, 8))
            model = nullptr;
        SetTime(self, 0xff4, SequenceDuration_140CC5940(self, model, sequence) / time);
        StopSequence_140CCCCA0(self);
        SetTime(self, 0xff4, _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(Field<float>(self, 0xff4)), _mm_set_ss(12.f))));
    }
    else
        SetTime(self, 0xff4, 1.f);
    StopSequence_140CCCCA0(self);
    Refresh_140B4E700(self);
}
