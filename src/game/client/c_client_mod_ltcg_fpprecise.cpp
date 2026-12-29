// @decomp-flags /fp:precise
// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include <math.h>
#include <intrin.h>
#include "tier0/platform.h"
#include "mathlib/vector.h"
#include "vscript/script_numeric.h"
#include <wchar.h>

// --- Merged from c99a_hud_marker.cpp ---
namespace src_m0 {
namespace {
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
struct Time {
    byte pad[16];
    float current;
};
struct Random {
    struct Methods {
        void* slots[2];
        float (*Range)(Random*, float, float);
    }* methods;
};
extern "C" Time* time_14171F448;
extern "C" Random* random_14D415020;
extern "C" float minimum_163FEA524;
extern "C" float originX_167215060, originY_167215064, originZ_167215068;
struct Vector {
    float x, y, z;

    FORCEINLINE void Normalize()
    {
        float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(y*y + x*x + z*z)));
        float scale = 1.0f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(length), _mm_set_ss(minimum_163FEA524)));
        x *= scale;
        y *= scale;
        z *= scale;
    }
};
extern "C" Vector origins_164323548[];
extern "C" void* Realloc_140461330(void*, size_t);
struct Marker {
    float strength, end, start;
    Vector direction;
};
struct Hud {
    byte pad[0x284];
    float spread;
    byte pad2[0x1c];
    float duration;
    byte pad3[0x28];
    Marker* data;
    s64 capacity;
    s64 grow;
    int count;
    byte pad4[0x24];
    int client;

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            s64 prior = nNewSize - 1;
            nGrowSize -= prior % nGrowSize;
            unsigned __int64 val;
            _addcarry_u64(0, nGrowSize, prior, &val);
            nAllocationCount = val;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = 2;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (grow < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(capacity, grow, nAllocationRequested);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        capacity = nNew;
        Marker*& storage = data;
        if (storage)
            data = static_cast<Marker*>(Realloc_140461330(data, capacity * sizeof(Marker)));
        else
        {
            size_t bytes = nNew * sizeof(Marker);
            data = static_cast<Marker*>(Memory()->Allocate(bytes));
        }
    }
};
}

// @decomp va=0x1409762f0 symbol=Hud_Marker_1409762F0 status=cleaned name=HudElement::AddMarker subsys=hud_and_rui
extern "C" void Hud_Marker_1409762F0(Hud* self, const Vector* position, float strength)
{
    if (originX_167215060 == position->x && originY_167215064 == position->y && originZ_167215068 == position->z)
        return;
    Marker marker;
    marker.strength = strength;
    marker.start = time_14171F448->current;
    marker.end = marker.start + self->duration;
    const Vector& origin = origins_164323548[self->client];
    Vector direction;
    direction.x = position->x - origin.x;
    direction.y = position->y - origin.y;
    direction.z = position->z - origin.z;
    float l2 = direction.y * direction.y;
    l2 += direction.x * direction.x;
    l2 += direction.z * direction.z;
    float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(l2)));
    float scale = 1.0f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(length), _mm_set_ss(minimum_163FEA524)));
    direction.x = direction.x * scale + random_14D415020->methods->Range(random_14D415020, -self->spread, self->spread);
    direction.y = direction.y * scale + random_14D415020->methods->Range(random_14D415020, -self->spread, self->spread);
    direction.z = direction.z * scale + random_14D415020->methods->Range(random_14D415020, -self->spread, self->spread);
    marker.direction = direction;
    marker.direction.Normalize();
    int index = self->count;
    s64 needed = index + 1;
    if (needed - self->capacity > 0)
        self->EnsureCapacity(needed);
    ++self->count;
    self->data[index] = marker;
}
} // namespace src_m0

