// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include "tier0/platform.h"
#include "vscript/script_instance.h"
#include <string.h>

// --- Merged from zqce_cleanup.cpp ---
namespace src_m0 {
// Client entities: unlinks a client object from its list and frees its storage.

namespace {
struct Node {
    void* object;
    u16 prev, next;
};
struct ClientList {
    Node* nodes;
    u16 capacity;
    u8 reserved[14];
    u16 head, tail, reserved1C, count, allocated, last;
};
}
extern "C" ClientList g_ClientList_142315370;

static DECOMP_NOINLINE void ClientList_Unlink_14084B7A0(void*, u16 index)
{
    auto& list = g_ClientList_142315370;
    if (index >= list.capacity || index > list.last)
        return;
    if (list.nodes[index].prev == index)
        return;
    Node& node = list.nodes[index];
    if (node.prev != 0xffff)
        list.nodes[node.prev].next = node.next;
    else
        list.head = node.next;
    if (node.next != 0xffff)
        list.nodes[node.next].prev = node.prev;
    else
        list.tail = node.prev;
    node.prev = node.next = index;
    --list.count;
}

extern "C" __declspec(selectany) int _fltused = 0x9875;
namespace ClientObjectCleanup
{
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);
extern "C" byte g_ObjectTable_141445B48[];
extern "C" byte g_MutexTable_1413AA328[];

struct Allocator
{
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
struct Mutex
{
    void* methods;
    int depth;
    int reserved;
    byte section[40];
    FORCEINLINE void Destroy()
    {
        methods = g_MutexTable_1413AA328;
        DeleteCriticalSection(section);
    }
};
struct TimedEntry
{
    int data[2];
    u16 prev, next;
};
struct TimedList
{
    float time, duration;
    TimedEntry* entries;
    u64 capacity;
    s64 growSize;
    u16 head, tail, freeHead, count, allocated, last;
    void* base;

    FORCEINLINE void Destroy()
    {
        if (last != 0xffff)
        {
            u16 i = head;
            while (i != 0xffff)
            {
                TimedEntry& item = entries[i];
                u16 next = item.next;
                _ReadBarrier();
                item.prev = i;
                item.next = next == 0xffff ? freeHead : next;
                i = next;
            }
            if (head != 0xffff)
                freeHead = head;
            head = tail = 0xffff;
            count = 0;
        }
        if (growSize < 0)
            return;
        if (entries)
        {
            if (!g_Allocator_14D40B538)
                g_Allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
            g_Allocator_14D40B538->Free(entries);
            entries = nullptr;
        }
        capacity = 0;
    }
};
struct ClientObject
{
    void* methods;
    byte data[0x90];
    Mutex first, second;
    TimedList active, pending;
};

extern "C" u16 g_FreeHead_14231538C;
static FORCEINLINE void Detach(ClientObject* self)
{
    auto& list = g_ClientList_142315370;
    u16 index = list.head;
    while (index != 0xffff)
    {
        if (list.nodes[index].object == self)
            break;
        index = list.nodes[index].next;
    }
    if (index != 0xffff)
    {
        ClientList_Unlink_14084B7A0(&list, index);
        list.nodes[index].next = g_FreeHead_14231538C;
        g_FreeHead_14231538C = index;
    }
}

// @decomp va=0x140802180 symbol=DestroyClientObject_140802180 status=cleaned name=DestroyClientObject subsys=client_entities
extern "C" DECOMP_NOINLINE void DestroyClientObject_140802180(ClientObject* self)
{
    self->methods = g_ObjectTable_141445B48;
    Detach(self);
    self->pending.Destroy();
    self->active.Destroy();
    self->second.Destroy();
    self->first.Destroy();
}
}
} // namespace src_m0

