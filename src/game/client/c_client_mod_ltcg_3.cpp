// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include "vscript/script_instance.h"
#include <new>
#include <string.h>

// --- Merged from zq2c_relative.cpp ---
namespace src_m0 {
namespace
{
struct Vector { float x, y, z; };
struct Matrix { float rows[3][4]; };
static FORCEINLINE __m128 LoadRow(const float* row)
{
    return _mm_castsi128_ps(_mm_lddqu_si128(reinterpret_cast<const __m128i*>(row)));
}

__declspec(align(16)) static const u32 kTranslationMask[4] = {0, 0, 0, 0xffffffffu};

static FORCEINLINE __m128 MultiplyRow(__m128 row, __m128 a, __m128 b, __m128 c, __m128 mask)
{
    __m128 x = _mm_mul_ps(a, _mm_shuffle_ps(row, row, 0));
    __m128 y = _mm_mul_ps(b, _mm_shuffle_ps(row, row, 0x55));
    __m128 z = _mm_mul_ps(c, _mm_shuffle_ps(row, row, 0xaa));
    __m128 w = _mm_and_ps(row, mask);
    return _mm_add_ps(_mm_add_ps(_mm_add_ps(z, y), x), w);
}

extern "C" const __m128i g_QuadrantParity_1415BCD60;
extern "C" const __m128i g_QuadrantSign_1415BCDB0;
extern "C" const __m128 g_AngleScale_1415BD260;
extern "C" const __m128 g_QuarterTurnScale_1415BDA30;
extern "C" const __m128 g_Sine0_1415BDD80;
extern "C" const __m128 g_Sine1_1415BD320;
extern "C" const __m128 g_Sine2_1415BDE10;
extern "C" const __m128 g_Sine3_1415BD560;
extern "C" const __m128 g_Cosine0_1415BD220;
extern "C" const __m128 g_Cosine1_1415BDD90;
extern "C" const __m128 g_Cosine2_1415BD3C0;
extern "C" const __m128 g_Cosine3_1415BDDE0;
extern "C" const __m128 g_One_141312BB0;
extern "C" const __m128 g_MatrixSigns0_141312BE0;
extern "C" const __m128 g_MatrixSigns1_141312C30;

static DECOMP_NOINLINE void AngleMatrix_14042CFC0(const Vector* angles, Matrix* matrix)
{
    __m128 xy = _mm_castsi128_ps(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(angles)));
    __m128 degrees = _mm_movelh_ps(xy, _mm_load_ss(&angles->z));
    __m128 turns = _mm_mul_ps(_mm_mul_ps(degrees, g_AngleScale_1415BD260), g_QuarterTurnScale_1415BDA30);
    __m128i nearest = _mm_cvtps_epi32(turns);
    __m128i sinSign = _mm_slli_epi32(_mm_and_si128(nearest, g_QuadrantSign_1415BCDB0), 30);
    __m128i cosSign = _mm_slli_epi32(_mm_and_si128(_mm_add_epi32(nearest, g_QuadrantParity_1415BCD60),
                                                  g_QuadrantSign_1415BCDB0), 30);
    __m128 mask = _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(nearest, g_QuadrantParity_1415BCD60),
                                                  _mm_setzero_si128()));
    __m128 offset = _mm_sub_ps(turns, _mm_cvtepi32_ps(nearest));
    __m128 square = _mm_mul_ps(offset, offset);
    __m128 sin = _mm_add_ps(_mm_mul_ps(g_Sine0_1415BDD80, square), g_Sine1_1415BD320);
    sin = _mm_add_ps(_mm_mul_ps(sin, square), g_Sine2_1415BDE10);
    sin = _mm_add_ps(_mm_mul_ps(sin, square), g_Sine3_1415BD560);
    sin = _mm_add_ps(_mm_mul_ps(sin, offset), offset);
    __m128 cos = _mm_add_ps(_mm_mul_ps(g_Cosine0_1415BD220, square), g_Cosine1_1415BDD90);
    cos = _mm_add_ps(_mm_mul_ps(cos, square), g_Cosine2_1415BD3C0);
    cos = _mm_add_ps(_mm_mul_ps(cos, square), g_Cosine3_1415BDDE0);
    cos = _mm_sub_ps(g_One_141312BB0, _mm_sub_ps(square, _mm_mul_ps(cos, square)));
    __m128 sine = _mm_xor_ps(_mm_or_ps(_mm_and_ps(mask, sin), _mm_andnot_ps(mask, cos)), _mm_castsi128_ps(sinSign));
    __m128 cosine = _mm_xor_ps(_mm_or_ps(_mm_andnot_ps(mask, sin), _mm_and_ps(mask, cos)), _mm_castsi128_ps(cosSign));

    __m128 pitchRoll = _mm_shuffle_ps(sine, cosine, 0x88);
    __m128 axes = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(pitchRoll), 0x82));
    __m128 high = _mm_movehl_ps(cosine, sine);
    __m128 factors = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(high), 0x63));
    __m128 diagonals = _mm_xor_ps(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(high), 0x49)),
                                  g_MatrixSigns0_141312BE0);
    __m128 sineYaw = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(sine), 0x55));
    __m128 cosineYaw = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(cosine), 0x55));
    __m128 products = _mm_mul_ps(axes, factors);
    _mm_storeu_ps(matrix->rows[0], _mm_sub_ps(_mm_mul_ps(cosineYaw, products), _mm_mul_ps(sineYaw, diagonals)));
    _mm_storeu_ps(matrix->rows[1], _mm_add_ps(_mm_mul_ps(cosineYaw, diagonals), _mm_mul_ps(sineYaw, products)));
    __m128 last = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(axes), 0x4e));
    _mm_storeu_ps(matrix->rows[2], _mm_xor_ps(_mm_mul_ps(last, factors), g_MatrixSigns1_141312C30));
}

