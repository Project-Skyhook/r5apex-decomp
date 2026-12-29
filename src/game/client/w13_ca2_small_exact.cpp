// Small client entity list helpers and C_TriggerCylinderHeavy callback.
#include "tier0/platform.h"

namespace SmallExact_W13CA2
{

struct Elem130
{
    virtual void V0() = 0;
    void* vtbl_pad[0x25];
    virtual void SetActive(bool b) = 0;   // +0x130
    virtual bool IsActive() = 0;          // +0x138
};

struct ElemObj
{
    void** vtbl;
    u8 pad08[0x468];
    s32 m_iTeam; // +0x470
};

struct ElemList
{
    ElemObj** m_pMemory; // +0x00
    u8 pad08[0x10];
    s32 m_nCount;        // +0x18
};

extern "C" ElemList g_ElemList_1647B4FA8;
extern "C" void VideoElem_Call_140751680(ElemObj*, bool);
extern "C" void VideoElem_Format_140752100(void*, char*);
extern "C" u8 g_bVideoLoop_1414152CD;
extern "C" u8 g_bVideoFlag_14B37D938;
extern "C" f32 g_flVideoSleep_14B37D93C;
extern "C" u64 g_pVideoCheck_141740D20;
extern "C" s32 g_nVideoTick_141717B8C;
extern "C" void* g_pObj_14140B348;
extern "C" void* g_pObj_14140B300;
extern "C" void* g_pObj_14140B348_2;
extern "C" void* g_pObj_14140B358;
extern "C" void* g_pObj_141414FE0;
extern "C" void* g_pObj_1401199E8;
extern "C" s32 g_nVideoMode_14B5B9660;
extern "C" void VideoFn_14095B480(char*);
extern "C" void VideoFn_140956660(s32);
extern "C" void VideoFn_1401C8320(void*, s64);
extern "C" void* g_pVideoCB_14171FF88;
extern "C" void* g_pVideoVM_1414151D0;
extern "C" void VideoCall_141055BF0(void*, void*, void*, void*, void*, void*);
extern "C" void VideoFn_14020BE30();
extern "C" void VideoFn_1402FE5F0();
extern "C" void VideoFn_140229A90();
extern "C" void (*g_pfnSleep_14B2968C8)(u32);

struct GlobalVars
{
    u8 pad00[0x10];
    f32 curtime;
};
extern "C" GlobalVars* g_pGlobals_14171F488;
extern "C" void TriggerCyl_Base_14061B960(void* self);

struct TriggerCylinderSub
{
    void** vtbl;
};

struct TriggerCylinder
{
    u8 pad00[0xf0];
    u32 m_pos[3];          // +0xf0..+0xfb
    u8 pad_fc[0x66c];
    u8 m_bFlag768;         // +0x768
    u8 pad_769[0x283];
    u32 m_prevPos[3];      // +0x9ec..+0x9f7
    f32 m_flLastTime;      // +0x9f8
    u8 pad_9fc[0xc];
    s32 m_nStateA08;       // +0xa08
    u8 pad_a0c[4];
    u8 m_bStateA10;        // +0xa10
    u8 pad_a11[0x83];
    s32 m_nTypeA94;        // +0xa94
    u8 pad_a98[4];
    f32 m_flTimeA9C;       // +0xa9c
    f32 m_flTimeAA0;       // +0xaa0
};

} // namespace SmallExact_W13CA2
using namespace SmallExact_W13CA2;