// --- Merged from fc3_screen_project.cpp ---
namespace src_m1 {
// Projects a world-space position to screen coordinates, handling letterbox/aspect scaling.

namespace
{
struct DisplayInfo
{
    byte pad_00[0x10];
    float m_flAspect; // +0x10
};

struct VGuiSurface
{
    struct VTable
    {
        void* pad[0x1a8 / 8];
        void (*GetScreenSize)(VGuiSurface*, int& w, int& h);
    }* vtable;
};

struct MaterialSystem
{
    struct VTable
    {
        void* pad[0x1d8 / 8];
        const DisplayInfo* (*GetDisplayInfo)(MaterialSystem*);
    }* vtable;
};

struct FlagBox
{
    bool val;
    byte pad[7];
};

extern "C" byte g_bUseOverride_16447F760;
extern "C" byte g_bLetterbox_14D415264;
extern "C" int g_nViewMode_14171FDAC;
extern "C" int g_nOverrideW_16859ABF8;
extern "C" int g_nOverrideH_16859ABFC;
extern "C" void* g_pLetterboxObj_14D474DF0;
extern "C" VGuiSurface* g_pVGuiSurface_14D40B3B0;
extern "C" MaterialSystem* g_pMatSys_14D40B378;

extern "C" bool View_GetAspectExt_14074C640(bool* flag, float* scale, int* outH, int* outH2);
extern "C" int ProjectPoint_1405C3890(int* outX, int* outY, const Vector* worldPos, int w, int h, int offX, int offY);

static DECOMP_NOINLINE bool View_GetAspect_14074C640(void* unused, bool* flag, float* scale, int* outH, int* outH2)
{
    (void)unused;
    return View_GetAspectExt_14074C640(flag, scale, outH, outH2);
}

static FORCEINLINE void GetViewportSize(int& w, int& h)
{
    if ((g_bUseOverride_16447F760 & 1) || (g_bLetterbox_14D415264 && g_pLetterboxObj_14D474DF0))
    {
        w = g_nOverrideW_16859ABF8;
        h = g_nOverrideH_16859ABFC;
    }
    else
    {
        g_pVGuiSurface_14D40B3B0->vtable->GetScreenSize(g_pVGuiSurface_14D40B3B0, w, h);
    }
}
}

extern "C" __declspec(dllexport) bool KeepViewGetAspect_14074C640(void* unused, bool* flag, float* scale, int* outH, int* outH2)
{
    return View_GetAspect_14074C640(unused, flag, scale, outH, outH2);
}

// @decomp va=0x1405c3970 symbol=WorldToScreenScaled_1405C3970 status=cleaned name=sub_1405c3970 subsys=client_entities
extern "C" DECOMP_NOINLINE bool WorldToScreenScaled_1405C3970(const Vector* worldPos, int* outX, int* outY, FlagBox flag)
{
    Vector pos = *worldPos;
    int screenW, screenH;
    int offY = 0;
    int offX = 0;

    if (((g_bUseOverride_16447F760 & 1) || (g_bLetterbox_14D415264 && g_pLetterboxObj_14D474DF0)) && g_nViewMode_14171FDAC != 1)
    {
        GetViewportSize(screenW, screenH);

        flag.val = false;
        float scale = 1.0f;
        int aspectH;
        if (View_GetAspect_14074C640(nullptr, &flag.val, &scale, &aspectH, &aspectH))
        {
            float targetAspect = g_pMatSys_14D40B378->vtable->GetDisplayInfo(g_pMatSys_14D40B378)->m_flAspect * scale;
            float screenAspect = static_cast<float>(screenW) / static_cast<float>(screenH);
            if (targetAspect / screenAspect > 1.0f)
            {
                int newH = static_cast<int>(static_cast<float>(screenW) / targetAspect);
                offY = (screenH - newH) / 2;
                screenH = newH;
            }
            else
            {
                int newW = static_cast<int>(static_cast<float>(screenH) * targetAspect);
                offX = (screenW - newW) / 2;
                screenW = newW;
            }
        }
    }
    else
    {
        g_pVGuiSurface_14D40B3B0->vtable->GetScreenSize(g_pVGuiSurface_14D40B3B0, screenW, screenH);
    }

    if (ProjectPoint_1405C3890(outX, outY, &pos, screenW, screenH, offX, offY) != 0)
    {
        *outX = -640;
        *outY = -640;
        return false;
    }
    return true;
}
} // namespace src_m1

// --- Merged from zqsl_community_list.cpp ---
namespace src_m2 {
namespace
{
struct Object { void** methods; };
template<int Offset, class R, class... Args>
static FORCEINLINE R Call(Object* obj, Args... args)
{
    return reinterpret_cast<R (*)(Object*, Args...)>(obj->methods[Offset / 8])(obj, args...);
}
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Slot2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}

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

struct List : Object
{
    byte pad[0x423 - 8];
    char name[32];
};

extern "C"
{
    extern Object* g_Schemes_14D40B3A8;
    void ApplyBase_1404B5A50(List*, KeyValues*);
    // This fixed-size copy passes 32 in R8D, zero-extending the count to size_t.
    char* Copy_1411BD6D0(char*, const char*, unsigned);
    int Compare_140466D30(const char*, const char*);
    Object* CreateImages_1404A8F30(void*);
    __declspec(noalias) void AppendImage_1401E97E0(Object*, Object**);
}

static FORCEINLINE int Column(List* list, KeyValues* settings, const char* key, int fallback)
{
    Object* schemes = g_Schemes_14D40B3A8;
    KeyValues* value = FindKey_1404744E0(settings, key, false);
    int width = value ? ReadInt(value) : fallback;
    void** methods = schemes->methods;
    return reinterpret_cast<int (*)(Object*, int, int)>(methods[15])(schemes, Call<0xd0, int>(list), width);
}

static FORCEINLINE void SetIcon(List* list, const char* path, int width)
{
    void* memory = Memory()->Allocate(0x28);
    Object* images = memory ? CreateImages_1404A8F30(memory) : nullptr;
    Object* image = Call<0x38, Object*>(g_Schemes_14D40B3A8, path, false);
    Call<0x20, void>(image, width, width);
    Object* slot = image;
    AppendImage_1401E97E0(images, &slot);
    Call<0x8d8, void>(list, images, true);
}
}

