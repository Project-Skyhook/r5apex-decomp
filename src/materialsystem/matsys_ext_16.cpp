// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <cstring>
#include <emmintrin.h>
#include <string.h>

// --- Merged from rd1_wait_queued_render.cpp ---
namespace src_u0 {
// Source Engine materialsystem: WaitForQueuedRender implementation.

namespace
{
using WaitPredicate = bool (*)();
extern "C" bool Help_14045BAC0(WaitPredicate, void*, u64, u64);
extern "C" void HelpOrSleep_14045A1D0(WaitPredicate, void*, u64, u64, void*, bool);
extern "C" bool RenderQueue_IsEmpty();
extern "C" volatile long g_RenderWaitPending_1635A7290;
extern "C" u32 g_RenderWaitFinished_1635A7288;
extern "C" u32 g_RenderWaitIssued_1635A728C;
}

// @decomp va=0x1403dee10 symbol=WaitForQueuedRender_1403DEE10 status=cleaned name=WaitForQueuedRender subsys=rendering
extern "C" DECOMP_NOINLINE void WaitForQueuedRender_1403DEE10()
{
    if (g_RenderWaitIssued_1635A728C == g_RenderWaitFinished_1635A7288)
        return;

    _InterlockedExchange(&g_RenderWaitPending_1635A7290, 1);
    if (g_RenderWaitIssued_1635A728C == g_RenderWaitFinished_1635A7288)
    {
        _InterlockedExchange(&g_RenderWaitPending_1635A7290, 0);
        return;
    }

    if (!Help_14045BAC0(RenderQueue_IsEmpty, nullptr, ~0ULL, 0))
        HelpOrSleep_14045A1D0(RenderQueue_IsEmpty, nullptr, ~0ULL, 0, nullptr, true);
}
} // namespace src_u0

// --- Merged from rd1_wait_texture_large.cpp ---
namespace src_u1 {
// Source Engine materialsystem: WaitTextureCopy implementation.

namespace
{
struct Resource
{
    virtual void QueryInterface() = 0;
    virtual unsigned AddRef() = 0;
    virtual unsigned Release() = 0;
};
struct Texture
{
    byte reserved[0x1e];
    byte slices;
    byte padding[0x141];
    Resource* resource;
    Resource* view;
};
struct CopyJob
{
    void* pending;
    byte reserved[0x20];
    unsigned levels;
    byte pad[0x24];
    Texture* texture;
    void* view;
    unsigned srcLevel, dstLevel, count;
    Resource* resource;
    Resource* newView;
    unsigned frame;
};
static_assert(sizeof(CopyJob) == 0x88, "Texture copy record");
struct CopyQueue
{
    void* reserved;
    void* lock;
    void* state;
    void* ready;
    unsigned first, copied, submitted, next;
    unsigned frame, count, completed, updated;
    void* storage;
    CopyJob jobs[8192];
};
extern "C" CopyQueue g_Queue_14C1E13A0;
extern "C" void CopyTextureLevels_1403F00D0(CopyJob*);

static FORCEINLINE void Commit(CopyJob& job)
{
    Texture* texture = job.texture;
    texture->resource->Release();
    texture->resource = job.resource;
    texture->view->Release();
    texture->view = job.newView;
}
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
extern "C" __declspec(dllimport) int SleepConditionVariableSRW(void*, void*, unsigned, unsigned);
}

// @decomp va=0x1403f04c0 symbol=WaitTextureCopy_1403F04C0 status=cleaned name=WaitTextureCopy subsys=rendering
extern "C" DECOMP_NOINLINE void WaitTextureCopy_1403F04C0(unsigned index)
{
    auto& queue = g_Queue_14C1E13A0;
    AcquireSRWLockExclusive(&queue.lock);
    while (queue.submitted <= index)
        SleepConditionVariableSRW(&queue.ready, &queue.lock, ~0u, 0);
    ReleaseSRWLockExclusive(&queue.lock);

    CopyJob& job = queue.jobs[index & 8191];
    if (job.texture)
    {
        CopyTextureLevels_1403F00D0(&job);
        if (queue.copied == index)
            ++queue.copied;
        Commit(job);
        if (queue.first == index)
            ++queue.first;
        job.texture = nullptr;
        if (job.pending)
        {
            job.pending = nullptr;
            ++queue.completed;
        }
    }
}
} // namespace src_u1

