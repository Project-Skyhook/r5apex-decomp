// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>
#include "tier1/utl_tree_unlink_offset.h"

// --- Merged from zqsl_localize.cpp ---
namespace src_m0 {
namespace
{
struct Localize
{
    struct Methods
    {
        void* reserved[11];
        const u16* (*Find)(Localize*, const char*);
    }* methods;
};

extern "C" Localize* g_Localize_14D40B388;
extern "C" size_t FormatText_1402F33E0(char*, size_t, const char*, ...);

static FORCEINLINE unsigned ReadCharacter(const u16*& text)
{
    unsigned code = *text++;
    if (code >= 0xd800 && code <= 0xdfff)
    {
        unsigned low = *text++;
        code = ((code - 0xd800) << 10) + (low - 0xdc00) + 0x10000;
    }
    return code;
}

static FORCEINLINE unsigned WriteCharacter(char* dst, unsigned code)
{
    if (code <= 0x7f)
    {
        dst[0] = char(code);
        return 1;
    }
    if (code <= 0x7ff)
    {
        dst[0] = char((code >> 6) | 0xc0);
        dst[1] = char((code & 63) | 0x80);
        return 2;
    }
    if (code <= 0xffff)
    {
        dst[0] = char((code >> 12) | 0xe0);
        dst[1] = char(((code >> 6) & 63) | 0x80);
        dst[2] = char((code & 63) | 0x80);
        return 3;
    }
    dst[0] = char((code >> 18) | 0xf0);
    dst[1] = char(((code >> 12) & 63) | 0x80);
    dst[2] = char(((code >> 6) & 63) | 0x80);
    dst[3] = char((code & 63) | 0x80);
    return 4;
}
}

// @decomp va=0x1402fb4e0 symbol=FormatLocalizedText_1402FB4E0 status=cleaned name=FormatLocalizedText subsys=network
extern "C" DECOMP_NOINLINE bool FormatLocalizedText_1402FB4E0(const char* token, const char** args,
    unsigned argCount, char* output, unsigned size, unsigned* written)
{
    const u16* text = g_Localize_14D40B388->methods->Find(g_Localize_14D40B388, token);
    if (!text)
    {
        size_t length = FormatText_1402F33E0(output, size, "%s", token);
        if (length >= size - 1)
            return false;
        if (written)
            *written = unsigned(length + 1);
        return true;
    }

    unsigned pos = 0;
    while (unsigned code = ReadCharacter(text))
    {
        if (code == '%' && text[0] == 's' && text[1] >= '1' && text[1] <= '9' && unsigned(text[1] - '1') < argCount)
        {
            const char* arg = args[unsigned(text[1] - '1')];
            text += 2;
            while (*arg)
            {
                if (pos + 1 >= size)
                    return false;
                output[pos++] = *arg++;
            }
            continue;
        }
        if (pos + 4 >= size)
            return false;
        pos += WriteCharacter(output + pos, code);
    }
    output[pos] = 0;
    if (written)
        *written = pos + 1;
    return true;
}
} // namespace src_m0

// --- Merged from zqsl_move.cpp ---
namespace src_m1 {
namespace
{
struct Writer
{
    unsigned* data;
    int bytes, bits, position;
    bool overflow, assertOnOverflow;
    const char* debugName;
};

extern "C" void WriteCheckedBits_1401F9620(Writer*, unsigned, int);
struct Message
{
    struct Methods
    {
        void* reserved[5];
        bool (*WriteToBuffer)(Message*, Writer*);
        bool (*IsReliable)(Message*);
        void* slot;
        int (*GetType)(Message*);
        const char* (*GetName)(Message*);
    }* methods;
    int group;
    bool reliable;
    void* channel;
    void* reserved;
    int backup, commands;
    byte pad[8];
    void* data;
    bool overflow;
    volatile s64 length;
    void* name;
    byte extra[32];
    Writer writer;
};

struct Channel
{
    byte pad[0x20];
    void* lock;
    Writer reliable;
    byte reserved[24];
    Writer unreliable;
    byte pad2[0x1ab0 - 0x80];
    int active;
};
struct Client
{
    struct Methods
    {
        void* reserved[5];
        int (*GetSlot)(Client*);
        void* pad[7];
        bool (*IsPaused)(Client*, int);
    }* methods;
    byte pad[0x68];
    Channel* channel;
    byte pad2[0x34a28 - 0x78];
};
struct Game
{
    struct Methods
    {
        void* slots[30];
        bool (*WriteDelta)(Game*, int, Writer*, int, int);
    }* methods;
};
struct Ack { byte pad[64]; int sequence; };
struct Var { byte pad[0x6c]; int value; };
struct ClientSlots { Client slots[2]; };
extern "C" ClientSlots g_Client_14180A080;
extern "C" Game* g_Game_14B37C3C0;
extern "C" Message::Methods g_MoveMethods_14133F8D0;
extern "C" Ack* g_Ack_141822D38;
extern "C" int g_Current_141822D5C;
extern "C" int g_Sent_141822D60;
extern "C" Var* g_Backup_141808B08;
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);

static FORCEINLINE Writer* WriterPointer(Writer* writer)
{
    return reinterpret_cast<Writer*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(writer))));
}

