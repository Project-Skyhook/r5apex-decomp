// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

// --- Merged from rd2_sky_update.cpp ---
namespace src_u0 {
// Source Engine materialsystem: Sky::CShader::UpdateSkyShader implementation.

namespace
{
struct Texture
{
    struct Methods
    {
        void* slots[3];
        int (*GetWidth)(Texture*);
        int (*GetHeight)(Texture*);
        void* slots5[18];
        unsigned (*GetFormat)(Texture*);
        void* slots24[19];
        u16 (*GetHandle)(Texture*, int);
    }* methods;
};
struct MapData
{
    void* data;
    u32 rowPitch, depthPitch;
};
struct Context
{
    struct Methods
    {
        void* slots[14];
        int (*Map)(Context*, void*, unsigned, unsigned, unsigned, MapData*);
        void (*Unmap)(Context*, void*, unsigned);
    }* methods;
};
struct DrawState
{
    u64 reserved;
    u64 flags;
    void* buffer;
    byte reserved2[96];
    u16 handle;
};
struct Pair
{
    float x, y;
};
struct Parameters
{
    byte reserved[8];
    float color[3];
    byte padding[28];
    Pair transform[3];
    Texture* baseTexture;
    Texture* hdrTexture;
};
extern "C" Context* g_Context_14D3F7F10;
extern "C" u16 g_TextureHandleBase_141322DF8;
}

// @decomp va=0x140423bb0 symbol=UpdateSkyShader_140423BB0 status=cleaned name=Sky::CShader::UpdateSkyShader subsys=rendering
extern "C" DECOMP_NOINLINE void UpdateSkyShader_140423BB0(void*, const Parameters* params, DrawState* __restrict state)
{
    {
        MapData mapped;
        g_Context_14D3F7F10->methods->Map(g_Context_14D3F7F10, state->buffer, 0, 4, 0, &mapped);
        auto* out = static_cast<u64*>(mapped.data);
        float width = 0.0f;
        float scale = 1.0f;
        float height = 0.0f;
        float offsetX = 0.0f;
        float offsetY = 0.0f;

        if (state->flags & 1)
        {
            Texture* texture = params->hdrTexture;
            state->handle = texture->methods->GetHandle(texture, 0);
            width = static_cast<float>(params->hdrTexture->methods->GetWidth(params->hdrTexture));
            height = static_cast<float>(params->hdrTexture->methods->GetHeight(params->hdrTexture));
            scale = 8.0f;
            offsetX = -0.5f / width;
            offsetY = -0.5f / height;
        }
        else if (params->baseTexture)
        {
            Texture* texture = params->baseTexture;
            state->handle = texture->methods->GetHandle(texture, 0);
            switch (params->baseTexture->methods->GetFormat(params->baseTexture))
            {
                case 24:
                case 25:
                    scale = 16.0f;
                    break;
            }
        }
        else
        {
            state->handle = static_cast<u16>(g_TextureHandleBase_141322DF8 + 2);
        }

        union
        {
            Pair pair;
            u64 bits;
        } packed;
        packed.pair = params->transform[0];
        reinterpret_cast<volatile u64*>(out)[0] = packed.bits;
        packed.pair = params->transform[1];
        reinterpret_cast<volatile u64*>(out)[1] = packed.bits;
        packed.pair = {params->transform[2].x + offsetX, params->transform[2].y + offsetY};
        reinterpret_cast<volatile u64*>(out)[2] = packed.bits;
        packed.pair = {width, height};
        reinterpret_cast<volatile u64*>(out)[3] = packed.bits;

        struct Color
        {
            float r, g, b;
        };
        *reinterpret_cast<Color*>(out + 4) = {
            scale * params->color[0], scale * params->color[1], scale * params->color[2]
        };
        reinterpret_cast<u32*>(out)[11] = 0;
    }
    return g_Context_14D3F7F10->methods->Unmap(g_Context_14D3F7F10, state->buffer, 0);
}
} // namespace src_u0