// --- Merged from zqce_describe.cpp ---
namespace src_m1 {
// Formats a human-readable entity description with class, weapon/player/NPC name, and origin.

namespace
{
using namespace ScriptBinding;
struct Vector { float x, y, z; };
struct Entity
{
    struct Methods
    {
        void* reserved[8];
        Vector* (*Origin)(Entity*);
        void* pad[(0x4b8-0x48)/8];
        bool (*IsPlayer)(Entity*);
        void* pad2[(0x550-0x4c0)/8];
        Entity* (*AsPlayer)(Entity*);
        void* pad3[(0x598-0x558)/8];
        bool (*IsNpc)(Entity*);
        void* pad4[(0x5f0-0x5a0)/8];
        bool (*IsWeapon)(Entity*);
        void* pad5[2];
        Entity* (*AsWeapon)(Entity*);
    }* methods;
    byte reserved[0x30];
    int index;
    byte pad[0x16c0-0x3c];
    char weapon[0x1a34-0x16c0];
    int npcType;
};
struct NpcName { char name[0x1ac8]; };
extern "C" NpcName* g_NpcNames_16570C5C0;
extern "C" const char g_Empty_141324120[];
extern "C" void* g_PlayerNames_14D414740;
extern "C" SQTypeTag g_EntityTag_141F30CF0;
extern "C" const char* ClassName_1407DC230(Entity*);
extern "C" const char* LookupPlayerName(void*, int);
// The player name lookup uses the shared table and receives the index in EDX.
static DECOMP_NOINLINE const char* PlayerName_14068DB80(void*, int index)
{
    return LookupPlayerName(g_PlayerNames_14D414740, index);
}
extern "C" void Format_14047CBE0(char*, u64, const char*, ...);
}

// @decomp va=0x1408d5130 symbol=DescribeEntity_1408D5130 status=cleaned name=DescribeEntity subsys=client_entities
extern "C" DECOMP_NOINLINE void DescribeEntity_1408D5130(Value* value, char* out, u64 size)
{
    if (!size)
        return;
    *out = 0;
    Entity* entity = value ? static_cast<Entity*>(SQ_CheckInstance_141056980(reinterpret_cast<VM*>(value), value, &g_EntityTag_141F30CF0)) : nullptr;
    if (!entity)
    {
        Format_14047CBE0(out, size, "NULL");
        return;
    }
    const Vector& pos = *entity->methods->Origin(entity);
    if (entity->methods->IsWeapon(entity))
    {
        Entity* weapon = entity->methods->AsWeapon(entity);
        Format_14047CBE0(out, size, "%s (weapon \"%s\" at <%g %g %g>)", ClassName_1407DC230(weapon), weapon->weapon, pos.x, pos.y, pos.z);
    }
    else if (entity->methods->IsPlayer(entity))
    {
        Entity* player = entity->methods->AsPlayer(entity);
        const char* name = g_PlayerNames_14D414740 ? PlayerName_14068DB80(g_PlayerNames_14D414740, player->index) : g_Empty_141324120;
        Format_14047CBE0(out, size, "%s (player \"%s\" at <%g %g %g>)", ClassName_1407DC230(player), name, pos.x, pos.y, pos.z);
    }
    else if (entity->methods->IsNpc(entity))
    {
        Entity* npc = entity->methods->IsNpc(entity) ? entity : nullptr;
        Format_14047CBE0(out, size, "%s (NPC \"%s\" at <%g %g %g>)", ClassName_1407DC230(npc), g_NpcNames_16570C5C0[npc->npcType].name, pos.x, pos.y, pos.z);
    }
    else
        Format_14047CBE0(out, size, "%s at <%g %g %g>", ClassName_1407DC230(entity), pos.x, pos.y, pos.z);
}
} // namespace src_m1

