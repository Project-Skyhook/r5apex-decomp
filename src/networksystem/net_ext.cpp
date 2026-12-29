// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <windows.h>
#include <string.h>
#include <xmmintrin.h>
#include <stdlib.h>
#include <wchar.h>

// --- Merged from nt1_allocate_pooled_record_large.cpp ---
namespace src_u0 {
// Source Engine networksystem: AllocatePooledRecord implementation.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved;
        byte* (*Allocate)(Allocator*, size_t);
    }* methods;
};

struct PooledRecord
{
    byte reserved[0x60];
    void* state;
    byte padding[0x340];
    void* owner;
    byte tail[0x10];
};

extern "C" Allocator* GetAllocator_140462930();
static Allocator* g_Allocator_14D40B538;
extern "C" SLIST_HEADER g_RecordFreeList_16073ADF0;
extern "C" byte g_RecordOwner_1634F1430[];
extern "C" void* ClearPooledRecord_14119FFD0(void*, int, size_t);
__forceinline Allocator* GetRecordAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
    return g_Allocator_14D40B538;
}
}

// @decomp va=0x140317720 symbol=AllocatePooledRecord_140317720 status=cleaned name=AllocatePooledRecord subsys=network
extern "C" DECOMP_NOINLINE PooledRecord* AllocatePooledRecord_140317720()
{
    auto* storage = reinterpret_cast<byte*>(InterlockedPopEntrySList(&g_RecordFreeList_16073ADF0));
    if (!storage)
    {
        auto* allocator = GetRecordAllocator();

        auto* raw = allocator->methods->Allocate(allocator, 999);
        if (raw)
        {
            storage = reinterpret_cast<byte*>((reinterpret_cast<size_t>(raw) + 23) & ~size_t{15});
            reinterpret_cast<byte**>(storage)[-1] = raw;
            auto* record = reinterpret_cast<PooledRecord*>(storage + 16);
            record->state = nullptr;
            ClearPooledRecord_14119FFD0(record, 0, sizeof(PooledRecord));
        }
        else
            storage = nullptr;
    }
    auto* record = reinterpret_cast<PooledRecord*>(storage + 16);
    record->owner = g_RecordOwner_1634F1430;
    return record;
}
} // namespace src_u0

// --- Merged from nt1_allocate_spatial_node_large.cpp ---
namespace src_u1 {
// Source Engine networksystem: AllocateSpatialNode implementation.

namespace
{
struct Tree
{
    byte reserved[0x38];
    int capacity;
    byte pad[0x14];
    void* resizeLock;
};

extern "C" unsigned AllocateSlot_1404363F0(Tree*);
extern "C" void Resize_1402EE270(Tree*, int, bool);
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void**);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void**);
}

// @decomp va=0x1402ee960 symbol=AllocateSpatialNode_1402EE960 status=cleaned name=AllocateSpatialNode subsys=network
extern "C" DECOMP_NOINLINE u16 AllocateSpatialNode_1402EE960(Tree* tree)
{
    unsigned index = AllocateSlot_1404363F0(tree);
    if (index == ~0u)
    {
        const int capacity = tree->capacity + 200;
        AcquireSRWLockExclusive(&tree->resizeLock);
        Resize_1402EE270(tree, capacity, true);
        ReleaseSRWLockExclusive(&tree->resizeLock);
        index = AllocateSlot_1404363F0(tree);
    }
    return static_cast<u16>(index) & 0x7fff;
}
} // namespace src_u1

// --- Merged from nt1_atan2_turns_large.cpp ---
namespace src_u2 {
// Source Engine networksystem: Atan2Turns implementation.

namespace
{
extern "C" const __m128 g_Sign_141312B70;
extern "C" const __m128 g_Quarter_141312C50;
extern "C" const __m128 g_Eighth_1415BD340;
extern "C" const __m128d C15_1415BDE20, C13_1415BD6C0, C11_1415BDE90, C9_1415BD890;
extern "C" const __m128d C7_1415BDEA0, C5_1415BD8A0, C3_1415BDEC0, C1_1415BD8D0;
}

// @decomp va=0x1402fe780 symbol=Atan2Turns_1402FE780 status=cleaned name=Atan2Turns subsys=network
extern "C" DECOMP_NOINLINE __m128 Atan2Turns_1402FE780(const float* input)
{
    __m128 y = _mm_loadu_ps(input);
    __m128 x = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(y), 0x4e));
    __m128 signY = _mm_and_ps(g_Sign_141312B70, y);
    __m128 sign = _mm_xor_ps(_mm_and_ps(g_Sign_141312B70, x), signY);
    x = _mm_xor_ps(sign, x);
    __m128d t = _mm_cvtps_pd(_mm_div_ps(_mm_sub_ps(y, x), _mm_add_ps(x, y)));
    __m128d t2 = _mm_mul_pd(t, t);
    __m128d t4 = _mm_mul_pd(t2, t2);
    __m128d t8 = _mm_mul_pd(t4, t4);
    __m128d a = _mm_add_pd(_mm_mul_pd(C15_1415BDE20, t2), C13_1415BD6C0);
    __m128d b = _mm_add_pd(_mm_mul_pd(C11_1415BDE90, t2), C9_1415BD890);
    __m128d c = _mm_add_pd(_mm_mul_pd(C7_1415BDEA0, t2), C5_1415BD8A0);
    __m128d d = _mm_add_pd(_mm_mul_pd(C3_1415BDEC0, t2), C1_1415BD8D0);
    __m128d hi = _mm_add_pd(_mm_mul_pd(a, t4), b);
    __m128d lo = _mm_add_pd(_mm_mul_pd(c, t4), d);
    __m128d value = _mm_mul_pd(_mm_add_pd(_mm_mul_pd(hi, t8), lo), t);
    __m128 angle = _mm_sub_ps(_mm_cvtpd_ps(value), g_Eighth_1415BD340);
    return _mm_add_ps(_mm_xor_ps(angle, sign), _mm_xor_ps(g_Quarter_141312C50, signY));
}
} // namespace src_u2