static FORCEINLINE void Send(Channel* channel, Message* message)
{
    if (!channel->active)
        return;
    Writer* writer = &channel->unreliable;
    if (message->methods->IsReliable(message))
        writer = &channel->reliable;
    writer = WriterPointer(writer);
    if (writer == &channel->unreliable && ((writer->bits - writer->position) & ~7) < 2048)
        return;
    writer = WriterPointer(writer);
    AcquireSRWLockExclusive(&channel->lock);
    message->methods->GetName(message);
    WriteCheckedBits_1401F9620(writer, message->methods->GetType(message), 7);
    if (!writer->overflow)
        message->methods->WriteToBuffer(message, writer);
    ReleaseSRWLockExclusive(&channel->lock);
}
}

// @decomp va=0x1402c1830 symbol=CL_SendMove_1402C1830 status=cleaned name=CL_SendMove subsys=network
extern "C" DECOMP_NOINLINE void CL_SendMove_1402C1830()
{
    int current = g_Current_141822D5C;
    int sent = g_Sent_141822D60;
    int ack = g_Ack_141822D38 ? g_Ack_141822D38->sequence : 0;
    auto* client = g_Client_14180A080.slots;
    if (client->methods->IsPaused(client, 0))
        return;

    Message move;
    unsigned buffer[2000];
    move.methods = &g_MoveMethods_14133F8D0;
    move.group = 0;
    move.channel = nullptr;
    move.overflow = false;
    move.data = nullptr;
    move.length = -1;
    move.name = nullptr;
    move.writer.overflow = false;
    move.writer.assertOnOverflow = true;
    move.writer.debugName = nullptr;
    move.reliable = false;
    move.writer.data = buffer;
    move.writer.bytes = sizeof(buffer);
    move.writer.bits = sizeof(buffer) * 8;
    move.writer.position = 0;

    int backup = g_Backup_141808B08->value < sent - ack ? g_Backup_141808B08->value : sent - ack;
    int commands = current - sent;
    move.backup = backup < 0 ? 0 : backup > 7 ? 7 : backup;
    move.commands = commands < 0 ? 0 : commands > 15 ? 15 : commands;
    int start = sent > current - 15 ? sent : current - 15;
    int total = move.backup + move.commands;
    start = start - move.backup + 1;
    int minimum = _mm_cvtsi128_si32(_mm_cvtsi32_si128(0));
    start = start <= minimum ? minimum : start;

    int previous = -1;
    if (total > 0)
    {
        for (int i = start; i - start < total; ++i)
        {
            if (!g_Game_14B37C3C0->methods->WriteDelta(g_Game_14B37C3C0, 0, &move.writer, previous, i))
                return;
            previous = i;
            g_Sent_141822D60 = i;
        }
    }

    Send(client[client->methods->GetSlot(client)].channel, &move);
}
} // namespace src_m1

