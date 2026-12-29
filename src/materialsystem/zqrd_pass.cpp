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
struct Config { byte pad[248]; u32 a,b,c,d; Shader* shader; };
struct Cache { byte pad[40]; void* shader; };
extern "C" Context* g_Context_14D3F7F10;
extern "C" Entry** g_TexturePages_167200588;
extern "C" short g_TextureBase_141322F68;
extern "C" Pass* g_Pass_14D3F7D88;
extern "C" Config* g_Config_14D3F7E88;
extern "C" void* g_Output_14D4031D0;
extern "C" u32 g_Count_14D403218;
extern "C" Cache* g_Cache_14171AC68;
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

// @decomp va=0x1403fe1c0 symbol=DispatchPass_1403FE1C0 status=matched name=DispatchPass subsys=rendering
extern "C" DECOMP_NOINLINE void DispatchPass_1403FE1C0(u32 x,u32 y,u16 texture)
{
    u16 input=g_Pass_14D3F7D88->input;
    Config* config=g_Config_14D3F7E88;
    u16 d=config->d,c=config->c,a=config->a,b=config->b;
    void* views[64];
    views[0]=Read(texture);
    views[1]=Read(input);
    views[2]=Read(d);
    views[3]=Read(c);
    views[4]=Read(a);
    views[5]=Read(b);
    g_Context_14D3F7F10->methods->Resources(g_Context_14D3F7F10,0,6,views);
    void* sampler=g_Pass_14D3F7D88->sampler;
    g_Context_14D3F7F10->methods->Samplers(g_Context_14D3F7F10,0,1,&sampler);
    u16 output=g_Pass_14D3F7D88->output;
    void* p=Lookup(output).uav;
    g_Output_14D4031D0=Lookup(output).uavArray ? *static_cast<void**>(p) : p;
    g_Count_14D403218=1>=g_Count_14D403218 ? 1 : g_Count_14D403218;
    FlushViews_1403FDC70();
    void* shader=*g_Config_14D3F7E88->shader->code;
    g_Context_14D3F7F10->methods->Shader(g_Context_14D3F7F10,shader,nullptr,0);
    g_Cache_14171AC68->shader=shader;
    g_Context_14D3F7F10->methods->Dispatch(g_Context_14D3F7F10,x,y,1);
}