// --- Merged from nt1_child_model_list_large.cpp ---
namespace src_u3 {
// Source Engine networksystem: InitializeChildModelList, GetChildModel, and GetModelGroupEntry implementations.

namespace
{
struct Model { byte reserved[0x14c]; int entryOffset; };
struct ChildModel
{
    u16 handle;
    byte reserved[0xee];
};

struct Group
{
    byte reserved[0x68];
    const ChildModel* children;
    byte pad[0x10];
    int count;
    byte entryPadding[0x44];
    struct Entry { int child; int index; }* entries;
};

struct ChildCache
{
    Model** models;
    size_t capacity;
    size_t growSize;
    int count;
};

struct ModelList
{
    byte reserved[8];
    Model* fallback;
    Group* group;
    ChildCache cache;
    int generation;
    const int* currentGeneration;
};

struct ModelCache
{
    struct Methods
    {
        void* reserved[13];
        Model* (*GetModel)(ModelCache*, u16, int);
    }* methods;
};

extern "C" void InsertModels_140226BF0(ChildCache*, int, int);
extern "C" ModelCache* g_ModelCache_14D40B328;
extern "C" int g_BadModelIndexCount;
}

// @decomp va=0x14033da20 symbol=InitializeChildModelList_14033DA20 status=cleaned name=InitializeChildModelList subsys=network
extern "C" DECOMP_NOINLINE Group* InitializeChildModelList_14033DA20(ModelList* list, Group* group)
{
    if (group)
    {
        list->group = group;
        const int count = group->count;
        list->cache.count = 0;
        InsertModels_140226BF0(&list->cache, 0, count);
        for (int i = 0; i < list->cache.count; ++i)
            list->cache.models[i] = nullptr;
        return group;
    }

    list->group = nullptr;
    return nullptr;
}

// @decomp va=0x14033dac0 symbol=GetChildModel_14033DAC0 status=cleaned name=GetChildModel subsys=network
extern "C" DECOMP_NOINLINE Model* GetChildModel_14033DAC0(ModelList* list, int i)
{
    if (list->generation != *list->currentGeneration)
    {
        memset(list->cache.models, 0, static_cast<size_t>(list->cache.count) * sizeof(Model*));
        list->generation = *list->currentGeneration;
    }

    if (i < 0 || i >= list->cache.count)
    {
        if (g_BadModelIndexCount < 5)
            ++g_BadModelIndexCount;
        return list->fallback;
    }

    Model* model = list->cache.models[i];
    if (!model)
    {
        const u16 handle = list->group->children[i].handle;
        auto* cache = g_ModelCache_14D40B328;
        model = cache->methods->GetModel(cache, handle, 0);
        list->cache.models[i] = model;
    }
    return model;
}



// @decomp va=0x14033e180 symbol=GetModelGroupEntry_14033E180 status=cleaned name=GetModelGroupEntry subsys=network
extern "C" DECOMP_NOINLINE byte* GetModelGroupEntry_14033E180(ModelList* list, int index)
{
    if (!list->group)
    {
        auto* model = list->fallback;
        return reinterpret_cast<byte*>(model) + model->entryOffset + static_cast<ptrdiff_t>(index) * 16;
    }
    auto* model = GetChildModel_14033DAC0(list, list->group->entries[index].child);
    const int entryOffset = model->entryOffset;
    const int entryIndex = list->group->entries[index].index;
    return reinterpret_cast<byte*>(model) + static_cast<ptrdiff_t>(entryIndex) * 16 + entryOffset;
}
} // namespace src_u3

// --- Merged from nt1_chroma_init_large.cpp ---
namespace src_u4 {
// Source Engine networksystem: Chroma_Init implementation.

namespace
{
extern "C" bool g_ChromaAvailable_16705BA5B;
extern "C" bool g_ChromaActive_16705BA5A;
extern "C" FARPROC g_ChromaInit_14B38B6F0;
extern "C" FARPROC g_ChromaUnInit_14B38B730;
extern "C" FARPROC g_QueryDevice_14B38B710;
extern "C" FARPROC g_ChromaLinkEffect_14B38B718;
extern "C" FARPROC g_HeadsetEffect_14B38B6F8;
extern "C" FARPROC g_KeyboardEffect_14B38B708;
extern "C" FARPROC g_MouseEffect_14B38B720;
extern "C" FARPROC g_MousepadEffect_14B38B740;
extern "C" FARPROC g_KeypadEffect_14B38B748;
extern "C" FARPROC g_CreateEffect_14B38B738;
extern "C" FARPROC g_SetEffect_14B38B728;
extern "C" FARPROC g_DeleteEffect_14B38B700;
extern "C" FARPROC g_KeyboardCreate_141719970;
extern "C" FARPROC g_MouseCreate_141719988;
extern "C" FARPROC g_HeadsetCreate_1417199A0;
extern "C" FARPROC g_MousepadCreate_1417199B8;
extern "C" FARPROC g_KeypadCreate_1417199D0;
extern "C" FARPROC g_ChromaLinkCreate_1417199E8;
extern "C" byte g_ChromaOwner_16709DDF8[];

extern "C" void RegisterChromaEffects_1402B4EC0();
extern "C" void FillChromaEffect_1402B6AC0(byte*, const float*, const float*);
extern "C" void QueueChromaEvent_1402B64C0(void*, void*, const void*, float, float);

__forceinline bool Resolve(HMODULE module, const char* name, FARPROC& function)
{
    function = GetProcAddress(module, name);
    return function != nullptr;
}
}

// @decomp va=0x1402b8b30 symbol=Chroma_Init status=cleaned name=Chroma_Init subsys=network
extern "C" DECOMP_NOINLINE void Chroma_Init()
{
    g_ChromaAvailable_16705BA5B = false;
    g_ChromaActive_16705BA5A = false;
    const auto module = LoadLibraryA("RzChromaSDK64.dll");
    if (!module ||
        !Resolve(module, "Init", g_ChromaInit_14B38B6F0) ||
        !Resolve(module, "UnInit", g_ChromaUnInit_14B38B730) ||
        !Resolve(module, "QueryDevice", g_QueryDevice_14B38B710) ||
        !Resolve(module, "CreateChromaLinkEffect", g_ChromaLinkEffect_14B38B718) ||
        !Resolve(module, "CreateHeadsetEffect", g_HeadsetEffect_14B38B6F8) ||
        !Resolve(module, "CreateKeyboardEffect", g_KeyboardEffect_14B38B708) ||
        !Resolve(module, "CreateMouseEffect", g_MouseEffect_14B38B720) ||
        !Resolve(module, "CreateMousepadEffect", g_MousepadEffect_14B38B740) ||
        !Resolve(module, "CreateKeypadEffect", g_KeypadEffect_14B38B748) ||
        !Resolve(module, "CreateEffect", g_CreateEffect_14B38B738) ||
        !Resolve(module, "SetEffect", g_SetEffect_14B38B728) ||
        !Resolve(module, "DeleteEffect", g_DeleteEffect_14B38B700))
        return;

    g_KeyboardCreate_141719970 = g_KeyboardEffect_14B38B708;
    g_MouseCreate_141719988 = g_MouseEffect_14B38B720;
    g_HeadsetCreate_1417199A0 = g_HeadsetEffect_14B38B6F8;
    g_MousepadCreate_1417199B8 = g_MousepadEffect_14B38B740;
    g_KeypadCreate_1417199D0 = g_KeypadEffect_14B38B748;
    g_ChromaLinkCreate_1417199E8 = g_ChromaLinkEffect_14B38B718;
    RegisterChromaEffects_1402B4EC0();

    float colors[6];
    _mm_storeu_ps(colors, _mm_setr_ps(1.0f, 0.17f, 0.1f, 0.3f));
    colors[4] = colors[5] = 0.0f;
    byte effect[1024];
    FillChromaEffect_1402B6AC0(effect, colors, colors + 3);
    QueueChromaEvent_1402B64C0(g_ChromaOwner_16709DDF8, nullptr, effect, 1.0f, 1.0f);
    g_ChromaAvailable_16705BA5B = true;
}
} // namespace src_u4

