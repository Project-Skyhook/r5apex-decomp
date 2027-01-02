#include <cassert>
// @decomp-ltcg
// @decomp-remove-flags /GT /fp:fast
// @decomp-flags /GA /fp:precise
// MaterialSystem: SSAO compute and composite render pass.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace SSAORenderPass {

struct Object { void** methods; };

template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args) {
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}

struct CommandBuffer {
    u64 reserved;
    u8* data;
    u32 offset;
};

struct Shader {
    u8 pad[0x18];
    const u64* layout;
};

struct ComputeShader {
    u8 pad[0x10];
    void** ppShader;
};

struct ConstantSlot {
    u32 slot;
    void* buffer;
};

struct ConstantBufferCount {
    s32 value;
};

struct ConVar {
    u8 pad[0x68];
    float m_fValue;
    s32 m_nValue;
};

struct TexEntry {
    u8 pad0[0x20];
    void* uavOrPtr;
    u8 pad28[0x26];
    u16 flags;
    u16 pad50;
    u16 isIndirect;
    u16 pad54[2];
};
static_assert(sizeof(TexEntry) == 0x58, "TexEntry size");

struct Bindings {
    void* targets[8];
    u8 pad[0x78];
    s32 count;
    u8 reserved[0x14];
};
static_assert(sizeof(Bindings) == 0xd0, "Bindings size");

struct TargetBinding {
    s16* handles;
    u32 targetCount;
    s16 depth;
    void** views;
    u32 viewCount;
    u32 first;
    s32 flags;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
};

struct ViewportInt {
    s32 x, y;
    u32 w, h;
};

struct Viewport {
    float x, y, width, height, minDepth, maxDepth;
};

struct ShaderBindState {
    u8 pad[0x28];
    void* pCS;
};

struct TexSlotPair {
    u16 handle;
    u32 mode;
};

extern "C" __declspec(selectany) unsigned long _tls_index = 0;