// --- Merged from rd2_sprite_draw.cpp ---
namespace src_u1 {
// Source Engine materialsystem: Sprite::CShader::DrawSpriteShader implementation.

namespace
{
struct DrawState
{
    byte reserved[8];
    u32 combo;
    u32 padding;
    void* constantBuffer;
    byte padding2[96];
    u16 textureHandle[2];
};

struct HandleNode
{
    u16 reserved;
    u16 option;
    u32 padding;
    void** shader;
    u8 flags;
    byte padding2[15];
};

struct ShaderRecord
{
    u16 handle;
    u16 variants[23];
};

struct Context
{
    struct Methods
    {
        void* reserved[9];
        void (*SetPsShader)(Context*, void*, void*, u32);
        void* slot10;
        void (*SetVsShader)(Context*, void*, void*, u32);
        void* slots12[4];
        void (*SetPsConstants)(Context*, u32, u32, void* const*);
    }* methods;
};

extern "C" s16 g_ActiveShaderRecord_163FE9008;
extern "C" ShaderRecord g_ShaderRecords_163F18FCE[];
extern "C" HandleNode** g_ShaderPages_163F15228;
extern "C" u64 g_ShaderPageMeta_163F15234;
extern "C" void* g_CurrentVsShader_163F151D8;
extern "C" void* g_CurrentPsShader_163F151D0;
extern "C" u8 g_ShaderVariant_14171A08A;
extern "C" u64 g_ShaderVariantMask_14171AE78;
extern "C" Context* g_Context_14D3F7F10;
extern "C" int g_SpriteShaderCombo_14D3FC744;
extern "C" bool Shader_SelectPS_1404189A0(int, int, u8*);
extern "C" void Shader_BindTextures_1404132D0(const u16*, size_t);
}

// @decomp va=0x1404247b0 symbol=DrawSpriteShader_1404247B0 status=cleaned name=Sprite::CShader::DrawSpriteShader subsys=rendering
extern "C" DECOMP_NOINLINE u32 DrawSpriteShader_1404247B0(void*, void*, void*, DrawState* state)
{
    const u16 handle = g_ShaderRecords_163F18FCE[g_ActiveShaderRecord_163FE9008].handle;
    u8 variant = 0xff;
    void* shader;
    if (handle == 0xffff)
    {
        shader = nullptr;
    }
    else
    {
        const u64 meta = g_ShaderPageMeta_163F15234;
        const int shift = static_cast<s32>(meta) >> 27;
        const s64 mask = static_cast<s64>(static_cast<s32>(static_cast<u32>(meta) << 5)) >> 5;
        const HandleNode& node = g_ShaderPages_163F15228[static_cast<u64>(handle) >> shift][static_cast<u64>(mask) & handle];
        void** shaders = node.shader;
        shader = shaders[0];
        if (node.flags & 2)
            shader = nullptr;
        else
            variant = *reinterpret_cast<u8*>(shaders + node.option);
    }

    if (g_CurrentVsShader_163F151D8 != shader)
    {
        g_CurrentVsShader_163F151D8 = shader;
        g_Context_14D3F7F10->methods->SetVsShader(g_Context_14D3F7F10, shader, nullptr, 0);
    }
    if (variant != g_ShaderVariant_14171A08A)
    {
        g_ShaderVariant_14171A08A = variant;
        g_ShaderVariantMask_14171AE78 = ~0ull;
    }
    if (Shader_SelectPS_1404189A0(0, g_SpriteShaderCombo_14D3FC744, nullptr))
        g_Context_14D3F7F10->methods->SetPsShader(g_Context_14D3F7F10, g_CurrentPsShader_163F151D0, nullptr, 0);
    g_Context_14D3F7F10->methods->SetPsConstants(g_Context_14D3F7F10, 0, 1, &state->constantBuffer);
    Shader_BindTextures_1404132D0(state->textureHandle, 2);
    return state->combo;
}
} // namespace src_u1