// --- Merged from nt1_clear_network_node_list_large.cpp ---
namespace src_u5 {
// Source Engine networksystem: ClearNetworkNodeList implementation.

namespace
{
struct Node
{
    Node* next;
};

struct List
{
    Node* head;
    Node* tail;
};

struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
}

// @decomp va=0x1402da030 symbol=ClearNetworkNodeList_1402DA030 status=cleaned name=ClearNetworkNodeList subsys=network
extern "C" DECOMP_NOINLINE void ClearNetworkNodeList_1402DA030(List* list)
{
    Node* node = list->head;
    if (node)
    {
        do
        {
            auto* allocator = g_Allocator_14D40B538;
            Node* current = node;
            node = node->next;
            if (!allocator)
                g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
            allocator->methods->Free(allocator, current);
        } while (node);

        list->head = nullptr;
        list->tail = nullptr;
    }
}
} // namespace src_u5

// --- Merged from nt1_client_party_sub_large.cpp ---
namespace src_u6 {
// Source Engine networksystem: GetClientPartySub implementation.

namespace
{
struct ClientPartyInfo
{
    byte reserved[0x360];
    void* userInfo;
};

struct KeyValue
{
    byte reserved[8];
    const char* text;
    const wchar_t* wideText;
    union
    {
        int integer;
        float real;
    } value;
    byte pad[12];
    signed char type;
};

extern "C" const char g_EmptyString[];
extern "C" const char* GetString_140474AE0(void*, const char*, const char*);
extern "C" KeyValue* FindKey_1404744E0(void*, const char*, bool);
}

// @decomp va=0x140308240 symbol=GetClientPartySub_140308240 status=cleaned name=GetClientPartySub subsys=network
extern "C" DECOMP_NOINLINE const char* GetClientPartySub_140308240(const void* object)
{
    const auto* client = static_cast<const ClientPartyInfo*>(object);
    const char* sub = GetString_140474AE0(client->userInfo, "match_partySub", g_EmptyString);
    const auto* key = FindKey_1404744E0(client->userInfo, "match_partySize", false);
    if (key)
    {
        int count;
        switch (key->type)
        {
        case 1:
            count = atoi(key->text);
            break;
        case 3:
            count = static_cast<int>(key->value.real);
            break;
        case 5:
            count = _wtoi(key->wideText);
            break;
        case 7:
            return g_EmptyString;
        default:
            count = key->value.integer;
            break;
        }

        if (count && sub && count > 1)
            return sub;
    }
    return g_EmptyString;
}
} // namespace src_u6

// --- Merged from nt1_datacenters_selection_large.cpp ---
namespace src_u7 {
// Source Engine networksystem: Datacenters_UpdateSelection implementation.

namespace
{
struct Center
{
    byte reserved[0x44];
    char name[64];
    int region;
    byte pad[36];
    int samples;
    int flags;
};

struct Directory
{
    Center centers[128];
    byte reserved[8];
    int best[29];
    int selected;
    int preferred;
    bool ready;
};

struct ConVar
{
    struct Methods
    {
        void* slots[14];
        void (*SetValue)(ConVar*, const char*);
    }* methods;
    byte reserved[0x64];
    int value;
};

extern "C" Directory g_Centers_16068CCC0;
extern "C" ConVar* g_Requested_14173D548;
extern "C" ConVar* g_Current_14173D198;
extern "C" ConVar* g_Preferred_14173D238;
extern "C" ConVar* g_MinSamples_141738D28;
extern "C" int ChooseCenter_140246260(int, int);
}

// @decomp va=0x1402464a0 symbol=UpdateSelection_1402464A0 status=cleaned name=Datacenters_UpdateSelection subsys=network
extern "C" DECOMP_NOINLINE void UpdateSelection_1402464A0(int index)
{
    Directory& dir = g_Centers_16068CCC0;
    Center& center = dir.centers[index];
    if (ChooseCenter_140246260(index, dir.best[center.region]) == index)
        dir.best[center.region] = index;
    if (ChooseCenter_140246260(index, dir.selected) != index)
        return;
    if (dir.selected != index)
    {
        dir.selected = index;
        dir.preferred = index;
        g_Requested_14173D548->methods->SetValue(g_Requested_14173D548, center.name);
        g_Current_14173D198->methods->SetValue(g_Current_14173D198, center.name);
        g_Preferred_14173D238->methods->SetValue(g_Preferred_14173D238, center.name);
    }
    if (!dir.ready && center.samples >= g_MinSamples_141738D28->value)
        dir.ready = true;
}
} // namespace src_u7

