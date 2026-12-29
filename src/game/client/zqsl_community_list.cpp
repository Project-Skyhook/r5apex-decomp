// @decomp-ltcg
// @decomp-flags /fp:precise
#include <intrin.h>
#include "tier0/platform.h"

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