// --- Merged from zqsl_offsets.cpp ---
namespace src_m2 {
namespace
{
struct SendProp
{
    int type;
    byte pad[20];
    SendProp* element;
    byte reserved[8];
    int count;
};
struct RecvProp { int type; };
struct Decoder
{
    byte pad[24];
    SendProp** send;
    byte reserved[0x4060];
    RecvProp** props;
    byte unused[16];
    int count;
};
struct RecvTable
{
    byte pad[0x4c0];
    Decoder* decoder;
    const char* name;
};
struct ClientClass
{
    byte pad[24];
    RecvTable* table;
};
struct Entry { ClientClass* type; byte pad[24]; };
struct IndexMap
{
    u16 offsets[0x445c0 / 2];
    int used;
    int pad;
    u16* classes[512];
};
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Error_140464C60(const char*, ...);
extern "C" Entry* g_Classes_14180A3C0;
extern "C" int g_Count_14180A3C8;
extern "C" IndexMap g_IndexMap_1670AE790;
static_assert(sizeof(IndexMap) == 0x455c8, "Index map size");

static FORCEINLINE int FieldSize(int type)
{
    switch (type)
    {
    case 0: case 1: case 5: case 8: case 9: return 4;
    case 3: case 7: return 8;
    case 2: return 12;
    case 6: return 16;
    case 4: return 62;
    case 10: return 0;
    default: return 0;
    }
}
}

// @decomp va=0x1402da1c0 symbol=BuildFieldOffsets_1402DA1C0 status=cleaned name=BuildFieldOffsets subsys=network
extern "C" DECOMP_NOINLINE void BuildFieldOffsets_1402DA1C0()
{
    Clear_14119FFD0(&g_IndexMap_1670AE790, 0, sizeof(g_IndexMap_1670AE790));
    for (int i = 0; i < g_Count_14180A3C8; ++i)
    {
        ClientClass* cls = g_Classes_14180A3C0 ? g_Classes_14180A3C0[i].type : nullptr;
        RecvTable* table = cls->table;
        Decoder* decoder = table->decoder;
        if (!decoder)
            Error_140464C60("RecvTable_Decode: table '%s' missing a decoder.", table->name);
        int count = decoder->count;
        int offset = 0;
        u16* fields = g_IndexMap_1670AE790.offsets + g_IndexMap_1670AE790.used;
        g_IndexMap_1670AE790.classes[i] = fields;
        for (int j = 0; j < count; ++j)
        {
            int type = decoder->props[j]->type;
            int size = FieldSize(type);
            fields[j] = u16(offset / 4);
            offset += size + (4 - size % 4) % 4;
            if (type == 5)
            {
                SendProp* prop = decoder->send[j];
                int elements = prop->count;
                _ReadWriteBarrier();
                int elementType = prop->element->type;
                for (int k = 0; k < elements; ++k)
                    offset += FieldSize(elementType);
            }
        }
        g_IndexMap_1670AE790.used += offset;
    }
}
} // namespace src_m2

// --- Merged from zqsl_op.cpp ---
namespace src_m3 {
namespace
{
struct DrawOp
{
    u16 type;
    byte reserved[14];
};

struct DrawList
{
    byte reserved[0x48];
    u16 required;
    u16 pad;
    u16 count;
    byte unused[10];
    DrawOp* commands;
};

struct CommandState
{
    byte reserved[10];
    byte enabled, active;
};

struct DrawInstance
{
    DrawList* list;
    byte reserved[16];
    byte* state;

    FORCEINLINE CommandState& State(DrawOp* op)
    {
        const unsigned offset = unsigned(reinterpret_cast<size_t>(op) - reinterpret_cast<size_t>(list->commands));
        return reinterpret_cast<CommandState*>(state + 0x20)[size_t(offset) >> 4];
    }
};

struct DrawBuffer
{
    byte reserved[0x20];
    unsigned vertexCount;
    byte pad[12];
    unsigned count, capacity;
};
using Handler = int (*)(void*, DrawInstance*, DrawOp*, DrawBuffer*, unsigned);
extern "C" const Handler g_DrawHandlers_141300BB0[];
extern "C" const unsigned g_OpSizes_141300A70[];
extern "C" void PrepareDraw_1402FC900(void*, DrawInstance*, DrawBuffer*);
}

// @decomp va=0x1402fcff0 symbol=ExecuteDrawList_1402FCFF0 status=cleaned name=ExecuteDrawList subsys=network
extern "C" DECOMP_NOINLINE int ExecuteDrawList_1402FCFF0(void* context, DrawInstance* instance, DrawBuffer* buffer)
{
    DrawList* list = instance->list;
    unsigned start = buffer->count;
    int result = 1;
    if (start + list->required <= buffer->capacity)
    {
        const unsigned vertices = buffer->vertexCount;
        bool prepared = false;
        DrawOp* op = list->commands;
        for (size_t i = 0; i < list->count; ++i)
        {
            if (vertices != buffer->vertexCount)
            {
                if (op->type != 5)
                {
                    if (op->type != 0) goto execute;
                    CommandState& state = instance->State(op);
                    state.active = state.enabled != 0;
                    if (!state.enabled) goto execute;
                }
                if (!prepared)
                {
                    PrepareDraw_1402FC900(context, instance, buffer);
                    prepared = true;
                }
            }
    execute:
            result = g_DrawHandlers_141300BB0[op->type](context, instance, op, buffer, start);
            if (!result)
                break;
            if (op->type != 5)
            {
                if (op->type != 0) goto advance;
                CommandState& state = instance->State(op);
                state.active = false;
                if (!state.enabled) goto advance;
            }
            if (!prepared)
            {
                start = buffer->count;
                start = _mm_cvtsi128_si32(_mm_cvtsi32_si128(start));
                if (start + list->required > buffer->capacity)
                    return 1;
            }
    advance:
            op = reinterpret_cast<DrawOp*>(reinterpret_cast<byte*>(op) + g_OpSizes_141300A70[op->type]);
        }
        if (vertices != buffer->vertexCount && !prepared)
            PrepareDraw_1402FC900(context, instance, buffer);
    }
    return result;
}
} // namespace src_m3