// --- Merged from nt1_exec_game_type_configuration_large.cpp ---
namespace src_u8 {
// Source Engine networksystem: ExecGameTypeConfiguration implementation.

namespace
{
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void (*Free)(KeySystem*, void*);
        void* slots[7];
        int (*InternName)(KeySystem*, int*, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_KeySystem_141F105C0;

struct KeyValues
{
    u32 keyName;
    u32 reserved;
    const char* narrowValue;
    const wchar_t* wideValue;
    union
    {
        void* data;
        int integer;
        float real;
    };
    u64 reserved2;
    u32 type;
    u32 reserved3;
    KeyValues* child;
    KeyValues* sibling;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE static void operator delete(void* storage)
    {
        g_KeySystem_141F105C0.methods->Free(&g_KeySystem_141F105C0, storage);
    }

    FORCEINLINE KeyValues(const char* name)
    {
        keyName &= 0xff000000u;
        reinterpret_cast<byte*>(&keyName)[3] = 0;
        type = 0;
        sibling = nullptr;
        child = nullptr;
        chain = nullptr;
        narrowValue = nullptr;
        wideValue = nullptr;
        data = nullptr;
        int foldedSymbol = -1;
        int symbol = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &foldedSymbol, name, true);
        keyName = (keyName & 0xff000000u) | (foldedSymbol & 0xffffff);
        reinterpret_cast<byte*>(&keyName)[3] = static_cast<byte>(symbol);
        reinterpret_cast<u16*>(&type)[1] = static_cast<u16>(symbol >> 8);
    }

    FORCEINLINE ~KeyValues();
};

extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void SetString_140474FD0(KeyValues*, const char*);
extern "C" int ReadInteger_1411ADD80(const char*);
extern "C" int ReadWideInteger_1411ADD54(const wchar_t*);
extern "C" void ClearKeyValues_140473210(KeyValues*);
extern "C" void UpdateSlots_140312870(void*, int);

FORCEINLINE KeyValues::~KeyValues()
{
    ClearKeyValues_140473210(this);
}

struct ServerDLL
{
    struct Methods
    {
        void* reserved[0xc8 / sizeof(void*)];
        void (*Apply)(ServerDLL*, KeyValues*);
    }* methods;
};

struct CommandList
{
    struct Methods
    {
        void* reserved[0xb8 / sizeof(void*)];
        void (*Add)(CommandList*, const char*);
        void* padC0;
        void (*Run)(CommandList*);
    }* methods;
};

extern "C" ServerDLL* g_ServerDLL_141732048;
extern "C" CommandList g_CommandList_141732B48;
}

// @decomp va=0x140312bd0 symbol=ExecGameTypeConfiguration_140312BD0 status=cleaned name=ExecGameTypeConfiguration subsys=network
extern "C" DECOMP_NOINLINE void ExecGameTypeConfiguration_140312BD0(void* session, const char* map)
{
    auto* settings = new KeyValues("::ExecGameTypeCfg");
    if (auto* mapName = FindKey_1404744E0(settings, "map/mapname", true))
        SetString_140474FD0(mapName, map);
    g_ServerDLL_141732048->methods->Apply(g_ServerDLL_141732048, settings);

    if (const auto* numSlots = FindKey_1404744E0(settings, "members/numSlots", false))
    {
        int slots = 0;
        switch (static_cast<s8>(numSlots->type))
        {
            case 1:
                slots = ReadInteger_1411ADD80(numSlots->narrowValue);
                break;
            case 3:
                slots = static_cast<int>(numSlots->real);
                break;
            case 5:
                slots = ReadWideInteger_1411ADD54(numSlots->wideValue);
                break;
            case 7:
                break;
            default:
                slots = numSlots->integer;
                break;
        }
        if (slots >= 0)
        {
            UpdateSlots_140312870(session, slots);
            g_CommandList_141732B48.methods->Add(&g_CommandList_141732B48, "exec spmp.cfg\n");
            g_CommandList_141732B48.methods->Run(&g_CommandList_141732B48);
        }
    }
    delete settings;
}
} // namespace src_u8

// --- Merged from nt1_find_font_glyph_large.cpp ---
namespace src_u9 {
// Source Engine networksystem: FindFontGlyph implementation.

namespace
{
struct Font
{
    const char* name;
    byte reserved[6];
    u16 blockCount;
    byte pad[4];
    u32 firstCodePoint;
    byte indicesPad[0x18];
    const u16* blocks;
    const u16* glyphOffsets;
    const u64* occupancy;
};

extern "C" void ReportError_1401EAF50(int, const char*, ...);
}

// @decomp va=0x1402f4bc0 symbol=FindFontGlyph_1402F4BC0 status=cleaned name=FindFontGlyph subsys=network
extern "C" DECOMP_NOINLINE u32 FindFontGlyph_1402F4BC0(const void* object, u32 codePoint)
{
    const auto* font = static_cast<const Font*>(object);
    const u32 first = font->firstCodePoint;
    const u32 count = font->blockCount;
    constexpr u32 MissingGlyph = 0x25a1;

    for (;;)
    {
        const u32 index = codePoint - first;
        const u32 block = index >> 6;
        if (block < count)
        {
            const u16 entry = font->blocks[block];
            const u64 occupied = font->occupancy[entry];
            const u64 bit = 1ull << (index & 63);
            if (occupied & bit)
                return font->glyphOffsets[entry] + static_cast<u32>(__popcnt64(occupied & (bit - 1)));
        }
        if (codePoint == MissingGlyph)
            break;
        codePoint = MissingGlyph;
    }

    ReportError_1401EAF50(5, "Font %s doesn't have the code point U+%04X which is required to display a missing glyph.\n",
        font->name, MissingGlyph);
    return ~0u;
}
} // namespace src_u9

// --- Merged from nt1_get_client_userinfo_value_large.cpp ---
namespace src_u10 {
// Source Engine networksystem: GetClientUserInfoValue implementation.

namespace
{
struct ClientUserInfo
{
    byte reserved[0x360];
    void* values;
    byte pad[0x238];
    bool isFake;
    byte pad2[2];
    bool isLocal;
};

struct KeyValue
{
    byte reserved[0x28];
    byte type;
};

extern "C" const char g_EmptyString[];
extern "C" const char* GetString_140474AE0(void*, const char*, const char*);
extern "C" KeyValue* FindKey_1404744E0(void*, const char*, bool);
}

// @decomp va=0x140302f20 symbol=GetClientUserInfoValue_140302F20 status=cleaned name=GetClientUserInfoValue subsys=network
extern "C" DECOMP_NOINLINE const char* GetClientUserInfoValue_140302F20(const ClientUserInfo* client, const char* key)
{
    if (!client->values || !key || !*key)
        return g_EmptyString;

    const char* value = GetString_140474AE0(client->values, key, g_EmptyString);
    if (!*value)
    {
        const auto* entry = FindKey_1404744E0(client->values, key, false);
        if ((!entry || !entry->type) && !client->isFake && !client->isLocal)
            return g_EmptyString;
    }
    return value;
}
} // namespace src_u10