static DECOMP_NOINLINE void Invert_14042B580(const Matrix* in, Matrix* out)
{
    out->rows[0][0] = in->rows[0][0];
    out->rows[0][1] = in->rows[1][0];
    out->rows[0][2] = in->rows[2][0];
    out->rows[1][0] = in->rows[0][1];
    out->rows[1][1] = in->rows[1][1];
    out->rows[1][2] = in->rows[2][1];
    out->rows[2][0] = in->rows[0][2];
    out->rows[2][1] = in->rows[1][2];
    out->rows[2][2] = in->rows[2][2];
    out->rows[0][3] = -(out->rows[0][0] * in->rows[0][3] + out->rows[0][1] * in->rows[1][3] + out->rows[0][2] * in->rows[2][3]);
    out->rows[1][3] = -(out->rows[1][0] * in->rows[0][3] + out->rows[1][1] * in->rows[1][3] + out->rows[1][2] * in->rows[2][3]);
    out->rows[2][3] = -(out->rows[2][0] * in->rows[0][3] + out->rows[2][1] * in->rows[1][3] + out->rows[2][2] * in->rows[2][3]);
}

// Callee stub for the matrix-to-angles conversion.
static DECOMP_NOINLINE void MatrixAngles_14042AAA0(const Matrix* matrix, Vector* angles)
{
    angles->x = matrix->rows[0][0];
}
}

extern "C" __declspec(dllexport) void KeepRelativeAngleHelpers(Vector* a, Matrix* m, Matrix* out)
{
    AngleMatrix_14042CFC0(a, m);
    Invert_14042B580(m, out);
    MatrixAngles_14042AAA0(out, a);
}

// @decomp va=0x1408b2230 symbol=RelativeAngles_1408B2230 status=cleaned name=RelativeAngles subsys=client_entities
extern "C" DECOMP_NOINLINE Vector* RelativeAngles_1408B2230(Vector* result, Vector* origin, Vector* parent, Vector* angles)
{
    Matrix local, inverse;
    {
        Vector parentAngles = {parent->x, parent->y, parent->z};
        AngleMatrix_14042CFC0(&parentAngles, &local);
    }
    local.rows[0][3] = origin->x;
    local.rows[1][3] = origin->y;
    local.rows[2][3] = origin->z;
    Invert_14042B580(&local, &inverse);
    Vector temp = {angles->x, angles->y, angles->z};
    AngleMatrix_14042CFC0(&temp, &local);
    __m128 mask = _mm_load_ps(reinterpret_cast<const float*>(kTranslationMask));
    __m128 j = LoadRow(inverse.rows[1]);
    __m128 i = LoadRow(inverse.rows[0]);
    __m128 k = LoadRow(inverse.rows[2]);
    __m128 b = LoadRow(local.rows[1]);
    __m128 c = LoadRow(local.rows[2]);
    __m128 a = LoadRow(local.rows[0]);
    _mm_storeu_ps(inverse.rows[0], MultiplyRow(i, a, b, c, mask));
    _mm_storeu_ps(inverse.rows[1], MultiplyRow(j, a, b, c, mask));
    _mm_storeu_ps(inverse.rows[2], MultiplyRow(k, a, b, c, mask));
    MatrixAngles_14042AAA0(&inverse, &temp);
    result->x = temp.x;
    result->y = temp.y;
    result->z = temp.z;
    return result;
}
} // namespace src_m0