// --- Merged from zqsl_panel.cpp ---
namespace src_m4 {
namespace
{
struct TextureList;

struct TextureEditor
{
    struct Methods
    {
        void* (*GetPanel)(TextureEditor*);
        void* pad008[37];
        void (*SetVisible)(TextureEditor*, bool);
        void* pad138[(0x848 - 0x138) / 8];
        void (*SetTitle)(TextureEditor*, const char*, bool);
        void* pad850[(0x880 - 0x850) / 8];
        void (*SetMoveable)(TextureEditor*, bool);
        void* pad888;
        void (*SetSizeable)(TextureEditor*, bool);
        void* pad898[(0x8c0 - 0x898) / 8];
        void (*SetCloseButtonVisible)(TextureEditor*, bool);
        void* pad8c8[(0x8f8 - 0x8c8) / 8];
        void (*SetDeleteOnClose)(TextureEditor*, bool);
    }* methods;
};

struct TextureList
{
    void* methods;
    byte reserved[0x2c0 - 8];
    void* texture;
    TextureEditor* editor;
    bool active;
};

struct PanelService
{
    struct Methods
    {
        void* pad[2];
        void (*SetPos)(PanelService*, void*, int, int);
    }* methods;
};

using Factory = const char* (*)();

struct MessageMap
{
    byte reserved[0x28];
    MessageMap* base;
    Factory factory;
};

struct AnimationMap
{
    byte reserved[0x20];
    AnimationMap* base;
    Factory factory;
};

struct VariableMap
{
    byte reserved[0x28];
    VariableMap* base;
    byte padding[0x40];
    Factory factory;
};

struct Allocator
{
    struct Methods
    {
        void* reserved;
        TextureEditor* (*Allocate)(Allocator*, size_t);
    }* methods;
};

static bool g_MessageMapRegistered_1696A9E2B;
static bool g_AnimationMapRegistered_1696A9E28;
static bool g_VariableMapRegistered_1696A9E30;
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" byte g_TextureListVTable_141341530[];
extern "C" PanelService* g_PanelService_14D40B358;
extern "C" const char g_EmptyTitle_141324120[];
extern "C" TextureList* TileViewPanelEx_Construct_1402C3580(TextureList*, void*);
extern "C" TextureEditor* TextureEditor_Construct_1402C5910(TextureEditor*, TextureList*);
extern "C" void TextureEditor_Setup_1402C6D00(TextureEditor*);
extern "C" const char* TextureList_GetClass_1402C8F10();
extern "C" void* GetMessages_1404D4770();
extern "C" MessageMap* FindMessages_1404D4190(void*, const char*);
extern "C" void* GetAnimations_140489E10();
extern "C" AnimationMap* FindAnimations_140489AF0(void*, const char*);
extern "C" void* GetVariables_1404D4800();
extern "C" VariableMap* FindVariables_1404D4540(void*, const char*);
extern "C" Allocator* GetAllocator_140462930();
}

// @decomp va=0x1402c8f30 symbol=RenderTexturesListViewPanel_Construct_1402C8F30 status=cleaned name=RenderTexturesListViewPanel_Construct subsys=network
extern "C" DECOMP_NOINLINE TextureList* RenderTexturesListViewPanel_Construct_1402C8F30(TextureList* self, void* parent)
{
    TileViewPanelEx_Construct_1402C3580(self, parent);
    self->methods = g_TextureListVTable_141341530;

    if (!g_MessageMapRegistered_1696A9E2B)
    {
        g_MessageMapRegistered_1696A9E2B = true;
        auto* entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CRenderTexturesListViewPanel");
        entry->factory = TextureList_GetClass_1402C8F10;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::TileViewPanelEx");
    }
    if (!g_AnimationMapRegistered_1696A9E28)
    {
        g_AnimationMapRegistered_1696A9E28 = true;
        auto* entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CRenderTexturesListViewPanel");
        entry->factory = TextureList_GetClass_1402C8F10;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::TileViewPanelEx");
    }
    if (!g_VariableMapRegistered_1696A9E30)
    {
        g_VariableMapRegistered_1696A9E30 = true;
        auto* entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CRenderTexturesListViewPanel");
        entry->factory = TextureList_GetClass_1402C8F10;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::TileViewPanelEx");
    }

    auto* allocator = g_Allocator_14D40B538;
    self->texture = nullptr;
    self->active = false;
    if (!allocator)
    {
        allocator = GetAllocator_140462930();
        g_Allocator_14D40B538 = allocator;
    }
    auto* storage = allocator->methods->Allocate(allocator, 0x488);
    auto* editor = storage ? TextureEditor_Construct_1402C5910(storage, self) : nullptr;
    auto* panels = g_PanelService_14D40B358;
    self->editor = editor;
    panels->methods->SetPos(
        reinterpret_cast<PanelService*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(panels)))),
        editor->methods->GetPanel(editor), 10, 10);
    TextureEditor_Setup_1402C6D00(self->editor);
    self->editor->methods->SetMoveable(self->editor, true);
    self->editor->methods->SetSizeable(self->editor, false);
    self->editor->methods->SetDeleteOnClose(self->editor, true);
    self->editor->methods->SetTitle(self->editor, g_EmptyTitle_141324120, true);
    self->editor->methods->SetCloseButtonVisible(self->editor, false);
    self->editor->methods->SetVisible(self->editor, false);
    return self;
}
} // namespace src_m4