// --- Merged from zqce_grid_settings.cpp ---
namespace src_m2 {
// Client UI: applies KeyValues settings to a GridButtonListPanel.

namespace
{
struct KeyValues
{
    byte reserved[8];
    const char* text;
    const wchar_t* wideText;
    union
    {
        int integer;
        float real;
    } value;
    byte reserved2[0xc];
    signed char type;
};

extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" int ParseInteger_1411ADD80(const char*);
extern "C" int ParseWideInteger_1411ADD54(const wchar_t*);

static FORCEINLINE int ReadInt(KeyValues* value)
{
    switch (value->type)
    {
        case 1:
            return ParseInteger_1411ADD80(value->text);
        case 3:
            return static_cast<int>(value->value.real);
        case 5:
            return ParseWideInteger_1411ADD54(value->wideText);
        case 7:
            return 0;
        default:
            return value->value.integer;
    }
}

struct Layout
{
    struct Methods { void* slots[6]; void (*Apply)(Layout*, KeyValues*); }* methods;
};
struct Scheme
{
    struct Methods { void* slots[11]; int (*Scale)(Scheme*, int); }* methods;
};
struct KeySystem
{
    struct Methods { void* slots[2]; void (*Free)(KeySystem*, KeyValues*); }* methods;
};
struct Panel
{
    byte pad[0xec];
    short left, top, right, bottom;
    byte pad2[6];
    byte pin;
    byte pad3[5];
    byte resize;
};
struct Grid
{
    byte pad[0x280];
    Layout* layout;
    byte pad2[0x70];
    Panel* viewport;
    Panel* scrollbar;
    KeyValues* buttons;
    int rows, columns, spacing, scrollSpacing, scrollWidth, width, height;
    byte pad3[0x24];
    bool selectOnNav;
};
extern "C" Scheme* g_Scheme_14D40B3A8;
extern "C" KeySystem g_Keys_141F105C0;
extern "C" void ApplyBase_1404CA510(Grid*, KeyValues*);
extern "C" void Delete_140473210(KeyValues*);
extern "C" KeyValues* Copy_140475760(KeyValues*);
extern "C" void SetWidth_1404C8CD0(Grid*, int);
extern "C" void SetHeight_1404C8D80(Grid*, int);

static FORCEINLINE int ReadScaled(KeyValues* settings, const char* name)
{
    auto* scheme = g_Scheme_14D40B3A8;
    auto* value = FindKey_1404744E0(settings, name, false);
    return scheme->methods->Scale(scheme, value ? ReadInt(value) : 0);
}
}

// @decomp va=0x14092f7e0 symbol=GridListApplySettings_14092F7E0 status=cleaned name=GridButtonListPanel::ApplySettings subsys=client_entities
extern "C" DECOMP_NOINLINE void GridListApplySettings_14092F7E0(Grid* self, KeyValues* settings)
{
    ApplyBase_1404CA510(self, settings);
    self->layout->methods->Apply(self->layout, settings);
    auto* value = FindKey_1404744E0(settings, "rows", false);
    self->rows = value ? ReadInt(value) : 1;
    value = FindKey_1404744E0(settings, "columns", false);
    self->columns = value ? ReadInt(value) : 1;
    self->spacing = ReadScaled(settings, "buttonSpacing");
    self->scrollSpacing = ReadScaled(settings, "scrollbarSpacing");
    if (auto* old = self->buttons)
    {
        Delete_140473210(old);
        g_Keys_141F105C0.methods->Free(&g_Keys_141F105C0, old);
        self->buttons = nullptr;
    }
    if (auto* button = FindKey_1404744E0(settings, "ButtonSettings", false))
    {
        self->buttons = Copy_140475760(button);
        self->width = ReadScaled(self->buttons, "wide");
        self->height = ReadScaled(self->buttons, "tall");
    }
    int columns = self->columns;
    int contentWidth = columns * self->width + (columns - 1) * self->spacing + self->scrollWidth;
    SetWidth_1404C8CD0(self, _mm_cvtsi128_si32(_mm_cvtsi32_si128(contentWidth)) + self->scrollSpacing);
    int rows = self->rows;
    SetHeight_1404C8D80(self, rows * self->height + (rows - 1) * self->spacing);
    value = FindKey_1404744E0(settings, "scrollbarOnLeft", false);
    int onLeft = value ? ReadInt(value) : 0;
    if (onLeft)
    {
        int offset = self->scrollWidth;
        auto* bar = self->scrollbar;
        bar->resize = (bar->resize & 0xf2) | 2;
        bar->left = 0;
        bar->top = 0;
        bar->bottom = 0;
        bar->right = -offset;
        bar->pin &= 0xf0;
        int space = self->scrollWidth;
        auto* panel = self->viewport;
        panel->pin &= 0xf0;
        panel->resize = (panel->resize & 0xf3) | 3;
        panel->left = space;
        panel->top = 0;
        panel->right = 0;
        panel->bottom = 0;
    }
    else
    {
        int offset = self->scrollWidth;
        auto* bar = self->scrollbar;
        bar->resize = (bar->resize & 0xf2) | 2;
        bar->left = 0;
        bar->top = 0;
        bar->bottom = 0;
        bar->right = -offset;
        bar->pin = (bar->pin & 0xf1) | 1;
        int space = -self->scrollWidth;
        auto* panel = self->viewport;
        panel->pin &= 0xf0;
        panel->resize = (panel->resize & 0xf3) | 3;
        panel->left = 0;
        panel->top = 0;
        panel->right = space;
        panel->bottom = 0;
    }
    value = FindKey_1404744E0(settings, "selectOnDpadNav", false);
    self->selectOnNav = (value ? ReadInt(value) : 0) != 0;
}
} // namespace src_m2

