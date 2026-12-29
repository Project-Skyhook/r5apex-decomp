// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// Client entity exact-twin helpers: netvar getters and global map RemoveAll routines.
#include "tier0/platform.h"

namespace
{
struct NetVarEntry_t1
{
    u8 pad00[0x0C];
    s32 m_nType;
    s32 m_nOffset;
    u8 pad14[0x24];
};
static_assert(sizeof(NetVarEntry_t1) == 0x38, "NetVarEntry stride");

struct GlobalNode_t1
{
    s32 m_nPrev;
    s32 m_nNext;
    u8 pad08[0x18];
};
static_assert(sizeof(GlobalNode_t1) == 0x20, "GlobalNode size");

struct GlobalList_t1
{
    GlobalNode_t1* m_pMem;
    u32 m_nAlloc;
    u8 pad0C[0x0C];
    s32 m_nHead;
    s32 m_nCount;
    s32 m_nMaxAlloc;
};

extern "C" {
    void sub_1408ddb70(const char* fmt, ...);
    bool sub_14088adf0(const char* name, s32* outIdx);

    extern NetVarEntry_t1 g_NetVars_88af_t1[];
    extern void* g_pNetVarMgr_88af_t1;

    extern GlobalList_t1 g_List_70f210_t1;
    extern GlobalList_t1 g_List_70f8a0_t1;
    extern GlobalList_t1 g_List_8fe960_t1;
    GlobalNode_t1* sub_140711e40(s32 unused_maxAlloc, s32 idx);
    GlobalNode_t1* sub_1407121a0(s32 unused_maxAlloc, s32 idx);
    GlobalNode_t1* sub_140901340(s32 unused_maxAlloc, s32 idx);
}
} // namespace

// @decomp va=0x14088af40 size=126 status=cleaned symbol=GetNetVarBool_88af40
extern "C" DECOMP_NOINLINE bool GetNetVarBool_88af40(const char* name)
{
    s32 idx;
    if (!sub_14088adf0(name, &idx))
        return false;
    bool res = false;
    if (g_NetVars_88af_t1[idx].m_nType != 0)
    {
        sub_1408ddb70("Network var \"%s\" is not a bool", name);
    }
    else
    {
        using GetBoolFn = bool (__fastcall*)(void*, s32);
        res = (*reinterpret_cast<GetBoolFn**>(g_pNetVarMgr_88af_t1))[0x748 / 8](
            g_pNetVarMgr_88af_t1, g_NetVars_88af_t1[idx].m_nOffset);
    }
    return res;
}

// @decomp va=0x14088afc0 size=128 status=cleaned symbol=GetNetVarTime_88afc0
extern "C" DECOMP_NOINLINE float GetNetVarTime_88afc0(const char* name)
{
    s32 idx;
    if (!sub_14088adf0(name, &idx))
        return 0.0f;
    float res = 0.0f;
    if (g_NetVars_88af_t1[idx].m_nType != 6)
    {
        sub_1408ddb70("Network var \"%s\" is not a time", name);
    }
    else
    {
        using GetTimeFn = float (__fastcall*)(void*, s32);
        res = (*reinterpret_cast<GetTimeFn**>(g_pNetVarMgr_88af_t1))[0x760 / 8](
            g_pNetVarMgr_88af_t1, g_NetVars_88af_t1[idx].m_nOffset);
    }
    return res;
}

#define DEFINE_GLOBAL_LIST_REMOVE_ALL(name, gList, findFn) \
extern "C" DECOMP_NOINLINE void name() \
{ \
    GlobalList_t1& list = gList; \
    if (list.m_nMaxAlloc == -1) \
        return; \
    s32 i = (list.m_nAlloc > 0) ? 0 : -1; \
    while (i != -1) \
    { \
        if (static_cast<u32>(i) < list.m_nAlloc && i <= list.m_nMaxAlloc) \
        { \
            GlobalNode_t1* n = findFn(list.m_nMaxAlloc, i); \
            if (n->m_nPrev != i) \
            { \
                s32 h = list.m_nHead; \
                list.m_pMem[i].m_nNext = h; \
                list.m_pMem[i].m_nPrev = i; \
                list.m_nHead = i; \
            } \
        } \
        if (i == list.m_nMaxAlloc) \
            break; \
        s32 next = i + 1; \
        i = (static_cast<u32>(next) < list.m_nAlloc) ? next : -1; \
    } \
    list.m_nMaxAlloc = -1; \
    list.m_nCount = 0; \
}

// @decomp va=0x14070f210 size=171 status=cleaned symbol=GlobalList_RemoveAll_70f210
DEFINE_GLOBAL_LIST_REMOVE_ALL(GlobalList_RemoveAll_70f210, g_List_70f210_t1, sub_140711e40)

// @decomp va=0x14070f8a0 size=171 status=cleaned symbol=GlobalList_RemoveAll_70f8a0
DEFINE_GLOBAL_LIST_REMOVE_ALL(GlobalList_RemoveAll_70f8a0, g_List_70f8a0_t1, sub_1407121a0)

// @decomp va=0x1408fe960 size=171 status=cleaned symbol=GlobalList_RemoveAll_8fe960
DEFINE_GLOBAL_LIST_REMOVE_ALL(GlobalList_RemoveAll_8fe960, g_List_8fe960_t1, sub_140901340)
