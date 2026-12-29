#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>

namespace
{
template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

struct ModelSystem
{
    virtual void Reserved() = 0;
    virtual void* GetModel(int) = 0;
};
extern "C" ModelSystem* g_ModelSystem_14D4EC360;
extern "C" void LoadModel_140B4F170(byte*);
struct Appearance
{
    unsigned count;
    int uiCount;
    int indices[4];
    char name[128];
    char bodygroups[4][128];
    char uiData[4][128];
};
struct Settings
{
    byte prefix[0x45a0];
    unsigned count;
    Appearance appearances[32];
    Appearance overrides[32 * 8];
};
extern "C" int FindGroup_140B4F470(byte*, const char*);
extern "C" void SetGroup_140B4F520(byte*, int, int);
extern "C" int Strcmp_1411C3A50(const char*, const char*);
extern "C" void Apply_140B69A10(byte*, byte*, const char*, int);
struct Methods
{
    void* reserved[0x250 / 8];
    byte* (*GetWeapon)(byte*);
};
}

// @decomp va=0x140b69a90 symbol=Update_140B69A90 status=matched name=UpdateOpticAppearance subsys=particles
extern "C" DECOMP_NOINLINE void Update_140B69A90(byte* view, byte* self, Settings* base, byte* data)
{
    const char* name = Field<const char*>(data, 0xed8);
    if (name && *name && Strcmp_1411C3A50(name, "__use_old__"))
    {
        byte* weapon = Field<Methods*>(self, 0)->GetWeapon(self);
        Settings* settings = Field<Settings*>(weapon, 0x15a8);
        Appearance* found = nullptr;
        int index = -1;
        for (unsigned i = 0; i < settings->count; ++i)
        {
            if (!strcmp(settings->appearances[i].name, Field<const char*>(weapon, 0x26b8)))
            {
                found = &settings->appearances[i];
                index = i;
                break;
            }
        }
        int overrideIndex = Field<int>(weapon, 0x15a0);
        const int slot = _mm_cvtsi128_si32(_mm_cvtsi32_si128(overrideIndex));
        if (slot >= 0 && overrideIndex != -1)
            found = &settings->overrides[size_t(index) * 8 + slot];
        if (found)
            for (unsigned i = 0; i < found->count; ++i)
                Apply_140B69A10(view, self, found->bodygroups[i], found->indices[i]);
        return;
    }
    for (int i = 0; i < 32; ++i)
    {
        unsigned offset = Field<unsigned short>(reinterpret_cast<byte*>(base), 0x6a6 + 2 * i);
        int value = Field<int>(data, 0x984 + 4 * i);
        const char* groupName = reinterpret_cast<const char*>(base) + 0x6f8 + offset;
        if (!*groupName || value < 0)
            continue;
        if (!Field<byte*>(self, 0xfd8) && g_ModelSystem_14D4EC360->GetModel(Field<short>(self, 0xde)))
            LoadModel_140B4F170(self);
        byte* model = Field<byte*>(self, 0xfd8);
        if (!model || !Field<void*>(model, 8))
            continue;
        int group = FindGroup_140B4F470(self, groupName);
        if (group < 0)
            continue;
        if (view)
            SetGroup_140B4F520(view, group, value);
        SetGroup_140B4F520(self, group, value);
    }
}