// @decomp va=0x140937390 symbol=CommunitySettings_140937390 status=cleaned name=CCommunityList::ApplySettings subsys=client_entities
extern "C" DECOMP_NOINLINE void CommunitySettings_140937390(List* list, KeyValues* settings)
{
    ApplyBase_1404B5A50(list, settings);
    Copy_1411BD6D0(list->name, GetString_140474AE0(settings, "listName", ""), 32);
    list->name[31] = 0;
    if (!Compare_140466D30(list->name, "mycommunities"))
    {
        int active = Column(list, settings, "activeColumnWidth", 32);
        int name = Column(list, settings, "nameColumnWidth", 250);
        int happyHour = Column(list, settings, "happyHourColumnWidth", 280);
        int online = Column(list, settings, "onlinePlayersColumnWidth", 200);
        SetIcon(list, "ui/menu/main_menu/currently_selected", active);
        Call<0x778, void>(list, 0, "active", "", active, 4);
        Call<0x778, void>(list, 1, "displayName", "#COMMUNITY_NAME_LABEL_SHORT", name, 0);
        Call<0x778, void>(list, 2, "tth", "#COMMUNITY_HAPPYHOUR_LABEL", happyHour, 0);
        Call<0x778, void>(list, 3, "count", "#COMMUNITY_ONLINE", online, 0);
        Call<0x7f0, void>(list, 0, false);
        Call<0x7f0, void>(list, 1, false);
        Call<0x7f0, void>(list, 2, false);
        Call<0x7f0, void>(list, 3, false);
        Call<0x7c0, void>(list, 0, 5);
        Call<0x7c0, void>(list, 1, 3);
        Call<0x7c0, void>(list, 2, 3);
        Call<0x7c0, void>(list, 3, 5);
    }
    else if (!Compare_140466D30(list->name, "browsecommunities"))
    {
        int verified = Column(list, settings, "verifiedColumnWidth", 32);
        int name = Column(list, settings, "nameColumnWidth", 250);
        int members = Column(list, settings, "totalMembersColumnWidth", 200);
        SetIcon(list, "ui/menu/main_menu/verified_community", verified);
        Call<0x778, void>(list, 0, "verified", "#COMMUNITY_VERIFIED_LABEL_SHORT", verified, 4);
        Call<0x778, void>(list, 1, "displayName", "#COMMUNITY_NAME_LABEL_SHORT", name, 0);
        Call<0x778, void>(list, 2, "count", "#COMMUNITY_ACTIVE_MEMBERS", members, 0);
        Call<0x7f0, void>(list, 0, false);
        Call<0x7f0, void>(list, 1, false);
        Call<0x7f0, void>(list, 2, false);
        Call<0x7c0, void>(list, 0, 5);
        Call<0x7c0, void>(list, 1, 3);
        Call<0x7c0, void>(list, 2, 5);
    }
}
} // namespace src_m2

// --- Merged from zqsl_fadeentity.cpp ---
namespace src_m3 {
using namespace ScriptNumeric;

namespace
{
extern "C" void TypeName_14109AED0(VM*, Value*, Value*);
extern "C" int Error_1410833A0(VM*, const char*, ...);
static FORCEINLINE void StringArgument(VM* vm, Value* arg, const char** text, Value& type)
{
    if (arg->type != 0x08000010)
    {
        type.tag = 0x1000001;
        type.object = reinterpret_cast<RefCounted*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(0)));
        TypeName_14109AED0(vm, arg, &type);
        Error_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", type.stringObject + 64);
        if ((type.type & 0x8000000) && --type.object->refs == 0)
            type.object->Release();
    }
    else
        *text = arg->stringObject + 64;
}

struct Entity { byte pad[0x38]; int id; };
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" Entity* Resolve_141056980(VM*, Value*, const void*);
extern "C" const byte entityType_141F30CF0[];
extern "C" const char* Name_1407DC230(Entity*);
extern "C" volatile int mode_1655B9644;
extern "C" int index_1655B9660;
struct SoundEntry
{
    unsigned next;
    unsigned reserved;
    u64 nameHash;
    byte data[32];
};
extern "C" u32 g_SoundBuckets_14D4E0AE8[4096];
extern "C" SoundEntry* g_SoundEntries_14D4E4AE8;
extern "C" u64 g_SoundName_1655B9658;

static DECOMP_NOINLINE void SoundName_14095B480(const char* name)
{
    if (!*name)
    {
        g_SoundName_1655B9658 = 1;
        return;
    }

    u64 hash = 0xcbf29ce484222325ull;
    for (; *name; ++name)
    {
        byte c = byte(*name);
        if (c >= 'A' && c <= 'Z')
            c += 'a' - 'A';
        else if (c == '.')
            c = '_';
        hash = (hash * 0x100000001b3ull) ^ c;
    }
    SoundEntry* entry = &g_SoundEntries_14D4E4AE8[g_SoundBuckets_14D4E0AE8[hash & 4095]];
    while (entry->nameHash != hash)
    {
        if (!entry->next)
        {
            g_SoundName_1655B9658 = 2;
            return;
        }
        entry = &g_SoundEntries_14D4E4AE8[entry->next];
    }
    g_SoundName_1655B9658 = reinterpret_cast<u64>(&entry->nameHash);
}