// --- Merged from rd2_utf8_copy_tail.cpp ---
namespace src_u2 {
// Source Engine materialsystem: UTF8_CopyTail implementation.


// @decomp va=0x1404370f0 symbol=UTF8_CopyTail_1404370F0 status=cleaned name=UTF8_CopyTail subsys=rendering
extern "C" DECOMP_NOINLINE size_t UTF8_CopyTail_1404370F0(char* dest, const char* text, size_t capacity)
{
    const size_t length = strlen(text);
    const size_t limit = capacity - 1;
    if (length <= limit)
    {
        memcpy(dest, text, length + 1);
        return length;
    }
    text += length - limit;
    u32 skip = 0;
    while ((text[skip] & 0xc0) == 0x80)
        ++skip;
    memcpy(dest, text + skip, capacity - skip);
    return limit - skip;
}
} // namespace src_u2

// --- Merged from rd2_utf8_decode.cpp ---
namespace src_u3 {
// Source Engine materialsystem: UTF8_DecodeMultibyte implementation.

namespace
{
static FORCEINLINE bool IsContinuation(u8 byte)
{
    return (byte & 0xc0) == 0x80;
}
}

// @decomp va=0x140437dd0 symbol=UTF8_DecodeMultibyte_140437DD0 status=cleaned name=UTF8_DecodeMultibyte subsys=rendering
extern "C" DECOMP_NOINLINE u32 UTF8_DecodeMultibyte_140437DD0(const char** next, const char* text, u8 lead)
{
    const u8 second = text[1];
    if (!IsContinuation(second))
        return 0;
    text += 2;
    if (lead < 0xe0)
    {
        if (lead < 0xc2)
            return 0;
        *next = text;
        return ((lead & 0x3f) << 6) | (second & 0x3f);
    }

    const char third = *text;
    if (!IsContinuation(third))
        return 0;
    ++text;
    u32 codepoint = ((lead & 0x0f) << 6) | (second & 0x3f);
    codepoint = (codepoint << 6) | (third & 0x3f);
    if (lead < 0xf0)
    {
        if (codepoint - 0xd800 <= 0x7ff)
            return 0;
    }
    else
    {
        const char fourth = *text++;
        if (!IsContinuation(fourth))
            return 0;
        codepoint = (fourth & 0x3f) | (codepoint << 6);
        if (codepoint > 0x10ffff)
            return 0;
    }
    *next = text;
    return codepoint;
}
} // namespace src_u3

// --- Merged from rd2_utf8_truncate.cpp ---
namespace src_u4 {
// Source Engine materialsystem: UTF8_TruncatePartial implementation.

// @decomp va=0x140437f50 symbol=UTF8_TruncatePartial_140437F50 status=cleaned name=UTF8_TruncatePartial subsys=rendering
extern "C" DECOMP_NOINLINE char* UTF8_TruncatePartial_140437F50(size_t length, char* text)
{
    if (text)
    {
        char* last = text + (length - 1);
        u32 continuation = 0;
        while ((static_cast<byte>(last[-static_cast<size_t>(continuation)]) & 0xc0) == 0x80)
            ++continuation;
        char* lead = last - continuation;
        const u32 required = (0xe5000000u >> ((static_cast<byte>(*lead) >> 3) & 0x1e)) & 3;
        if (continuation != required)
        {
            *lead = 0;
            text -= continuation;
        }
    }
    return text;
}
} // namespace src_u4