// --- Merged from zqce_list_panel.cpp ---
namespace src_m3 {
// Client UI: allocates and initializes the community list panel.

namespace
{
using Factory = void* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    Factory factory;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    Factory factory;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    Factory factory;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

struct Allocator
{
    struct Methods
    {
        void* first;
        void* (*Allocate)(Allocator*, size_t);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

struct Methods
{
    void* (*GetVPanel)(void*);
    void* reserved[89];
    void (*SetScheme)(void*, int);
};
struct VGui
{
    struct Methods
    {
        void* reserved[21];
        void (*AddTickSignal)(VGui*, void*, int);
        void* pad[13];
        u16 (*AllocateHandle)(VGui*, void*);
    }* methods;
};
extern "C" VGui* g_VGui_14D40B3C0;
struct Panel
{
    Methods* volatile methods;
    byte pad[0x90];
    int flags;
    byte data[0x6c];
    byte options;
    byte reserved[0x31a];
    volatile bool initialized;
    byte more[32];
    int selected;
};
extern "C" void ListPanel_Init_1404AED40(Panel*, void*, const char*);
extern "C" Methods g_Methods_141489D80;
extern "C" void* Create_140930C00();
static bool g_MessagesRegistered_1696E97E9;
static bool g_AnimationsRegistered_1696E97EA;
static bool g_VariablesRegistered_1696E97EB;

static FORCEINLINE void Customize(Panel* __restrict self)
{
    self->initialized = false;
    self->selected = -1;
    auto* gui = g_VGui_14D40B3C0;
    auto* methods = gui->methods;
    methods->AddTickSignal(gui, self->methods->GetVPanel(self), 100);
    self->flags |= 0x10000;
    self->options |= 8;
}
}

// @decomp va=0x140930eb0 symbol=CommunityList_Create_140930EB0 status=cleaned name=CommunityList_Create subsys=client_entities
extern "C" DECOMP_NOINLINE Panel* CommunityList_Create_140930EB0()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    auto* self = static_cast<Panel*>(g_Allocator_14D40B538->methods->Allocate(g_Allocator_14D40B538, 0x448));
    if (self)
    {
        ListPanel_Init_1404AED40(self, nullptr, nullptr);
        self->methods = &g_Methods_141489D80;
        if (!g_MessagesRegistered_1696E97E9)
        {
            g_MessagesRegistered_1696E97E9 = true;
            auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CCommunityList");
            entry->factory = Create_140930C00;
            entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::ListPanel");
        }

        if (!g_AnimationsRegistered_1696E97EA)
        {
            g_AnimationsRegistered_1696E97EA = true;
            auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CCommunityList");
            entry->factory = Create_140930C00;
            entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::ListPanel");
        }

        if (!g_VariablesRegistered_1696E97EB)
        {
            g_VariablesRegistered_1696E97EB = true;
            auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CCommunityList");
            entry->factory = Create_140930C00;
            entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::ListPanel");
        }

        Customize(self);
        return self;
    }
    return nullptr;
}
} // namespace src_m3

// --- Merged from zqce_mtx.cpp ---
namespace src_m4 {
// Squirrel bindings writing MTX open-pack and craft-item user messages into reliable buffers.
namespace ClientMtx
{
struct Writer
{
    unsigned* data;
    int bytes, bits, pos;
    bool overflow, assertOverflow;
    const char* name;
};
struct Message
{
    struct Methods
    {
        void* slots[5];
        bool (*Write)(Message*, Writer*);
        bool (*Reliable)(Message*);
        void* unused;
        int (*Type)(Message*);
        int (*Group)(Message*);
    }* methods;
    int group;
    bool reliable;
    void* channel;
    byte pad[16];
    void* buffer;
    bool overflow;
    s64 limit;
    s64 length;
    byte reserved[32];
    Writer writer;
};
struct Channel
{
    byte pad[32];
    void* lock;
    Writer reliable;
    byte other[24];
    Writer unreliable;
    byte reserved[0x1a30];
    int type;
};
extern "C" Channel* g_Channel_14180A0F0;
extern "C" Message::Methods g_MessageMethods_14133C5A0;
extern "C" unsigned g_WriteMasks_14D40D6A0[32][33];
static DECOMP_NOINLINE void WriteCheckedBits_1401F9620(Writer* writer, unsigned value, int bits, bool = true, const char* = nullptr)
{
    if (writer->pos + bits > writer->bits)
    {
        writer->pos = writer->bits;
        writer->overflow = true;
        return;
    }
    unsigned word = writer->pos >> 5;
    unsigned offset = writer->pos & 31;
    unsigned& dest = writer->data[word];
    dest &= g_WriteMasks_14D40D6A0[offset][bits];
    dest |= value << offset;
    int available = 32 - offset;
    if (available < bits)
    {
        ++word;
        unsigned& next = writer->data[word];
        next &= g_WriteMasks_14D40D6A0[0][bits - available];
        next |= value >> available;
    }
    writer->pos += bits;
}
extern "C" void WriteBits_14046D130(Writer*, const void*, s64);
extern "C" void Error_140464C60(const char*, ...);
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);

struct ScriptValue
{
    int type;
    int reserved;
    union { float number; int integer; };
    int unused;
};
struct VM
{
    byte pad[0x58];
    ScriptValue* stack;
};
extern "C" byte g_State_1607351B0;
extern "C" void Report_140787BF0(int, int, int);
extern "C" bool GetItem_1408CACE0(VM*, int, u16*);
extern "C" void ScriptError_1408DDB70(const char*, ...);

// @decomp va=0x140788490 symbol=MTX_OpenPack_140788490 status=cleaned name=MTX_OpenPack subsys=client_entities
extern "C" DECOMP_NOINLINE int MTX_OpenPack_140788490(VM* vm)
{
    VM** slot = &vm;
    ScriptValue& value = vm->stack[1];
    if (value.type & 0x4000000)
    {
        int query = value.type == 0x5000004 ? static_cast<int>(value.number) : value.integer;
        if (g_State_1607351B0 != 3)
        {
            Report_140787BF0(query, 17, 4);
            return 0;
        }
        g_State_1607351B0 = 2;
        u16 item = 0;
        if (!GetItem_1408CACE0(*slot, 3, &item))
            return -1;
        item = *static_cast<volatile u16*>(&item);
        int id = query;
        Message msg;
        byte storage[8];
        msg.group = 0;
        msg.channel = nullptr;
        msg.methods = &g_MessageMethods_14133C5A0;
        msg.overflow = false;
        msg.buffer = nullptr;
        msg.limit = -1;
        msg.length = 0;
        Writer& out = msg.writer;
        out.overflow = false;
        out.assertOverflow = true;
        out.name = nullptr;
        msg.reliable = true;
        out.data = (unsigned*)storage;
        out.bytes = sizeof(storage);
        out.bits = sizeof(storage) * 8;
        out.pos = 0;
        WriteCheckedBits_1401F9620(&out, 4, 8);
        WriteBits_14046D130(&out, &id, 32);
        WriteBits_14046D130(&out, &item, 16);
        if (out.overflow)
            Error_140464C60("%s() overflowed on buf[%d].\n", "MTX_SendUserMsg_OpenPack", out.bytes);
        Channel* channel = g_Channel_14180A0F0;
        if (channel->type)
        {
            msg.methods->Reliable(&msg);
            Writer* writer = &channel->reliable;
            if (writer == &channel->unreliable && ((writer->bits - writer->pos) & ~7) < 2048)
                return 0;
            AcquireSRWLockExclusive(&channel->lock);
            msg.methods->Group(&msg);
            writer = reinterpret_cast<Writer*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((long long)writer)));
            WriteCheckedBits_1401F9620(writer, msg.methods->Type(&msg), 7);
            if (!writer->overflow)
                msg.methods->Write(&msg, writer);
            channel = reinterpret_cast<Channel*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((long long)channel)));
            ReleaseSRWLockExclusive(&channel->lock);
        }
        return 0;
    }
    ScriptError_1408DDB70("%s parameter #%d is invalid", "MTX_GetQueryScriptId", 1);
    return -1;
}