extern "C" {
#pragma comment(linker, "/include:g_SSAOThreadPrefix")
#pragma section(".tlsdata", long, read, write)
#pragma section(".tlsdata$ZZZ", long, read, write)
__declspec(selectany) __declspec(allocate(".tlsdata")) unsigned char g_SSAOThreadPrefix[0x10] = {};
#pragma comment(linker, "/alternatename:g_MatThreadMode_10=g_SSAOMatThreadModeSlot")
__declspec(selectany) __declspec(allocate(".tlsdata$ZZZ")) s32 g_SSAOMatThreadModeSlot = 0;
extern __declspec(thread) s32 g_MatThreadMode_10;

extern Object* g_pMaterialSystem_14D40B378;
extern Object* g_pD3D11Ctx_14D3F7F10;
extern ShaderBindState* g_pShaderState_14171AC68;
extern u8 g_ShaderLayout_14171A08A;
extern u64 g_BoundShaderMask_14171AE78;

extern u16 g_StateCompositeA_14D3F7D98;
extern u16 g_StateCompositeB_14D3F7D9A;
extern Shader* g_pFullscreenVS_14D3F7DA0;
extern void* g_pDownsamplePS_14D3F7DA8[3];
extern void* g_pDownsampleHbaoPS_14D3F7DC0;
extern void* g_pPass2PS_14D3F7DC8[2];
extern ComputeShader* g_pCS_A_14D3F7DD8;
extern ComputeShader* g_pCS_B_14D3F7DE0;
extern ComputeShader* g_pCS_C_14D3F7DE8;
extern ComputeShader* g_pCS_Half_14D3F7DF0[2];
extern ComputeShader* g_pCS_Up_14D3F7E00[2];
extern ComputeShader* g_pCS_Main0_14D3F7E10;
extern ComputeShader* g_pCS_Main1_14D3F7E18[2];
extern void* g_pCompositeDebugPS_14D3F7E28[2];
extern void* g_pCompositePS_14D3F7E38[2];
extern u16 g_RenderState_14D3F7E48;
extern u32 g_Width_14D3F7E4C;
extern u32 g_Height_14D3F7E50;
extern u32 g_HalfW_14D3F7E5C;
extern u32 g_HalfH_14D3F7E60;
extern u32 g_Slices_14D3F7E64;
extern u16 g_TexA_14D3F7E68;
extern u16 g_TexB_14D3F7E6A;
extern u16 g_TexC_14D3F7E6C;
extern u16 g_TexD_14D3F7E6E;
extern u16 g_TexE_14D3F7E70;
extern u16 g_TexF_14D3F7E72;
extern void* g_CBufA_14D3F7E78;
extern void* g_CBufB_14D3F7E80;
extern s16 g_DepthTex_14D3F7F28;
extern Bindings g_CurrentBindings_14D3FC768;
extern void* g_UavSlot0_14D4031D0;
extern u32 g_UavCount_14D403218;
extern u16 g_TexBaseA_141322DF8;
extern s16 g_TexBaseB_141322F68;
extern TexEntry** g_TexPages_167200588;

extern ConVar* g_cv_141988318;
extern ConVar* g_cv_141988458;
extern ConVar* g_cv_1419886D8;
extern ConVar* g_cv_141988B38;
extern ConVar* g_cv_141988BD8;
extern ConVar* g_cv_141988E58;
extern ConVar* g_cv_141988EF8;
extern ConVar* g_cv_141989178;

void Play_1403AB240(CommandBuffer*);
CommandBuffer* Reserve_1403DE660(void (*)(CommandBuffer*), u32, u32);
void Commit_1403DF1B0(u32);
void UpdateSSAOConstants_1403FC530(ViewportInt, bool);
void SetState_140413D40(bool);
void BindShaderPair_1403B51B0(Shader*, void*, void*);
u8 HashLookup64_140416C50(u64, u64*);
void SetRenderShaderState_14041AF20(u16);
void BindShaderConstants_1403F0AC0(Shader*, void*, void*, void*, const ConstantSlot*, ConstantBufferCount, u16);
void BindRenderTarget_1403F9B80(const u16*, u32, s16, u32, u32, const ViewportInt*);
void BindTex_1404131A0(u32, u16);
void DrawFullScreenQuad_1403F5AA0();
void ResetState_140410560();
void SetBindings_140413660(Bindings*);
void SetTexSlot_140413580(u32, u16, u32);
void FlushViews_1403FDC70();
void FlushState_14040D520();
void RunBlurPass_1403EC6F0(s32, u16, u16, u16, u16, float);
void SetTargets_140413C20(TargetBinding*, Viewport*);
void EndPass_140418BE0();
}

static FORCEINLINE void BindShaderConstantsInline(Shader* shader, void* pixelShader, const ConstantSlot* slots, s32 count, u16 state) {
    BindShaderPair_1403B51B0(shader, nullptr, pixelShader);
    const u8 layout = HashLookup64_140416C50(*shader->layout, nullptr);
    if (layout != g_ShaderLayout_14171A08A) {
        g_ShaderLayout_14171A08A = layout;
        g_BoundShaderMask_14171AE78 = ~0ULL;
    }
    if (count > 0) {
        const auto* buffers = reinterpret_cast<void* const*>(&slots->buffer);
        size_t i = static_cast<unsigned>(count);
        do {
            const u32 cslot = slots->slot;
            Call<0x80, void>(g_pD3D11Ctx_14D3F7F10, cslot, 1u, buffers);
            Call<0x38, void>(g_pD3D11Ctx_14D3F7F10, cslot, 1u, buffers);
            buffers += 2;
            ++slots;
        } while (--i);
    }
    SetRenderShaderState_14041AF20(state);
}

static FORCEINLINE TexEntry& LookupTex(u16 handle) {
    u64 index = static_cast<u32>(static_cast<s16>(handle) - g_TexBaseB_141322F68);
    return g_TexPages_167200588[index >> 7][index & 0x7f];
}

static FORCEINLINE void* LookupUav(u16 handle) {
    void* ptr = LookupTex(handle).uavOrPtr;
    return LookupTex(handle).isIndirect != 0 ? *reinterpret_cast<void**>(ptr) : ptr;
}