// --- Merged from rd2_virtual_simple_alloc.cpp ---
namespace src_u5 {
// Source Engine materialsystem: Sys_VirtualSimple_Alloc implementation.


namespace
{
struct SystemInfo
{
    u32 architecture;
    u32 pageSize;
    void* minimumAddress;
    void* maximumAddress;
    size_t processorMask;
    u32 processors;
    u32 processorType;
    u32 allocationGranularity;
    u16 processorLevel;
    u16 processorRevision;
};

extern "C" __declspec(dllimport) void GetSystemInfo(SystemInfo*);
extern "C" __declspec(dllimport) void* VirtualAlloc(void*, size_t, u32, u32);
extern "C" int Sprintf_1401DBD00(char*, const char*, ...);
extern "C" void ReportAllocationFailure_14045EA30(size_t, const char*);
extern "C" volatile s64 g_ZeroSizeAllocations_167F4F4B0;
extern "C" size_t g_SystemPageSize_167EDD928;
extern "C" void* g_AllocationFailureMarker_167EDD920;
}

// @decomp va=0x14043c860 symbol=Sys_VirtualSimple_Alloc status=cleaned name=Sys_VirtualSimple_Alloc subsys=rendering
extern "C" DECOMP_NOINLINE void* Sys_VirtualSimple_Alloc(void*, size_t size)
{
    void* memory;
    if (!size)
    {
        _InterlockedIncrement64(&g_ZeroSizeAllocations_167F4F4B0);
        memory = reinterpret_cast<void*>((g_ZeroSizeAllocations_167F4F4B0 & 0xffffffffffull) | 0xabcdef0000000000ull);
    }
    else
    {
        size_t pageSize = g_SystemPageSize_167EDD928;
        if (!pageSize)
        {
            SystemInfo info;
            GetSystemInfo(&info);
            pageSize = info.pageSize;
            g_SystemPageSize_167EDD928 = pageSize;
        }

        const size_t rounded = (size + pageSize - 1) & ~(pageSize - 1);
        memory = VirtualAlloc(nullptr, rounded, 0x3000, 4);
    }

    if (!memory)
    {
        char message[512];
        const u32 reportedSize = static_cast<u32>(size);
        const u32 allocationType = static_cast<u32>(reinterpret_cast<size_t>(memory));
        Sprintf_1401DBD00(message, "%s failed for size %zu, type %u.", "Sys_VirtualSimple_Alloc", reportedSize, allocationType);
        if (g_AllocationFailureMarker_167EDD920 == memory)
            ReportAllocationFailure_14045EA30(size, message);
    }
    return memory;
}
} // namespace src_u5

// --- Merged from rd2_wait_request_large.cpp ---
namespace src_u6 {
// Source Engine materialsystem: WaitForRequest implementation.

namespace
{
struct Lock;
extern "C" u64 g_Pending_167ED7BC0;
extern "C" u16 g_Read_167ED7C6C;
extern "C" u16 g_Write_167ED7C6E;
extern "C" Lock g_RenderLock_167ED7BE0;
extern "C" unsigned g_MainThread_1641E443C;
extern "C" bool g_LockHeld_167208B0C;
extern "C" __declspec(dllimport) unsigned long GetCurrentThreadId();
extern "C" bool TryLock_14045C0A0(Lock*);
extern "C" bool WaitForLock_14045C070(Lock*);
extern "C" bool Help_14045BAC0(bool (*)(Lock*), Lock*, u64, u64);
extern "C" void HelpOrSleep_14045A1D0(bool (*)(Lock*), Lock*, u64, u64, void*, bool);
extern "C" void Release_14045C1E0(Lock*);
extern "C" void Update_140441220();

struct Request
{
    unsigned handle;
    int status;
    byte reserved[0xb0];
};
extern "C" Request g_Requests_167D40B70[512];
static FORCEINLINE void Process()
{
    if (!TryLock_14045C0A0(&g_RenderLock_167ED7BE0) &&
        !Help_14045BAC0(WaitForLock_14045C070, &g_RenderLock_167ED7BE0, ~u64(0), 0))
    {
        HelpOrSleep_14045A1D0(WaitForLock_14045C070, &g_RenderLock_167ED7BE0, ~u64(0), 0, nullptr, true);
    }
    Update_140441220();
    if (GetCurrentThreadId() == g_MainThread_1641E443C && g_LockHeld_167208B0C)
    {
        g_LockHeld_167208B0C = false;
        Release_14045C1E0(&g_RenderLock_167ED7BE0);
    }
    Release_14045C1E0(&g_RenderLock_167ED7BE0);
}
}

// @decomp va=0x1404418a0 symbol=WaitForRequest_1404418A0 status=cleaned name=WaitForRequest subsys=rendering
extern "C" DECOMP_NOINLINE void WaitForRequest_1404418A0(unsigned handle)
{
    Request& request = g_Requests_167D40B70[handle & 511];
    if (request.handle != handle)
        return;
    if (static_cast<volatile Request&>(request).handle != handle)
        return;
    while (request.status == 10 && request.status != 13)
    {
        if (g_Pending_167ED7BC0 || g_Read_167ED7C6C != g_Write_167ED7C6E)
            Process();
    }
    if (g_Pending_167ED7BC0)
        Process();
}
} // namespace src_u6