// --- Merged from rd1_wireframe.cpp ---
namespace src_u2 {
// Source Engine materialsystem: Basic::BasicForceWireframe::CShader::InitForceWireframeParameters and CShaderSystem::GetShaderSystemValue helpers.

namespace
{
struct WireframeParameters
{
    unsigned flags;
    unsigned flags2;
    u8 padding[0x64];
    int mode;
};
}

// @decomp va=0x14041c180 symbol=InitForceWireframeParameters_14041C180 status=cleaned name=Basic::BasicForceWireframe::CShader::InitForceWireframeParameters subsys=rendering
extern "C" DECOMP_NOINLINE void InitForceWireframeParameters_14041C180(void*, WireframeParameters** params)
{
    auto* shader = params[1];
    shader->flags |= 0x20000000;
    _ReadWriteBarrier();
    const unsigned flags = shader->flags | 0x40;
    shader->flags2 |= 0x40000;
    shader->flags = flags;
    if (!(flags & 0x20000))
        shader->mode = 1;
}

namespace
{
struct SymbolTable
{
    u8 storage[0x60];
};
extern "C" SymbolTable* SymbolTable_Init_14047FFF0(SymbolTable*, int, u16, bool);
extern "C" void ClearSymbols_1404800A0(SymbolTable*);
}

// @decomp va=0x1403dfa80 symbol=GetShaderSystemValue_1403DFA80 status=cleaned name=CShaderSystem::GetShaderSystemValue subsys=rendering
extern "C" DECOMP_NOINLINE int GetShaderSystemValue_1403DFA80(void*, int value)
{
    alignas(8) SymbolTable table;
    SymbolTable_Init_14047FFF0(&table, value, 512, true);
    ClearSymbols_1404800A0(&table);
    return 29;
}
} // namespace src_u2

// --- Merged from rd1_write_material_float.cpp ---
namespace src_u3 {
// Source Engine materialsystem: WriteMaterialFloat implementation.

namespace
{
struct Allocator
{
    void** methods;
};
struct Format
{
    u32 reserved;
    u8 type;
};

extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" ptrdiff_t Format_14047CBE0(char*, ptrdiff_t, const char*, ...);

FORCEINLINE Allocator* GetAllocator()
{
    auto* allocator = g_pMemAlloc_14D40B538;
    if (!allocator)
        g_pMemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc();
    return allocator;
}
}

// @decomp va=0x1403db930 symbol=WriteMaterialFloat_1403DB930 status=cleaned name=WriteMaterialFloat subsys=rendering
extern "C" DECOMP_NOINLINE unsigned WriteMaterialFloat_1403DB930(void*, Format* format, void* output, float value)
{
    const __m128 splat = _mm_set1_ps(value);
    auto* numbers = static_cast<float*>(output);
    switch (format->type)
    {
    case 9:
        format->type = 1;
        numbers[0] = _mm_cvtss_f32(splat);
        return 4;
    case 0:
        *static_cast<int*>(output) = _mm_cvttss_si32(splat);
        return 4;
    case 1:
        numbers[0] = _mm_cvtss_f32(splat);
        return 4;
    case 2:
        numbers[0] = _mm_cvtss_f32(splat);
        numbers[1] = _mm_cvtss_f32(splat);
        return 8;
    case 3:
        numbers[0] = _mm_cvtss_f32(splat);
        numbers[1] = _mm_cvtss_f32(splat);
        numbers[2] = _mm_cvtss_f32(splat);
        return 12;
    case 4:
        _mm_storeu_ps(numbers, splat);
        return 16;
    case 7:
    {
        auto* current = *static_cast<char**>(output);
        if (current)
        {
            auto* allocator = GetAllocator();
            reinterpret_cast<void (*)(Allocator*, void*)>(allocator->methods[5])(allocator, current);
        }
        char text[64];
        Format_14047CBE0(text, sizeof(text), "%.8g", static_cast<double>(_mm_cvtss_f32(splat)));
        auto* allocator = GetAllocator();
        auto* replacement = reinterpret_cast<char* (*)(Allocator*, size_t)>(allocator->methods[1])(allocator, std::strlen(text) + 1);
        std::strcpy(replacement, text);
        *static_cast<char**>(output) = replacement;
        return 8;
    }
    default:
        return 0;
    }
}
} // namespace src_u3