extern "C" u64 Dispatch_140956660(int);
}

// @decomp va=0x1409a7c60 symbol=Hud_Fade_1409A7C60 status=cleaned name=Script::FadeOutSoundOnEntity subsys=hud_and_rui
extern "C" int Hud_Fade_1409A7C60(VM* vm)
{
    const char* function = "FadeOutSoundOnEntity";
    int count = int(vm->top) - *reinterpret_cast<int*>(vm->pad + 0x54) - 1;
    if (count != 3)
    {
        Warning_1408DDB70("%s: Wrong number of arguments (wanted %d, got %d.)\n", function, 3, count);
        return -1;
    }
    Value arg;
    auto raw = _mm_loadu_ps(reinterpret_cast<const float*>(vm->args + 1));
    _mm_storeu_ps(reinterpret_cast<float*>(&arg), raw);
    Entity* entity = _mm_cvtsi128_si32(_mm_castps_si128(raw)) == 0x1000001 ? nullptr : Resolve_141056980(vm, &arg, entityType_141F30CF0);
    if (!entity)
    {
        Warning_1408DDB70("%s - null entity", function);
        return -1;
    }
    // The VM signals a type error before assigning the string on invalid input.
    const char* sound;
    StringArgument(vm, &vm->args[2], &sound, arg);
    if (!*sound)
    {
        Warning_1408DDB70("%s: Sound name was empty string! Associated entity debugName is '%s'\n", function, Name_1407DC230(entity));
        return -1;
    }
    // The binding requires a numeric time argument.
    float fadeTime;
    auto& time = vm->args[3];
    if (time.type & 0x4000000)
        fadeTime = time.type == 0x5000002 ? float(time.integer) : time.number;
    if (0.0f > fadeTime)
    {
        Warning_1408DDB70("%s - fadeTime %g out of bounds (< 0.0)", function, fadeTime);
        return -1;
    }
    mode_1655B9644 = 3;
    index_1655B9660 = static_cast<volatile Entity*>(entity)->id;
    SoundName_14095B480(sound);
    Dispatch_140956660(2);
    return 0;
}
} // namespace src_m3

// --- Merged from zqsl_footeritem.cpp ---
namespace src_m4 {
namespace
{
struct Object { void** methods; };
template<int Offset, class R, class... Args>
static FORCEINLINE R Call(Object* obj, Args... args)
{
    return reinterpret_cast<R (*)(Object*, Args...)>(obj->methods[Offset / 8])(obj, args...);
}
struct Layout
{
    byte pad[0xcc];
    int start;
    byte rest[8];
};
struct Panel : Object
{
    byte pad[0x714 - 8];
    int index;
    Layout layouts[3];
    byte gap[0x9d0 - 0x718 - 3 * 0xd8];
    int iconFont, textFont;
    byte gap2[0xc];
    int iconGap, unused, spacing, rowHeight;
    int reserved;
    unsigned foreground, altForeground;
};

extern "C"
{
    extern Object* g_Localize_14D40B388;
    extern Object* g_Surface_14D40B3B0;
    extern Object* g_Panels_14D40B358;
    extern Object* g_Engine_14D415040;
}

static FORCEINLINE int Width(Panel* panel)
{
    int width, height;
    Object* panels = g_Panels_14D40B358;
    void** methods = panels->methods;
    reinterpret_cast<void (*)(Object*, void*, int*, int*)>(methods[12])(panels, Call<0, void*>(panel), &width, &height);
    return width;
}
}

// @decomp va=0x14093ed00 symbol=FooterItem_14093ED00 status=cleaned name=DrawFooterItem subsys=client_entities
extern "C" DECOMP_NOINLINE void FooterItem_14093ED00(Panel* panel, int* x, int* y, const char* icon, const char* label, bool nextRow)
{
    Layout& layout = panel->layouts[panel->index];
    int iconLength = 0;
    int font = panel->textFont;
    wchar_t iconBuffer[128] = {};
    const wchar_t* glyph = nullptr;
    if (icon)
    {
        glyph = Call<0x58, const wchar_t*>(g_Localize_14D40B388, icon);
        if (!glyph)
        {
            iconLength = Call<0x68, s64>(g_Localize_14D40B388, icon, iconBuffer, sizeof(iconBuffer));
            glyph = iconBuffer;
        }
        else
            iconLength = int(wcslen(glyph));
    }
    int screenWidth, screenHeight;
    Call<0x1a8, void>(g_Surface_14D40B3B0, &screenWidth, &screenHeight);
    int iconWidth = 0, iconHeight = 0;
    if (glyph)
        Call<0x2e8, void>(g_Surface_14D40B3B0, panel->iconFont, glyph, &iconWidth, &iconHeight);
    int advance = iconWidth + panel->iconGap;
    int textWidth = 0, textHeight = 0;
    const wchar_t* text = reinterpret_cast<const wchar_t*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(0)));
    int length = 0;
    wchar_t textBuffer[256];
    if (label && *label)
    {
        text = Call<0x58, const wchar_t*>(g_Localize_14D40B388, label);
        if (!text)
        {
            Call<0x68, s64>(g_Localize_14D40B388, label, textBuffer, sizeof(textBuffer));
            text = textBuffer;
        }
        length = int(wcslen(text));
        Call<0x2e8, void>(g_Surface_14D40B3B0, font, text, &textWidth, &textHeight);
        advance += textWidth + panel->spacing;
    }
    if (*x != layout.start && (nextRow || *x + advance > Width(panel)))
    {
        *x = layout.start;
        *y += panel->rowHeight;
    }
    if (glyph)
    {
        Call<0xb0, void>(g_Surface_14D40B3B0, panel->iconFont);
        Call<0xd0, void>(g_Surface_14D40B3B0, *x, *y);
        Call<0xc8, void>(g_Surface_14D40B3B0, 255, 255, 255, 255);
        Call<0xf0, void>(g_Surface_14D40B3B0, glyph, s64(iconLength));
    }
    if (text)
    {
        int left = *x + panel->iconGap + iconWidth;
        Call<0xb0, void>(g_Surface_14D40B3B0, font);
        Call<0xd0, void>(g_Surface_14D40B3B0, left, *y);
        const char* level = Call<0x690, const char*>(g_Engine_14D415040);
        unsigned color = level && *level && !Call<0x818, bool>(g_Engine_14D415040) ? panel->altForeground : panel->foreground;
        Call<0xc0, void>(g_Surface_14D40B3B0, color);
        Call<0xf0, void>(g_Surface_14D40B3B0, text, s64(length));
    }
    *x += advance;
}
} // namespace src_m4

