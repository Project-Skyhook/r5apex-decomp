#include "tier0/platform.h"
namespace
{
struct Context
{
    struct Methods
    {
        void* slots[41];
        void (*Dispatch)(Context*, u32, u32, u32);
        void* pad[25];
        void (*Resources)(Context*, u32, u32, void**);
        void* pad2;
        void (*Shader)(Context*, void*, void*, u32);
        void (*Samplers)(Context*, u32, u32, void**);
    }* methods;
};
struct Entry
{
    byte pad[24];
    void *srv, *uav;
    byte pad2[40];
    u16 srvArray,uavArray;
    u32 tail;
};
struct Pass { u16 input, output; byte pad[220]; void* sampler; };
struct Shader { byte pad[16]; void** code; };
struct Config { byte pad[248]; u16 a,pad1,b,c,d,output; u32 pad2; Shader *first, *second; };
struct Cache { byte pad[40]; void* shader; };
extern "C" Context* g_Context_14D3F7F10;
extern "C" Entry** g_TexturePages_167200588;
extern "C" short g_TextureBase_141322F68;
extern "C" Pass* g_Pass_14D3F7D88;
extern "C" Config* g_Config_14D3F7E88;
extern "C" void* g_Output_14D4031D0;
extern "C" u32 g_Count_14D403218;
extern "C" Cache* g_Cache_14171AC68;
extern "C" void FlushState_14040D520();
extern "C" void SetTexSlot_140413580(u32,u32,u32);
extern "C" u16 g_Texture_141CFAC9C;
extern "C" void FlushViews_1403FDC70();

static FORCEINLINE Entry& Lookup(u16 handle)
{
    u64 index=u32(s16(handle)-g_TextureBase_141322F68);
    return g_TexturePages_167200588[index>>7][index&127];
}
static FORCEINLINE void* Read(u16 handle)
{
    void* p=Lookup(handle).srv;
    return Lookup(handle).srvArray ? *static_cast<void**>(p) : p;
}
}


static FORCEINLINE void BindInputs()
{
    Config* config=g_Config_14D3F7E88;
    u16 d=config->d,a=config->a,b=config->b,c=config->c;
    u16 input=g_Pass_14D3F7D88->output;
    void* views[64];
    views[0]=Read(d);
    views[1]=Read(a);
    views[2]=Read(b);
    views[3]=Read(c);
    views[4]=Read(input);
    g_Context_14D3F7F10->methods->Resources(g_Context_14D3F7F10,0,5,views);
}

// @decomp va=0x1403fdf70 symbol=SecondPass_1403FDF70 status=cleaned name=SecondPass subsys=rendering
extern "C" DECOMP_NOINLINE void SecondPass_1403FDF70(int x, int y)
{
    FlushState_14040D520();
    void* shader=*g_Config_14D3F7E88->second->code;
    g_Context_14D3F7F10->methods->Shader(g_Context_14D3F7F10,shader,nullptr,0);
    g_Cache_14171AC68->shader=shader;

    u16 output=g_Config_14D3F7E88->output;
    void* p=Lookup(output).uav;
    g_Output_14D4031D0=Lookup(output).uavArray ? *static_cast<void**>(p) : p;
    g_Count_14D403218=1>=g_Count_14D403218 ? 1 : g_Count_14D403218;
    FlushViews_1403FDC70();
    SetTexSlot_140413580(5,g_Texture_141CFAC9C,0);

    BindInputs();
    g_Context_14D3F7F10->methods->Dispatch(g_Context_14D3F7F10,x,y,1);
}