// --- Merged from rd1_write_material_int.cpp ---
namespace src_u4 {
// Source Engine materialsystem: WriteMaterialInt implementation.

namespace
{
struct Allocator
{
    void** methods;
};
struct Format
{
    u32 reserved;
    u8 type;
    u8 flags;
};

extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" ptrdiff_t Format_14047CBE0(char*, ptrdiff_t, const char*, ...);

FORCEINLINE Allocator* GetAllocator()
{
    auto* allocator = g_pMemAlloc_14D40B538;
    if (!allocator)
        g_pMemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc();
    return allocator;
}
}

// @decomp va=0x1403db760 symbol=WriteMaterialInt_1403DB760 status=cleaned name=WriteMaterialInt subsys=rendering
extern "C" DECOMP_NOINLINE unsigned WriteMaterialInt_1403DB760(void*, Format* format, void* output, int value)
{
    auto* numbers = static_cast<float*>(output);
    switch (format->type)
    {
    case 9:
        format->flags |= 0x80;
        format->type = 0;
        *static_cast<int*>(output) = value;
        return 4;
    case 0:
        *static_cast<int*>(output) = value;
        return 4;
    case 1:
    {
        const float converted = static_cast<float>(value);
        numbers[0] = converted;
        return 4;
    }
    case 2:
    {
        const float converted = static_cast<float>(value);
        numbers[0] = converted;
        numbers[1] = converted;
        return 8;
    }
    case 3:
    {
        const float converted = static_cast<float>(value);
        numbers[0] = converted;
        numbers[1] = converted;
        numbers[2] = converted;
        return 12;
    }
    case 4:
    {
        _mm_storeu_ps(numbers, _mm_set1_ps(static_cast<float>(value)));
        return 16;
    }
    case 7:
    {
        auto* current = *static_cast<char**>(output);
        if (current)
        {
            auto* allocator = GetAllocator();
            reinterpret_cast<void (*)(Allocator*, void*)>(allocator->methods[5])(allocator, current);
        }
        char text[16];
        Format_14047CBE0(text, sizeof(text), "%d", value);
        auto* allocator = GetAllocator();
        auto* replacement = reinterpret_cast<char* (*)(Allocator*, size_t)>(allocator->methods[1])(allocator, std::strlen(text) + 1);
        std::strcpy(replacement, text);
        *static_cast<char**>(output) = replacement;
        return 8;
    }
    default:
        return 0;
    }
}
} // namespace src_u4

