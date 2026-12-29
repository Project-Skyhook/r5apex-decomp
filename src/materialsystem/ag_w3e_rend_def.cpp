// Render context identity matrix load and shader lookup helpers.

#include <stddef.h>
#include <stdint.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int s32;
typedef long long s64;

#define DECOMP_NOINLINE __declspec(noinline)

struct __declspec(align(16)) Mat4x4A_w3e_rt {
    float m[4][4];
};

struct ShaderEntry_w3e_rt {
    virtual const char* GetName() = 0;
};

struct ShaderTex_w3e_rt {
    struct Methods {
        void* slots[43];
        u16 (*GetHandle)(ShaderTex_w3e_rt*, s32);
    }* methods;
};

struct MapData_w3e_rt {
    void* data;
    u32 rowPitch;
    u32 depthPitch;
};

struct D3DCtx_w3e_rt {
    struct Methods {
        void* slots[14];
        s32 (*Map)(D3DCtx_w3e_rt*, void*, u32, u32, u32, MapData_w3e_rt*);
        void (*Unmap)(D3DCtx_w3e_rt*, void*, u32);
    }* methods;
};

struct ShaderDrawState_w3e_rt {
    u8 pad00[16];
    void* buffer;
    u8 pad18[96];
    u16* handlePtr;
};

struct FloatPair_w3e_rt {
    float x;
    float y;
};

struct DepthWriteParams_w3e_rt {
    u32 flags;
    u8 pad04[20];
    s32 frame;
    u8 pad1c[12];
    ShaderTex_w3e_rt* texture;
    FloatPair_w3e_rt transform[3];
};

extern "C" {
    extern u32 g_MatDirtyMask_w3e_rt;
    extern u8 g_LightBase_w3e_rt[];
    extern ShaderEntry_w3e_rt* g_ShaderList_w3e_rt[32];
    extern D3DCtx_w3e_rt* g_pD3DCtx_w3e_rt;
}

static __forceinline s32 StrCaseCmp_w3e_rt(const char* left, const char* right) {
    const u8* a = reinterpret_cast<const u8*>(left);
    const u8* b = reinterpret_cast<const u8*>(right);
    for (;;) {
        s32 x = *a++;
        s32 y = *b++;
        if (x == y) {
            if (!x) return 0;
        } else {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
        x = *a++;
        y = *b++;
        if (x == y) {
            if (!x) return 0;
        } else {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

// @decomp va=0x1403d0d70 size=104 status=cleaned symbol=CMatRCtx_LoadIdentity_w3e
extern "C" DECOMP_NOINLINE void CMatRCtx_LoadIdentity_w3e(void*, s32 idx) {
    g_MatDirtyMask_w3e_rt |= (1 << idx);
    u32 depth = *reinterpret_cast<u32*>(g_LightBase_w3e_rt + 0x578 + static_cast<s64>(idx) * 4);
    Mat4x4A_w3e_rt* dst = reinterpret_cast<Mat4x4A_w3e_rt*>(g_LightBase_w3e_rt + 0x590 + (((static_cast<s64>(depth) + (static_cast<s64>(idx) << 4)) << 6)));
    static const Mat4x4A_w3e_rt kIdentity = {{
        { 1.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 1.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 1.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 1.0f }
    }};
    *dst = kIdentity;
}

// @decomp va=0x1403df980 size=247 status=cleaned symbol=CShaderSystem_FindShader_w3e
extern "C" DECOMP_NOINLINE ShaderEntry_w3e_rt* CShaderSystem_FindShader_w3e(void*, const char* name) {
    for (s32 i = 0; i < 32; ++i) {
        ShaderEntry_w3e_rt* sh = g_ShaderList_w3e_rt[i];
        if (!StrCaseCmp_w3e_rt(sh->GetName(), name)) {
            return sh;
        }
    }
    return nullptr;
}

// @decomp va=0x14041dcf0 size=258 status=cleaned symbol=DepthWrite_vfunc11_w3e
extern "C" DECOMP_NOINLINE void DepthWrite_vfunc11_w3e(void*, const DepthWriteParams_w3e_rt* params, ShaderDrawState_w3e_rt* state) {
    u16* dst = state->handlePtr;
    if (params->flags & 0x10) {
        ShaderTex_w3e_rt* texture = params->texture;
        *dst = texture->methods->GetHandle(texture, params->frame);
        MapData_w3e_rt mapped;
        g_pD3DCtx_w3e_rt->methods->Map(g_pD3DCtx_w3e_rt, state->buffer, 0, 4, 0, &mapped);
        auto* out = static_cast<FloatPair_w3e_rt*>(mapped.data);
        void* unmapBuf = state->buffer;
        union {
            FloatPair_w3e_rt pair;
            u64 bits;
        } packed;
        packed.pair = params->transform[0];
        reinterpret_cast<volatile u64*>(out)[0] = packed.bits;
        packed.pair = params->transform[1];
        reinterpret_cast<volatile u64*>(out)[1] = packed.bits;
        packed.pair = params->transform[2];
        reinterpret_cast<volatile u64*>(out)[2] = packed.bits;
        reinterpret_cast<volatile u64*>(out)[3] = 0x3f800000ull;
        reinterpret_cast<volatile u32*>(out)[8] = 0;
        g_pD3DCtx_w3e_rt->methods->Unmap(g_pD3DCtx_w3e_rt, unmapBuf, 0);
    } else {
        *dst = 0;
    }
}