// --- Merged from zqsl_promo.cpp ---
namespace src_m5 {
namespace
{
struct Value
{
    const char* key;
    unsigned type;
    union { s64 number; const char* text; };
    const Value* next;
};
struct Promos
{
    unsigned protocol, version;
    char package[260], mini[260], layout[3072];
};
struct CVar { byte pad[108]; int value; };
struct UI
{
    struct Methods
    {
        void* pad[156];
        void (*Update)(UI*);
    }* methods;
};

extern "C" Promos g_Promos_14C063680;
extern "C" CVar* g_Enabled_141845228;
extern "C" UI* g_UI_14B37C3C0;
extern "C" int Compare_1411BE9F4(const char*, const char*);
extern "C" char* Strncpy_1411BD6D0(char*, const char*, size_t);
extern "C" void LoadPromo_140316AB0(int, const char*);

static FORCEINLINE const Value* Find(const Value* entry, const char* key)
{
    while (entry)
    {
        if (!Compare_1411BE9F4(entry->key, key))
            break;
        entry = entry->next;
    }
    return entry;
}

static FORCEINLINE bool ReadUnsigned(const Value* values, const char* key, unsigned* out)
{
    const Value* v = Find(values, key);
    if (v && (v->type == 32 || v->type == 64 || v->type == 128))
    {
        *out = static_cast<unsigned>(v->number);
        return true;
    }
    *out = 0;
    return false;
}

template<size_t N>
static FORCEINLINE bool ReadText(const Value* values, const char* key, char (&out)[N])
{
    const Value* v = Find(values, key);
    if (v && v->type == 2)
    {
        Strncpy_1411BD6D0(out, v->text, N);
        out[N - 1] = 0;
        return true;
    }
    memset(out, 0, N);
    return false;
}
}

// @decomp va=0x1403278e0 symbol=UpdatePromos_1403278E0 status=cleaned name=UpdatePromos subsys=network
extern "C" DECOMP_NOINLINE void UpdatePromos_1403278E0(const Value* values)
{
    auto& promos = g_Promos_14C063680;
    unsigned protocol, version;
    bool valid = ReadUnsigned(values, "prot", &protocol);
    if (!protocol)
        return;
    valid = valid && ReadUnsigned(values, "version", &version);
    _ReadWriteBarrier();
    if (!version)
        return;
    if (valid && !ReadText(values, "layout", promos.layout))
        valid = false;
    if (g_Enabled_141845228->value)
    {
        if (ReadText(values, "promoRpak", promos.package) && *promos.package)
            LoadPromo_140316AB0(2, promos.package);
        if (ReadText(values, "miniPromoRpak", promos.mini) && *promos.mini)
            LoadPromo_140316AB0(1, promos.mini);
    }
    if (valid)
    {
        promos.version = version;
        promos.protocol = protocol;
        g_UI_14B37C3C0->methods->Update(g_UI_14B37C3C0);
    }
}
} // namespace src_m5

