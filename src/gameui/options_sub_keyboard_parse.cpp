// GameUI: COptionsSubKeyboard::ParseActionDescriptions.

#include "tier0/platform.h"
#include "tier1/stricmp.h"
#include <string.h>

namespace OptionsSubKeyboardParse
{
struct IMemAlloc
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(IMemAlloc*, void*);
    }* methods;
};

extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

struct CUtlBuffer
{
    u8* m_pMemory;                                          // +0x00
    ptrdiff_t m_nAllocCount;                                // +0x08
    ptrdiff_t m_nGrowSize;                                  // +0x10
    ptrdiff_t m_Get;                                        // +0x18
    ptrdiff_t m_Put;                                        // +0x20
    u8 m_Error;                                             // +0x28
    u8 m_Flags;                                             // +0x29
    int m_nTab;                                             // +0x2c
    ptrdiff_t m_nMaxPut;                                    // +0x30
    ptrdiff_t m_nOffset;                                    // +0x38
    bool (*m_GetOverflowFunc)(CUtlBuffer*, ptrdiff_t);      // +0x40
    bool (*m_PutOverflowFunc)(CUtlBuffer*, ptrdiff_t);      // +0x48
    unsigned m_nFlagsBits : 2;                              // +0x50

    FORCEINLINE CUtlBuffer(bool (*getOv)(CUtlBuffer*, ptrdiff_t), bool (*putOv)(CUtlBuffer*, ptrdiff_t))
    {
        m_pMemory = nullptr;
        m_nAllocCount = 0;
        m_nGrowSize = 0;
        m_Error = 0;
        m_Flags = 1;
        m_Get = 0;
        m_Put = 0;
        m_nTab = 0;
        m_nOffset = 0;
        m_nMaxPut = 0;
        m_GetOverflowFunc = getOv;
        m_PutOverflowFunc = putOv;
        m_nFlagsBits = 0;
    }

    FORCEINLINE ~CUtlBuffer()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                if (!g_pMemAlloc_14D40B538)
                    g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
                g_pMemAlloc_14D40B538->methods->Free(g_pMemAlloc_14D40B538, m_pMemory);
            }
        }
    }
};

struct KeyValues
{
    unsigned symbol : 24;
    unsigned low : 8;
    char* text;
    wchar_t* wide;
    union { s64 value; int number; };
    size_t reserved;
    union
    {
        unsigned flags;
        struct
        {
            u8 type, options;
            u16 high;
        };
    };
    KeyValues* peer;
    KeyValues* child;
    KeyValues* chain;
    size_t extra;
};
static_assert(sizeof(KeyValues) == 80, "KeyValues layout");

struct IKeyValuesSystem
{
    struct Methods
    {
        void* reserved;
        KeyValues* (*Alloc)(IKeyValuesSystem*, size_t);
        void (*Free)(IKeyValuesSystem*, KeyValues*);
        void* slots[7];
        int (*GetSymbol)(IKeyValuesSystem*, int*, const char*, bool);
    }* methods;
};

struct BaseFileSystem
{
    struct Methods
    {
        void* slots[14];
        bool (*ReadFile)(BaseFileSystem*, const char*, const char*, CUtlBuffer*, ptrdiff_t, ptrdiff_t, void*); // +0x70
    }* methods;
};

struct FileSystem
{
    void* vtbl;
    BaseFileSystem base;
};

struct IEngineClient
{
    struct Methods
    {
        void* slots[14];
        const char* (*ParseFile)(IEngineClient*, const char*, char*, int); // +0x70
    }* methods;
};

#define VPAD(n) virtual void _pad_##n() {}
#define VPAD8(n) VPAD(n##_0) VPAD(n##_1) VPAD(n##_2) VPAD(n##_3) VPAD(n##_4) VPAD(n##_5) VPAD(n##_6) VPAD(n##_7)