// --- Merged from zq2c_resource_event.cpp ---
namespace src_m1 {
// Handle settings, layout and effect resource events.

namespace ClientResourceEvents
{
struct Part { byte data[0x1a0]; };
struct Effect { const char* name; Part* parts; u64 count; byte pad[16]; };
struct Manager { byte pad[0x100]; void* system; };
extern "C" Manager* manager_14D4E6D68;
extern "C" void RegisterPart_140B107C0(void*, Effect*, Part*);
struct Resource
{
    union { const char* name; Effect* effects; };
    u64 count;
    byte pad[16];
    u32 sizeClass;
};

struct Field { byte pad[48]; Field* next; };
struct Cache { int offset, size; byte pad[8]; Cache* next; };
struct Runtime
{
    u64 key;
    Resource* layout;
    bool ready;
    int used;
    Field* fields;
    Cache* caches;
};
extern "C" Runtime layouts_14D4ED1F0[64];
extern "C" int sizes_14131FE48[];
extern "C" void Settings_1409EEC70(int, Resource*);
extern "C" void Error_140464C60(const char*, ...);
extern "C" void RegisterField_140FB2D00(Field*, int, Runtime*);
static DECOMP_NOINLINE void RegisterFieldStub_140FB2D00(Field* f, int i, Runtime* data, void*, void*)
{
    RegisterField_140FB2D00(f, i, data);
}

extern "C" __declspec(dllexport) void RegisterClientResourceField(Field* f, int index, Runtime* data)
{
    RegisterFieldStub_140FB2D00(f, index, data, nullptr, nullptr);
}

static FORCEINLINE Runtime* Find(u64 key)
{
    for (unsigned i = 0; i < 64; ++i)
    {
        unsigned slot = ((key & 63u) + u16(i)) & 63;
        Runtime* item = (Runtime*)((u64)layouts_14D4ED1F0 + slot*sizeof(Runtime));
        if (layouts_14D4ED1F0[slot].key == key)
            return item;
        if (!item->key)
            break;
    }
    return nullptr;
}

static FORCEINLINE Runtime* Insert(u64 key)
{
    for (unsigned i = 0; i < 64; ++i)
    {
        unsigned slot = ((key & 63u) + u16(i)) & 63;
        if (!layouts_14D4ED1F0[slot].key)
        {
            Runtime* item = &layouts_14D4ED1F0[slot];
            item->key = key;
            return item;
        }
    }
    Error_140464C60("Out of room for settings layout runtime data (increase size of s_settingsLayoutRuntimeData)");
    return nullptr;
}
}
using namespace ClientResourceEvents;

// @decomp va=0x1405c2ef0 symbol=OnResource_1405C2EF0 status=cleaned name=OnClientResource subsys=client_entities
extern "C" DECOMP_NOINLINE void OnResource_1405C2EF0(void*, int event, u32 tag, Resource* resource, void*, void*, u64 key)
{
    switch (tag)
    {
    case 0x65666374:
        if (event == 16)
        {
            for (u64 i = 0; i != resource->count; ++i)
            {
                Effect* effect = resource->effects + i;
                Manager* manager = manager_14D4E6D68;
                u64 count = effect->count;
                for (u64 j = 0; j != count; ++j)
                    RegisterPart_140B107C0(manager->system, effect, effect->parts + j);
            }
        }
        break;
    case 0x73746773:
        Settings_1409EEC70(event, resource);
        break;
    case 0x73746c74:
        if (event == 4 || event == 16)
        {
            Runtime* item = Find(key);
            if (!item)
                item = Insert(key);
            item->used = 0;
            item->layout = resource;
            for (Field* f = item->fields; f; f = f->next)
                RegisterFieldStub_140FB2D00(f, 0, item, nullptr, nullptr);
            for (Cache* c = item->caches; c; c = c->next)
            {
                int available = sizes_14131FE48[item->layout->sizeClass] - item->used;
                if (available < c->size)
                    Error_140464C60("Not enough extra data in settings blocks for \"%s\" cache struct; check SettingsBlockExtraDataSize", item->layout->name);
                c->offset = item->used - available;
                item->used += c->size;
            }
            item->ready = true;
        }
        break;
    }
}
} // namespace src_m1

// --- Merged from zq2c_slider.cpp ---
namespace src_m2 {
namespace
{
struct Key
{
    byte pad[8];
    const char* text;
    const wchar_t* wideText;
    union
   
