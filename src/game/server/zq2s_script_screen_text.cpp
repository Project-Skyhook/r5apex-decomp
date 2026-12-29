// @decomp-remove-flags /GT
// @decomp-flags /GA

namespace
{
struct Base
{
    char data[0x40];
};

struct IConVar
{
    void* methods;
};

struct ConVar : Base, IConVar
{
    char data[0x20];
    float value;
};

struct CvarSystem
{
    using Find = ConVar* (*)(CvarSystem*, const char*);
    Find* methods;
};

extern "C" CvarSystem* g_Cvars_14D40B348;
extern "C" ConVar g_EmptyCvar_141F0A360;
extern "C" bool g_WarnMissing_1427D7D3F;

struct ConVarRef
{
    IConVar* object;
    ConVar* variable;

    explicit ConVarRef(const char* name)
    {
        ConVar* found = g_Cvars_14D40B348
            ? g_Cvars_14D40B348->methods[16](g_Cvars_14D40B348, name)
            : &g_EmptyCvar_141F0A360;
        IConVar* result = found;
        object = result;
        if (!result)
            object = static_cast<IConVar*>(&g_EmptyCvar_141F0A360);
        variable = static_cast<ConVar*>(object);
        if (object == static_cast<IConVar*>(&g_EmptyCvar_141F0A360) && (g_Cvars_14D40B348 || g_WarnMissing_1427D7D3F))
            g_WarnMissing_1427D7D3F = false;
    }
};
}


namespace
{
struct DebugOverlay
{
    using Text = void (*)(DebugOverlay*, float, float, float, int, int, int, int, const char*, int);
    Text* methods;
};
extern "C" DebugOverlay* g_Overlay_14D4ECC50;
}

// @decomp va=0x140c61aa0 symbol=ScriptScreenText_140C61AA0 status=cleaned name=ScriptScreenText subsys=server_and_world
extern "C" __declspec(noinline) void ScriptScreenText_140C61AA0(
    float x, float y, const char* text, int red, int green, int blue)
{
    float duration = 0.01023f;
    static ConVarRef fps("script_server_fps");
    if (fps.object != static_cast<IConVar*>(&g_EmptyCvar_141F0A360) && fps.variable->value > 0.0f)
        duration = 1.0f / fps.variable->value;
    if (g_Overlay_14D4ECC50)
        g_Overlay_14D4ECC50->methods[11](g_Overlay_14D4ECC50, x, y, duration, red, green, blue, 255, text, 0);
}