// @decomp va=0x140787c70 symbol=MTX_CraftItem_140787C70 status=cleaned name=MTX_CraftItem subsys=client_entities
extern "C" DECOMP_NOINLINE int MTX_CraftItem_140787C70(VM* vm)
{
    VM** slot = &vm;
    ScriptValue& value = vm->stack[1];
    if (value.type & 0x4000000)
    {
        int query = value.type == 0x5000004 ? static_cast<int>(value.number) : value.integer;
        if (g_State_1607351B0 != 3)
        {
            Report_140787BF0(query, 1, 4);
            return 0;
        }
        g_State_1607351B0 = 2;
        u16 item = 0;
        if (!GetItem_1408CACE0(*slot, 3, &item))
            return -1;
        item = *static_cast<volatile u16*>(&item);
        int id = query;
        Message msg;
        byte storage[8];
        msg.group = 0;
        msg.channel = nullptr;
        msg.methods = &g_MessageMethods_14133C5A0;
        msg.overflow = false;
        msg.buffer = nullptr;
        msg.limit = -1;
        msg.length = 0;
        Writer& out = msg.writer;
        out.overflow = false;
        out.assertOverflow = true;
        out.name = nullptr;
        msg.reliable = true;
        out.data = (unsigned*)storage;
        out.bytes = sizeof(storage);
        out.bits = sizeof(storage) * 8;
        out.pos = 0;
        WriteCheckedBits_1401F9620(&out, 1, 8);
        WriteBits_14046D130(&out, &id, 32);
        WriteBits_14046D130(&out, &item, 16);
        if (out.overflow)
            Error_140464C60("%s() overflowed on buf[%d].\n", "MTX_SendUserMsg_CraftItem", out.bytes);
        Channel* channel = g_Channel_14180A0F0;
        if (channel->type)
        {
            msg.methods->Reliable(&msg);
            Writer* writer = &channel->reliable;
            if (writer == &channel->unreliable && ((writer->bits - writer->pos) & ~7) < 2048)
                return 0;
            AcquireSRWLockExclusive(&channel->lock);
            msg.methods->Group(&msg);
            writer = reinterpret_cast<Writer*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((long long)writer)));
            WriteCheckedBits_1401F9620(writer, msg.methods->Type(&msg), 7);
            if (!writer->overflow)
                msg.methods->Write(&msg, writer);
            channel = reinterpret_cast<Channel*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((long long)channel)));
            ReleaseSRWLockExclusive(&channel->lock);
        }
        return 0;
    }
    ScriptError_1408DDB70("%s parameter #%d is invalid", "MTX_GetQueryScriptId", 1);
    return -1;
}

}
} // namespace src_m4

