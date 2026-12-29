// @decomp-ltcg
// CShaderSystem material lookup helpers with LTCG dead-arg elimination.

#include <stddef.h>
#include <stdint.h>

typedef unsigned int u32;
typedef unsigned long long u64;

#define DECOMP_NOINLINE __declspec(noinline)

namespace RendShaderLtcgW3I {

static volatile u64 g_sink_w3irs = 0;

static DECOMP_NOINLINE void* LoadMat_1403E58C0_w3irs(
    const char* name, u32 /*unused*/, u32 /*unused2*/, u32 flags, void* pNull) {
    g_sink_w3irs += reinterpret_cast<u64>(name) + flags + reinterpret_cast<u64>(pNull);
    return reinterpret_cast<void*>(g_sink_w3irs);
}

extern "C" {
void* __fastcall FindMat_1403E5990_w3irs(const char* name);
extern void* g_pErrorMat_14C1DF3A8_w3irs;
}

} // namespace RendShaderLtcgW3I

using namespace RendShaderLtcgW3I;

extern "C" __declspec(dllexport) void* Keep_RendShaderLtcg_w3i(const char* name, u32 flags, void* pNull) {
    return LoadMat_1403E58C0_w3irs(name, 0, 0, flags, pNull);
}

// @decomp va=0x1403e02b0 size=85 status=cleaned symbol=CShaderSystem_vfunc1_w3i
extern "C" DECOMP_NOINLINE void* CShaderSystem_vfunc1_w3i(
    void* self, const char* name, u32 unused, u32 flags) {
    (void)self;
    void* mat = nullptr;
    if (name) {
        mat = FindMat_1403E5990_w3irs(name);
    }
    if (!mat) {
        mat = LoadMat_1403E58C0_w3irs(name, unused, 0, flags, nullptr);
    }
    return mat ? mat : g_pErrorMat_14C1DF3A8_w3irs;
}

// @decomp va=0x1403e0250 size=90 status=cleaned symbol=CShaderSystem_vfunc0_w3i
extern "C" DECOMP_NOINLINE void* CShaderSystem_vfunc0_w3i(
    void* self, const char* name, u32 unused, u32 unused2, u32 flags) {
    (void)self;
    if (name[0] == '\\' || name[1] == '\\') {
        ++name;
    }
    void* mat = nullptr;
    if (name) {
        mat = FindMat_1403E5990_w3irs(name);
    }
    if (!mat) {
        mat = LoadMat_1403E58C0_w3irs(name, unused, unused2, flags, nullptr);
    }
    return mat ? mat : g_pErrorMat_14C1DF3A8_w3irs;
}