  {
        int integer;
        float number;
    };
    byte reserved[0xc];
    signed char type;
};

struct Panel;
struct PanelMethods
{
    void* pad00[0x170 / 8];
    Panel* (*GetParent)(Panel*);
    void* pad178[(0x1b0 - 0x178) / 8];
    void (*RegisterControl)(Panel*, Panel*);
    void* pad1b8[(0x7a8 - 0x1b8) / 8];
    void (*SetLabels)(Panel*, const char*, const char*);
    void* pad7b0[(0x7c0 - 0x7b0) / 8];
    void (*SetThumbWidth)(Panel*, int);
};
struct Panel
{
    PanelMethods* methods;
    byte pad008[0x350 - 8];
    bool modified;
};
extern "C" void Panel_ApplySettings_1404CA510(Panel*, Key*);
extern "C" float GetFloat_140474A20(Key*, const char*, float);
extern "C" const char* GetString_140474AE0(Key*, const char*, const char*);
extern "C" const char g_EmptyString_141324120[];
extern "C" void SetRange_140922910(Panel*, float, float, const char*, bool);
extern "C" const byte g_PanelType_1428825B0[];
extern "C" const byte g_PropertyPageType_1428870D8[];
extern "C" Panel* DynamicCast_14119FA5C(Panel*, int, const void*, const void*, int);
extern "C" Key* FindKey_1404744E0(Key*, const char*, bool);
extern "C" int ParseInt_1411ADD80(const char*);
extern "C" int ParseWideInt_1411ADD54(const wchar_t*);

static FORCEINLINE int GetInt(Key* settings, const char* name)
{
    const Key* key = FindKey_1404744E0(settings, name, false);
    if (key)
   
  {
        switch (key->type)
       
      {
        case 1:
            return ParseInt_1411ADD80(key->text);
        case 3:
            return static_cast<int>(key->number);
        case 5:
            return ParseWideInt_1411ADD54(key->wideText);
        case 7:
            break;
        default:
            return key->integer;
        }
    }
    return 0;
}
}

// @decomp va=0x140922a30 symbol=CvarSlider_ApplySettings status=cleaned name=CCvarSlider::ApplySettings subsys=client_entities
extern "C" void CvarSlider_ApplySettings(Panel* slider, Key* settings)
{
    Panel_ApplySettings_1404CA510(slider, settings);
    const char* left = GetString_140474AE0(settings, "leftText", nullptr);
    const char* right = GetString_140474AE0(settings, "rightText", nullptr);
    const int width = GetInt(settings, "thumbwidth");
    if (width)
    {
        slider->methods->SetThumbWidth(slider, width);
    }
    slider->methods->SetLabels(slider, left, right);
    if (slider->modified)
        return;
   
  {
        const float minimum = GetFloat_140474A20(settings, "minvalue", 0.0f);
        const float maximum = GetFloat_140474A20(settings, "maxvalue", 1.0f);
        const char* name = GetString_140474AE0(settings, "cvar_name", g_EmptyString_141324120);
        const bool allowOutOfRange = GetInt(settings, "allowoutofrange") != 0;
        SetRange_140922910(slider, minimum, maximum, name, allowOutOfRange);
    }
    if (slider->methods->GetParent(slider))
    {
        Panel* target;
        Panel* parent = slider->methods->GetParent(slider);
        if (DynamicCast_14119FA5C(parent, 0, g_PanelType_1428825B0, g_PropertyPageType_1428870D8, 0)
            && (parent = slider->methods->GetParent(slider), parent->methods->GetParent(parent)))
            {
            parent = slider->methods->GetParent(slider);
            auto* pageParent = parent->methods->GetParent(parent);
            target = reinterpret_cast<Panel*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(pageParent))));
        }
        else
        {
            target = slider->methods->GetParent(slider);
        }
        target->methods->RegisterControl(target, slider);
    }
}
} // namespace src_m2

// --- Merged from zq2c_trace_ignore_list.cpp ---
namespace src_m3 {
namespace ClientScriptTraceList
{
using namespace ScriptBinding;
struct List
{
    void** data;
    u8 pad[0x98];
    s64 count;
};
struct Filter { u8 pad[0x28]; List ignored; };
extern "C" Value g_null_142348B20;
extern "C" SQTypeTag g_entityTag_141F30CF0;
extern "C" int Next_141065D70(VM*);
extern "C" void AddToTail_1408FE730(List*);
static FORCEINLINE void PushRef(VM* vm, const Value& value)
{
    u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    Value& slot = *reinterpret_cast<Value*>(address);
    if (value.type & 0x08000000u)
        ++value.object->refs;
    ReplaceSlot(slot, value);
}
static FORCEINLINE void Pop(VM* vm, size_t count)
{
    do
    {
        u32 index = vm->top - 1;
        vm->top = index;
        Value& slot = vm->stack[index];
        u32 type = slot.type & 0x08000000u;
        slot.tag = 0x1000001;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(type)))
        {
            RefCounted* old = slot.object;
            slot.object = nullptr;
            if (--old->refs == 0)
                old->Release();
        }
        else
            slot.object = nullptr;
    } while (--count);
}
}
using namespace ClientScriptTraceList;

extern "C" __declspec(dllexport) void* KeepClientTraceCast(VM* vm, const Value* value, const SQTypeTag* tag)
{
    return CastType(vm, value, tag);
}

// @decomp va=0x1408b4b00 symbol=AddIgnoredEntities_1408B4B00 status=cleaned name=AddIgnoredEntities subsys=client_entities
extern "C" DECOMP_NOINLINE bool AddIgnoredEntities_1408B4B00(VM* vm, int index, Filter* filter)
{
    u32 top = vm->top;
    Value* stack = vm->stack;
    const Value& array = index >= 0 ? (vm->args - 1)[index] : stack[top + index];
    u64 address;
    _addcarry_u64(0, u64(top) * sizeof(Value), reinterpret_cast<u64>(stack), &address);
    Value& dest = *reinterpret_cast<Value*>(address);
    vm->top = top + 1;
    if (array.type & 0x08000000u)
        ++array.object->refs;
    ReplaceSlot(dest, array);
    PushRef(vm, g_null_142348B20);
    while (Next_141065D70(vm) >= 0)
    {
        Value arg = vm->stack[vm->top - 1];
        void* entity = CastType(vm, &arg, &g_entityTag_141F30CF0);
        if (!entity)
            return false;
        s64 pos = filter->ignored.count;
        AddToTail_1408FE730(&filter->ignored);
        filter->ignored.data[pos] = entity;
        Pop(vm, 2);
    }
    Pop(vm, 2);
    return true;
}
} // namespace src_m3

