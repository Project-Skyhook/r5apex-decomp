#include "tier0/pointer_bits.h"
// Datacenter list panel: populates and refreshes datacenter ping and packet loss rows.
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

namespace
{
struct KeyValuesAlloc
{
    struct VTable
    {
        void* pad0;
        void* (*Alloc)(KeyValuesAlloc*, size_t sz);
        void (*Free)(KeyValuesAlloc*, void* mem);
    }* vtable;
};

struct KeyValues
{
    byte pad_00[8];
    const char* m_sValue;   // +0x08
    const wchar_t* m_wsValue; // +0x10
    union
    {
        int m_iValue;
        float m_flValue;
    };                      // +0x18
    byte pad_1c[0xc];
    char m_iDataType;       // +0x28
};

struct DatacenterEntry
{
    char m_szDisplayName[64];
    char name[64];
    byte reserved80[0x24];
    int m_nPing;                // +0xa4
    byte pad_a8[0xc];
};

static_assert(sizeof(DatacenterEntry) == 0xb4, "Datacenter stride");

struct DatacenterPool
{
    int m_nCount;
    DatacenterEntry m_Entries[128]; // +0x04
};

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
extern "C" KeyValuesAlloc g_KeyValuesAlloc_141F105C0;
extern "C" int g_DatacenterGen_160692748;
extern "C" int g_SelectedDatacenter_16069273C;
extern "C" DatacenterPool g_DatacenterPool_16068CCC0;

extern "C" float Datacenter_GetLoss(int idx);
extern "C" KeyValues* InitKeyValueString_140472DC0(KeyValues* mem, const char* name, const char* key, const char* val);
extern "C" KeyValues* FindKey_1404744E0(KeyValues* kv, const char* name, bool create);
extern "C" void SetString_140474FD0(KeyValues* kv, const char* val);
extern "C" void DestroyKeyValues_140473210(KeyValues* kv);
extern "C" int ParseInt_1411ADD80(const char* str);
extern "C" int ParseWideInt_1411ADD54(const wchar_t* str);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);

template<bool Stage = true>
static FORCEINLINE int KV_GetInt(KeyValues* kv, const char* key, int defaultVal)
{
    KeyValues* dat = FindKey_1404744E0(kv, key, false);
    if (Stage ? PointerOps::ThroughCarry(dat) : dat)
    {
        switch (dat->m_iDataType)
        {
        case 1:
            return ParseInt_1411ADD80(dat->m_sValue);
        case 3:
            return static_cast<int>(dat->m_flValue);
        case 5:
            return ParseWideInt_1411ADD54(dat->m_wsValue);
        case 7:
            return 0;
        default:
            return dat->m_iValue;
        }
    }
    return defaultVal;
}

static FORCEINLINE void KV_SetInt(KeyValues* kv, const char* key, int val)
{
    KeyValues* dat = FindKey_1404744E0(kv, key, true);
    if (dat)
    {
        dat->m_iValue = val;
        dat->m_iDataType = 2;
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
    int count = g_DatacenterPool_16068CCC0.m_nCount;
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
            const char* displayName = PointerOps::ThroughCarry(g_DatacenterPool_16068CCC0.m_Entries[i].m_szDisplayName);
            const char* name = g_pClientMode_14D415040->vtable->GetDatacenterName(g_pClientMode_14D415040, i);
            int ping = g_DatacenterPool_16068CCC0.m_Entries[i].m_nPing;
            int loss = _mm_cvtss_si32(_mm_set_ss(Datacenter_GetLoss(i) * 100.0f));

            void* mem = g_KeyValuesAlloc_141F105C0.vtable->Alloc(&g_KeyValuesAlloc_141F105C0, 0x50);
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
                g_KeyValuesAlloc_141F105C0.vtable->Free(&g_KeyValuesAlloc_141F105C0, kv);
            }
        }
    }

    for (int i = 0; i < count; ++i)
    {
        KeyValues* kv = self->vtable->GetItemData(self, i);
        int ping = g_DatacenterPool_16068CCC0.m_Entries[i].m_nPing;
        if (KV_GetInt(kv, "ping", -1) != ping)
        {
            KV_SetInt(kv, "ping", ping);
            changed = true;
        }
        int loss = _mm_cvtss_si32(_mm_set_ss(Datacenter_GetLoss(i) * 100.0f));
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
