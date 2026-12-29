#include "tier0/platform.h"

namespace ClientSqBindings
{

struct SQVMShared
{
    u8    pad_00[0x4428];
    void* m_pErrCtx;
    u8    pad_4430[0x08];
    s32   m_nErrFlag;
};

struct SQState
{
    u8          pad_00[0x60];
    SQVMShared* m_pShared;
};

extern "C"
{
    extern s32 g_cnt_14D4D96E4;
    extern u8 g_flag_14171DC2E;
    extern u64 g_qword_168590DD0;
    extern u64 g_qword_168590DD8;
    extern u64 g_qword_168590DE0;
    extern void* g_pEngine_14D415040;

    void sub_141055b50(void* errCtx, SQState* s);
    s32 sub_1407224c0(SQState* s, u8 a, s32 b, s32 c);
    void sub_141061cd0(SQState* s, bool b);
    void sub_1408ddb70(const char* msg);
}

static FORCEINLINE s32 RetOne(SQState* s)
{
    SQVMShared* sh = s->m_pShared;
    if (sh->m_nErrFlag == 0)
        return 1;
    sub_141055b50(sh->m_pErrCtx, s);
    return -1;
}

// @decomp va=0x1407af890 symbol=SQ_IncGlobalCounter status=cleaned name=SQ_IncGlobalCounter subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_IncGlobalCounter(SQState* s)
{
    SQVMShared* sh = s->m_pShared;
    ++g_cnt_14D4D96E4;
    if (sh->m_nErrFlag == 0)
        return 0;
    sub_141055b50(sh->m_pErrCtx, s);
    return -1;
}

// @decomp va=0x1407b13d0 symbol=SQ_SetGlobalFlag status=cleaned name=SQ_SetGlobalFlag subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_SetGlobalFlag(SQState* s)
{
    SQVMShared* sh = s->m_pShared;
    g_flag_14171DC2E = 1;
    if (sh->m_nErrFlag == 0)
        return 0;
    sub_141055b50(sh->m_pErrCtx, s);
    return -1;
}

// @decomp va=0x1407b19f0 symbol=SQ_ClearGlobalTriplet status=cleaned name=SQ_ClearGlobalTriplet subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_ClearGlobalTriplet(SQState* s)
{
    g_qword_168590DD0 = 0;
    g_qword_168590DD8 = 0;
    g_qword_168590DE0 = 0;
    SQVMShared* sh = s->m_pShared;
    if (sh->m_nErrFlag == 0)
        return 0;
    sub_141055b50(sh->m_pErrCtx, s);
    return -1;
}

// @decomp va=0x1407a53c0 symbol=SQ_ForwardCall717 status=cleaned name=SQ_ForwardCall717 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_ForwardCall717(SQState* s)
{
    s32 ret = sub_1407224c0(s, 7, 1, 7);
    SQVMShared* sh = s->m_pShared;
    if (sh->m_nErrFlag != 0)
    {
        sub_141055b50(sh->m_pErrCtx, s);
        return -1;
    }
    return ret;
}

// @decomp va=0x140846900 symbol=SQ_CheckEngineReadyPair status=cleaned name=SQ_CheckEngineReadyPair subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_CheckEngineReadyPair(SQState* s)
{
    typedef bool (*Fn)(void*);
    void** vt0 = *reinterpret_cast<void***>(g_pEngine_14D415040);
    bool r = reinterpret_cast<Fn>(vt0[0x488 / 8])(g_pEngine_14D415040);
    if (r)
    {
        void** vt1 = *reinterpret_cast<void***>(g_pEngine_14D415040);
        r = reinterpret_cast<Fn>(vt1[0x490 / 8])(g_pEngine_14D415040);
    }
    sub_141061cd0(s, r);
    return RetOne(s);
}

// @decomp va=0x1407ad390 symbol=Script_UserHasEAAccess status=cleaned name=Script_UserHasEAAccess subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Script_UserHasEAAccess(SQState* s)
{
    bool r;
    if (g_pEngine_14D415040)
    {
        typedef bool (*Fn)(void*);
        void** vt = *reinterpret_cast<void***>(g_pEngine_14D415040);
        r = reinterpret_cast<Fn>(vt[0x530 / 8])(g_pEngine_14D415040);
    }
    else
    {
        sub_1408ddb70("Script_UserHasEAAccess: no engine pointer.\n");
        r = false;
    }
    sub_141061cd0(s, r);
    return RetOne(s);
}

} // namespace ClientSqBindings
