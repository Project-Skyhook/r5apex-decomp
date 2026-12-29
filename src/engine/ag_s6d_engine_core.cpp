// Source Engine: Engine core dispatch thunks, client/model accessors,
// key-binding lookups, static prop lookup, and job group initialization.
#include "tier0/platform.h"
#include <intrin.h>

extern "C" {
    void OriginShowBrowserUI(s32 mode, void* param, s32 a, s32 b);                    // 0x1410a3d00
    void EngineThunk_Pre(void* self, void* d, void* e, void* f);                      // 0x140217800
    void* Model_PreLoad(void* self);                                                  // 0x140252f10
    void* EngineCmd_GetStr(void* arg);                                                // 0x140210750
    void* EngineCmd_Strncpy(char* dst, const char* src, s64 maxLen);                  // 0x1411bd6d0
    bool Key_CodeForBinding(const char* name, s32* outCode, void* a, s32 b, s32 c, s32 d); // 0x140241900
    u32 JT_AllocateJob();                                                             // 0x14045cdf0
}

extern u8 g_OriginUiParam;               // 0x1634f379c
extern void* g_EngineSoundObj;           // 0x141741310
extern float g_EngineAudioMinDist;       // 0x141730aa8
extern float g_EngineAudioMaxDist;       // 0x141730aac
extern void* g_EngineUiMgr;              // 0x14b3833a0
extern void* g_ModelSys_253350;          // 0x14d40b328
extern const char g_EngineClientStrBuf[];// 0x14b37b8a0
extern void* g_InputSys_2042d0;          // 0x14d40b380
extern u8 g_ClientMgr_204270[];          // 0x14180a080
extern void* g_StaticPropMdl_2913c0;     // 0x14d40b328
extern u8* g_StaticPropTbl_2913c0;       // 0x141744e80
extern u8 g_JobSlots_45b3b0[];           // 0x167ee3e00

struct ClientSlot620
{
    u8 data[0x620];
};

extern ClientSlot620 g_ClientSlots_1ffbf0[32]; // 0x163597680
extern u8 g_ClientDirty_1ffbf0[32];            // 0x163597660

struct EngineThunkTarget
{
    u8 pad00[0x20];
    u8 sub20[0x18]; // +0x20
    void** obj;     // +0x38
    u8 pad40[0x10];
    void* arg1;     // +0x50
    void* arg2;     // +0x58
    void* pre1;     // +0x60
    void* pre2;     // +0x68
};

struct ModelLoaderObj
{
    u8 pad00[0x68];
    u8* entries; // +0x68
};

struct EnginePairKey
{
    s64 a;
    u64 b;
};

// @decomp va=0x140217970 symbol=EngineThunk_Dispatch9 status=cleaned name=sub_140217970 subsys=engine_core
extern "C" DECOMP_NOINLINE void EngineThunk_Dispatch9(EngineThunkTarget* self)
{
    ((void (*)(EngineThunkTarget*, void*, void*))self->obj[0x48 / 8])(self, self->arg1, self->arg2);
}

// @decomp va=0x140217980 symbol=EngineThunk_PreAndDispatch9 status=cleaned name=sub_140217980 subsys=engine_core
extern "C" DECOMP_NOINLINE void EngineThunk_PreAndDispatch9(EngineThunkTarget* self)
{
    EngineThunk_Pre(self, self->pre1, self->pre2, self->sub20);
    ((void (*)(EngineThunkTarget*, void*, void*))self->obj[0x48 / 8])(self, self->arg1, self->arg2);
}

// @decomp va=0x1401f8fb0 symbol=Engine_FloatSignBit status=cleaned name=sub_1401f8fb0 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 Engine_FloatSignBit(float v)
{
    __m128 vx = _mm_set_ss(v);
    __m128 zero = _mm_setzero_ps();
    return _mm_movemask_ps(_mm_cmplt_ss(vx, zero));
}