// --- Merged from zq2c_weapon_data.cpp ---
namespace src_m4 {
namespace
{
struct WeaponData
{
    u16 index;
};

struct Key
{
    const char* name;
    WeaponData* data;
};

struct Node
{
    u16 left, right, parent, tag;
    Key key;

    FORCEINLINE explicit Node(u16 parentIndex) : parent(parentIndex)
    {
        left = 0xffff;
        right = 0xffff;
        tag = 0;
    }
};

extern "C"
{
    extern bool (*g_Less_142327DE0)(const Key*, const Key*);
    extern Node* g_Nodes_142327DE8;
    extern u16 g_Root_142327E00, g_Count_142327E02;

    WeaponData* AllocateWeaponData_1408E37D0();
    const char* CopyWeaponName_1401B3310(const char*);
    u16 AllocTreeNode_1409013C0();
    void BalanceTree_140902AB0(void*, u16);
}

static DECOMP_NOINLINE Node* TreeLinks_1409015C0(void*, u16 index)
{
    struct Sentinel
    {
        u16 left, right, parent, color;

        Sentinel()
        {
            _ReadWriteBarrier();
            left = 0xffff;
            right = 0xffff;
            parent = 0xffff;
            color = 1;
        }
    };
    static Sentinel nil;
    return index == 0xffff ? reinterpret_cast<Node*>(&nil) : &g_Nodes_142327DE8[index];
}

static DECOMP_NOINLINE void BalanceWeaponTree_140902AB0(void*, u16 index)
{
    BalanceTree_140902AB0(nullptr, index);
}
}

// @decomp va=0x1408e39a0 symbol=FindOrAddWeaponData_1408E39A0 status=cleaned name=FindOrAddWeaponData subsys=client_entities
extern "C" DECOMP_NOINLINE u16 FindOrAddWeaponData_1408E39A0(const char* name)
{
    constexpr u16 invalid = 0xffff;
    Key key;
    if (name)
    {
        key.name = name;
        auto index = g_Root_142327E00;
        if (index != invalid)
        {
            do
            {
                if (g_Less_142327DE0(&key, &g_Nodes_142327DE8[index].key))
                {
                    index = TreeLinks_1409015C0(nullptr, index)->left;
                    continue;
                }
                if (!g_Less_142327DE0(&g_Nodes_142327DE8[index].key, &key))
                    break;
                index = TreeLinks_1409015C0(nullptr, index)->right;
            } while (index != invalid);
            if (index != invalid)
                return index;
        }
    }

    auto* data = AllocateWeaponData_1408E37D0();
    key.name = CopyWeaponName_1401B3310(name);
    key.data = data;
    auto index = g_Root_142327E00;
    u16 parent = invalid;
    bool left = false;
    while (index != invalid)
    {
        parent = index;
        if (g_Less_142327DE0(&key, &g_Nodes_142327DE8[index].key))
        {
            left = true;
            index = TreeLinks_1409015C0(nullptr, index)->left;
        }
        else
        {
            left = false;
            index = TreeLinks_1409015C0(nullptr, index)->right;
        }
    }

    const u16 added = AllocTreeNode_1409013C0();
    new (&g_Nodes_142327DE8[added]) Node(parent);
    _ReadWriteBarrier();
    if (parent != invalid)
    {
        Node& previous = static_cast<Node* volatile&>(g_Nodes_142327DE8)[parent];
        if (left)
            previous.left = added;
        else
            previous.right = added;
    }
    else
        g_Root_142327E00 = added;

    BalanceWeaponTree_140902AB0(nullptr, added);
    Node& stored = static_cast<Node* volatile&>(g_Nodes_142327DE8)[added];
    auto nameCopy = static_cast<volatile Key&>(key).name;
    ++g_Count_142327E02;
    stored.key.name = nameCopy;
    stored.key.data = static_cast<volatile Key&>(key).data;
    data->index = added;
    return added;
}
} // namespace src_m4

// --- Merged from zq2e_hud_count.cpp ---
namespace src_m5 {
namespace
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Slot2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc();
    return g_MemAlloc_14D40B538;
}
struct Panel {
    struct Methods {
        void* slots[193];
        bool (*Enabled)(Panel*);
    }* methods;
};
struct Time {
    byte pad[0x10];
    float current;
};
struct Text {
    u64 data[4];
};
extern "C" Time* globals_14171F448;
extern "C" void Assign_14047FA30(Text*, const char*, size_t);
extern "C" void* methods_141491BC0[];
struct Listener {
    struct Methods {
        void (*Destroy)(Listener*, int);
    }* methods;
    bool active;
    Listener* next;
    Listener* previous;
    Panel* panel;
    int type;
    Text text;
    float start, end;
    float from, to, limit;

    static FORCEINLINE void* operator new(size_t size)
    {
        return Memory()->Allocate(size);
    }

