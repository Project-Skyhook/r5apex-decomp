#include <intrin.h>
// @decomp-flags /fp:precise
#include "tier0/platform.h"
namespace
{
struct Context
{
    struct Methods
    {
        void* slots[67];
        void (*Resources)(Context*, u32, u32, void**);
        void* pad2;
        void (*Shader)(Context*, void*, void*, u32);
        void (*Samplers)(Context*, u32, u32, void**);
        void (*Constants)(Context*, u32, u32, void**);
    }* methods;
};
struct Entry
{
    byte pad[24];
    void *srv, *uav, *readView, *writeView;
    byte pad2[22];
    u16 sampler, srvArray, uavArray;
    u32 tail;
};
struct Settings
{
    byte pad[96];
    int mode;
    float scale;
    int layer,flagA,flagB;
    byte pad3[20];
    int alternate;
};
struct Command
{
    void* pad;
    int result, reserved;
    void* constants;
    byte pad2[96];
    u16 input, first, second, output;
};
extern "C" Context* g_Context_14D3F7F10;
extern "C" Entry** g_TexturePages_167200588;
extern "C" short g_TextureBase_141322F68;
extern "C" void* g_Output_14D4031D0;
extern "C" u32 g_Count_14D403218;
extern "C" void* g_Samplers_167200590[];
extern "C" void* g_Shader_163F151F8;
extern "C" void SetTexSlot_140413580(u32,u16,u32);
extern "C" bool Shader_SelectPS_1404189A0(int, int, u8*);
extern "C" void* CreateSamp_140413050(u32 idx);

static FORCEINLINE Entry& Lookup(u16 handle)
{
    u64 index=u32(s16(handle)-g_TextureBase_141322F68);
    return g_TexturePages_167200588[index>>7][index&127];
}
static FORCEINLINE void BindInput(u16 handle)
{
    u16& flags=Lookup(handle).sampler;
    void* p=Lookup(handle).srv;
    void* resource=Lookup(handle).srvArray ? *static_cast<void**>(p) : p;
    g_Context_14D3F7F10->methods->Resources(g_Context_14D3F7F10,0,1,&resource);
    u64 index=flags;
    if (!g_Samplers_167200590[index])
        g_Samplers_167200590[index]=CreateSamp_140413050(index);
    void* sampler=g_Samplers_167200590[index];
    g_Context_14D3F7F10->methods->Samplers(g_Context_14D3F7F10,0,1,&sampler);
}
}


// @decomp va=0x14041cf00 symbol=BindLayer_14041CF00 status=cleaned name=BindLayer subsys=rendering
extern "C" DECOMP_NOINLINE int BindLayer_14041CF00(void*,Settings** settings,Command* cmd)
{
    Settings* s=*settings;
    int variant;
    if (s->mode > 0.0f)
    {
        if (!s->alternate)
            variant=s->mode!=3;
        else
            variant=2+(s->mode!=3);
    }
    else
        variant=s->scale==1.0f ? 5 : 4;
    // Preserve the register allocation for the two permutation flags.
    if (Shader_SelectPS_1404189A0(5,reinterpret_cast<Settings*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(s))))->flagA+2*(s->flagB+2*variant),nullptr))
        g_Context_14D3F7F10->methods->Shader(g_Context_14D3F7F10,g_Shader_163F151F8,nullptr,0);
    g_Context_14D3F7F10->methods->Constants(g_Context_14D3F7F10,0,1,&cmd->constants);
    BindInput(cmd->input);
    if (cmd->first) SetTexSlot_140413580(1,cmd->first,0);
    if (cmd->second) SetTexSlot_140413580(2,cmd->second,0);
    u16 handle=cmd->output;
    if (s->layer>0)
    {
        void* p=Lookup(handle).uav;
        void* view=Lookup(handle).uavArray ? static_cast<void**>(p)[u16(s->layer)] : p;
        int result=cmd->result;
        g_Output_14D4031D0=view;
        if (g_Count_14D403218 > 1) return result;
        g_Count_14D403218=1;
        return result;
    }
    else
    {
        void* p=Lookup(handle).uav;
        g_Output_14D4031D0=Lookup(handle).uavArray ? *static_cast<void**>(p) : p;
        g_Count_14D403218=1>=g_Count_14D403218 ? 1 : g_Count_14D403218;
    }
    return cmd->result;
}