struct ISchemeManager
{
    VPAD8(a)
    VPAD(b0) VPAD(b1) VPAD(b2) VPAD(b3) VPAD(b4) VPAD(b5) VPAD(b6)
    virtual int GetProportionalScaledValueEx(int scheme, int normalizedValue) = 0; // slot 15 = +0x78
};

struct RowPanel
{
    u8 pad00[0x38b];
    u8 m_bFlag38b;      // +0x38b
    u8 pad38c[4];
    u8 m_nMask390;      // +0x390
};

struct ListItemEntry
{
    RowPanel* panel;    // +0x00
    s64 unused;         // +0x08
};

struct KeyBindList
{
    struct Methods
    {
        u8 pad00[0x780];
        void (*AddSection)(KeyBindList*, int, const char*, void*); // +0x780
        u8 pad788[0x28];
        void (*AddColumnToSection)(KeyBindList*, int, const char*, const char*, int, int, int); // +0x7b0
        void* pad7b8;
        int (*AddItem)(KeyBindList*, int, KeyValues*); // +0x7c0
    }* methods;
    u8 pad08[0x2b0];
    ListItemEntry* m_Items; // +0x2b8
};

struct COptionsSubKeyboard
{
    struct Methods
    {
        u8 pad00[0xd0];
        int (*GetScheme)(COptionsSubKeyboard*);        // +0xd0
        bool (*IsProportional)(COptionsSubKeyboard*);  // +0xd8
    }* methods;
    u8 pad08[0x3e8];
    KeyBindList* m_pKeyBindList; // +0x3f0
};

extern "C"
{
extern FileSystem* g_pFullFileSystem_14D40B390;
extern IEngineClient* g_pEngineClient_14D415040;
extern ISchemeManager* g_pSchemeManager_14D40B3A8;
extern IKeyValuesSystem g_KeyValuesSystem_141F105C0;
extern const char* g_KeyColNames_14131AB00[];

extern bool CUtlBuffer_GetOverflow_1401F9930(CUtlBuffer*, ptrdiff_t);
extern bool CUtlBuffer_PutOverflow_14047F000(CUtlBuffer*, ptrdiff_t);
extern char* V_strncpy_1411BD6D0(char*, const char*, size_t);
extern KeyValues* KeyValues_FindKey_1404744E0(KeyValues*, const char*, bool);
extern void KeyValues_SetString_140474FD0(KeyValues*, const char*);
extern void KeyValues_Destroy_140473210(KeyValues*);
}

static FORCEINLINE KeyValues* NewKeyValues(const char* name)
{
    KeyValues* kv = g_KeyValuesSystem_141F105C0.methods->Alloc(&g_KeyValuesSystem_141F105C0, sizeof(KeyValues));
    if (kv)
    {
        kv->symbol = 0;
        reinterpret_cast<u8*>(kv)[3] = 0;
        kv->type = 0;
        kv->options = 0;
        kv->high = 0;
        kv->child = nullptr;
        kv->peer = nullptr;
        kv->chain = nullptr;
        kv->text = nullptr;
        kv->wide = nullptr;
        kv->value = 0;
        int sym = -1;
        int code = g_KeyValuesSystem_141F105C0.methods->GetSymbol(&g_KeyValuesSystem_141F105C0, &sym, name, true);
        kv->symbol = sym;
        reinterpret_cast<u8*>(kv)[3] = u8(code);
        kv->high = u16(code >> 8);
    }
    else
    {
        kv = nullptr;
    }
    return kv;
}

static FORCEINLINE void DeleteKeyValues(KeyValues* kv)
{
    if (kv)
    {
        KeyValues_Destroy_140473210(kv);
        g_KeyValuesSystem_141F105C0.methods->Free(&g_KeyValuesSystem_141F105C0, kv);
    }
}

static FORCEINLINE void SetKVString(KeyValues* kv, const char* keyName, const char* val)
{
    KeyValues* sub = KeyValues_FindKey_1404744E0(kv, keyName, true);
    if (sub)
        KeyValues_SetString_140474FD0(sub, val);
}
} // namespace OptionsSubKeyboardParse

using namespace OptionsSubKeyboardParse;