    FORCEINLINE Listener(Panel* target, const char* name, float a, float b, float duration)
    {
        active = true;
        next = nullptr;
        previous = nullptr;
        methods = reinterpret_cast<Methods*>(methods_141491BC0);
        panel = target;
        type = 45;
        Text* storage = &text;
        storage->data[0] = 0;
        storage->data[1] = 0;
        storage->data[2] = 0;
        storage->data[3] = 0;
        Assign_14047FA30(storage, name, name ? strlen(name) + 1 : 0);
        start = end = 0;
        from = a;
        to = b;
        limit = 3.402823466e+38F;
        start = globals_14171F448->current;
        end = duration + globals_14171F448->current;
    }
};
struct Hud {
    byte pad[0x28];
    Panel* panel;
    byte pad2[0x128];
    Listener* listener;
};
extern "C" Listener* head_14D4E6D00;
}

// @decomp va=0x14097e9b0 symbol=Hud_CountTo_14097E9B0 status=cleaned name=HudElement::AutoTextCountTo subsys=hud_and_rui
extern "C" void Hud_CountTo_14097E9B0(Hud* hud, const char* name, float from, float to, float duration)
{
    if (hud->listener)
    {
        hud->listener->methods->Destroy(hud->listener, 1);
        hud->listener = nullptr;
    }
    Panel* panel = hud->panel;
    if (panel && panel->methods->Enabled(panel))
        hud->listener = new Listener(panel, name, from, to, duration);
    auto entry = hud->listener;
    if (entry && !entry->next && !entry->previous && head_14D4E6D00 != entry)
    {
        if (head_14D4E6D00)
        {
            head_14D4E6D00->previous = entry;
            _ReadWriteBarrier();
        }
        entry->next = head_14D4E6D00;
        head_14D4E6D00 = entry;
    }
}
} // namespace src_m5

// --- Merged from zq2e_hud_highlight.cpp ---
namespace src_m6 {
namespace
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
};
struct Entity
{
    byte reserved[8];
    int handle;
};
struct Globals
{
    byte reserved[16];
    float time;
};
struct Entry
{
    int handle;
    float radiusSquared;
    int highlight;
    float expiration;
    bool active;
};
struct Panel
{
    byte reserved[0x2f0];
    Entry* entries;
    s64 capacity;
    s64 grow;
    int count;
};
extern "C" Allocator* g_pMemAlloc;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" Entry* Reallocate_140461330(void*, size_t);
extern "C" void ResetHighlight_1408AD630(int*);
extern "C" Globals* g_Globals_14171F448;

static FORCEINLINE void Reserve(Panel* panel, s64 required)
{
    if (required - panel->capacity <= 0)
        return;
    if (panel->grow < 0)
        return;

    unsigned __int64 result;
    long long capacity = panel->capacity;
    if (panel->grow)
    {
        capacity = required - 1;
        capacity = panel->grow - capacity % panel->grow;
        _addcarry_u64(0, capacity, required - 1, &result);
        capacity = result;
    }
    else
    {
        if (!capacity)
            capacity = 2;
        if (capacity < required)
        {
            do { capacity *= 2; } while (capacity < required);
            _ReadWriteBarrier();
        }
    }
    if (capacity < required)
    {
        if (!capacity && required < 0)
            capacity = -1;
        else
            while (capacity < required)
                capacity = (capacity + required) / 2;
    }
    panel->capacity = capacity;
    size_t bytes = capacity * sizeof(Entry);

    Entry*& storage = panel->entries;
    if (storage)
        panel->entries = Reallocate_140461330(storage, capacity * sizeof(Entry));
    else
    {
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        panel->entries = static_cast<Entry*>(g_pMemAlloc->Alloc(bytes));
    }
}
}

// @decomp va=0x140976650 symbol=Hud_AddHighlight_140976650 status=cleaned name=Hud_AddHighlight subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void Hud_AddHighlight_140976650(Panel* self, Entity* entity, float radius, float duration, bool active)
{
    Entry entry;
    entry.highlight = -1;
    float squared = radius * radius;
    entry.radiusSquared = squared;
    union { u32 handle; struct { u16 indexBits, serial; }; };
    handle = entity ? entity->handle : -1;
    float expiration = duration + g_Globals_14171F448->time;
    entry.handle = handle;
    entry.expiration = expiration;
    entry.active = active;
    int index = self->count;
    Reserve(self, index + 1);
    ++self->count;
    auto& out = self->entries[index];
    out.handle = handle;
    _WriteBarrier();
    out.radiusSquared = squared;
    out.highlight = -1;
    _WriteBarrier();
    out.expiration = expiration;
    out.active = active;
    ResetHighlight_1408AD630(&entry.highlight);
}
} // namespace src_m6