// --- Merged from zqce_node_14070fb60.cpp ---
namespace src_m5 {
// Client entities: allocates and initializes a red-black tree node, growing pool storage when empty.

namespace
{
using Index = int;
struct Node
{
    Index left, right, parent, tag;
    int a, b, c, d;
};
struct Iterator
{
    Index index;
    Iterator(Index i) : index(i) {}
};
struct Tree
{
    void* compare;
    Node* memory;
    long long capacity;
    long long growSize;
    Index root, count, firstFree;
    Iterator last;
    Node* elements;

    bool Valid(const Iterator& it) const { return unsigned(it.index) < unsigned(capacity); }
    Iterator Next(const Iterator& it) const
    {
        Index next = it.index + 1;
        Iterator result(-1);
        if (Valid(next))
            result.index = next;
        return result;
    }
    Iterator First() const { return Valid(0) ? Iterator(0) : Iterator(-1); }
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual Node* Allocate(unsigned long long size) = 0;
    virtual void Reserved2() = 0;
    virtual Node* Reallocate(Node* memory, unsigned long long size) = 0;
};
}
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static __forceinline void Grow(Tree& list)
{
    long long step = list.growSize;
    if (step < 0)
        return;
    long long requested = list.capacity + 1;
    long long capacity = list.capacity;
    if (step)
    {
        capacity = requested - 1;
        capacity -= capacity % step;
        unsigned __int64 result;
        _addcarry_u64(0, capacity, step, &result);
        capacity = result;
    }
    else
    {
        if (!capacity)
            capacity = 1;
        while (capacity < requested)
            capacity *= 2;
    }
    if ((Index)capacity < requested)
    {
        if (!(Index)capacity && requested <= -1)
            --capacity;
        else
        {
            if ((Index)requested != requested)
                return;
            while ((Index)capacity < requested)
            {
                unsigned __int64 sum;
                _addcarry_u64(0, capacity, requested, &sum);
                capacity = (long long)sum / 2;
            }
        }
    }

    list.capacity = capacity;
    if (list.memory)
    {
        Allocator* allocator = g_Allocator_14D40B538;
        Node* memory = list.memory;
        long long size = capacity;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc_140462930();
            size = list.capacity;
            memory = list.memory;
            g_Allocator_14D40B538 = allocator;
        }
        list.memory = allocator->Reallocate(memory, size * sizeof(Node));
    }
    else
    {
        unsigned long long size = capacity * sizeof(Node);
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
        list.memory = allocator->Allocate(size);
    }
}