// --- Merged from zqsl_gridbuttons.cpp ---
namespace src_m5 {
namespace
{
struct Object { void** methods; };
template<int Offset, class R, class... Args>
static FORCEINLINE R Call(Object* obj, Args... args)
{
    return reinterpret_cast<R (*)(Object*, Args...)>(obj->methods[Offset / 8])(obj, args...);
}
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Slot2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}



struct Button : Object
{
    byte padding[0x770];
    int index;
};

struct Grid : Object
{
    byte padding[0x2d0];
    Button** data;
    s64 capacity, grow;
    int count;
    Object* parent;
    byte gap[8];
    void* style;
    int rows, columns, spacing, left, right, width, height;
    int unused, selection;
    byte gap2[0x350 - 0x334];
    bool flags;

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            s64 prior = nNewSize - 1;
            nAllocationCount = prior - prior % nGrowSize + nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = 4;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (grow < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(capacity, grow, nAllocationRequested);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        capacity = nNew;
        Button**& storage = data;
        if (storage)
            data = static_cast<Button**>(Memory()->Reallocate(storage, capacity * sizeof(Button*)));
        else
        {
            size_t bytes = nNew * sizeof(Button*);
            data = static_cast<Button**>(Memory()->Allocate(bytes));
        }
    }
};


extern "C"
{
    void Width_1404C8CD0(Grid*, int);
    void Height_1404C8D80(Grid*, int);
    void Format_14047CBE0(char*, int, const char*, ...);
    Button* Create_14092EA00(void*, Object*, const char*, int, bool);
    void Apply_140938EE0(Button*, void*);
    void Up_1404D3730(Button*, Button*);
    void Down_1404D37B0(Button*, Button*);
    void Left_1404D3830(Button*, Button*);
    void Right_1404D38B0(Button*, Button*);
}
}

// @decomp va=0x14092fde0 symbol=ResizeGrid_14092FDE0 status=cleaned name=ResizeButtonGrid subsys=client_entities
extern "C" DECOMP_NOINLINE void ResizeGrid_14092FDE0(Grid* grid, int limit, int rows, int columns)
{
    while (grid->count > limit)
    {
        Button* button = grid->data[static_cast<volatile int&>(grid->count) - 1];
        if (button)
            Call<0x128, void>(button, 1);
        --grid->count;
        _ReadWriteBarrier();
    }
    if (rows > 0 && columns > 0)
    {
        grid->rows = rows;
        grid->columns = columns;
        Width_1404C8CD0(grid, grid->width * columns + (columns - 1) * grid->spacing + grid->right + grid->left);
        Height_1404C8D80(grid, grid->height * grid->rows + (grid->rows - 1) * grid->spacing);
    }
    while (grid->count < limit)
    {
        char name[32];
        Format_14047CBE0(name, sizeof(name), "GridButton%d", grid->count);
        void* memory = Memory()->Allocate(0x780);
        Button* button = memory ? Create_14092EA00(memory, grid->parent, name, grid->count, grid->flags) : nullptr;
        Apply_140938EE0(button, grid->style);
        Call<0x1b0, void>(button, grid);
        if (!grid->count)
            Call<0x248, void>(button, 1);
        else
        {
            int index = button->index;
            if (index / grid->columns >= 1)
            {
                Up_1404D3730(button, grid->data[index - grid->columns]);
                Down_1404D37B0(grid->data[index - grid->columns], button);
            }
            if (index % grid->columns)
            {
                Left_1404D3830(button, grid->data[index - 1]);
                Right_1404D38B0(grid->data[index - 1], button);
            }
        }
        int old = grid->count;
        s64 increase = old + 1 - grid->capacity;
        if (increase > 0)
            grid->EnsureCapacity(grid->capacity + increase);
        ++grid->count;
        grid->data[old] = button;
    }
    grid->selection = -1;
    Call<0x240, void>(grid, 0, 0);
}
} // namespace src_m5