static FORCEINLINE void SetComputeShaderAndCB(ComputeShader* cs, const ConstantSlot* slot) {
    void* pCS = *cs->ppShader;
    Call<0x228, void>(g_pD3D11Ctx_14D3F7F10, pCS, nullptr, 0u);
    g_pShaderState_14171AC68->pCS = pCS;
    Call<0x238, void>(g_pD3D11Ctx_14D3F7F10, slot->slot, 1u, &slot->buffer);
}

static FORCEINLINE void BindUav0AndFlush(u16 handle) {
    g_UavSlot0_14D4031D0 = LookupUav(handle);
    if (g_UavCount_14D403218 <= 1)
        g_UavCount_14D403218 = 1;
    FlushViews_1403FDC70();
    FlushState_14040D520();
}

static FORCEINLINE void ClearUavSlot(u32 slot) {
    void* nullUav = nullptr;
    Call<0x220, void>(g_pD3D11Ctx_14D3F7F10, slot, 1u, &nullUav, nullptr);
}

static FORCEINLINE void ClearUavSlotRef(u32 slot, void*& nullUav) {
    nullUav = nullptr;
    Call<0x220, void>(g_pD3D11Ctx_14D3F7F10, slot, 1u, &nullUav, nullptr);
}

static FORCEINLINE void DispatchWith1Srv(u16 srvTex, u16 uavTex, u32 dx, u32 dy, u32 dz) {
    SetTexSlot_140413580(0, srvTex, 1);
    BindUav0AndFlush(uavTex);
    Call<0x148, void>(g_pD3D11Ctx_14D3F7F10, dx, dy, dz);
    ClearUavSlot(0);
}

static FORCEINLINE void DispatchWith1SrvRef(u16 srvTex, u16 uavTex, u32 dx, u32 dy, u32 dz, void*& nullUav) {
    SetTexSlot_140413580(0, srvTex, 1);
    BindUav0AndFlush(uavTex);
    Call<0x148, void>(g_pD3D11Ctx_14D3F7F10, dx, dy, dz);
    ClearUavSlotRef(0, nullUav);
}

static FORCEINLINE void DispatchWith2Srvs(const TexSlotPair (&slots)[2], u16 uavTex, u32 dx, u32 dy, u32 dz) {
    for (s32 i = 0; i < 2; ++i) {
        SetTexSlot_140413580(i, slots[i].handle, slots[i].mode);
    }
    BindUav0AndFlush(uavTex);
    Call<0x148, void>(g_pD3D11Ctx_14D3F7F10, dx, dy, dz);
}

static FORCEINLINE void BindRenderTargetInline(
    const u16* targets, s32 targetCount, s16 depth,
    const u16* uavs, s32 uavCount, const ViewportInt* vp) {
    TargetBinding binding;
    memset(&binding, 0, sizeof(binding));
    binding.handles = const_cast<s16*>(reinterpret_cast<const s16*>(targets));
    binding.depth = depth;
    binding.targetCount = targetCount;
    binding.first = (uavCount > 0) ? targetCount : 0;
    binding.viewCount = uavCount;
    binding.flags = 0;
    u16 texW = 0, texH = 0;
    if (vp) {
        binding.x = vp->x;
        binding.y = vp->y;
        binding.w = vp->w;
        binding.h = vp->h;
    } else {
        binding.x = 0;
        binding.y = 0;
        binding.w = texW;
        binding.h = texH;
    }

    Viewport vpF;
    memset(&vpF, 0, sizeof(vpF));
    vpF.x = static_cast<float>(vp ? vp->x : 0);
    vpF.y = static_cast<float>(vp ? vp->y : 0);
    vpF.width = static_cast<float>(vp ? vp->w : texW);
    vpF.height = static_cast<float>(vp ? vp->h : texH);
    vpF.minDepth = 0.0f;
    vpF.maxDepth = 1.0f;

    void* views[8];
    for (s32 i = 0; i < uavCount; ++i) {
        views[i] = LookupUav(uavs[i]);
    }
    binding.views = views;
    SetTargets_140413C20(&binding, &vpF);
}

