// Refresh datacenter ping and packet loss rows.
#include "networksystem/datacenter_directory.h"
#include "tier0/pointer_bits.h"
#include "tier1/keyvalues_node.h"
#include "tier1/keyvalues_read.h"
#include <intrin.h>
#include <cstring>

namespace
{
using KeyValues = KeyValueTree::Key;

struct ClientMode
{
    struct VTable
    {
        void* pad0[0x360 / 8];
        const char* (*GetDatacenterName)(ClientMode*, int idx);
        void* pad1[(0x628 - 0x368) / 8];
        bool (*IsBusy)(ClientMode*);
    }* vtable;
};

struct CDatacenterListPanel
{
    struct VTable
    {
        void* (*GetVPanel)(CDatacenterListPanel*);
        void* reserved[238];
        void (*AddColumn)(CDatacenterListPanel*, int, const char*, const char*, int, int);
        void* unused[11];
        void (*SetSortFunc)(CDatacenterListPanel*, int column, int (*compare)(void*, KeyValues* const*, KeyValues* const*));
        void (*SetSortColumn)(CDatacenterListPanel*, int col);
        void (*SortList)(CDatacenterListPanel*);
        void* pad1[(0x808 - 0x7f0) / 8];
        void (*AddItem)(CDatacenterListPanel*, KeyValues* kv, uintptr_t userData, bool b1, bool b2);
        int (*GetItemCount)(CDatacenterListPanel*);
        KeyValues* (*GetItemData)(CDatacenterListPanel*, int idx);
        void* pad2[(0x870 - 0x820) / 8];
        void (*RemoveAll)(CDatacenterListPanel*);
        void* pad3[(0x910 - 0x878) / 8];
        void (*SelectItem)(CDatacenterListPanel*, int idx);
    }* vtable;
    byte pad_08[0x420];
    s64 m_nLastGeneration; // +0x428
};

extern "C" ClientMode* g_pClientMode_14D415040;
extern "C" int g_DatacenterGen_160692748;
extern "C" int g_SelectedDatacenter_16069273C;

extern "C" KeyValues* InitKeyValueString_140472DC0(KeyValues* mem, const char* name, const char* key, const char* val);
extern "C" void SetString_140474FD0(KeyValues* kv, const char* val);
extern "C" void DestroyKeyValues_140473210(KeyValues* kv);
extern "C" int ParseInt_1411ADD80(const char* str);
extern "C" int ParseWideInt_1411ADD54(const wchar_t* str);

template<bool Stage = true>
static FORCEINLINE int KV_GetInt(KeyValues* kv, const char* key, int defaultVal)
{
    KeyValues* dat = FindKey_1404744E0(kv, key, false);
    if (Stage ? PointerOps::ThroughCarry(dat) : dat)
    {
        switch (dat->type)
        {
        case 1:
            return ParseInt_1411ADD80(dat->string);
        case 3:
            return static_cast<int>(dat->number);
        case 5:
            return ParseWideInt_1411ADD54(dat->wideString);
        case 7:
            return 0;
        default:
            return dat->integer;
        }
    }
    return defaultVal;
}

static FORCEINLINE void KV_SetInt(KeyValues* kv, const char* key, int val)
{
    KeyValues* dat = FindKey_1404744E0(kv, key, true);
    if (dat)
    {
        dat->integer = val;
        dat->type = 2;
    }
}
}

// @decomp va=0x14092dc70 symbol=ComparePing_14092DC70 status=cleaned name=ComparePing subsys=client_entities
extern "C" DECOMP_NOINLINE int ComparePing_14092DC70(void*, KeyValues* const* left, KeyValues* const* right)
{
    const int firstPing = KV_GetInt<false>(*left, "ping", 0);
    const int secondPing = KV_GetInt<false>(*right, "ping", 0);
    if (firstPing < 0)
        return 1;
    if (secondPing < 0)
        return -1;
    if (firstPing != secondPing)
        return firstPing - secondPing;
    const char* firstName = GetString_140474AE0(*left, "displayName", "");
    const char* secondName = GetString_140474AE0(*right, "displayName", "");
    return strcmp(firstName, secondName);
}

namespace
{
struct VGui
{
    struct Methods
    {
        void* reserved[21];
        void (*AddTickSignal)(VGui*, void*, int);
    }* methods;
};
extern "C" VGui* g_VGui_14D40B3C0;
extern "C" void BaseApplySettings_1404B5A50(CDatacenterListPanel*, void*);
}