// --- Merged from zqsl_panelfade.cpp ---
namespace src_m6 {
namespace
{
struct Object { void** methods; };
template<int Offset, class R, class... Args>
static FORCEINLINE R Call(Object* obj, Args... args)
{
    return reinterpret_cast<R (*)(Object*, Args...)>(obj->methods[Offset / 8])(obj, args...);
}
struct Panel
{
    byte pad[0x204];
    float alpha;
    byte gap[0x350 - 0x208];
    float delay;
    bool reset;
    byte gap2[0x370 - 0x355];
    int frames;
    int unused;
    bool blocked;
};
struct Timer
{
    byte pad[0x27c];
    float time;
    byte gap[0x308 - 0x280];
    int state;
};
struct Player { byte pad[0x310]; s64 handle; };
struct Item { byte pad[0x788]; int id; };
struct ConVar { byte pad[0x68]; float value; };
extern "C"
{
    extern int g_Delay_14D410874, g_Count_1655B4860, g_Item_14D4DCFBC;
    extern Object** g_Listeners_1655B4848;
    extern Player* g_Player_14D4DCFE8;
    extern Object *g_Lookup_14D40B3C0, *g_Query_14D40B358, *g_Engine_14D40B390, *g_Status_14D4DCFA0;
    extern byte g_Context_167F4FAF0[];
    extern bool g_Show_1427D7D78, g_Visible_1427D7D80;
    extern int g_Initial_1427D7D74;
    extern float g_Start_1696E9B90;
    extern ConVar* g_Duration_142333208;
    double Time_140466C00();
    Timer* GetTimer_1404847A0();
    bool Enabled_1404875A0(Timer*);
    void SetActive_140486BD0(Timer*, bool);
    void SetVisible_140487110(Timer*, bool);
    void Tick_140484EE0(Timer*);
    void Update_140939A50();
    void Refresh_14092B7D0(Panel*);
    void Preload_140341700(const char*, const char*, bool);
    int State_14092B210(Panel*);
}
}

// @decomp va=0x14092b9b0 symbol=UpdatePanel_14092B9B0 status=cleaned name=UpdatePanelFade subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdatePanel_14092B9B0(Panel* self)
{
    if (g_Delay_14D410874 > 0)
        --g_Delay_14D410874;
    float now = float(Time_140466C00());
    Timer* timer = GetTimer_1404847A0();
    timer->time = now;
    if (Enabled_1404875A0(timer) && timer->state)
    {
        SetActive_140486BD0(timer, true);
        SetVisible_140487110(timer, true);
        Tick_140484EE0(timer);
    }
    SetActive_140486BD0(timer, false);
    SetVisible_140487110(timer, false);
    int i = 0;
    if (i < g_Count_1655B4860)
    {
        u64 offset;
        _addcarry_u64(0, 0, 0, &offset);
        do
        {
            Call<0, void>(*reinterpret_cast<Object**>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(offset)) +
                reinterpret_cast<u64>(g_Listeners_1655B4848)));
            ++i;
            offset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(offset + sizeof(Object*)));
        } while (i < g_Count_1655B4860);
    }
    Update_140939A50();
    if (g_Item_14D4DCFBC)
    {
        s64 handle = g_Player_14D4DCFE8->handle;
        void* object;
        Item* item;
        if (handle == -1 || !(object = Call<0x98, void*>(g_Lookup_14D40B3C0, handle)) ||
            !(item = Call<0x270, Item*>(g_Query_14D40B358, object, g_Context_167F4FAF0)) ||
            item->id != g_Item_14D4DCFBC)
            g_Item_14D4DCFBC = 0;
    }
    if (self->frames)
    {
        --self->frames;
        if (!self->blocked && !self->frames)
        {
            Refresh_14092B7D0(self);
            if (Call<0x280, bool>(g_Engine_14D40B390))
                Preload_140341700("vpk/client_mp_common.bsp", nullptr, false);
        }
    }
    bool show = true;
    if (self->reset)
    {
        show = false;
        self->reset = false;
        g_Visible_1427D7D80 = false;
    }
    int target = show ? 255 : 1;
    if (g_Show_1427D7D78 != show)
    {
        if (!g_Visible_1427D7D80 && !show)
            self->alpha = 1.0f;
        g_Start_1696E9B90 = float(Time_140466C00());
        if (show)
        {
            g_Start_1696E9B90 += self->delay;
            self->delay = 0;
        }
        g_Show_1427D7D78 = show;
        g_Initial_1427D7D74 = int(self->alpha);
    }
    if (g_Start_1696E9B90 > 0)
    {
        float duration = g_Duration_142333208->value;
        float elapsed = float((Time_140466C00() - g_Start_1696E9B90) / duration);
        int alpha = int((1.0 - elapsed) * float(g_Initial_1427D7D74) + float(target) * elapsed);
        alpha = alpha < 255 ? alpha : 255;
        alpha = alpha > 1 ? alpha : 1;
        if (alpha == target)
            g_Start_1696E9B90 = 0;
        self->alpha = float(alpha);
    }
    if (State_14092B210(self) == 2)
        self->alpha = 255;
    g_Visible_1427D7D80 = g_Status_14D4DCFA0 && Call<0x18, bool>(g_Status_14D4DCFA0);
}
} // namespace src_m6