// @decomp va=0x1401ffec0 symbol=CEngineClient_ShowBrowser status=cleaned name=CEngineClient::vfunc_367 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_ShowBrowser()
{
    OriginShowBrowserUI(8, &g_OriginUiParam, 0, 0);
}

// @decomp va=0x140255e10 symbol=CModelLoader_MarkEntry status=cleaned name=CModelLoader::vfunc_21 subsys=engine_core
extern "C" DECOMP_NOINLINE void CModelLoader_MarkEntry(ModelLoaderObj* self, u16 idx)
{
    u8* entry = self->entries + (u64)idx * 0x160;
    *(u16*)(entry + 0x152) |= 1;
}

// @decomp va=0x1401f8f60 symbol=Engine_PackFloat4 status=cleaned name=sub_1401f8f60 subsys=engine_core
extern "C" DECOMP_NOINLINE float* Engine_PackFloat4(float* out, float x, float y, float z, float w)
{
    __m128 v = _mm_set_ps(w, z, y, x);
    _mm_storeu_ps(out, v);
    return out;
}

// @decomp va=0x140205920 symbol=CEngineClient_SoundStopAll status=cleaned name=CEngineClient::vfunc_310 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_SoundStopAll()
{
    ((void (*)(void*, s32, s32))(*(void***)&g_EngineSoundObj)[0x58 / 8])(&g_EngineSoundObj, -1, 0);
}

// @decomp va=0x1402047d0 symbol=CEngineClient_ResetAudioDist status=cleaned name=CEngineClient::vfunc_217 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_ResetAudioDist()
{
    g_EngineAudioMinDist = 24000.0f;
    g_EngineAudioMaxDist = 0.0f;
}

// @decomp va=0x140288ed0 symbol=Engine_NotifyUiMgr status=cleaned name=sub_140288ed0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_NotifyUiMgr()
{
    u8* mgr = (u8*)g_EngineUiMgr;
    if (!mgr)
        return;
    void* panel = *(void**)(mgr + 0x3b8);
    if (!panel)
        return;
    ((void (*)(void*))(*(void***)panel)[0x7b0 / 8])(panel);
}

// @decomp va=0x14027b420 symbol=EnginePairKey_Less status=cleaned name=sub_14027b420 subsys=engine_core
extern "C" DECOMP_NOINLINE bool EnginePairKey_Less(const EnginePairKey* lhs, const EnginePairKey* rhs)
{
    if (!lhs->b || !rhs->b)
        return lhs->a < rhs->a;
    if (lhs->a == rhs->a)
        return lhs->b < rhs->b;
    return lhs->a < rhs->a;
}

// @decomp va=0x140253350 symbol=Model_ReloadIfNeeded status=cleaned name=sub_140253350 subsys=engine_core
extern "C" DECOMP_NOINLINE void Model_ReloadIfNeeded(u8* self)
{
    if (self[0x108] & 2)
    {
        void* sys = g_ModelSys_253350;
        ((void (*)(void*, u16))(*(void***)sys)[0x140 / 8])(sys, *(u16*)(self + 0x140));
    }
    if (*(u16*)(self + 0x140) != 0xffff)
        Model_PreLoad(self);
}

// @decomp va=0x140201bc0 symbol=CEngineClient_GetCommandStr status=cleaned name=CEngineClient::vfunc_14 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CEngineClient_GetCommandStr(void* self, void* arg, char* dst, s32 maxLen)
{
    (void)self;
    void* ret = EngineCmd_GetStr(arg);
    s64 len = maxLen;
    EngineCmd_Strncpy(dst, g_EngineClientStrBuf, len);
    if (len > 0)
        dst[len - 1] = 0;
    return ret;
}

// @decomp va=0x1402042d0 symbol=CEngineClient_GetKeyBindingName status=cleaned name=CEngineClient::vfunc_191 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_GetKeyBindingName(void* self, const char* bind, void** outName, void* a)
{
    (void)self;
    if (!bind)
        return false;
    s32 code;
    if (!Key_CodeForBinding(bind, &code, a, -1, 0, -1))
        return false;
    void* inputSys = g_InputSys_2042d0;
    *outName = ((void* (*)(void*, s32))(*(void***)inputSys)[0xc8 / 8])(inputSys, code);
    return true;
}

