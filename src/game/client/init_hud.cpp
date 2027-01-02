#include <string.h>
#include "tier0/pointer_bits.h"
#include "tier0/index_bits.h"
// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct KeyValues
{
    u32 index : 24;
    u32 symbolLow : 8;
    u32 padding;
    void* values[3];
    u64 extra;
    u32 type;
    KeyValues* next;
    KeyValues* children;
    KeyValues* chain;
    void* reserved;
};
static_assert(sizeof(KeyValues) == 0x50, "KeyValues layout");

struct KeySystem
{
    struct Table
    {
        void* reserved0;
        KeyValues* (*Allocate)(KeySystem*, size_t);
        void (*Free)(KeySystem*, KeyValues*);
        void* reserved1[7];
        int (*Intern)(KeySystem*, int*, const char*, bool);
    }* table;
};

struct HudElement
{
    struct Table
    {
        void* reserved0;
        void (*Register)(HudElement*, void*);
        void (*Init)(HudElement*);
        void* reserved1[4];
        const char* (*Name)(HudElement*);
    }* table;
    byte pad[8];
    int slot;
    byte pad2[12];
    bool registered;
    bool skipLayout;
};
struct Panel
{
    struct Table
    {
        void* reserved0[0xc0 / 8];
        const char* (*Name)(Panel*);
        void* reserved1[(0x170 - 0xc8) / 8];
        void (*ApplyLayout)(Panel*);
    }* table;
};
struct ElementFactory
{
    ElementFactory* next;
    HudElement* (*volatile Create)();
};
template<class T> struct PointerArray
{
    T** data;
    u64 capacity;
    u64 grow;
    int count;
};
struct Hud
{
    byte pad0[0x10];
    PointerArray<HudElement> elements;
    PointerArray<Panel> panels;
    byte pad1[0x50];
    int active;
};

extern "C" KeySystem g_System_141F105C0;
extern "C" byte* g_FileSystem_14D4ECC48;
extern "C" bool LoadFile_140473670(KeyValues*, void*, const char*, const char*, void*);
extern "C" void DestroyKeyValues_140473210(KeyValues*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void RegisterCmd_1408ACA20(Hud*, const char*, void (*)());
extern "C" void ResetHudCallback_1406F0EF0();
extern "C" ElementFactory* g_Factories_14D415100;
extern "C" PointerArray<HudElement> g_Elements_1422CAE20;
extern "C" PointerArray<Panel> g_Panels_1422CAE40;
extern "C" byte g_Hud_1422CAE10;
extern "C" byte g_Layout_1422CD610;
extern "C" void Grow_14029F440(PointerArray<HudElement>*);
extern "C" void Append_1401E97E0(PointerArray<Panel>*, Panel**);
extern "C" Panel* DynamicCast_14119FA5C(HudElement*, int, const void*, const void*, int);
extern "C" byte g_HudElementType_14288AAF0, g_PanelType_1428825B0;
extern "C" void Error_140464C60(const char*, ...);
extern "C" void InitHudLayout_1406F1900(void*);
}

// @decomp va=0x1406f0f00 symbol=InitHud_1406F0F00 status=cleaned name=InitHud subsys=client_entities
extern "C" DECOMP_NOINLINE void InitHud_1406F0F00(Hud* self)
{
    {
        union
        {
            Panel* panel;
            int symbolIndex;
        } scratch;
        self->active = 0;
        RegisterCmd_1408ACA20(self, "ResetHUD", ResetHudCallback_1406F0EF0);
        for (auto* factory = g_Factories_14D415100; factory; factory = factory->next)
        {
            HudElement* element = factory->Create();
            if (element)
            {
                element->slot = 0;
                const s64 added = g_Elements_1422CAE20.count;
                Grow_14029F440(&g_Elements_1422CAE20);
                g_Elements_1422CAE20.data[added] = element;
                scratch.panel = DynamicCast_14119FA5C(element, 0, &g_HudElementType_14288AAF0, &g_PanelType_1428825B0, 0);
                if (!scratch.panel)
                    Error_140464C60("All hud elements must derive from vgui::Panel * (%s)\n", element->table->Name(element));
                Append_1401E97E0(&g_Panels_1422CAE40, &scratch.panel);
                element->table->Register(element, &g_Hud_1422CAE10);
                element->registered = true;
            }
        }
        int i = IndexOps::ThroughCarry(0);
        if (self->elements.count > i)
        {
            s64 pos = 0;
            do
            {
                auto* element = self->elements.data[pos];
                element->table->Init(element);
                ++pos;
            } while (++i < self->elements.count);
        }

        auto* layout = g_System_141F105C0.table->Allocate(&g_System_141F105C0, sizeof(KeyValues));
        if (layout)
        {
            layout->index = 0;
            layout->symbolLow = 0;
            layout->type = 0;
            layout->children = nullptr;
            layout->next = nullptr;
            layout->chain = nullptr;
            layout->values[0] = nullptr;
            layout->values[1] = nullptr;
            layout->values[2] = nullptr;
            scratch.symbolIndex = -1;
            const int symbol = g_System_141F105C0.table->Intern(&g_System_141F105C0, &scratch.symbolIndex, "layout", true);
            // Clear the 24-bit name index before installing the interned symbol.
            layout->index = 0;
            layout->index = scratch.symbolIndex;
            layout->symbolLow = symbol;
            const u16 symbolHigh = static_cast<u16>(symbol >> 8);
            memcpy(reinterpret_cast<byte*>(&layout->type) + 2, &symbolHigh, sizeof(symbolHigh));

            byte* fs = g_FileSystem_14D4ECC48;
            if (fs)
            {
                _ReadWriteBarrier();
                fs += 8;
            }
            else
                fs = PointerOps::ThroughCarry(static_cast<byte*>(nullptr));
            if (LoadFile_140473670(layout, fs, "resource/HudLayout.res", nullptr, nullptr))
            {
                const s64 count = self->elements.count;
                for (s64 i = 0; i < count; ++i)
                {
                    auto* element = self->elements.data[i];
                    auto* panel = self->panels.data[i];
                    FindKey_1404744E0(layout, panel->table->Name(panel), false);
                    if (!element->skipLayout)
                        panel->table->ApplyLayout(panel);
                }
            }
            DestroyKeyValues_140473210(layout);
            g_System_141F105C0.table->Free(&g_System_141F105C0, layout);
        }
    }
    InitHudLayout_1406F1900(&g_Layout_1422CD610);
}