extern "C" DECOMP_NOINLINE void BindShaderPair_1403B51B0(Shader* a, void* /*unused*/, void* b) {
    void* pA = *reinterpret_cast<void** const*>(reinterpret_cast<u8*>(a) + 0x10);
    Call<0x58, void>(g_pD3D11Ctx_14D3F7F10, pA, nullptr, 0u);
    *reinterpret_cast<void**>(reinterpret_cast<u8*>(g_pShaderState_14171AC68) + 0x00) = pA;
    void* pB = b ? *reinterpret_cast<void** const*>(reinterpret_cast<u8*>(b) + 0x10) : nullptr;
    Call<0x48, void>(g_pD3D11Ctx_14D3F7F10, pB, nullptr, 0u);
    *reinterpret_cast<void**>(reinterpret_cast<u8*>(g_pShaderState_14171AC68) + 0x08) = pB;
}

extern "C" DECOMP_NOINLINE void BindShaderConstants_1403F0AC0(Shader* shader, void* /*unused*/, void* pixelShader, void* /*unused2*/,
    const ConstantSlot* slots, ConstantBufferCount countInput, u16 state) {
    BindShaderConstantsInline(shader, pixelShader, slots, countInput.value, state);
}

extern "C" __declspec(dllexport) void* KeepSSAOShaderBinders(Shader* shader, void* pixelShader,
    const ConstantSlot* slots, ConstantBufferCount countInput, u16 state) {
    BindShaderPair_1403B51B0(shader, nullptr, pixelShader);
    BindShaderConstants_1403F0AC0(shader, nullptr, pixelShader, nullptr, slots, countInput, state);
    return &g_pD3D11Ctx_14D3F7F10;
}

} // namespace SSAORenderPass

using namespace SSAORenderPass;