// --- Merged from zqsl_surface.cpp ---
namespace src_m6 {
namespace
{
struct Surface
{
    u16 width, height;
    unsigned flags, format;
    byte reserved[0x178 - 12];
};
struct TexelBounds
{
    float left, top, right, bottom;
};

extern "C" {
extern int g_Refresh_14D40629C;
extern int (*g_Width_14C119B10)(int);
extern int (*g_Height_14C119B18)(int);
extern int (*g_Format_14C119B20)(int);
extern int (*g_OutputWidth_14C119B30)();
extern int (*g_OutputHeight_14C119B38)();
extern int (*g_OutputFormat_14C119B40)();
extern int (*g_Create_14C119A88)(int, int, TexelBounds*, int, u16);
extern void (*g_Free_14C119A98)(int);
extern Surface g_Surfaces_1670F3D90[10];
extern Surface g_Output_1670F4D40;
extern TexelBounds g_Bounds_1670F59A0;
extern TexelBounds g_OutputBounds_1670F58D0;
extern int g_Handle_14171A4E0, g_OutputHandle_14171A4B4;
}

static FORCEINLINE void Update(TexelBounds& bounds, int& handle, u16 width, u16 height)
{
    const float x = width ? 1.0f / width : 0.0f;
    bounds.left = x;
    bounds.right = 1.0f - x;
    const float y = height ? 1.0f / height : 0.0f;
    bounds.top = y;
    bounds.bottom = 1.0f - y;
    if (handle != -1)
        g_Free_14C119A98(handle);
    handle = g_Create_14C119A88(16, 1, &bounds, 0, 16);
}
}

// @decomp va=0x1402fdf80 symbol=RefreshSurfaceSizes_1402FDF80 status=cleaned name=RefreshSurfaceSizes subsys=network
extern "C" DECOMP_NOINLINE void RefreshSurfaceSizes_1402FDF80()
{
    if (g_Refresh_14D40629C != 1)
        return;

    const u16 width = g_Width_14C119B10(0);
    const u16 height = g_Height_14C119B18(0);
    const u16 format = g_Format_14C119B20(0);
    if (g_Surfaces_1670F3D90[0].width != width || g_Surfaces_1670F3D90[0].height != height)
    {
        for (unsigned i = 0; i < _mm_cvtsi128_si32(_mm_cvtsi32_si128(10)); ++i)
        {
            auto* widthPtr = &g_Surfaces_1670F3D90[i].width;
            auto* heightPtr = &g_Surfaces_1670F3D90[i].height;
            auto* formatPtr = &g_Surfaces_1670F3D90[i].format;
            *widthPtr = width;
            *heightPtr = height;
            *formatPtr = format;
        }
        const u16 w = u16(*reinterpret_cast<const volatile __unaligned u64*>(&g_Surfaces_1670F3D90[0].width));
        const float x = w ? 1.0f / w : 0.0f;
        g_Bounds_1670F59A0.left = x;
        g_Bounds_1670F59A0.right = 1.0f - x;
        const u16 h = u16(*reinterpret_cast<const volatile __unaligned u64*>(&g_Surfaces_1670F3D90[0].height));
        const float y = h ? 1.0f / h : 0.0f;
        g_Bounds_1670F59A0.top = y;
        g_Bounds_1670F59A0.bottom = 1.0f - y;
        if (g_Handle_14171A4E0 != -1)
            g_Free_14C119A98(g_Handle_14171A4E0);
        g_Handle_14171A4E0 = g_Create_14C119A88(16, 1, &g_Bounds_1670F59A0, 0, 16);
    }

    const u16 outWidth = g_OutputWidth_14C119B30();
    const u16 outHeight = g_OutputHeight_14C119B38();
    const u16 outFormat = g_OutputFormat_14C119B40();
    if (g_Output_1670F4D40.width != outWidth || g_Output_1670F4D40.height != outHeight)
    {
        g_Output_1670F4D40.width = outWidth;
        g_Output_1670F4D40.height = outHeight;
        g_Output_1670F4D40.format = outFormat;
        Update(g_OutputBounds_1670F58D0, g_OutputHandle_14171A4B4, outWidth, outHeight);
    }
    g_Refresh_14D40629C = 0;
}
} // namespace src_m6

// --- Merged from zqsl_texture.cpp ---
namespace src_m7 {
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


extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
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

extern "C" int Compare_140466D30(const char*, const char*);
extern "C" void SetString_140474FD0(KeyValues*, const char*);

static FORCEINLINE int GetInt(KeyValues* settings, const char* key)
{
    KeyValues* value = FindKey_1404744E0(settings, key, false);
    return value ? ReadInt(value) : 0;
}

static FORCEINLINE void SetInt(KeyValues* settings, const char* key, int number)
{
    if (KeyValues* value = FindKey_1404744E0(settings, key, true))
    {
        value->value.integer = number;
        value->type = 2;
    }
}

static FORCEINLINE void CopyString(KeyValues* dest, KeyValues* source, const char* key)
{
    const char* text = GetString_140474AE0(source, key, "");
    if (KeyValues* value = FindKey_1404744E0(dest, key, true))
        SetString_140474FD0(value, text);
}
}