// --- Merged from zq2r_hud_init_script.cpp ---
namespace src_m7 {
namespace
{

struct SQRefCounted
{
    virtual void Dtor0() = 0;
    virtual void Release() = 0;
    u32 m_nRefCount; // +0x08
};

struct SQString : SQRefCounted
{
    u8    pad0c[0x14];
    void* m_pSharedState; // +0x28
};

struct SQObject
{
    u32   m_Type;   // +0x00
    s32   m_Pad04;  // +0x04
    union
    {
        s64           m_Raw64;
        s32           m_nInt;
        SQRefCounted* m_pRef;
    };              // +0x08
};

static_assert(sizeof(SQObject) == 0x10, "SQObject must be 0x10 bytes");

struct SQSharedState
{
    u8       pad00[0x4048];
    void*    m_pStringTable; // +0x4048
    u8       pad4050[0x98];
    SQObject m_Consts;       // +0x40e8
};

struct SQVM
{
    u8             pad00[0x60];
    SQSharedState* m_pSharedState; // +0x60
    u8             pad68[0x10];
    u32            m_nTop;         // +0x78
    u8             pad7c[0x0c];
    SQObject*      m_pStack;       // +0x88
    byte pad90[0x50];
    SQObject root;
};

extern "C" SQString* SQString_Create_140B34C60(void* pStringTable, const char* pszStr, s32 nLen);
extern "C" int SQ_NewSlot_141064250(SQVM* v, s32 idx);

FORCEINLINE void AssignObj(SQObject& dst, const SQObject& src)
{
    if (src.m_Type & 0x08000000)
        ++src.m_pRef->m_nRefCount;
    if (dst.m_Type & 0x08000000)
    {
        SQRefCounted* pOld = dst.m_pRef;
        dst = src;
        if (!--pOld->m_nRefCount)
            pOld->Release();
    }
    else
    {
        dst = src;
    }
}

FORCEINLINE void PushObj(SQVM* v, const SQObject& obj)
{
    u32 idx = v->m_nTop;
    v->m_nTop = idx + 1;
    AssignObj(v->m_pStack[idx], obj);
}

struct StringEntry { SQSharedState* state; SQString* string; SQObject obj; };
FORCEINLINE void PushStringInline(SQVM* v, const char* pszStr, StringEntry& entry)
{
    SQSharedState* ss = v->m_pSharedState;
    SQString* str = SQString_Create_140B34C60(ss->m_pStringTable, pszStr, -1);

    entry.state = ss;
    entry.string = str;
    auto& obj = entry.obj;
    obj.m_Type = 0x08000010;
    obj.m_Pad04 = 0;
    obj.m_pRef = str;
    entry.string->m_pSharedState = entry.state;
    ++obj.m_pRef->m_nRefCount;
    PushObj(v, obj);
    if (!--obj.m_pRef->m_nRefCount)
        obj.m_pRef->Release();
}

struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Slot2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_MemAlloc_14D40B538;
}

struct Script {
    void* methods;
    SQVM* vm;
    byte gap[0x28];
    int context;
};
struct Hud {
    void *head;
    s64 id;
    void* current;
    byte elements[0xfa00];
    int size;
    Script* script;
    int ui;
    void* data;
    s64 capacity, grow;
    int count;

    FORCEINLINE static void* operator new(size_t n) { return Memory()->Allocate(n); }
    FORCEINLINE Hud() {
        data = nullptr;
        capacity = 0;
        grow = 0;
        count = 0;
        head = nullptr;
        id = -1;
        script = nullptr;
        ui = 0;
        size = 0;
        current = nullptr;
    }
};
struct Context {
    byte pad[0x330];
    Hud* hud;
};
struct Handle {
    void* volatile value;
    int reserved;
    volatile unsigned type;
};
struct Layer {
    int count;
    u64 state;
    byte pad[0x1af40];
};
extern "C" Script* script_14D4D9700;
extern "C" Context* context_1693C2A98;
extern "C" byte descriptor_1423376F0[];
extern "C" void* Create_141056680(Script*, void*, Hud*, int);
extern "C" void Push_141059660(Script*, Handle*);
extern "C" Layer layers_1656057E8[8];
extern "C" int counter_165600FC0;
extern "C" int active_1656057D0[3];
extern "C" int timer_1656037C8[2];
extern "C" void* state_1656DD268;
extern "C" int last_1656DD2B0[2];
extern "C" byte pool_1656DD2B8[4096];
extern "C" int frame_14D4DCFF8;

static FORCEINLINE void Pop(SQVM* vm)
{
    auto top = vm->m_nTop - 1;
    vm->m_nTop = top;
    auto& value = vm->m_pStack[top];
    auto type = value.m_Type;
    value.m_Type = 0x1000001;
    value.m_Pad04 = 0;
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(type & 0x8000000))) {
        auto old = value.m_pRef;
        value.m_pRef = nullptr;
        if (!--old->m_nRefCount)
            old->Release();
    } else
        value.m_pRef = nullptr;
}
}