// @decomp va=0x14092de00 symbol=DatacenterApplySettings_14092DE00 status=cleaned name=CDatacenterListPanel::ApplySettings subsys=client_entities
extern "C" DECOMP_NOINLINE void DatacenterApplySettings_14092DE00(CDatacenterListPanel* panel, void* settings)
{
    BaseApplySettings_1404B5A50(panel, settings);
    panel->vtable->AddColumn(panel, 0, "displayName", "#GAMEUI_DATACENTERNAME", 220, 0);
    panel->vtable->AddColumn(panel, 1, "ping", "#GAMEUI_DATACENTERPING", 80, 0);
    panel->vtable->AddColumn(panel, 2, "loss", "#GAMEUI_DATACENTERLOSS", 180, 0);
    VGui* gui = g_VGui_14D40B3C0;
    VGui::Methods* methods = gui->methods;
    methods->AddTickSignal(gui, panel->vtable->GetVPanel(panel), 100);
    panel->vtable->SetSortFunc(panel, 1, ComparePing_14092DC70);
    panel->vtable->SetSortColumn(panel, 1);
}

// @decomp va=0x14092e070 symbol=CDatacenterListPanel_UpdateList_14092E070 status=cleaned name=CDatacenterListPanel::UpdateList subsys=client_entities
extern "C" DECOMP_NOINLINE void CDatacenterListPanel_UpdateList_14092E070(CDatacenterListPanel* self)
{
    if (g_pClientMode_14D415040->vtable->IsBusy(g_pClientMode_14D415040))
        return;

    s64 gen = g_DatacenterGen_160692748;
    int count = Datacenters::g_Centers_16068CCC0.count;
    bool changed = false;

    if (gen != self->m_nLastGeneration)
    {
        self->vtable->RemoveAll(self);
        self->m_nLastGeneration = gen;
    }

    if (!self->vtable->GetItemCount(self))
    {
        for (int i = 0; i < count; ++i)
        {
            changed = true;
            const char* displayName = PointerOps::ThroughCarry(Datacenters::g_Centers_16068CCC0.entries[i].displayName);
            const char* name = g_pClientMode_14D415040->vtable->GetDatacenterName(g_pClientMode_14D415040, i);
            int ping = Datacenters::g_Centers_16068CCC0.entries[i].averagePing;
            int loss = _mm_cvtss_si32(_mm_set_ss(Datacenters::Datacenter_GetLoss(i) * 100.0f));

            auto* system = KeyValueTree::GetSystem();
            void* mem = system->Alloc(sizeof(KeyValues));
            KeyValues* kv = mem ? InitKeyValueString_140472DC0(static_cast<KeyValues*>(mem), "datacenter", "displayName", displayName) : nullptr;
            KeyValues* nameKey = FindKey_1404744E0(kv, "name", true);
            if (nameKey)
                SetString_140474FD0(nameKey, name);
            KV_SetInt(kv, "ping", ping);
            KV_SetInt(kv, "loss", loss);

            self->vtable->AddItem(self, kv, 0, false, false);
            if (kv)
            {
                DestroyKeyValues_140473210(kv);
                system->Free(kv);
            }
        }
    }

    for (int i = 0; i < count; ++i)
    {
        KeyValues* kv = self->vtable->GetItemData(self, i);
        int ping = Datacenters::g_Centers_16068CCC0.entries[i].averagePing;
        if (KV_GetInt(kv, "ping", -1) != ping)
        {
            KV_SetInt(kv, "ping", ping);
            changed = true;
        }
        int loss = _mm_cvtss_si32(_mm_set_ss(Datacenters::Datacenter_GetLoss(i) * 100.0f));
        if (KV_GetInt(kv, "loss", -1) != loss)
        {
            KV_SetInt(kv, "loss", loss);
            changed = true;
        }
    }

    if (changed)
    {
        int sel = g_SelectedDatacenter_16069273C;
        if (sel > -1)
            self->vtable->SelectItem(self, sel);
        self->vtable->SetSortFunc(self, 1, &ComparePing_14092DC70);
        self->vtable->SetSortColumn(self, 1);
        self->vtable->SortList(self);
    }
}