// --- Merged from zqsp_scroll.cpp ---
namespace src_m7 {
namespace
{
struct ScrollBarSlider;
struct RuiScrollBar
{
    struct Methods
    {
        void* (*Handle)(RuiScrollBar*);
    }* methods;
    byte base[0x30 - 8];
    struct State
    {
        byte reserved[0x78];
        bool active;
    }* state;
    byte pad[0x98 - 0x38];
    volatile int flags;
    byte reserved[0x280 - 0x9c];
    ScrollBarSlider* slider;
};
struct PanelManager
{
    struct Methods
    {
        void* slots[11];
        void (*SetSize)(PanelManager*, void*, int, int);
    }* methods;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
};
extern "C" Allocator* Memory_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" PanelManager* PanelManager_14D40B358;
extern "C" void PanelInit_1404C1920(void*, void*, const char*);
extern "C" void SetSlider_140939850(RuiScrollBar*, ScrollBarSlider*);
struct Messages;
struct Handler
{
    void (*invoke)();
    int offset, index, delta;
};
struct Message
{
    const char* name;
    int symbol;
    Handler handler;
    int count;
    int type;
    const char* argument;
    int argumentSymbol;
    int padding;
    const char* argument2;
    size_t argumentSymbol2;
    int type2;
};
extern "C" void OnMoved_1409510E0();
extern "C" void OnReleased_1409510EC();
extern "C" void RegisterMessage_1402227B0(Messages*, const Message&);
static bool g_MovedRegistered_1696E9BA1;
static bool g_ReleasedRegistered_1696E97DE;
extern "C" RuiScrollBar::Methods Methods_14148B148;

using ClassNameFn = const char* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    ClassNameFn className;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    ClassNameFn className;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    ClassNameFn className;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

extern "C" const char* ClassName_14092E670();
static bool g_MessagesRegistered_1696E97EC;
static bool g_AnimationsRegistered_1696E9B80;
static bool g_VariablesRegistered_1696E9B59;

struct ScrollBarSlider;
struct Methods
{
    void* slots[5];
    void (*Repaint)(ScrollBarSlider*);
    void* slots2[75];
    void (*Size)(ScrollBarSlider*, int&, int&);
    void* unused[167];
    void (*Show)(ScrollBarSlider*, bool);
};
struct Color
{
    byte r, g, b, a;
    Color& operator=(const Color& src)
    {
        *reinterpret_cast<unsigned*>(this) = *reinterpret_cast<const unsigned*>(&src);
        return *this;
    }
};
struct Drag
{
    byte pad[0x78];
    bool enabled;
};
struct ScrollBarSlider
{
    Methods* methods;
    byte pad[0x28];
    Drag* drag;
    byte pad2[0x243];
    bool vertical, dragging, active;
    int thumb[2];
    byte pad3[0x10];
    int range[2];
    int value, window, offset, step;
    void* track;
    void* knob;
    void* border;
    Color colors[2];
};
extern "C" Methods g_Methods_14138B118;
extern "C" const char* ClassName_1404E50D0();
static bool g_MessagesRegistered_1696CCB44;
static bool g_AnimationsRegistered_1696CCB29;
static bool g_VariablesRegistered_1696CCB30;
}

static DECOMP_NOINLINE ScrollBarSlider* ScrollBarSlider_Init_1404E50E0(ScrollBarSlider* self, void*, const char* name, bool vertical)
{
    PanelInit_1404C1920(self, nullptr, name);
    self->methods = &g_Methods_14138B118;
    if (!g_MessagesRegistered_1696CCB44)
    {
        g_MessagesRegistered_1696CCB44 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "ScrollBarSlider");
        entry->className = ClassName_1404E50D0;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
    }

