// @decomp-ltcg
// @decomp-flags /GA
// @decomp-remove-flags /GT
// Client entity TLS-guarded static singletons.
#include "tier0/platform.h"

extern "C" __declspec(selectany) unsigned long _tls_index = 0;
extern "C" {
#pragma comment(linker, "/include:g_ThreadData_ag_w6f")
#pragma section(".tlsdata", long, read, write)
#pragma section(".tlsdata$ZZZ", long, read, write)
__declspec(selectany) __declspec(allocate(".tlsdata")) unsigned char g_ThreadData_ag_w6f[0x40] = {};
#pragma comment(linker, "/alternatename:_Init_thread_epoch=g_ThreadEpoch_ag_w6f")
__declspec(selectany) __declspec(allocate(".tlsdata$ZZZ")) int g_ThreadEpoch_ag_w6f = (-2147483647 - 1);
}

namespace
{
struct IEngine_w6f
{
    void** vtbl;
    bool Call350()
    {
        using Fn = bool (__fastcall*)(IEngine_w6f*);
        return reinterpret_cast<Fn>(vtbl[0x350 / 8])(this);
    }
};

struct ConVar_w6f
{
    u8 pad00[0x6C];
    s32 nValue6C;
};

extern "C" {
    extern IEngine_w6f* g_pEngine_w6f;
    extern s32 g_nMatchSlot_w6f;
    extern void* g_vtbl_7071c0_w6f;

    void sub_1402b00d0(void* mem);
    void sub_140925080(void* obj, const char* name);
    void sub_140707_sink(void* mem, u16 count, bool grow);
}

static DECOMP_NOINLINE void __fastcall sub_14047fff0(void* mem, s32 /*unused*/, u16 count, bool grow)
{
    sub_140707_sink(mem, count, grow);
}

struct Obj_7071c0_w6f
{
    void* vtbl;
    u8 data[0x20];
    u8 rest[0x40];

    Obj_7071c0_w6f()
    {
        sub_14047fff0(&rest[0], 0, 0x20, true);
    }
    ~Obj_7071c0_w6f()
    {
        sub_1402b00d0(data);
        vtbl = &g_vtbl_7071c0_w6f;
    }
};

struct MatchHolder_931090_w6f
{
    u8 data[0x18];
    MatchHolder_931090_w6f()
    {
        sub_140925080(this, "match_teamsDisplayAsBalanced");
    }
};
} // namespace

extern "C" __declspec(dllexport) void __keep_ag_w6f_tls(void* mem, s32 u, u16 c, bool g)
{
    sub_14047fff0(mem, u, c, g);
}

// @decomp va=0x1407071c0 size=112 status=cleaned symbol=GetStaticObj_7071c0
extern "C" DECOMP_NOINLINE void* GetStaticObj_7071c0()
{
    static Obj_7071c0_w6f s_obj;
    return &s_obj;
}

// @decomp va=0x140931090 size=153 status=cleaned symbol=GetMatchTeamsBalanced_931090
extern "C" DECOMP_NOINLINE bool GetMatchTeamsBalanced_931090()
{
    if (g_pEngine_w6f->Call350())
        return true;
    static MatchHolder_931090_w6f s_var;
    ConVar_w6f* cv = reinterpret_cast<ConVar_w6f**>(s_var.data + 8)[static_cast<s64>(g_nMatchSlot_w6f) * 2];
    return cv->nValue6C != 0;
}