// @decomp va=0x1402cc810 symbol=UpdateTextureStats_1402CC810 status=cleaned name=UpdateTextureStats subsys=network
extern "C" DECOMP_NOINLINE bool UpdateTextureStats_1402CC810(void*, KeyValues* dest, KeyValues* source)
{
    bool changed = false;
    if (GetInt(dest, "BindsFrame") != GetInt(source, "BindsFrame"))
    {
        SetInt(dest, "BindsFrame", GetInt(source, "BindsFrame"));
        changed = true;
    }
    if (GetInt(dest, "BindsMax") != GetInt(source, "BindsMax"))
    {
        SetInt(dest, "BindsMax", GetInt(source, "BindsMax"));
        changed = true;
    }
    if (GetInt(dest, "Size") != GetInt(source, "Size") ||
        GetInt(dest, "Width") != GetInt(source, "Width") ||
        GetInt(dest, "Height") != GetInt(source, "Height") ||
        Compare_140466D30(GetString_140474AE0(dest, "Format", ""), GetString_140474AE0(source, "Format", "")) ||
        Compare_140466D30(GetString_140474AE0(dest, "Path", ""), GetString_140474AE0(source, "Path", "")) ||
        Compare_140466D30(GetString_140474AE0(dest, "TexGroup", ""), GetString_140474AE0(source, "TexGroup", "")))
    {
        SetInt(dest, "Size", GetInt(source, "Size"));
        SetInt(dest, "Width", GetInt(source, "Width"));
        SetInt(dest, "Height", GetInt(source, "Height"));
        CopyString(dest, source, "Format");
        CopyString(dest, source, "Path");
        CopyString(dest, source, "TexGroup");
        changed = true;
    }
    return changed;
}
} // namespace src_m7

// --- Merged from zqsl_totals.cpp ---
namespace src_m8 {
namespace
{
struct TextureStats
{
    struct Methods
    {
        void* slot;
        s64 (*GetBytes)(TextureStats*, int);
    }* methods;
};
struct Localize
{
    struct Methods
    {
        void* slots[13];
        int (*Convert)(Localize*, const char*, wchar_t*, int);
    }* methods;
};
struct Toggle
{
    struct Methods
    {
        void* slots[287];
        bool (*IsSelected)(Toggle*);
    }* methods;
};
struct TexturePanel
{
    byte reserved[0x3f0];
    Toggle* compact;
    byte reserved1[0x20];
    unsigned selected;
    byte reserved2[0xc];
    void* label;
};
extern "C" TextureStats* g_TextureStats_14D40B2E8;
extern "C" Localize* g_Localize_14D40B388;
extern "C" int Print_1401DBD00(char*, const char*, ...);
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
extern "C" void SetText_1404AB7F0(void*, const wchar_t*, bool);

static FORCEINLINE void FormatNumber(char* dest, unsigned value)
{
    dest[0] = 0;
    for (unsigned divisor = 1000000000; divisor; divisor /= 1000)
    {
        if (value > divisor)
        {
            unsigned part = value / divisor;
            Print_1401DBD00(dest + strlen(dest), part < 1000 ? "%d," : "%03d,", part % 1000);
        }
    }
    size_t len = strlen(dest);
    if (!len)
        Print_1401DBD00(dest, "0");
    else if (dest[len - 1] == ',')
        dest[len - 1] = 0;
}

static FORCEINLINE unsigned GetKilobytes(int mode)
{
    return unsigned((g_TextureStats_14D40B2E8->methods->GetBytes(g_TextureStats_14D40B2E8, mode) + 511) / 1024);
}
}

// @decomp va=0x1402cc0d0 symbol=UpdateTextureMemory_1402CC0D0 status=cleaned name=UpdateTextureMemory subsys=network
extern "C" DECOMP_NOINLINE void UpdateTextureMemory_1402CC0D0(TexturePanel* panel)
{
    char frame[24], total[24], selected[24];
    char text[1024];
    wchar_t wide[1024];
    FormatNumber(frame, GetKilobytes(1));
    FormatNumber(total, GetKilobytes(2));
    FormatNumber(selected, panel->selected);
    if (panel->compact->methods->IsSelected(panel->compact))
    {
        Format_14047CBE0(text, sizeof(text), "%s[F %s Kb] / [T %s Kb] / [S %s Kb]", "", frame, total, selected);
    }
    else
    {
        char mip1[24], mip2[24];
        FormatNumber(mip1, GetKilobytes(3));
        FormatNumber(mip2, GetKilobytes(4));
        Format_14047CBE0(text, sizeof(text), "%s:  frame %s Kb  /  total %s Kb ( picmip1 = %s Kb, picmip2 = %s Kb )  /  shown %s Kb", "Texture Memory Usage", frame, total, mip1, mip2, selected);
    }
    g_Localize_14D40B388->methods->Convert(g_Localize_14D40B388, text, wide, sizeof(wide));
    SetText_1404AB7F0(panel->label, wide, false);
}
} // namespace src_m8

