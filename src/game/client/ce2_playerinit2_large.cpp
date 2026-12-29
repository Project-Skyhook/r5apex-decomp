#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: InitLocalPlayer.
// ---------------------------------------------------------------------------

namespace LocalPlayerInit
{
struct Player { byte pad[0x38]; int index; };
struct Entry { Player *player; unsigned serial; byte pad[20]; };
struct ConVar { byte pad[0x6c]; int value; };
struct CommandLine
{
    struct Table
    {
        void *pad[4];
        const char *(*CheckParm)(CommandLine*,const char*,const char**);
    } *vt;
};
struct Engine
{
    struct Table
    {
        void *pad[46];
        void (*Update)(Engine*);
    } *vt;
};
struct Request { void *data; int index; unsigned flags; };
extern "C"
{
    extern Entry g_Entities_141F33F58[];
    extern bool g_Ready_1681A0A80[];
    extern unsigned g_Local_141732B04[];
    extern void *g_Root_141722308;
    extern void *g_Context_14D4D9700;
    extern bool g_Loading_14D475397;
    extern ConVar *g_Extra_1422E4568;
    extern ConVar *g_Defer_141F1BE88;
    extern bool g_Pending_14D4109DB;
    extern bool g_Valid_167208B0D;
    extern CommandLine g_Args_141F07600;
    extern Engine *g_Engine_14D415040;
    bool Ready_1407D93E0(Player*);
    void *Resource_1407D9330(Player*);
    void Submit_141055BF0(void*,void*,Request*,int,void*,void*);
    void Refresh_14061D4B0();
    void Init_140771F00();
    void Init_140782E80();
    void Enable_140201540(bool);
}
static FORCEINLINE Player *Resolve(unsigned value)
{
    if (value == ~0u)
        return nullptr;
    Entry &entry = g_Entities_141F33F58[(u16)value];
    return entry.serial == value >> 16 ? entry.player : nullptr;
}
static FORCEINLINE void Update()
{
    CommandLine *line = &g_Args_141F07600;
    if (!g_Valid_167208B0D)
        line = nullptr;
    if (!line->vt->CheckParm(line,"-tools",nullptr))
        g_Engine_14D415040->vt->Update(g_Engine_14D415040);
}

// @decomp va=0x14067ae00 symbol=InitLocalPlayer_14067AE00 status=cleaned name=InitLocalPlayer subsys=client_entities
extern "C" void InitLocalPlayer_14067AE00(Player *player)
{
    if (g_Ready_1681A0A80[player->index-1] || !Ready_1407D93E0(player))
        return;

    auto root = g_Root_141722308;
    bool old = g_Loading_14D475397;
    g_Loading_14D475397 = true;
    Request request;
    auto data = Resource_1407D9330(player);
    request.flags = 0x230000;
    request.data = data;
    Submit_141055BF0(g_Context_14D4D9700,root,&request,1,nullptr,nullptr);
    g_Ready_1681A0A80[player->index-1] = true;
    g_Loading_14D475397 = old;
    Refresh_14061D4B0();

    if (g_Extra_1422E4568->value)
    {
        Init_140771F00();
        Init_140782E80();
    }
    Init_140771F00();
    Init_140782E80();
    auto slot = g_Local_141732B04;
    for (; slot == g_Local_141732B04; ++slot)
    {
        auto local = Resolve(*slot);
        if (!g_Ready_1681A0A80[local->index-1])
            goto done;
    }
    if (g_Defer_141F1BE88->value)
        g_Pending_14D4109DB = true;
    else
        Enable_140201540(true);
    Update();
done:
    Update();
}
}