// --- Merged from nt1_init_server_string_tables_large.cpp ---
namespace src_u11 {
// Source Engine networksystem: InitializeServerStringTables implementation.

namespace
{
struct StringTable
{
    struct Methods
    {
        void* reserved[6];
        void (*SetTick)(StringTable*, int);
        void* reserved1;
        int (*AddString)(StringTable*, bool, const char*, int, const void*);
    }* methods;
};

struct StringTables
{
    struct Methods
    {
        void* reserved;
        StringTable* (*CreateTable)(StringTables*, bool, const char*, int, int, int, int);
        void* reserved1[2];
        StringTable* (*GetTable)(StringTables*, int);
    }* methods;
    int reserved;
    int tick;
    byte reserved1[0x20];
    int count;
};

extern "C" int g_tickIndex_16073AE10;
extern "C" StringTables* g_ServerStringTables_16073AEC0;
extern "C" StringTable* g_ModelPrecacheTable_1634F13D8;
extern "C" StringTable* g_InstanceBaselineTable_16073AEC8;
extern "C" StringTable* g_LightStylesTable_16073AED0;
extern "C" StringTable* g_UserInfoTable_16073AED8;
extern "C" StringTable* g_ServerQueryInfoTable_16073AEE0;
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
}

// @decomp va=0x140313650 symbol=InitializeServerStringTables_140313650 status=cleaned name=InitializeServerStringTables subsys=network
extern "C" DECOMP_NOINLINE void InitializeServerStringTables_140313650(u64 scratchStorage)
{
    auto* tables = g_ServerStringTables_16073AEC0;
    const int tick = g_tickIndex_16073AE10;
    tables->tick = tick;
    for (int i = 0; i < tables->count; ++i)
    {
        auto* table = tables->methods->GetTable(tables, i);
        table->methods->SetTick(table, tick);
    }

    g_ModelPrecacheTable_1634F13D8 = g_ServerStringTables_16073AEC0->methods->CreateTable(
        g_ServerStringTables_16073AEC0, true, "modelprecache", 4096, 0, 0, 1);
    g_InstanceBaselineTable_16073AEC8 = g_ServerStringTables_16073AEC0->methods->CreateTable(
        g_ServerStringTables_16073AEC0, true, "instancebaseline", 256, 0, 0, 0);
    g_LightStylesTable_16073AED0 = g_ServerStringTables_16073AEC0->methods->CreateTable(
        g_ServerStringTables_16073AEC0, true, "lightstyles", 64, 0, 0, 0);
    g_UserInfoTable_16073AED8 = g_ServerStringTables_16073AEC0->methods->CreateTable(
        g_ServerStringTables_16073AEC0, true, "userinfo", 128, 0, 0, 0);
    g_ServerQueryInfoTable_16073AEE0 = g_ServerStringTables_16073AEC0->methods->CreateTable(
        g_ServerStringTables_16073AEC0, true, "server_query_info", 4, 0, 0, 0);

    auto* text = reinterpret_cast<char*>(&scratchStorage);
    for (int i = 0; i < 64; ++i)
    {
        Format_14047CBE0(text, sizeof(scratchStorage), "%i", i);
        auto* table = g_LightStylesTable_16073AED0;
        table->methods->AddString(table, true, text, -1, nullptr);
    }
    for (int i = 0; i < 128; ++i)
    {
        Format_14047CBE0(text, sizeof(scratchStorage), "%i", i);
        auto* table = g_UserInfoTable_16073AED8;
        table->methods->AddString(table, true, text, -1, nullptr);
    }
}
} // namespace src_u11

// --- Merged from nt1_init_spatial_trees_large.cpp ---
namespace src_u12 {
// Source Engine networksystem: InitSpatialTrees implementation.

namespace
{
struct Node
{
    float mins[4], maxs[4];
    u64 data;
    int id;
    u16 flags;
    u16 links[4];
    u16 parent;
    u64 reserved;
};
struct Tree
{
    byte reserved[0x20];
    Node* nodes;
    byte pad[0x30];
    void (*insert)();
    void (*remove)();
};
struct ConVar
{
    byte reserved[0x6c];
    int value;
};
extern "C" ConVar* g_ClientSize_1418409F8;
extern "C" ConVar* g_ServerSize_141840958;
extern "C" Tree g_ClientTree_14C01BAA0;
extern "C" Tree g_ServerTree_14C01BB10;
extern "C" void Resize_1402EE270(Tree*, int, bool);
extern "C" unsigned AllocateSlot_1404363F0(Tree*);
extern "C" void ClientInsert_1407EE4E0();
extern "C" void ClientRemove_1407EEDA0();
extern "C" void ServerInsert_140B71980();
extern "C" void ServerRemove_140B71E50();

static FORCEINLINE void Init(Tree* tree, int count)
{
    Resize_1402EE270(tree, count * 2, false);
    AllocateSlot_1404363F0(tree);
    Node* root = tree->nodes;
    const __m128i maxs = _mm_castps_si128(_mm_set1_ps(-3.402823466e38f));
    _mm_storeu_ps(root->mins, _mm_set1_ps(3.402823466e38f));
    _mm_storeu_si128(reinterpret_cast<__m128i*>(root->maxs), maxs);
    _ReadWriteBarrier();
    root->mins[3] = 0;
    root->maxs[3] = 0;
    root->data = 0;
    *reinterpret_cast<u64*>(root->links) = 0;
    root->id = 0;
    root->flags = 0;
    root->parent = 0xffff;
    root->reserved = 0;
}
}

// @decomp va=0x1402ee4a0 symbol=InitSpatialTrees_1402EE4A0 status=cleaned name=InitSpatialTrees subsys=network
extern "C" DECOMP_NOINLINE void InitSpatialTrees_1402EE4A0()
{
    Init(&g_ClientTree_14C01BAA0, g_ClientSize_1418409F8->value);
    g_ClientTree_14C01BAA0.insert = ClientInsert_1407EE4E0;
    g_ClientTree_14C01BAA0.remove = ClientRemove_1407EEDA0;
    Init(&g_ServerTree_14C01BB10, g_ServerSize_141840958->value);
    g_ServerTree_14C01BB10.insert = ServerInsert_140B71980;
    g_ServerTree_14C01BB10.remove = ServerRemove_140B71E50;
}
} // namespace src_u12

// --- Merged from nt1_initialize_entry_storage_large.cpp ---
namespace src_u13 {
// Source Engine networksystem: InitializeNetworkEntryStorage implementation.

namespace
{
struct EntryList
{
    void* entries;
    size_t capacity;
    size_t growth;
    int count;
};

struct EntryStorage
{
    void* data;
    int size;
    EntryList blocks;
    byte reserved[2];
    bool initialized;
    int indexMask;
    void* volatile first;
    void* last;
};

extern "C" void OuterVec_ClearPurge_1401D1990(EntryList*);
extern "C" void OuterVec_AddMultiple_1401D1BE0(EntryList*, int, int);
}

// @decomp va=0x14033d720 symbol=InitializeNetworkEntryStorage_14033D720 status=cleaned name=InitializeNetworkEntryStorage subsys=network
extern "C" DECOMP_NOINLINE EntryStorage* InitializeNetworkEntryStorage_14033D720(EntryStorage* storage)
{
    storage->data = nullptr;
    storage->size = 0;
    storage->blocks.entries = nullptr;
    storage->blocks.capacity = 0;
    storage->blocks.growth = 0;
    storage->blocks.count = 0;

    OuterVec_ClearPurge_1401D1990(&storage->blocks);
    OuterVec_AddMultiple_1401D1BE0(&storage->blocks, storage->blocks.count, 32);
    storage->initialized = true;
    storage->indexMask = 31;

    storage->first = nullptr;
    storage->last = nullptr;
    return storage;
}
} // namespace src_u13