    if (!g_AnimationsRegistered_1696CCB29)
    {
        g_AnimationsRegistered_1696CCB29 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "ScrollBarSlider");
        entry->className = ClassName_1404E50D0;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }

    if (!g_VariablesRegistered_1696CCB30)
    {
        g_VariablesRegistered_1696CCB30 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "ScrollBarSlider");
        entry->className = ClassName_1404E50D0;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
    }

    *reinterpret_cast<unsigned*>(&self->colors[0]) = 0;
    *reinterpret_cast<unsigned*>(&self->colors[1]) = 0;
    self->dragging = false;
    self->active = false;
    self->vertical = vertical;
    self->range[1] = 0;
    self->value = 0;
    self->range[0] = 0;
    self->window = 0;
    self->offset = 0;
    self->track = nullptr;
    self->knob = nullptr;
    self->border = nullptr;
    union { int wide; Color white; };
    int tall;
    self->methods->Size(self, wide, tall);
    int width = wide - 1;
    int height = tall - 1;
    float span = float(self->range[1] - self->range[0]);
    float window = float(self->window);
    float fraction = span == window ? 0.f : (self->value - self->range[0]) / (span - window);
    if (window > 0.f)
    {
        if (span <= 0.f)
            span = 1.f;
        float length = float(!self->vertical ? width : height);
        float minimum = float(!self->vertical ? height : width);
        float size = window / span * length;
        if (size < minimum)
            size = minimum;
        float maximum = length - size;
        float start = maximum * fraction;
        self->thumb[0] = int(start);
        self->thumb[1] = int(start + size);
        if (self->thumb[1] > length)
        {
            self->thumb[0] = int(maximum);
            self->thumb[1] = int(length);
        }
    }
    self->methods->Repaint(self);
    auto drag = self->drag;
    white.r = 255; white.g = 255; white.b = 255; white.a = 255;
    drag->enabled = true;
    self->colors[0] = white;
    self->colors[1] = Color{255, 255, 255, 255};
    self->step = 1;
    return self;
}

// @decomp va=0x140939290 symbol=ConstructRuiScrollBar_140939290 status=cleaned name=RuiScrollBar_Ctor subsys=client_entities
extern "C" DECOMP_NOINLINE RuiScrollBar* ConstructRuiScrollBar_140939290(RuiScrollBar* self, void* parent, const char* name)
{
    PanelInit_1404C1920(self, parent, name);
    self->methods = &Methods_14148B148;

    if (!g_MessagesRegistered_1696E97EC)
    {
        g_MessagesRegistered_1696E97EC = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "RuiScrollBar");
        entry->className = ClassName_14092E670;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
    }

    if (!g_AnimationsRegistered_1696E9B80)
    {
        g_AnimationsRegistered_1696E9B80 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "RuiScrollBar");
        entry->className = ClassName_14092E670;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }

    if (!g_VariablesRegistered_1696E9B59)
    {
        g_VariablesRegistered_1696E9B59 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "RuiScrollBar");
        entry->className = ClassName_14092E670;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
    }

    alignas(16) Message msg;
    if (!g_MovedRegistered_1696E9BA1)
    {
        g_MovedRegistered_1696E9BA1 = true;
        Handler handler = { OnMoved_1409510E0, 0, 0, 0 };
        auto map = FindMessages_1404D4190(GetMessages_1404D4770(), "RuiScrollBar");
        msg.name = "ScrollBarSliderMoved";
        msg.handler = handler;
        msg.count = 1;
        msg.type = 2;
        msg.argument = "position";
        msg.argumentSymbol = 0;
        msg.argument2 = nullptr;
        msg.argumentSymbol2 = 0;
        msg.type2 = 0;
        RegisterMessage_1402227B0(map, msg);
    }

    if (!g_ReleasedRegistered_1696E97DE)
    {
        g_ReleasedRegistered_1696E97DE = true;
        Handler handler = { OnReleased_1409510EC, 0, 0, 0 };
        auto map = FindMessages_1404D4190(GetMessages_1404D4770(), "RuiScrollBar");
        msg.name = "ScrollBarSliderReleased";
        msg.handler = handler;
        msg.count = 1;
        msg.type = 2;
        msg.argument = "position";
        msg.argumentSymbol = 0;
        msg.argument2 = nullptr;
        msg.argumentSymbol2 = 0;
        msg.type2 = 0;
        RegisterMessage_1402227B0(map, msg);
    }

    self->slider = nullptr;
    if (!Memory_14D40B538)
        Memory_14D40B538 = CreateAllocator_140462930();
    void* storage = Memory_14D40B538->Alloc(0x2d0);
    ScrollBarSlider* slider = nullptr;
    if (storage)
        slider = ScrollBarSlider_Init_1404E50E0(static_cast<ScrollBarSlider*>(storage), nullptr, "vslider", true);
    SetSlider_140939850(self, slider);
    auto manager = PanelManager_14D40B358;
    manager->methods->SetSize(manager, self->methods->Handle(self), 17, 64);
    self->flags = (self->flags & ~8) | 0x14;
    self->state->active = true;
    if (self->slider)
        self->slider->methods->Show(self->slider, false);
    return self;
}

// Keep the shared slider initializer available for either orientation.
extern "C" DECOMP_NOINLINE __declspec(dllexport) ScrollBarSlider* InitializeScrollBarSlider(ScrollBarSlider* slider, const char* name, bool vertical)
{
    return ScrollBarSlider_Init_1404E50E0(slider, nullptr, name, vertical);
}
} // namespace src_m7