// @decomp va=0x14070fb60 symbol=NewTreeNode_14070FB60 status=cleaned name=NewTreeNode subsys=client_entities
extern "C" Index NewTreeNode_14070FB60(Tree* tree)
{
    Index index;
    if (tree->firstFree == -1)
    {
        Iterator it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
        if (!tree->Valid(it))
        {
            Grow(*tree);
            it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
        }
        tree->last = it;
        index = tree->last.index;
    }
    else
    {
        index = tree->firstFree;
        tree->firstFree = tree->memory[tree->firstFree].right;
    }
    auto offset = index;
    auto memory = const_cast<Node* volatile&>(tree->memory);
    auto& node = memory[offset];
    node.a = 0;
    node.b = 0;
    node.c = 0;
    node.d = 0;
    tree->elements = tree->memory;
    return index;
}
} // namespace src_m5

// --- Merged from zqce_node_140712560.cpp ---
namespace src_m6 {
// Client entities: allocates and initializes a red-black tree node, growing pool storage when empty.

namespace
{
using Index = int;
struct Node
{
    Index left, right, parent, tag;
    void* first;
    int data;
};
struct Iterator
{
    Index index;
    Iterator(Index i) : index(i) {}
};
struct Tree
{
    void* compare;
    Node* memory;
    long long capacity;
    long long growSize;
    Index root, count, firstFree;
    Iterator last;
    Node* elements;

    bool Valid(const Iterator& it) const { return unsigned(it.index) < unsigned(capacity); }
    Iterator Next(const Iterator& it) const
    {
        Index next = it.index + 1;
        Iterator result(-1);
        if (Valid(next))
            result.index = next;
        return result;
    }
    Iterator First() const { return Valid(0) ? Iterator(0) : Iterator(-1); }
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual Node* Allocate(unsigned long long size) = 0;
    virtual void Reserved2() = 0;
    virtual Node* Reallocate(Node* memory, unsigned long long size) = 0;
};
}
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static __forceinline void Grow(Tree& list)
{
    long long step = list.growSize;
    if (step < 0)
        return;
    long long requested = list.capacity + 1;
    long long capacity = list.capacity;
    if (step)
    {
        capacity = requested - 1;
        capacity -= capacity % step;
        unsigned __int64 result;
        _addcarry_u64(0, capacity, step, &result);
        capacity = result;
    }
    else
    {
        if (!capacity)
            capacity = 1;
        while (capacity < requested)
            capacity *= 2;
    }
    if ((Index)capacity < requested)
    {
        if (!(Index)capacity && requested <= -1)
            --capacity;
        else
        {
            if ((Index)requested != requested)
                return;
            while ((Index)capacity < requested)
            {
                unsigned __int64 sum;
                _addcarry_u64(0, capacity, requested, &sum);
                capacity = (long long)sum / 2;
            }
        }
    }

    list.capacity = capacity;
    if (list.memory)
    {
        Allocator* allocator = g_Allocator_14D40B538;
        Node* memory = list.memory;
        long long size = capacity;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc_140462930();
            size = list.capacity;
            memory = list.memory;
            g_Allocator_14D40B538 = allocator;
        }
        list.memory = allocator->Reallocate(memory, size * sizeof(Node));
    }
    else
    {
        unsigned long long size = capacity * sizeof(Node);
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
        list.memory = allocator->Allocate(size);
    }
}

// @decomp va=0x140712560 symbol=NewTreeNode_140712560 status=cleaned name=NewTreeNode subsys=client_entities
extern "C" Index NewTreeNode_140712560(Tree* tree)
{
    Index index;
    if (tree->firstFree == -1)
    {
        Iterator it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
        if (!tree->Valid(it))
        {
            Grow(*tree);
            it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
        }
        tree->last = it;
        index = tree->last.index;
    }
    else
    {
        index = tree->firstFree;
        tree->firstFree = tree->memory[tree->firstFree].right;
    }
    auto offset = _mm_cvtsi128_si32(_mm_cvtsi32_si128(index));
    _ReadWriteBarrier();
    auto memory = tree->memory;
    auto& node = memory[offset];
    node.data = 0;
    tree->elements = tree->memory;
    return index;
}
} // namespace src_m6

