#include "tier0/memalloc.h"
#include <cstring>
#include "vscript/script_numeric.h"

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
struct Parser
{
    struct Methods
    {
        void* reserved[14];
        const char* (*NextToken)(Parser*, const char*, char*, int);
    }* methods;
};

struct FileSystem
{
    void* methods;
    Reader reader;
};

extern "C" FileSystem* g_FS_14D4ECC48;
extern "C" Parser* g_Parser_14D415040;
extern "C" byte g_Strings_1647CCF48;
extern "C" const char* Intern_14047BDA0(void*, const char*);
extern "C" void Error_140464C60(const char*, ...);

struct StatusEffect
{
    const char* name;
    ScriptNumeric::Value callbacks[2];
};
extern "C" StatusEffect g_Effects_1685ACBE0[128];
extern "C" int g_Count_14D4D96B4;
extern "C" int g_anti_slow_1685ACB60;
extern "C" int g_turn_slow_16859E474;
extern "C" int g_move_slow_1685ACB64;
extern "C" int g_dodge_speed_slow_1685ACBD4;
extern "C" int g_dodge_regen_slow_16859E470;
extern "C" int g_frozencontrols_16859D664;
extern "C" int g_grapple_slow_16859E488;
extern "C" int g_speed_boost_14D4D96FC;
extern "C" int g_stim_visual_effect_1685A5058;
extern "C" int g_timeshift_visual_effect_16859D658;
extern "C" int g_enemy_only_threat_vision_16859B504;
extern "C" int g_threat_vision_16859D668;
extern "C" int g_disable_wall_run_and_double_jump_1685B4A60;
extern "C" int g_hunt_mode_1685A0094;
extern "C" int g_gravity_grenade_visual_14D4D96F8;
extern "C" int g_flamethrower_14D4D9698;

constexpr const char* path = "scripts/status_effect_types.txt";

static FORCEINLINE void Require(int& id, const char* name)
{
    int found = 0;
    for (; found < g_Count_14D4D96B4; ++found)
    {
        if (!strcmp(g_Effects_1685ACBE0[found].name, name))
            goto matched;
    }
    found = -1;
matched:
    id = found;
    if (id < 0)
        Error_140464C60("Code expects a status effect of type '%s', but it has not been defined in '%s'.\n", name, path);
}
}

// @decomp va=0x14089be80 symbol=LoadStatusEffects_14089BE80 status=cleaned name=LoadStatusEffects subsys=client_entities
extern "C" DECOMP_NOINLINE void LoadStatusEffects_14089BE80()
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
    const char* text = g_Parser_14D415040->methods->NextToken(g_Parser_14D415040,
        reinterpret_cast<char*>(buf.data), token, sizeof(token));
    std::memset(g_Effects_1685ACBE0, 0, sizeof(g_Effects_1685ACBE0));
    int count = g_Count_14D4D96B4 = 0;
    while (text)
    {
        if (count >= 128)
        {
            Error_140464C60("Too many status effects in '%s', can't add '%s'.", path, token);
            count = g_Count_14D4D96B4;
        }
        StatusEffect& slot = g_Effects_1685ACBE0[count];
        const char* name;
        if (*token)
        {
            name = Intern_14047BDA0(&g_Strings_1647CCF48, token);
            count = g_Count_14D4D96B4;
        }
        else
            name = nullptr;
        slot.name = name;
        slot.callbacks[0].type = 0x01000001;
        slot.callbacks[1].type = 0x01000001;
        auto* parser = g_Parser_14D415040;
        auto* methods = parser->methods;
        ++count;
        g_Count_14D4D96B4 = count;
        text = methods->NextToken(parser, text, token, sizeof(token));
        if (!text)
            break;
        count = g_Count_14D4D96B4;
    }

    Require(g_anti_slow_1685ACB60, "anti_slow");
    Require(g_turn_slow_16859E474, "turn_slow");
    Require(g_move_slow_1685ACB64, "move_slow");
    Require(g_dodge_speed_slow_1685ACBD4, "dodge_speed_slow");
    Require(g_dodge_regen_slow_16859E470, "dodge_regen_slow");
    Require(g_frozencontrols_16859D664, "frozencontrols");
    Require(g_grapple_slow_16859E488, "grapple_slow");
    Require(g_speed_boost_14D4D96FC, "speed_boost");
    Require(g_stim_visual_effect_1685A5058, "stim_visual_effect");
    Require(g_timeshift_visual_effect_16859D658, "timeshift_visual_effect");
    Require(g_enemy_only_threat_vision_16859B504, "enemy_only_threat_vision");
    Require(g_threat_vision_16859D668, "threat_vision");
    Require(g_disable_wall_run_and_double_jump_1685B4A60, "disable_wall_run_and_double_jump");
    Require(g_hunt_mode_1685A0094, "hunt_mode");
    Require(g_gravity_grenade_visual_14D4D96F8, "gravity_grenade_visual");
    Require(g_flamethrower_14D4D9698, "flamethrower");

    if (buf.grow >= 0 && buf.data)
        MemAlloc_Get()->FreeImpl(buf.data);
}