// @decomp va=0x140205480 symbol=CEngineClient_GetKeyBindingNameEx status=cleaned name=CEngineClient::vfunc_294 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_GetKeyBindingNameEx(void* self, const char* bind, void** outName, void* a, s32 b, s32 c, s32 d)
{
    (void)self;
    if (!bind)
        return false;
    s32 code;
    if (!Key_CodeForBinding(bind, &code, a, b, c, d))
        return false;
    void* inputSys = g_InputSys_2042d0;
    *outName = ((void* (*)(void*, s32))(*(void***)inputSys)[0xc8 / 8])(inputSys, code);
    return true;
}

// @decomp va=0x140204270 symbol=CEngineClient_vfunc61 status=cleaned name=CEngineClient::vfunc_61 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_vfunc61(void* self, bool flag)
{
    (void)self;
    void* mgr = g_ClientMgr_204270;
    s32 slot = ((s32 (*)(void*))(*(void***)mgr)[0x28 / 8])(mgr);
    g_ClientMgr_204270[(s64)slot * 0x34a28 + 0x18d70] = flag;
}

// @decomp va=0x1401ffbf0 symbol=CEngineClient_vfunc355 status=cleaned name=CEngineClient::vfunc_355 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_vfunc355(void* self, u8* slot)
{
    (void)self;
    if (!slot)
        return;
    *(u64*)(slot + 0x00) = 0;
    *(u64*)(slot + 0x08) = 0;
    *(u64*)(slot + 0x14) = 0;
    *(u32*)(slot + 0x1c) = 0;
    slot[0x120] = 0;
    slot[0x220] = 0;
    slot[0x20] = 0;
    slot[0x10] = 0;
    for (s32 i = 0; i < 32; ++i)
    {
        if ((u8*)&g_ClientSlots_1ffbf0[i] == slot)
        {
            g_ClientDirty_1ffbf0[i] = 0;
            return;
        }
    }
}

// @decomp va=0x1402913c0 symbol=CStaticPropMgr_vfunc0 status=cleaned name=CStaticPropMgr::vfunc_0 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CStaticPropMgr_vfunc0(void* self, u32 idx)
{
    (void)self;
    void* mdl = g_StaticPropMdl_2913c0;
    u8* hdr = ((u8* (*)(void*, u16, s32))(*(void***)mdl)[0x68 / 8])(
        mdl, *(u16*)(g_StaticPropTbl_2913c0 + ((u64)idx << 5)), 0);
    s32 off = *(s32*)(hdr + 0x0c);
    return off ? (hdr + off) : nullptr;
}

// @decomp va=0x14045b3b0 symbol=JT_BeginJobGroup status=cleaned name=JT_BeginJobGroup subsys=engine_core
extern "C" DECOMP_NOINLINE u32 JT_BeginJobGroup(u32 parent)
{
    u32 id = JT_AllocateJob();
    u8* slot = g_JobSlots_45b3b0 + ((u64)id << 6);
    if (parent)
    {
        u8* p = g_JobSlots_45b3b0 + ((u64)(parent & 0xfff) << 6);
        _InterlockedExchangeAdd((volatile long*)(p + 0x14), 1);
    }
    *(u32*)(slot + 0x14) = 1;
    *(u64*)(slot + 0x00) = 0;
    *(u64*)(slot + 0x08) = 0;
    *(u32*)(slot + 0x10) = 0;
    *(u32*)(slot + 0x1c) = 0;
    *(u64*)(slot + 0x28) = 0;
    u32 hi = (u32)(*(u64*)(slot + 0x20) >> 32) & 0xfffff000u;
    *(u32*)(slot + 0x18) = parent;
    return hi | id | 0x3000u;
}