// --- Merged from zqsl_unlink.cpp ---
namespace src_m9 {
namespace
{
template<class T>
static FORCEINLINE T Pin(T value)
{
    return (T)_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)value));
}
using Tree = UtlTree::CUtlRBTree<u16, 160>;
using Node = UtlTree::RBNode<u16, 160>;

extern "C" Node* TreeLinks_14033FDE0(Tree*, u16);
extern "C" void Tree_RemoveRebalance_14033FE90(Tree*, u16);

}

// @decomp va=0x14033f820 symbol=UnlinkModelTreeNode_14033F820 status=cleaned name=UnlinkModelTreeNode subsys=network
extern "C" DECOMP_NOINLINE void UnlinkModelTreeNode_14033F820(Tree* self, u16 elem)
{
    const u16 invalid = static_cast<u16>(-1);
    if (elem == invalid)
        return;

    u16 removed;
    if (Pin(TreeLinks_14033FDE0(self, elem))->m_Left == invalid || TreeLinks_14033FDE0(self, elem)->m_Right == invalid)
        removed = elem;
    else
    {
        removed = TreeLinks_14033FDE0(self, elem)->m_Right;
        while (TreeLinks_14033FDE0(self, removed)->m_Left != invalid)
            removed = TreeLinks_14033FDE0(self, removed)->m_Left;
    }

    u16 first = TreeLinks_14033FDE0(self, removed)->m_Left;
    Node* links = TreeLinks_14033FDE0(self, removed);
    u16 child = first != invalid
        ? static_cast<volatile Node*>(links)->m_Left
        : static_cast<volatile Node*>(links)->m_Right;
    if (child != invalid)
    {
        u16 parent = Pin(TreeLinks_14033FDE0(self, removed)->m_Parent);
        self->m_pElements[child].m_Parent = parent;
    }
    if (removed != self->m_Root)
    {
        u16 left = TreeLinks_14033FDE0(self, TreeLinks_14033FDE0(self, removed)->m_Parent)->m_Left;
        u16 parent = TreeLinks_14033FDE0(self, removed)->m_Parent;
        Node* node = UtlTree::ParentAddress< Node >(self->m_pElements, parent);
        if (left == removed)
            node->m_Left = child;
        else
            node->m_Right = child;
    }
    else
        self->m_Root = child;

    u16 oldTag = TreeLinks_14033FDE0(self, removed)->m_Tag;
    if (removed != elem)
    {
        u16 oldParent = TreeLinks_14033FDE0(self, elem)->m_Parent;
        self->m_pElements[removed].m_Parent = oldParent;

        u16 oldRight = TreeLinks_14033FDE0(self, elem)->m_Right;
        self->m_pElements[removed].m_Right = oldRight;
        u16 oldLeft = TreeLinks_14033FDE0(self, elem)->m_Left;
        self->m_pElements[removed].m_Left = oldLeft;

        if (elem != self->m_Root)
        {
            u16 left = TreeLinks_14033FDE0(self, TreeLinks_14033FDE0(self, elem)->m_Parent)->m_Left;
            u16 parent = TreeLinks_14033FDE0(self, elem)->m_Parent;
            Node* node = UtlTree::ParentAddress< Node >(self->m_pElements, parent);
            if (left == elem)
                node->m_Left = removed;
            else
                node->m_Right = removed;
        }
        else
            self->m_Root = removed;

        if (TreeLinks_14033FDE0(self, removed)->m_Left != invalid)
            self->m_pElements[TreeLinks_14033FDE0(self, removed)->m_Left].m_Parent = removed;
        if (TreeLinks_14033FDE0(self, removed)->m_Right != invalid)
            self->m_pElements[TreeLinks_14033FDE0(self, removed)->m_Right].m_Parent = removed;
        u16 oldColor = TreeLinks_14033FDE0(self, elem)->m_Tag;
        self->m_pElements[removed].m_Tag = oldColor;
    }

    if (child != invalid && oldTag == 1)
        Tree_RemoveRebalance_14033FE90(self, child);
}
} // namespace src_m9