// --- Merged from nt1_insert_spatial_leaf_large.cpp ---
namespace src_u14 {
// Source Engine networksystem: InsertSpatialLeaf implementation.

namespace
{
struct SpatialNode
{
    byte reserved[0x20];
    u64 mortonCode;
    byte pad28[6];
    u16 parent;
    u16 children[2];
    u16 leafCount;
    u16 boundsIndex;
    byte pad38[8];
};

struct SpatialTree
{
    byte reserved[0x20];
    SpatialNode* nodes;
    byte pad28[0x20];
    u16 root;
};
}

// @decomp va=0x1402ee730 symbol=InsertSpatialLeaf_1402EE730 status=cleaned name=InsertSpatialLeaf subsys=network
extern "C" DECOMP_NOINLINE void InsertSpatialLeaf_1402EE730(SpatialTree* tree, u16 leafIndex, u16 branchIndex)
{
    u16 index = tree->root;
    auto* link = &tree->root;
    if (!index)
    {
        *link = leafIndex;
        return;
    }

    auto* nodes = tree->nodes;
    auto* current = nodes + index;
    auto* leaf = nodes + leafIndex;
    const u64 key = leaf->mortonCode;
    while (current->leafCount != 1)
    {
        const u64 code = current->mortonCode;
        const u64 prefixMask = ~(code ^ (code - 1));
        if ((key ^ code) & prefixMask)
            break;

        unsigned side;
        if ((code & 1) && current->leafCount >= 3)
            side = nodes[current->children[0]].leafCount > nodes[current->children[1]].leafCount;
        else
            side = key >= code;
        link = &current->children[side];
        index = *link;
        current = nodes + index;
    }

    *link = branchIndex;
    const u64 code = current->mortonCode;
    auto* branch = tree->nodes + branchIndex;
    // Set the low bit so the scan always returns a valid split position.
    const u64 difference = (key ^ code) | 1;
    unsigned long bit;
    const unsigned shift = _BitScanReverse64(&bit, difference) ? bit : ~0u;
    const u64 split = 1ull << shift;
    branch->mortonCode = (key | split) & -split;
    branch->leafCount = current->leafCount + 1;
    branch->boundsIndex = 0xffff;
    branch->parent = current->parent;

    branch->children[key >= code] = leafIndex;
    branch->children[key < code] = index;
    current->parent = branchIndex;
    leaf->parent = branchIndex;
}
} // namespace src_u14

// --- Merged from nt1_is_client_in_party_large.cpp ---
namespace src_u15 {
// Source Engine networksystem: CVEngineServer::vfunc_110 (IsClientInParty) implementation.

namespace
{
struct Client
{
    byte reserved[0x400];
    byte partyInfo[0x360];
    void* userInfo;
    byte pad[0x238];
    bool isFake;
    byte pad2[2];
    bool isLocal;
    byte remainder[0x49b1c];
};

struct UserInfoEntry
{
    byte reserved[0x28];
    bool hasValue;
};

extern "C" Client g_Clients[];
extern "C" const char g_PartySizeKey[];
extern "C" const char g_EmptyString[];
extern "C" const char* GetString_140474AE0(void*, const char*, const char*);
extern "C" UserInfoEntry* FindKey_1404744E0(void*, const char*, bool);
extern "C" const char* GetClientPartySub_140308240(const void*);
}

// @decomp va=0x1403158a0 symbol=IsClientInParty_1403158A0 status=cleaned name=CVEngineServer::vfunc_110 subsys=network
extern "C" DECOMP_NOINLINE bool IsClientInParty_1403158A0(void*, int slot)
{
    const ptrdiff_t offset = static_cast<ptrdiff_t>(slot) * sizeof(Client);
    const auto info = [&]()
    {
        return *reinterpret_cast<void* const*>(
            reinterpret_cast<const byte*>(&g_Clients->userInfo) + offset);
    };

    const char* text;
    if (info() && *g_PartySizeKey)
    {
        text = g_EmptyString;
        const char* setting = GetString_140474AE0(info(), g_PartySizeKey, text);
        if (!*setting)
        {
            const auto* key = FindKey_1404744E0(info(), g_PartySizeKey, false);
            if ((key && key->hasValue) ||
                *reinterpret_cast<const bool*>(reinterpret_cast<const byte*>(&g_Clients->isFake) + offset) ||
                *reinterpret_cast<const bool*>(reinterpret_cast<const byte*>(&g_Clients->isLocal) + offset))
                text = setting;
        }
        else
        {
            text = setting;
        }
    }
    else
    {
        text = g_EmptyString;
    }

    const int partySize = atoi(text);
    return *GetClientPartySub_140308240(g_Clients->partyInfo + offset) && partySize > 1;
}
} // namespace src_u15

// --- Merged from nt1_local_time_offset_large.cpp ---
namespace src_u16 {
// Source Engine networksystem: LocalTimeOffset implementation.

extern "C" __declspec(dllimport) void GetSystemTimeAsFileTime(u64*);
extern "C" __declspec(dllimport) int FileTimeToLocalFileTime(const u64*, u64*);

// @decomp va=0x14031e980 symbol=LocalTimeOffset_14031E980 status=cleaned name=LocalTimeOffset subsys=network
extern "C" DECOMP_NOINLINE int LocalTimeOffset_14031E980()
{
    u64 utc, local;
    GetSystemTimeAsFileTime(&utc);
    if (!FileTimeToLocalFileTime(&utc, &local))
        return 0;
    s64 seconds = s64(local / 10000000) - s64(utc / 10000000);
    return int(seconds / 3600);
}
} // namespace src_u16

// --- Merged from nt1_localize_text_large.cpp ---
namespace src_u17 {
// Source Engine networksystem: LocalizeText implementation.

namespace
{
struct Localization
{
    struct Methods
    {
        void* slots[11];
        const wchar_t* (*Find)(Localization*, const char*);
        void* reserved[2];
        int (*ToAnsi)(Localization*, const wchar_t*, char*, size_t);
        void* other[4];
        void (*Format)(Localization*, wchar_t*, int, const wchar_t*, void*);
    }* methods;
};
extern "C" Localization* g_Localize_14D40B388;
}

// @decomp va=0x14031e900 symbol=LocalizeText_14031E900 status=cleaned name=LocalizeText subsys=network
extern "C" DECOMP_NOINLINE void LocalizeText_14031E900(const char* key, char* out, int size)
{
    wchar_t buffer[1024];
    auto* methods = g_Localize_14D40B388->methods;
    const wchar_t* text = methods->Find(g_Localize_14D40B388, key);
    methods->Format(g_Localize_14D40B388, buffer, sizeof(buffer), text, nullptr);
    g_Localize_14D40B388->methods->ToAnsi(g_Localize_14D40B388, buffer, out, size);
}
} // namespace src_u17

