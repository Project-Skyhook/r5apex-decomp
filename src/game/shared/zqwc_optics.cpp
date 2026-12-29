// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Validates an optic appearance override name/index and updates the weapon bodygroup.
#include "tier0/platform.h"

extern "C" byte* g_WeaponGlobals_14D4EC368;
#include <string.h>

namespace WeaponOptics
{


template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}



struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entries_14241F1A8[];

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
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
extern "C" const char* WeaponName_140B61E30(byte*);
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" int Slot_140B545F0(byte*, byte*);
extern "C" int FindGroup_140B4F470(byte*, const char*);
extern "C" void SetGroup_140B4F520(byte*, int, int);
extern "C" void Refresh_141001EF0(byte*);
extern "C" void Update_140B69A90(byte*, byte*, Settings*, byte*);

// @decomp va=0x141001ff0 symbol=SetOpticAppearanceOverride_141001FF0 status=cleaned name=SetOpticAppearanceOverride subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetOpticAppearanceOverride_141001FF0(byte* self, const char* name, int index)
{
    if (!name || !name[0])
    {
        Warning_1408DDB70("Setting optic appearance override for weapon \"%s\". Optic appearance name is not valid.", WeaponName_140B61E30(self));
        return;
    }
    if (unsigned(index) + 1 > 32)
    {
        Warning_1408DDB70("Setting optic appearance override for weapon \"%s\", for optic appearance \"%s\". Override index [%d] is out of range [%d to %d]. %d is used to clear the override.", WeaponName_140B61E30(self), name, index, 0, 32, -1);
        return;
    }
    Settings* settings = Field<Settings*>(self, 0x15a8);
    int found = -1;
    for (unsigned i = 0; i < settings->count; ++i)
    {
        if (!strcmp(name, settings->appearances[i].name))
        {
            found = i;
            break;
        }
    }
    if (found < 0)
    {
        Warning_1408DDB70("Setting optic appearance override for weapon \"%s\", for optic appearance \"%s\". Optic appearance with the given name Not found in the weapon file", WeaponName_140B61E30(self), name, index);
        return;
    }
    Appearance* previous;
    if (index == -1)
        previous = &settings->overrides[size_t(found) * 8 + Field<int>(self, 0x15a0)];
    else
    {
        Appearance* replacement = &settings->overrides[size_t(found) * 8 + index];
        if (strcmp(name, replacement->name))
        {
            Warning_1408DDB70("Setting optic appearance override for weapon \"%s\", for optic appearance \"%s\". The override at that index( name: \"%s\" ) does not have the same name as the override you are trying to set. Make sure the override for that index has been set up for the weapon type.", WeaponName_140B61E30(self), name, replacement->name);
            return;
        }
        previous = &settings->appearances[found];
    }
    reinterpret_cast<int*>(self + 0x15f4)[found] = index;
    byte* owner = Resolve(Field<unsigned>(self, 0x11f0));
    int slot = Slot_140B545F0(owner + 0x1688, self);
    byte* view = unsigned(slot) < 3 ? Resolve(reinterpret_cast<unsigned*>(owner + 0x6390)[slot]) : nullptr;
    for (unsigned i = 0; i < previous->count; ++i)
    {
        if (!previous->bodygroups[i][0])
            continue;
        if (!Field<byte*>(self, 0xfd8) && g_ModelSystem_14D4EC360->GetModel(Field<short>(self, 0xde)))
            LoadModel_140B4F170(self);
        byte* model = Field<byte*>(self, 0xfd8);
        if (!model || !Field<void*>(model, 8))
            continue;
        int group = FindGroup_140B4F470(self, previous->bodygroups[i]);
        if (group < 0)
            continue;
        if (view)
            SetGroup_140B4F520(view, group, 0);
        SetGroup_140B4F520(self, group, 0);
    }
    Refresh_141001EF0(self);
    Update_140B69A90(view, self, settings, self + 0x17e0);
}
}