// --- Merged from zqce_player_update.cpp ---
namespace src_m7 {
// Client entities: per-frame C_Player update helper.

namespace PlayerUpdate
{
struct Vector { float x,y,z; };
struct Player
{
    struct Table
    {
        void *pad[151];
        bool (*IsPlayer)(Player*);
    } *vt;
    unsigned handle;
    byte pad[0x2188-12];
    Vector angles;
    byte pad2[0x3a93-0x2194];
    bool view;
};
struct Networkable
{
    byte pad[0xf0];
    Vector origin;
    byte pad2[0x1b6c-0xfc];
    unsigned target;
    int sequence, previous;
    byte pad3[0x2080-0x1b78];
    Vector offset;
    byte pad4[0x2f28-0x208c];
    unsigned cockpit;
    byte pad5[0x2fac-0x2f2c];
    bool titan,wasTitan;
    byte pad6[0x3a7a-0x2fae];
    bool local;
};
struct Engine
{
    struct Table
    {
        void *pad[58];
        void (*GetViewAngles)(Engine*,Vector&);
    } *vt;
};
struct View
{
    struct Table
    {
        void *pad[18];
        void (*Set)(View*,const Vector&,const Vector&,float,float);
    } *vt;
};
struct Entry { void *entity; unsigned serial; byte pad[20]; };
extern "C"
{
    extern Entry g_Entities_141F33F58[];
    extern byte g_Manager_1422C1330[];
    extern Engine *g_Engine_14D415040;
    extern View *g_View_14D4138F0;
    void SetThink_1405D6990(void*,unsigned*,float);
    void BaseUpdate_1405F81D0(Networkable*,int);
    void CalcViewAngles_14086B1F0(Player*,Vector&,const Vector&);
    float GetFov_140861560(Player*);
    void Release_1406207F0(void*);
    void UpdateCockpit_140670990(Player*);
    void UpdateView_14067E7E0(Player*);
    __declspec(noalias) void Finish_14089E300(Player*,bool,int);
}
static FORCEINLINE void *Resolve(const unsigned &handle)
{
    if (handle == ~0u)
        return nullptr;
    Entry &entry = g_Entities_141F33F58[(u16)handle];
    return entry.serial == handle >> 16 ? entry.entity : nullptr;
}

// @decomp va=0x140670770 symbol=UpdatePlayer_140670770 status=cleaned name=C_Player::UpdatePlayer subsys=client_entities
extern "C" void UpdatePlayer_140670770(Networkable *self,int type)
{
    Player *player = reinterpret_cast<Player*>(reinterpret_cast<byte*>(self) - 24);
    bool view = player && player->vt->IsPlayer(player) ? player->view : false;
    if (type == 1)
    {
        unsigned handle = *reinterpret_cast<unsigned*>(reinterpret_cast<byte*>(self) - 16);
        SetThink_1405D6990(g_Manager_1422C1330,&handle,-1293.0f);
    }
    BaseUpdate_1405F81D0(self,type);
    if (type == 1 && view)
    {
        Vector angles, adjusted;
        g_Engine_14D415040->vt->GetViewAngles(g_Engine_14D415040,angles);
        CalcViewAngles_14086B1F0(player,adjusted,angles);
        player->angles.x = adjusted.x;
        auto table = g_View_14D4138F0->vt;
        player->angles.z = adjusted.z;
        player->angles.y = adjusted.y;
        self->offset.x = 0;
        self->offset.y = 0;
        self->offset.z = 0;
        table->Set(g_View_14D4138F0,self->origin,angles,GetFov_140861560(player),0.5625f);
    }
    if (player)
        player->vt->IsPlayer(player);
    if (self->local)
    {
        if (self->wasTitan != self->titan && Resolve(self->cockpit))
        {
            Release_1406207F0(Resolve(self->cockpit));
            self->cockpit = ~0u;
        }
        UpdateCockpit_140670990(player);
    }
    if (type == 2)
    {
        void *target = Resolve(self->target);
        if (self->sequence != self->previous && target)
            self->previous = self->sequence;
    }
    volatile bool &titan = self->titan;
    bool current = titan;
    if ((type == 1 && self->local) || self->wasTitan != current)
        UpdateView_14067E7E0(player);
    Finish_14089E300(player,true,0);
}
}
} // namespace src_m7