// --- Merged from nt1_network_symbol_table_large.cpp ---
namespace src_u18 {
// Source Engine networksystem: FindNetworkSymbol and GetNetworkSymbolName implementations.

namespace
{
union SymbolLock
{
    struct
    {
        volatile long state;
        u32 owner;
    };
    volatile u64 word;
};

struct SymbolEntry
{
    byte reserved[8];
    u16 block;
    u16 offset;
};

struct SymbolTable
{
    byte reserved[8];
    const SymbolEntry* entries;
    byte pad[0x30];
    const char* const* blocks;
    byte pad2[0x18];
    SymbolLock lock;
};

extern "C" u32 (*CurrentThreadId_141296978)();
extern "C" void LockSlow_1404630A0(SymbolLock*);
extern "C" void WaitForRead_1404631F0(SymbolLock*);
extern "C" void FindSymbol_140480280(void*, u16*, const char*);
extern "C" const char g_EmptyName_141324120[];
}

// @decomp va=0x14033d610 symbol=FindNetworkSymbol_14033D610 status=cleaned name=FindNetworkSymbol subsys=network
extern "C" DECOMP_NOINLINE u16* FindNetworkSymbol_14033D610(SymbolTable* table, u16* result, const char* name)
{
    auto& lock = table->lock;
    if (!(lock.state & 0x10000) && _InterlockedCompareExchange(&lock.state, 0x10000, 0) == 0)
        lock.owner = CurrentThreadId_141296978();
    else
        LockSlow_1404630A0(&lock);

    FindSymbol_140480280(table, result, name);
    memset(&lock, 0, sizeof(SymbolLock));
    return result;
}

// @decomp va=0x14033d690 symbol=GetNetworkSymbolName_14033D690 status=cleaned name=GetNetworkSymbolName subsys=network
extern "C" DECOMP_NOINLINE const char* GetNetworkSymbolName_14033D690(SymbolTable* table, const u16* symbol)
{
    auto& lock = table->lock;
    long count;
    if ((lock.state & 0x10000) ||
        (count = static_cast<u16>(lock.state), _InterlockedCompareExchange(&lock.state, count + 1, count) != count))
        WaitForRead_1404631F0(&lock);

    const u16 index = *symbol;
    const char* name;
    if (index == 0xffff)
        name = g_EmptyName_141324120;
    else
    {
        const auto& entry = table->entries[index];
        name = table->blocks[entry.block] + 0x12 + entry.offset;
    }

    _InterlockedDecrement(&lock.state);
    return name;
}
} // namespace src_u18

// --- Merged from nt1_open_material_context_menu_large.cpp ---
namespace src_u19 {
// Source Engine networksystem: CVmtTextEntry::vfunc_262 (OpenMaterialContextMenu) implementation.

namespace
{
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void* slots[8];
        int (*InternName)(KeySystem*, int*, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_KeySystem_141F105C0;

struct KeyValues
{
    u32 keyName;
    u32 reserved;
    void* narrowValue;
    void* wideValue;
    void* data;
    u64 reserved2;
    u32 type;
    u32 reserved3;
    KeyValues* child;
    KeyValues* sibling;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE KeyValues(const char* name)
    {
        keyName &= 0xff000000u;
        reinterpret_cast<byte*>(&keyName)[3] = 0;
        type = 0;
        sibling = nullptr;
        child = nullptr;
        chain = nullptr;
        narrowValue = nullptr;
        wideValue = nullptr;
        data = nullptr;
        int foldedSymbol = -1;
        int symbol = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &foldedSymbol, name, true);
        keyName = (keyName & 0xff000000u) | (foldedSymbol & 0xffffff);
        reinterpret_cast<byte*>(&keyName)[3] = static_cast<byte>(symbol);
        reinterpret_cast<u16*>(&type)[1] = static_cast<u16>(symbol >> 8);
    }
};


struct TextEntry;

struct Menu
{
    struct Methods
    {
        void* reserved[242];
        int (*AddItem)(Menu*, const char*, KeyValues*, TextEntry*, KeyValues*);
        void* pad[23];
        void (*SetItemState)(Menu*, int, bool);
        void* pad2[3];
        void (*SetItemEnabled)(Menu*, const char*, bool);
    }* methods;
};

struct TextEntry
{
    struct Methods
    {
        void* reserved[312];
        bool (*GetSelectedRange)(TextEntry*, int*, int*);
    }* methods;
};

extern "C" Menu* TextEntry_GetPopupMenu_1404F5260(TextEntry*);
extern "C" void TextEntry_OpenContextMenu(TextEntry*);
}

// @decomp va=0x1402c5460 symbol=OpenMaterialContextMenu_1402C5460 status=cleaned name=CVmtTextEntry::vfunc_262 subsys=network
extern "C" DECOMP_NOINLINE void OpenMaterialContextMenu_1402C5460(TextEntry* entry)
{
    auto* menu = TextEntry_GetPopupMenu_1404F5260(entry);
    auto* action = new KeyValues("DoOpenVmtSelected");
    const int item = menu->methods->AddItem(menu, "Open VMT", action, entry, nullptr);
    menu->methods->SetItemState(menu, item, false);
    const auto* methods = menu->methods;
    int first, last;
    const bool selected = entry->methods->GetSelectedRange(entry, &first, &last);
    methods->SetItemEnabled(menu, "Open VMT", selected);
    TextEntry_OpenContextMenu(entry);
}
} // namespace src_u19

// --- Merged from nt1_party_sync_local_record_large.cpp ---
namespace src_u20 {
// Source Engine networksystem: PartySyncLocalRecord implementation.

namespace
{
#pragma pack(push, 1)
struct PartyRecord
{
    int sequence;
    byte pad04[9];
    char group[64];
    char members[6][64];
    byte pad1CD[0x47];
    char playlist[64];
    byte pad254[4];
    char server[64];
    int serverType;
    char map[45];
    byte pad2C9[3];
    int settings;
    u16 port;
    byte pad2D2[2];
};

struct PartyClient
{
    byte reserved[0x178];
    int memberCount;
    byte internal[0x82];
    bool leader;
    bool joining;
    bool wasJoining;
    byte pad201[3];
    bool memberJoined;
    bool memberLeft;
    byte pad206[6];
    int previousCount;
    byte pad210[0xee10 - 0x210];
    PartyRecord previous;
    PartyRecord current;
};
#pragma pack(pop)

extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);
extern "C" void Party_UpdatePartyPlaylist(const char*);
extern "C" void NotifyPlaylist_1402790C0(const char*);
extern "C" void Party_UpdatePartyServerInfo_1403326E0(const char*, u16, const char*, int, int);
extern "C" char g_PartyGroup_14B37C534[64];
extern "C" char g_PartyMembers_14B37C574[6][64];
}