extern "C" {

// @decomp va=0x1407506b0 symbol=ElemList_Deactivate_1407506B0 status=matched name=sub_1407506b0 subsys=client_entities
DECOMP_NOINLINE void ElemList_Deactivate_1407506B0(s32 team)
{
    typedef void (*Fn)(ElemObj*, bool);
    for (s32 i = g_ElemList_1647B4FA8.m_nCount - 1; i >= 0; --i)
    {
        ElemObj* p = g_ElemList_1647B4FA8.m_pMemory[i];
        if (!p)
            continue;
        if (p->m_iTeam == team || p->m_iTeam == 0 || team == 0)
            reinterpret_cast<Fn>(p->vtbl[0x130 / 8])(p, false);
    }
}

// @decomp va=0x140750710 symbol=ElemList_Activate_140750710 status=matched name=sub_140750710 subsys=client_entities
DECOMP_NOINLINE void ElemList_Activate_140750710(s32 team)
{
    typedef void (*Fn)(ElemObj*, bool);
    for (s32 i = g_ElemList_1647B4FA8.m_nCount - 1; i >= 0; --i)
    {
        ElemObj* p = g_ElemList_1647B4FA8.m_pMemory[i];
        if (!p)
            continue;
        if (p->m_iTeam == team || p->m_iTeam == 0 || team == 0)
            reinterpret_cast<Fn>(p->vtbl[0x130 / 8])(p, true);
    }
}

// @decomp va=0x140752ab0 symbol=ElemList_AnyActive_140752AB0 status=matched name=sub_140752ab0 subsys=client_entities
DECOMP_NOINLINE bool ElemList_AnyActive_140752AB0()
{
    typedef bool (*Fn)(ElemObj*);
    for (s32 i = 0; i < g_ElemList_1647B4FA8.m_nCount; ++i)
    {
        ElemObj* p = g_ElemList_1647B4FA8.m_pMemory[i];
        if (p && reinterpret_cast<Fn>(p->vtbl[0x138 / 8])(p))
            return true;
    }
    return false;
}

// @decomp va=0x1407504e0 symbol=ElemList_Invoke_1407504E0 status=matched name=sub_1407504e0 subsys=client_entities
DECOMP_NOINLINE void ElemList_Invoke_1407504E0(s32 team)
{
    for (s32 i = g_ElemList_1647B4FA8.m_nCount - 1; i >= 0; --i)
    {
        ElemObj* p = g_ElemList_1647B4FA8.m_pMemory[i];
        if (!p)
            continue;
        if (p->m_iTeam == team || p->m_iTeam == 0 || team == 0)
            VideoElem_Call_140751680(p, true);
    }
}

// @decomp va=0x140752b20 symbol=ElemList_FindByPath_140752B20 status=matched name=sub_140752b20 subsys=client_entities
DECOMP_NOINLINE bool ElemList_FindByPath_140752B20(void* ctx)
{
    char path[260];
    VideoElem_Format_140752100(ctx, path);
    for (s32 i = 0; i < g_ElemList_1647B4FA8.m_nCount; ++i)
    {
        u8* p = reinterpret_cast<u8*>(g_ElemList_1647B4FA8.m_pMemory[i]);
        if (!p)
            continue;
        if (*reinterpret_cast<u16*>(p + 0x2d4) == 0xffff)
            continue;
        if (*reinterpret_cast<u64*>(p + 0x2d8) == 0)
            continue;
        const char* a = reinterpret_cast<const char*>(p + 0x308);
        const char* b = path;
        s64 rem = 260;
        bool eq = true;
        while (rem-- > 0)
        {
            u8 c = static_cast<u8>(*a);
            if (c != static_cast<u8>(*b))
            {
                eq = false;
                break;
            }
            if (c == 0)
                break;
            ++a;
            ++b;
        }
        if (eq)
            return true;
    }
    return false;
}

// @decomp va=0x140752830 symbol=VideoThreadProc_140752830 status=matched name=sub_140752830 subsys=client_entities
DECOMP_NOINLINE u32 VideoThreadProc_140752830(void*)
{
    typedef void (*FnF)(void*, f32);
    typedef void (*FnV)(void*);
    if (g_bVideoLoop_1414152CD)
    {
        do
        {
            reinterpret_cast<FnF>((*reinterpret_cast<void***>(g_pObj_14140B348))[0x220 / 8])(g_pObj_14140B348, g_flVideoSleep_14B37D93C);
            if (g_pVideoCheck_141740D20)
            {
                ++g_nVideoTick_141717B8C;
                if (g_bVideoFlag_14B37D938)
                    VideoFn_14020BE30();
            }
            reinterpret_cast<FnV>((*reinterpret_cast<void***>(g_pObj_14140B300))[0x40 / 8])(g_pObj_14140B300);
            VideoFn_1402FE5F0();
            reinterpret_cast<FnV>((*reinterpret_cast<void***>(g_pObj_14140B348_2))[0x258 / 8])(g_pObj_14140B348_2);
            VideoFn_140229A90();
            reinterpret_cast<FnV>((*reinterpret_cast<void***>(g_pObj_14140B348_2))[0x228 / 8])(g_pObj_14140B348_2);
            g_pfnSleep_14B2968C8(16);
        } while (g_bVideoLoop_1414152CD);
    }
    return 0;
}

} // extern "C"