// @decomp va=0x1409a02c0 symbol=OptionsSubKeyboard_ParseActionDescriptions_1409A02C0 status=cleaned name=COptionsSubKeyboard::ParseActionDescriptions subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void OptionsSubKeyboard_ParseActionDescriptions_1409A02C0(COptionsSubKeyboard* self)
{
    char szDescription[256];
    char szBinding[256];
    char szToken[512];

    CUtlBuffer buf(&CUtlBuffer_GetOverflow_1401F9930, &CUtlBuffer_PutOverflow_14047F000);
    if (!g_pFullFileSystem_14D40B390->base.methods->ReadFile(&g_pFullFileSystem_14D40B390->base, "scripts/kb_act.lst", nullptr, &buf, 0, 0, nullptr))
        return;

    int section = 0;
    const char* pfile = g_pEngineClient_14D415040->methods->ParseFile(g_pEngineClient_14D415040, reinterpret_cast<const char*>(buf.m_pMemory), szToken, sizeof(szToken));
    while (strlen(szToken) > 0)
    {
        V_strncpy_1411BD6D0(szBinding, szToken, sizeof(szBinding));
        szBinding[sizeof(szBinding) - 1] = '\0';

        pfile = g_pEngineClient_14D415040->methods->ParseFile(g_pEngineClient_14D415040, pfile, szToken, sizeof(szToken));
        if (strlen(szToken) == 0)
            break;

        V_strncpy_1411BD6D0(szDescription, szToken, sizeof(szDescription));
        szDescription[sizeof(szDescription) - 1] = '\0';

        if (szDescription[0] != '=')
        {
            if (V_stricmp_Unrolled(szBinding, "blank") == 0)
            {
                int actionWidth = 286;
                int keyWidth = 128;
                if (self->methods->IsProportional(self))
                {
                    ISchemeManager* pScheme1 = g_pSchemeManager_14D40B3A8;
                    actionWidth = pScheme1->GetProportionalScaledValueEx(self->methods->GetScheme(self), actionWidth);
                    ISchemeManager* pScheme2 = g_pSchemeManager_14D40B3A8;
                    keyWidth = pScheme2->GetProportionalScaledValueEx(self->methods->GetScheme(self), 128);
                }

                ++section;
                self->m_pKeyBindList->methods->AddSection(self->m_pKeyBindList, section, szDescription, nullptr);
                self->m_pKeyBindList->methods->AddColumnToSection(self->m_pKeyBindList, section, "Action", szDescription, 0x44, actionWidth, 0);
                self->m_pKeyBindList->methods->AddColumnToSection(self->m_pKeyBindList, section, g_KeyColNames_14131AB00[0], "#GameUI_Key1", 0x2c, keyWidth, 0);
                self->m_pKeyBindList->methods->AddColumnToSection(self->m_pKeyBindList, section, g_KeyColNames_14131AB00[1], "#GameUI_Key2", 0x2c, keyWidth, 0);
            }
            else
            {
                KeyValues* item = NewKeyValues("Item");
                SetKVString(item, "Action", szDescription);
                SetKVString(item, "Binding", szBinding);
                const char** pCol = g_KeyColNames_14131AB00;
                ptrdiff_t remaining = 2;
                do
                {
                    SetKVString(item, *pCol, "");
                    ++pCol;
                    --remaining;
                } while (remaining != 0);

                int itemID = self->m_pKeyBindList->methods->AddItem(self->m_pKeyBindList, section, item);
                DeleteKeyValues(item);

                for (u32 i = 0; i < 2; ++i)
                {
                    RowPanel* row = self->m_pKeyBindList->m_Items[itemID].panel;
                    row->m_bFlag38b = 1;
                    row->m_nMask390 |= static_cast<u8>(1 << static_cast<u8>(i + 1));
                }
            }
        }

        pfile = g_pEngineClient_14D415040->methods->ParseFile(g_pEngineClient_14D415040, pfile, szToken, sizeof(szToken));
    }
}