// @decomp va=0x140334170 symbol=PartySyncLocalRecord_140334170 status=cleaned name=PartySyncLocalRecord subsys=network
extern "C" DECOMP_NOINLINE void PartySyncLocalRecord_140334170(PartyClient* client)
{
    auto& previous = client->previous;
    const auto& current = client->current;
    auto* playlist = previous.playlist;
    if (strcmp(playlist, current.playlist) != 0)
    {
        if (client->leader)
        {
            if (previous.playlist[0])
                Party_UpdatePartyPlaylist(previous.playlist);
        }
        else
        {
            CopyText_1411BD6D0(previous.playlist, current.playlist, sizeof(previous.playlist));
            playlist[sizeof(previous.playlist) - 1] = 0;
            if (strlen(playlist) >= 1)
                NotifyPlaylist_1402790C0(previous.playlist);
        }
    }

    auto* server = previous.server;
    if (strcmp(server, current.server) != 0)
    {
        if (client->leader)
        {
            Party_UpdatePartyServerInfo_1403326E0(previous.server, previous.port,
                previous.map, previous.serverType, previous.settings);
        }
        else
        {
            CopyText_1411BD6D0(previous.server, current.server, sizeof(previous.server));
            server[sizeof(previous.server) - 1] = 0;
            previous.port = current.port;
            previous.serverType = current.serverType;
            previous.settings = current.settings;
            CopyText_1411BD6D0(previous.map, current.map, sizeof(previous.map));
            previous.map[sizeof(previous.map) - 1] = 0;
        }
    }

    if (!client->leader)
    {
        CopyText_1411BD6D0(g_PartyGroup_14B37C534, current.group, sizeof(current.group));
        g_PartyGroup_14B37C534[sizeof(current.group) - 1] = 0;
        int i = 0;
        auto* target = g_PartyMembers_14B37C574;
        do
        {
            CopyText_1411BD6D0(*target, current.members[i], sizeof(current.members[i]));
            (*target)[sizeof(current.members[i]) - 1] = 0;
            ++i;
            ++target;
        } while (static_cast<unsigned>(i) < 6);
        previous = current;
    }

    const int lastCount = client->previousCount;
    const int count = client->memberCount;
    if (count != lastCount)
    {
        if (lastCount > count)
            client->memberLeft = true;
        else
            client->memberJoined = true;
        client->previousCount = count;
    }

    client->wasJoining = client->joining;
    previous.sequence = current.sequence;
}
} // namespace src_u20

// --- Merged from nt1_profile_numbers_large.cpp ---
namespace src_u21 {
// Source Engine networksystem: GetBool, GetInt, GetUnsigned, and 2 more helpers.

namespace
{
struct Value
{
    const char* key;
    unsigned type;
    s64 number;
    const Value* next;
};

extern "C" int Compare_1411BE9F4(const char*, const char*);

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
}

// @decomp va=0x14031e670 symbol=GetBool_14031E670 status=cleaned name=GetBool subsys=network
extern "C" DECOMP_NOINLINE bool GetBool_14031E670(const Value* values, const char* key, bool* out)
{
    const Value* v = Find(values, key);
    if (v && (v->type == 16 || v->type == 32 || v->type == 64))
    {
        *out = v->number > 0;
        return true;
    }
    *out = 0;
    return false;
}

// @decomp va=0x14031e6f0 symbol=GetInt_14031E6F0 status=cleaned name=GetInt subsys=network
extern "C" DECOMP_NOINLINE bool GetInt_14031E6F0(const Value* values, const char* key, int* out)
{
    const Value* v = Find(values, key);
    if (v && (v->type == 32 || v->type == 64))
    {
        *out = static_cast<int>(v->number);
        return true;
    }
    *out = 0;
    return false;
}

// @decomp va=0x14031e770 symbol=GetUnsigned_14031E770 status=cleaned name=GetUnsigned subsys=network
extern "C" DECOMP_NOINLINE bool GetUnsigned_14031E770(const Value* values, const char* key, unsigned* out)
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

// @decomp va=0x14031e7f0 symbol=GetInt64_14031E7F0 status=cleaned name=GetInt64 subsys=network
extern "C" DECOMP_NOINLINE bool GetInt64_14031E7F0(const Value* values, const char* key, s64* out)
{
    const Value* v = Find(values, key);
    if (v && (v->type == 32 || v->type == 64))
    {
        *out = static_cast<s64>(v->number);
        return true;
    }
    *out = 0;
    return false;
}

// @decomp va=0x14031e870 symbol=GetUInt64_14031E870 status=cleaned name=GetUInt64 subsys=network
extern "C" DECOMP_NOINLINE bool GetUInt64_14031E870(const Value* values, const char* key, u64* out)
{
    const Value* v = Find(values, key);
    if (v && (v->type == 32 || v->type == 64 || v->type == 128))
    {
        *out = static_cast<u64>(v->number);
        return true;
    }
    *out = 0;
    return false;
}
} // namespace src_u21

// --- Merged from nt1_profile_string_large.cpp ---
namespace src_u22 {
// Source Engine networksystem: GetProfileString implementation.

namespace
{
struct Value
{
    const char* key;
    unsigned type;
    union { s64 number; const char* text; const Value* children; };
    const Value* next;
};

extern "C" int Compare_1411BE9F4(const char*, const char*);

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
}

extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);

// @decomp va=0x14031e5e0 symbol=GetProfileString_14031E5E0 status=cleaned name=GetProfileString subsys=network
extern "C" DECOMP_NOINLINE bool GetProfileString_14031E5E0(
    const Value* values, const char* key, char* out, int size)
{
    const Value* v = Find(values, key);
    if (v && v->type == 2)
    {
        CopyText_1411BD6D0(out, v->text, size);
        if (size > 0)
            out[size - 1] = 0;
        return true;
    }
    memset(out, 0, size);
    return false;
}
} // namespace src_u22

// --- Merged from nt1_publish_buffer_large.cpp ---
namespace src_u23 {
// Source Engine networksystem: PublishBinaryBuffer and PublishTextBuffer implementations.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

struct Buffer
{
    char* storage;
    byte reserved[8];
    volatile u32 size;
    long lock;
};

struct FileData
{
    byte reserved[0x20];
    size_t size;
};

struct Request
{
    void* owner;
    Buffer* buffer;
    FileData* file;
    char* contents;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

template<bool Text>
FORCEINLINE void PublishBuffer(Request* request)
{
    Buffer* initial = request->buffer;
    while (_InterlockedCompareExchange(&initial->lock, 1, 0) != 0)
    {
    }

    if (request->buffer->storage)
    {
        auto* allocator = g_Allocator_14D40B538;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
        allocator->methods->Free(allocator, request->contents);
    }
    else
    {
        request->buffer->storage = request->contents;
        if (Text)
            request->buffer->storage[request->file->size] = '\0';
        request->buffer->size = static_cast<u32>(request->file->size);
    }

    _InterlockedExchange(&request->buffer->lock, 0);
}
}

// @decomp va=0x140340c90 symbol=PublishBinaryBuffer_140340C90 status=cleaned name=PublishBinaryBuffer subsys=network
extern "C" DECOMP_NOINLINE void PublishBinaryBuffer_140340C90(Request* request)
{
    PublishBuffer<false>(request);
}

// @decomp va=0x1403411c0 symbol=PublishTextBuffer_1403411C0 status=cleaned name=PublishTextBuffer subsys=network
extern "C" DECOMP_NOINLINE void PublishTextBuffer_1403411C0(Request* request)
{
    PublishBuffer<true>(request);
}
} // namespace src_u23