// @decomp va=0x14099b780 symbol=Hud_Init_14099B780 status=cleaned name=Hud::InitScript subsys=hud_and_rui
extern "C" void Hud_Init_14099B780()
{
    auto script = script_14D4D9700;
    auto hud = new Hud;
    struct Frame
    {
        StringEntry entry;
        Handle handle;
    } frame;
    Handle& handle = frame.handle;
    StringEntry& entry = frame.entry;
    handle.type = 0x230000;
    auto context = context_1693C2A98;
    context->hud = hud;
    context->hud->script = script;
    context->hud->ui = script->context == 2;
    handle.value = Create_141056680(script, descriptor_1423376F0, context->hud, 0xa008000);
    PushObj(script->vm, script->vm->root);
    PushStringInline(script->vm, "Hud", entry);
    u64 address;
    _addcarry_u64(0, u64(&handle), 0, &address);
    Push_141059660(script, reinterpret_cast<Handle*>(address));
    SQ_NewSlot_141064250(script->vm, -3);
    Pop(script->vm);

    layers_1656057E8[0].count = 0;
    layers_1656057E8[0].state = 0;
    layers_1656057E8[1].count = 0;
    layers_1656057E8[1].state = 0;
    layers_1656057E8[2].count = 0;
    layers_1656057E8[2].state = 0;
    layers_1656057E8[3].count = 0;
    layers_1656057E8[3].state = 0;
    layers_1656057E8[4].count = 0;
    layers_1656057E8[4].state = 0;
    layers_1656057E8[5].count = 0;
    layers_1656057E8[5].state = 0;
    layers_1656057E8[6].count = 0;
    layers_1656057E8[6].state = 0;
    layers_1656057E8[7].count = 0;
    layers_1656057E8[7].state = 0;

    counter_165600FC0 = 0;
    active_1656057D0[1] = active_1656057D0[2] = 0;
    timer_1656037C8[0] = timer_1656037C8[1] = 0;
    active_1656057D0[0] = 0;
    state_1656DD268 = nullptr;
    last_1656DD2B0[0] = last_1656DD2B0[1] = 0;
    memset(pool_1656DD2B8, 0, sizeof(pool_1656DD2B8));
    frame_14D4DCFF8 = 0;
}
} // namespace src_m7

namespace src_m0
{
// @decomp va=0x1408b2110 symbol=RelativePosition_1408B2110 status=cleaned name=RelativePosition subsys=client_entities
extern "C" DECOMP_NOINLINE Vector* RelativePosition_1408B2110(Vector* result, Vector* origin, Vector* parent, Vector* point)
{
    Matrix local, inverse;
    {
        Vector parentAngles = {parent->x, parent->y, parent->z};
        AngleMatrix_14042CFC0(&parentAngles, &local);
    }
    local.rows[0][3] = origin->x;
    local.rows[1][3] = origin->y;
    local.rows[2][3] = origin->z;
    Invert_14042B580(&local, &inverse);
    result->x = inverse.rows[0][0] * point->x + inverse.rows[0][1] * point->y + inverse.rows[0][2] * point->z + inverse.rows[0][3];
    result->y = inverse.rows[1][0] * point->x + inverse.rows[1][1] * point->y + inverse.rows[1][2] * point->z + inverse.rows[1][3];
    result->z = inverse.rows[2][0] * point->x + inverse.rows[2][1] * point->y + inverse.rows[2][2] * point->z + inverse.rows[2][3];
    return result;
}

extern "C" bool Intersect_14031B270(const Matrix*, const Vector*, const Vector*, const Matrix*, const Vector*, const Vector*, float);

// @decomp va=0x1408b6f00 symbol=IntersectOrientedBoxes_1408B6F00 status=cleaned name=IntersectOrientedBoxes subsys=client_entities
extern "C" DECOMP_NOINLINE bool IntersectOrientedBoxes_1408B6F00(const Vector* origin, const Vector* angles, const Vector* mins, const Vector* maxs,
    const Vector* otherOrigin, const Vector* otherAngles, const Vector* otherMins, const Vector* otherMaxs, float tolerance)
{
    Matrix first, second;
    Vector a = {angles->x, angles->y, angles->z};
    Vector b = {otherAngles->x, otherAngles->y, otherAngles->z};
    AngleMatrix_14042CFC0(&a, &first);
    first.rows[0][3] = origin->x;
    first.rows[1][3] = origin->y;
    first.rows[2][3] = origin->z;
    AngleMatrix_14042CFC0(&b, &second);
    second.rows[0][3] = otherOrigin->x;
    second.rows[1][3] = otherOrigin->y;
    second.rows[2][3] = otherOrigin->z;
    return Intersect_14031B270(&first, mins, maxs, &second, otherMins, otherMaxs, tolerance);
}
}

namespace src_m0
{
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" void Update_14061F810(u8*);

// @decomp va=0x1408b1e20 symbol=WorldToLocalPosition_1408B1E20 status=cleaned name=WorldToLocalPosition subsys=client_entities
extern "C" DECOMP_NOINLINE Vector WorldToLocalPosition_1408B1E20(u8* entity, const Vector* point)
{
    if (!entity)
    {
        Warning_1408DDB70("No entity given\n");
        return *point;
    }
    Update_14061F810(entity);
    Matrix inverse;
    Invert_14042B580(reinterpret_cast<const Matrix*>(entity + 0x870), &inverse);
    Vector result;
    result.x = inverse.rows[0][0] * point->x + inverse.rows[0][1] * point->y + inverse.rows[0][2] * point->z + inverse.rows[0][3];
    result.y = inverse.rows[1][0] * point->x + inverse.rows[1][1] * point->y + inverse.rows[1][2] * point->z + inverse.rows[1][3];
    result.z = inverse.rows[2][0] * point->x + inverse.rows[2][1] * point->y + inverse.rows[2][2] * point->z + inverse.rows[2][3];
    return result;
}
}
