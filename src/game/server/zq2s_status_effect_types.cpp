// Load the server status effect list and resolve the built-in effect indices.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Buffer
{
    byte* data;
    ptrdiff_t capacity, grow, get, put;
    byte error, flags;
    int tabs;
    ptrdiff_t maxPut, offset;
    bool (*getOverflow)(Buffer*, ptrdiff_t);
    bool (*putOverflow)(Buffer*, ptrdiff_t);
    unsigned swapped : 2;
};
struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" bool GetOverflow_1401F9930(Buffer*, ptrdiff_t);
extern "C" bool PutOverflow_14047F000(Buffer*, ptrdiff_t);

struct Reader
{
    struct Methods
    {
        void* reserved[14];
        bool (*Read)(Reader*, const char*, const char*, Buffer*, ptrdiff_t, ptrdiff_t, void*);
    }* methods;
};
struct FileSystem
{
    struct Methods
    {
        void* reserved[73];
        const char* (*NextToken)(FileSystem*, const char*, char*, int);
    }* methods;
    Reader reader;
};

extern "C" FileSystem* g_FS_14D4ECC48;
extern "C" FileSystem* g_Parser_14D4EC388;
extern "C" byte g_Strings_1657893A8;
extern "C" const char* Intern_14047BDA0(void*, const char*);
extern "C" void Error_140464C60(const char*, ...);
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" const char* g_Names_169514B30[128];
extern "C" int g_Count_14D4EB698;
extern "C" int FindNameIndex_140C32920(const char*);
extern "C" int g_anti_slow_16950CFB4;
extern "C" int g_turn_slow_1695075E0;
extern "C" int g_move_slow_16950D024;
extern "C" int g_dodge_speed_slow_16950D028;
extern "C" int g_dodge_regen_slow_1695067C8;
extern "C" int g_frozencontrols_1695067C0;
extern "C" int g_grapple_slow_1695075E4;
extern "C" int g_speed_boost_14D4E9D58;
extern "C" int g_stim_visual_effect_16950CFB0;
extern "C" int g_timeshift_visual_effect_1694FE7B8;
extern "C" int g_enemy_only_threat_vision_1694FE664;
extern "C" int g_threat_vision_1695067C4;
extern "C" int g_disable_wall_run_and_double_jump_16951AF34;
extern "C" int g_hunt_mode_16950B7A0;
extern "C" int g_gravity_grenade_visual_14D4E9D5C;
extern "C" int g_flamethrower_14D4EA6DC;

constexpr const char* path = "scripts/status_effect_types.txt";

static FORCEINLINE void Require(int& id, const char* name)
{
    id = FindNameIndex_140C32920(name);
    if (id < 0)
        Error_140464C60("Code expects a status effect of type '%s', but it has not been defined in '%s'.\n", name, path);
}
}

// @decomp va=0x140c329a0 symbol=LoadStatusEffects_140C329A0 status=cleaned name=sub_140c329a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void LoadStatusEffects_140C329A0()
{
    alignas(16) Buffer buf;
    buf.swapped = 0;
    buf.data = nullptr;
    buf.capacity = 0;
    buf.grow = 0;
    buf.error = buf.flags = 0;
    buf.get = 0;
    buf.put = 0;
    buf.tabs = 0;
    buf.offset = 0;
    buf.maxPut = 0;
    buf.getOverflow = GetOverflow_1401F9930;
    buf.putOverflow = PutOverflow_14047F000;
    Reader& reader = g_FS_14D4ECC48->reader;
    if (!reader.methods->Read(&reader, path, "game", &buf, 0, 0, nullptr))
        Error_140464C60("Couldn't read '%s'!\n", path);

    char token[128];
    const char* text = g_Parser_14D4EC388->methods->NextToken(g_Parser_14D4EC388,
        reinterpret_cast<char*>(buf.data), token, sizeof(token));
    Clear_14119FFD0(g_Names_169514B30, 0, sizeof(g_Names_169514B30));
    int count = 0;
    unsigned initial;
    _addcarry_u32(0, count, 0, &initial);
    count = initial;
    g_Count_14D4EB698 = count;
    while (text)
    {
        if (count >= 128)
        {
            Error_140464C60("Too many status effects in '%s', can't add '%s'.", path, token);
            count = g_Count_14D4EB698;
        }
        const char*& slot = g_Names_169514B30[count];
        const char* name;
        if (*token)
        {
            name = Intern_14047BDA0(&g_Strings_1657893A8, token);
            if (!name || !*name)
                name = nullptr;
            count = g_Count_14D4EB698;
        }
        else
            name = nullptr;
        slot = name;
        unsigned next;
        _addcarry_u32(0, count, 1, &next);
        count = next;
        g_Count_14D4EB698 = count;
        text = g_Parser_14D4EC388->methods->NextToken(g_Parser_14D4EC388, text, token, sizeof(token));
        if (!text)
            break;
        count = g_Count_14D4EB698;
    }

    Require(g_anti_slow_16950CFB4, "anti_slow");
    Require(g_turn_slow_1695075E0, "turn_slow");
    Require(g_move_slow_16950D024, "move_slow");
    Require(g_dodge_speed_slow_16950D028, "dodge_speed_slow");
    Require(g_dodge_regen_slow_1695067C8, "dodge_regen_slow");
    Require(g_frozencontrols_1695067C0, "frozencontrols");
    Require(g_grapple_slow_1695075E4, "grapple_slow");
    Require(g_speed_boost_14D4E9D58, "speed_boost");
    Require(g_stim_visual_effect_16950CFB0, "stim_visual_effect");
    Require(g_timeshift_visual_effect_1694FE7B8, "timeshift_visual_effect");
    Require(g_enemy_only_threat_vision_1694FE664, "enemy_only_threat_vision");
    Require(g_threat_vision_1695067C4, "threat_vision");
    Require(g_disable_wall_run_and_double_jump_16951AF34, "disable_wall_run_and_double_jump");
    Require(g_hunt_mode_16950B7A0, "hunt_mode");
    Require(g_gravity_grenade_visual_14D4E9D5C, "gravity_grenade_visual");
    Require(g_flamethrower_14D4EA6DC, "flamethrower");

    if (buf.grow >= 0 && buf.data)
    {
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateGlobalMemAlloc();
        g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, buf.data);
    }
}