// @decomp va=0x1403fcd70 symbol=RenderSSAO_1403FCD70 status=cleaned
extern "C" DECOMP_NOINLINE void RenderSSAO_1403FCD70(bool flag) {
    if (g_MatThreadMode_10 != 0) {
        struct Cmd {
            void (*execute)(bool);
            u64 arg;
        };
        CommandBuffer* buf = Reserve_1403DE660(Play_1403AB240, sizeof(Cmd), 7);
        Cmd* cmd = reinterpret_cast<Cmd*>(buf->data + buf->offset);
        memset(&cmd->arg, 0, 8);
        cmd->execute = &RenderSSAO_1403FCD70;
        *reinterpret_cast<bool*>(&cmd->arg) = flag;
        Commit_1403DF1B0(sizeof(Cmd));
        return;
    }

    struct CMatRenderContextPtr {
        Object* p;
        FORCEINLINE CMatRenderContextPtr() : p(Call<0x3f0, Object*>(g_pMaterialSystem_14D40B378)) {}
        FORCEINLINE ~CMatRenderContextPtr() { Call<0x8, void>(p); }
    } ctxGuard;
    Object* ctx = ctxGuard.p;
    ViewportInt vp;
    Call<0x1f8, void>(ctx, &vp.x, &vp.y, &vp.w, &vp.h);

    u32 ratio = (vp.h - 1 + g_Height_14D3F7E50) / g_Height_14D3F7E50;
    unsigned long bitIdx;
    u32 mipLevel = _BitScanReverse(&bitIdx, ratio - 1) ? (bitIdx + 1) : 0;
    mipLevel = (mipLevel < 2u) ? mipLevel : 2u;

    UpdateSSAOConstants_1403FC530(vp, flag);

    u32 halfW = g_HalfW_14D3F7E5C;
    u32 fullW = g_Width_14D3F7E4C;
    u32 fullH = g_Height_14D3F7E50;
    ConstantSlot cbA;
    cbA.slot = 1;
    cbA.buffer = g_CBufA_14D3F7E78;
    ConstantSlot cbB;
    cbB.slot = 1;
    cbB.buffer = g_CBufB_14D3F7E80;

    u32 fullW16 = (fullW + 15) >> 4;
    u32 fullH16 = (fullH + 15) >> 4;
    u32 halfW8 = (halfW + 7) >> 3;
    u32 halfH = g_HalfH_14D3F7E60;
    u32 halfH8 = (halfH + 7) >> 3;
    u32 halfW2 = (halfW + 1) >> 1;
    u32 halfH2 = (halfH + 1) >> 1;
    u32 slices16 = (g_Slices_14D3F7E64 + 15) >> 4;
    u32 fullW8 = (g_Width_14D3F7E4C + 7) >> 3;
    u32 fullH8 = (g_Height_14D3F7E50 + 7) >> 3;

    Call<0x478, void>(ctx);
    SetState_140413D40(true);

    s16 depthTex = g_DepthTex_14D3F7F28;
    LookupTex(static_cast<u16>(depthTex)).flags &= 0xf80f;

    s32 mode = g_cv_141988BD8->m_nValue;
    s32 quality = g_cv_141988318->m_nValue;
    quality = (quality < 0) ? 0 : quality;
    quality = (quality < 2) ? quality : 2;

    bool useHbao;
    if (quality != 0 && g_cv_141989178->m_nValue != 0 && static_cast<u32>(mode - 2) <= 1) {
        useHbao = true;
    } else {
        useHbao = false;
    }

    const ViewportInt* targetVp;
    if (g_cv_141988458->m_nValue != 0 && vp.h < g_Height_14D3F7E50) {
        targetVp = &vp;
    } else {
        targetVp = nullptr;
    }

    void* ps1 = useHbao ? g_pDownsampleHbaoPS_14D3F7DC0 : g_pDownsamplePS_14D3F7DA8[mipLevel];
    BindShaderConstantsInline(g_pFullscreenVS_14D3F7DA0, ps1, &cbA, 1, g_RenderState_14D3F7E48);
    BindRenderTarget_1403F9B80(&g_TexA_14D3F7E68, 1, -2, 0, 0, targetVp);
    BindTex_1404131A0(0, static_cast<u16>(depthTex));
    DrawFullScreenQuad_1403F5AA0();
    ResetState_140410560();

    if (mode > 0 && (mode <= 3 || static_cast<u32>(mode - 5) <= 2)) {
        BindShaderConstants_1403F0AC0(
            g_pFullscreenVS_14D3F7DA0, nullptr, g_pPass2PS_14D3F7DC8[useHbao ? 1 : 0], nullptr,
            &cbA, ConstantBufferCount{ 1 }, g_RenderState_14D3F7E48);
        BindRenderTarget_1403F9B80(&g_TexB_14D3F7E6A, 1, -2, 0, 0, targetVp);
        BindTex_1404131A0(0, g_TexA_14D3F7E68);
        DrawFullScreenQuad_1403F5AA0();
        ResetState_140410560();
    }

    Bindings empty = g_CurrentBindings_14D3FC768;
    memset(empty.targets, 0, sizeof(empty.targets));
    empty.count = 0;
    SetBindings_140413660(&empty);

    if (static_cast<u32>(mode - 1) <= 2) {
        SetComputeShaderAndCB(g_pCS_Half_14D3F7DF0[useHbao ? 1 : 0], &cbB);
        DispatchWith1Srv(g_TexA_14D3F7E68, g_TexE_14D3F7E70, halfW2, halfH2, slices16);

        ComputeShader* mainShaders[3] = {
            g_pCS_Main0_14D3F7E10,
            g_pCS_Main1_14D3F7E18[useHbao ? 1 : 0],
            g_pCS_Main1_14D3F7E18[useHbao ? 1 : 0],
        };
        s32 idx = mode - 1;
        idx = (idx <= 0) ? 0 : idx;
        SetComputeShaderAndCB(mainShaders[idx], &cbA);
        TexSlotPair slots[2];
        slots[0].handle = g_TexE_14D3F7E70;
        slots[0].mode = 1;
        slots[1].handle = g_TexB_14D3F7E6A;
        slots[1].mode = 1;
        DispatchWith2Srvs(slots, g_TexF_14D3F7E72, halfW8, halfH8, g_Slices_14D3F7E64);
    } else {
        ComputeShader* csList[4] = {
            g_pCS_A_14D3F7DD8,
            g_pCS_B_14D3F7DE0,
            g_pCS_C_14D3F7DE8,
            g_pCS_C_14D3F7DE8,
        };
        s32 idx = mode - 4;
        idx = (idx <= 0) ? 0 : idx;
        assert(idx >= 0 && idx < 4);
        SetComputeShaderAndCB(csList[idx], &cbA);
        TexSlotPair slots[2];
        slots[0].handle = g_TexA_14D3F7E68;
        slots[0].mode = 1;
        slots[1].handle = g_TexB_14D3F7E6A;
        slots[1].mode = 1;
        DispatchWith2Srvs(slots, g_TexC_14D3F7E6C, fullW16, fullH16, 1u);
    }
    {
        u16 texList3[4];
        union { void* nullUav; u16 handle; } uavOrTarget;
        ClearUavSlotRef(0, uavOrTarget.nullUav);
        ClearUavSlotRef(1, uavOrTarget.nullUav);

        if (mode == 1 || mode == 2 || mode == 3) {
            SetComputeShaderAndCB(g_pCS_Up_14D3F7E00[useHbao ? 1 : 0], &cbB);
            DispatchWith1SrvRef(g_TexF_14D3F7E72, g_TexC_14D3F7E6C, fullW8, fullH8, 1u, uavOrTarget.nullUav);
        }

        if (g_cv_1419886D8->m_nValue != 0) {
            float blurParam = g_cv_141988B38->m_fValue;
            s32 blurMode = (blurParam != 0.0f) ? 3 : 0;
            RunBlurPass_1403EC6F0(blurMode + (useHbao ? 1 : 0), g_TexC_14D3F7E6C, g_TexA_14D3F7E68, g_TexD_14D3F7E6E, g_TexC_14D3F7E6C, blurParam);
            ClearUavSlotRef(0, uavOrTarget.nullUav);
        }

    if (g_cv_141988E58->m_nValue != 0) {
        BindShaderConstantsInline(g_pFullscreenVS_14D3F7DA0, g_pCompositeDebugPS_14D3F7E28[useHbao ? 1 : 0], &cbA, 1, g_RenderState_14D3F7E48);
        uavOrTarget.handle = static_cast<u16>(g_TexBaseA_141322DF8 + 0x20);
        texList3[0] = g_TexC_14D3F7E6C;
        texList3[1] = static_cast<u16>(depthTex);
        texList3[2] = g_TexA_14D3F7E68;
        BindRenderTargetInline(&uavOrTarget.handle, 1, -2, nullptr, 0, &vp);

        s32 count = 3 - 2 * static_cast<s32>(!useHbao);
        const u16* pTex = texList3;
        for (s32 i = 0; i < count; ++i, ++pTex) {
            BindTex_1404131A0(i, *pTex);
        }
    } else {
        u16 compState = (g_cv_141988EF8->m_nValue != 0) ? g_StateCompositeB_14D3F7D9A : g_StateCompositeA_14D3F7D98;
        BindShaderConstantsInline(g_pFullscreenVS_14D3F7DA0, g_pCompositePS_14D3F7E38[useHbao ? 1 : 0], &cbA, 1, compState);
        uavOrTarget.handle = static_cast<u16>(g_TexBaseA_141322DF8 + 0x20);
        u16 texList[5] = {
            static_cast<u16>(g_TexBaseA_141322DF8 + 0x13),
            static_cast<u16>(g_TexBaseA_141322DF8 + 0x11),
            g_TexC_14D3F7E6C,
            static_cast<u16>(depthTex),
            g_TexA_14D3F7E68,
        };
        u16 uav = static_cast<u16>(g_TexBaseA_141322DF8 + 0x12);
        BindRenderTargetInline(&uavOrTarget.handle, 1, -2, &uav, 1, &vp);

        s32 count = 5 - 2 * static_cast<s32>(!useHbao);
        const u16* pTex = texList;
        for (s32 i = 0; i < count; ++i, ++pTex) {
            BindTex_1404131A0(i, *pTex);
        }
    }

    }

    DrawFullScreenQuad_1403F5AA0();
    ResetState_140410560();
    Call<0x480, void>(ctx);
    EndPass_140418BE0();
}