// --- Merged from rd2_cancel_pending.cpp ---
namespace src_u5 {
// Source Engine materialsystem: CancelPendingRequest implementation.

namespace
{
struct SRWLock
{
    void* state;
};

struct RequestEntry
{
    byte state;
    byte reserved[63];
};

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(SRWLock*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(SRWLock*);
extern "C" SRWLock g_RequestLock_16721D280;
extern "C" RequestEntry g_RequestEntries_16721923F[256];
}

// @decomp va=0x140439870 symbol=CancelPendingRequest_140439870 status=cleaned name=CancelPendingRequest subsys=rendering
extern "C" DECOMP_NOINLINE void CancelPendingRequest_140439870(u32 handle)
{
    AcquireSRWLockExclusive(&g_RequestLock_16721D280);
    RequestEntry& entry = g_RequestEntries_16721923F[handle & 255];
    if (entry.state == 1)
        entry.state = 3;
    ReleaseSRWLockExclusive(&g_RequestLock_16721D280);
}
} // namespace src_u5

// --- Merged from rd2_close_async.cpp ---
namespace src_u6 {
// Source Engine materialsystem: CloseAsyncRequest implementation.

namespace
{
struct SRWLock
{
    void* state;
};
struct FixedArray;
struct AsyncRequest
{
    byte reserved[12];
    u32 file;
    byte padding[46];
    volatile byte closeFile;
    byte state;
};

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(SRWLock*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(SRWLock*);
extern "C" AsyncRequest g_AsyncRequests_167215200[512];
extern "C" SRWLock g_AsyncLock_16721D280;
extern "C" SRWLock g_FreeRequestsLock_16721D260;
extern "C" FixedArray g_FreeRequests_16721D240;
extern "C" void Mat_WaitSlotReady(u32);
extern "C" void FS_CloseAsyncFile(u32);
extern "C" void RFixedArray_FreeSlot(FixedArray*, u32);
}

// @decomp va=0x1404398b0 symbol=CloseAsyncRequest_1404398B0 status=cleaned name=CloseAsyncRequest subsys=rendering
extern "C" DECOMP_NOINLINE void CloseAsyncRequest_1404398B0(u32 handle)
{
    const s64 offset = static_cast<s64>(static_cast<u8>(handle)) * sizeof(AsyncRequest);
    AcquireSRWLockExclusive(&g_AsyncLock_16721D280);
    AsyncRequest& request = *reinterpret_cast<AsyncRequest*>(reinterpret_cast<byte*>(g_AsyncRequests_167215200 + 256) + offset);
    if (request.state == 1)
        request.state = 3;
    ReleaseSRWLockExclusive(&g_AsyncLock_16721D280);
    Mat_WaitSlotReady(handle);
    if (request.closeFile)
    {
        FS_CloseAsyncFile(request.file);
        AcquireSRWLockExclusive(&g_FreeRequestsLock_16721D260);
        RFixedArray_FreeSlot(&g_FreeRequests_16721D240, static_cast<u32>(offset >> 6));
        ReleaseSRWLockExclusive(&g_FreeRequestsLock_16721D260);
    }
}
} // namespace src_u6

// --- Merged from rd2_crash_module_ranges.cpp ---
namespace src_u7 {
// Source Engine materialsystem: PrintCrashModuleRanges implementation.

namespace
{
struct DiagnosticOutput;
struct Module;
struct ModuleInfo
{
    const byte* base;
    u32 size;
    void* entryPoint;
};

extern "C" __declspec(dllimport) void* GetCurrentProcess();
extern "C" __declspec(dllimport) int K32EnumProcessModulesEx(void*, Module**, unsigned long, unsigned long*, unsigned long);
extern "C" __declspec(dllimport) unsigned long GetModuleFileNameA(Module*, char*, unsigned long);
extern "C" __declspec(dllimport) int K32GetModuleInformation(void*, Module*, ModuleInfo*, unsigned long);
extern "C" size_t FormatModuleName_1404487E0(char*, const char*, ...);
extern "C" void PrintDiagnostic_14043BC70(DiagnosticOutput*, const char*, ...);
extern "C" char g_CrashModulePath_167ED86B2[512];

static FORCEINLINE char* Basename(char* path)
{
    char* last = path;
    while (*path)
    {
        if (*path == '\\' || *path == '/')
            last = path + 1;
        ++path;
    }
    return last;
}

static FORCEINLINE void RemoveFileExtension(char* name)
{
    char* extension = nullptr;
    char ch = *static_cast<volatile char*>(name);
    while (ch)
    {
        if (ch == '.')
            extension = name;
        else if (ch == '\\' || ch == '/')
            extension = nullptr;
        ch = *++name;
    }
    *(extension ? extension : name) = 0;
}
}

// @decomp va=0x140447c10 symbol=PrintCrashModuleRanges_140447C10 status=cleaned name=PrintCrashModuleRanges subsys=rendering
extern "C" DECOMP_NOINLINE void PrintCrashModuleRanges_140447C10(DiagnosticOutput* output)
{
    void* process = GetCurrentProcess();
    Module* modules[4096];
    unsigned long needed;
    if (!K32EnumProcessModulesEx(process, modules, sizeof(modules), &needed, 3) || needed > sizeof(modules))
        return;

    const unsigned long count = needed / sizeof(*modules);
    for (unsigned long i = 0; i < count; ++i)
    {
        const unsigned long length = GetModuleFileNameA(modules[i], g_CrashModulePath_167ED86B2, sizeof(g_CrashModulePath_167ED86B2));
        const char* name;
        if (length - 1 <= 510)
        {
            char* base = Basename(g_CrashModulePath_167ED86B2);
            RemoveFileExtension(base);
            name = base;
        }
        else
        {
            FormatModuleName_1404487E0(g_CrashModulePath_167ED86B2, "module@%p", modules[i]);
            name = g_CrashModulePath_167ED86B2;
        }

        ModuleInfo information;
        if (K32GetModuleInformation(process, modules[i], &information, sizeof(information)))
        {
            PrintDiagnostic_14043BC70(output, "\t%s: [%p, %p]\n", name, information.base, information.base + information.size);
        }
        else
        {
            PrintDiagnostic_14043BC70(output, "\t%s: [%p, %p]\n", name, modules[i], modules[i]);
        }
    }
}
} // namespace src_u7

// --- Merged from rd2_expected_token_large.cpp ---
namespace src_u8 {
// Source Engine materialsystem: ExpectedToken implementation.


namespace
{
struct Parser
{
    const char* cursor;
    byte reserved[56];
    unsigned flags;
    byte state[28];
    int errors;
    int stopped;
};

struct Input
{
    const char* end;
    const char* begin;
    Parser* parser;
};

struct Token
{
    unsigned kind, length;
    char text[248];
};

static FORCEINLINE bool Report(Parser* parser, const char*)
{
    if (!parser->stopped)
    {
        ++parser->errors;
        if (parser->flags & 16)
        {
            parser->stopped = 1;
            while (*parser->cursor)
                ++parser->cursor;
        }
    }
    return false;
}
extern "C" void Format_140330E00(char*, const char*, ...);
extern "C" void Format_1403F4910(char*, const char*, ...);
}

// @decomp va=0x140444710 symbol=ExpectedToken_140444710 status=cleaned name=ExpectedToken subsys=rendering
extern "C" DECOMP_NOINLINE bool ExpectedToken_140444710(Input* input, const char* expected)
{
    char message[1024], found[64];
    unsigned length = static_cast<unsigned>(input->end - input->begin);
    if (length < sizeof(found))
    {
        memcpy(found, input->begin, length);
        found[length] = 0;
    }
    if (length + 1 <= sizeof(found))
        Format_140330E00(message, "Expected %s, but found %s.\n", expected, found);
    else
        Format_140330E00(message, "Expected %s, but didn't find it.\n", expected);
    return Report(input->parser, message);
}
} // namespace src_u8

// --- Merged from rd2_exposure_draw.cpp ---
namespace src_u9 {
// Source Engine materialsystem: ExposureAdaptation::CShader::DrawExposureAdaptation implementation.

namespace
{
struct DrawState
{
    byte reserved[8];
    u32 combo;
    u32 padding;
    void* constantBuffer;
    byte padding2[96];
    u16 textureHandle;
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
extern "C" bool Shader_SelectPS_1404189A0(int, int, u8*);
extern "C" void Shader_BindTextures_1404132D0(const u16*, size_t);
}

// @decomp va=0x140420e10 symbol=DrawExposureAdaptation_140420E10 status=cleaned name=ExposureAdaptation::CShader::DrawExposureAdaptation subsys=rendering
extern "C" DECOMP_NOINLINE u32 DrawExposureAdaptation_140420E10(void*, void*, void*, DrawState* state)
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
    if (Shader_SelectPS_1404189A0(0, 0, nullptr))
        g_Context_14D3F7F10->methods->SetPsShader(g_Context_14D3F7F10, g_CurrentPsShader_163F151D0, nullptr, 0);
    g_Context_14D3F7F10->methods->SetPsConstants(g_Context_14D3F7F10, 0, 1, &state->constantBuffer);
    Shader_BindTextures_1404132D0(&state->textureHandle, 1);
    return state->combo;
}
} // namespace src_u9

// --- Merged from rd2_exposure_large.cpp ---
namespace src_u10 {
// Source Engine materialsystem: ExposureAdaptation::CShader::ExposureAdaptation implementation.

namespace
{
struct Texture
{
    struct Methods
    {
        void* slots[43];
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
    byte reserved[16];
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
    byte reserved[24];
    int frame;
    byte padding[12];
    Texture* texture;
    Pair transform[3];
    u32 exposure[5];
};
extern "C" Context* g_Context_14D3F7F10;
}

// @decomp va=0x140420d80 symbol=ExposureAdaptation_140420D80 status=cleaned name=ExposureAdaptation::CShader::ExposureAdaptation subsys=rendering
extern "C" DECOMP_NOINLINE void ExposureAdaptation_140420D80(void*, const Parameters* params, DrawState* __restrict state)
{
    Texture* texture = params->texture;
    state->handle = texture->methods->GetHandle(texture, 0);
    {
        MapData mapped;
        g_Context_14D3F7F10->methods->Map(g_Context_14D3F7F10, state->buffer, 0, 4, 0, &mapped);
        auto* out = static_cast<u32*>(mapped.data);
        out[0] = params->exposure[0];
        out[1] = params->exposure[1];
        out[2] = params->exposure[2];
        out[3] = params->exposure[3];
        out[4] = params->exposure[4];
    }
    return g_Context_14D3F7F10->methods->Unmap(g_Context_14D3F7F10, state->buffer, 0);
}
} // namespace src_u10

// --- Merged from rd2_find_cache_entry.cpp ---
namespace src_u11 {
// Source Engine materialsystem: FindCacheEntry implementation.


namespace
{
struct CacheEntry
{
    byte reserved[16];
    u64 key;
    byte padding[8];
};

extern "C" const u32* g_CacheIndices_167D57B78;
extern "C" const s32* volatile g_CacheSlots_167D57B80;
extern "C" u32 g_CacheMask_167D57B98;
extern "C" CacheEntry g_CacheEntries_167240B30[];

struct CacheKey
{
    u64 key;
    byte reserved[24];
};

extern "C" CacheKey g_CacheKeys_167240B40[];

static FORCEINLINE u32 MixWord(u32 word)
{
    return _rotl(word * 0xcc9e2d51u, 15) * 0x1b873593u;
}

static FORCEINLINE u32 HashKey(u64 key)
{
    u32 hash = (_rotl(MixWord(static_cast<u32>(key)), 13) + 0xfaddaf14u) * 5;
    hash ^= MixWord(static_cast<u32>(key >> 32));
    hash = (_rotl(hash, 13) + 0xfaddaf14u) * 5;
    hash ^= 8;
    hash = (hash ^ (hash >> 16)) * 0x85ebca6bu;
    hash = (hash ^ (hash >> 13)) * 0xc2b2ae35u;
    return hash ^ (hash >> 16);
}
}

// @decomp va=0x14043cf10 symbol=FindCacheEntry_14043CF10 status=cleaned name=FindCacheEntry subsys=rendering
extern "C" DECOMP_NOINLINE CacheEntry* FindCacheEntry_14043CF10(u64 key)
{
    const u32* indices = g_CacheIndices_167D57B78;
    const u32* entryIndex;
    u32 slot = HashKey(key);
    for (;;)
    {
        slot &= g_CacheMask_167D57B98;
        const s32 index = g_CacheSlots_167D57B80[slot];
        if (index >= 0)
        {
            entryIndex = &indices[index];
            if (g_CacheKeys_167240B40[*entryIndex].key == key)
                break;
        }
        else if (index == -1)
        {
            entryIndex = nullptr;
            break;
        }
        ++slot;
    }
    // Callers pass keys that already have an entry.
    return &g_CacheEntries_167240B30[*entryIndex];
}
} // namespace src_u11
