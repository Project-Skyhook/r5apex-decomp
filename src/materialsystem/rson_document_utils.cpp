// RSON tree formatting/cleanup, JSON type names, and TLS/process utility helpers.

#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cmath>

// --- rend2_rson_tls ---
namespace RsonProcessUtils
{

struct MemoryBasicInfo
{
    void* BaseAddress;
    void* AllocationBase;
    u32 AllocationProtect;
    u32 pad14;
    size_t RegionSize;
    u32 State;
    u32 Protect;
    u32 Type;
    u32 pad2C;
};

extern "C" __declspec(dllimport) size_t __stdcall VirtualQuery(const void* lpAddress, MemoryBasicInfo* lpBuffer, size_t dwLength);

// Uses VirtualQuery to check if ptr lies in a committed, non-guard readable memory page.
// @decomp va=0x140447820 symbol=IsReadableCommittedPtr_140447820 status=cleaned name=IsReadableCommittedPtr subsys=rendering
extern "C" bool IsReadableCommittedPtr_140447820(const void* ptr)
{
    MemoryBasicInfo mbi = {};
    if (VirtualQuery(ptr, &mbi, sizeof(ptr)) < sizeof(mbi))
        return false;
    if (mbi.Protect & 1u)
        return false;
    if ((mbi.Protect & 6u) == 0)
        return false;
    return (mbi.State & 0x1000u) != 0;
}

struct StartupInfoA
{
    u32 cb;
    u8 pad[0x64];
};

struct ProcessInfo
{
    void* hProcess;
    void* hThread;
    u32 dwProcessId;
    u32 dwThreadId;
};

extern "C" __declspec(dllimport) int __stdcall CreateProcessA(
    const char* appName, char* cmdLine, void* procAttr, void* threadAttr,
    int inheritHandles, u32 creationFlags, void* env, const char* curDir,
    StartupInfoA* si, ProcessInfo* pi);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);
extern "C" u8 g_ProcessSpawnedOnce_14D40B2A7;

// Spawns cmdLine once as a CREATE_NO_WINDOW child process and immediately closes the returned handles.
// @decomp va=0x140447590 symbol=SpawnProcessOnce_140447590 status=cleaned name=SpawnProcessOnce subsys=rendering
extern "C" void SpawnProcessOnce_140447590(char* cmdLine)
{
    if (g_ProcessSpawnedOnce_14D40B2A7)
        return;
    g_ProcessSpawnedOnce_14D40B2A7 = 1;

    StartupInfoA si;
    ProcessInfo pi;
    memset(&si, 0, sizeof(si));
    si.cb = sizeof(si);
    if (CreateProcessA(nullptr, cmdLine, nullptr, nullptr, 1, 0x08000000u, nullptr, nullptr, &si, &pi))
    {
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
    }
}

} // namespace RsonProcessUtils

// --- rend2_rson_tree ---
namespace detail_rend2_rson_tree
{
extern "C" char* TLS_FormatAppend_140437D00(const char* fmt, ...);
extern "C" void DumpFmt_14043BC70(void* ctx, const char* fmt, ...);

namespace RsonTreeUtils
{

struct IAllocator
{
    void* (*Alloc)(IAllocator* self, size_t size, size_t align);
    void (*Free)(IAllocator* self, void* ptr);
};

struct RsonStrHdr
{
    IAllocator* alloc;
    volatile long refCount;
    u32 len;
};

static __forceinline void RsonStrRelease(char* str)
{
    if (!str)
        return;
    RsonStrHdr* hdr = reinterpret_cast<RsonStrHdr*>(str - 0x10);
    if (_InterlockedExchangeAdd(&hdr->refCount, -1) == 1)
    {
        IAllocator* a = hdr->alloc;
        a->Free(a, hdr);
    }
}

struct RsonValue
{
    u32 type;
    u32 count;
    union {
        void* ptr;
        char* str;
        s64 i64;
        u64 u64v;
        double f64;
        struct RsonNode* node;
        RsonValue* values;
        struct RsonNode** nodes;
        char** strings;
    } data;
};

struct RsonNode
{
    char* key;
    RsonValue val;
    RsonNode* next;
};

// Releases the ref-counted key string of an RSON node and frees the node itself.
// @decomp va=0x1404453c0 symbol=RSON_FreeNode_1404453C0 status=cleaned name=RSON_FreeNode subsys=rendering
extern "C" void RSON_FreeNode_1404453C0(IAllocator* alloc, RsonNode* node)
{
    if (!node)
        return;
    RsonStrRelease(node->key);
    alloc->Free(alloc, node);
}

extern "C" void RSON_FormatValue_140444FE0(RsonValue* val, int depth);

// Formats up to 6 key/value pairs of an RSON object into the TLS scratch buffer, appending "..." if truncated.
// @decomp va=0x140444f50 symbol=RSON_FormatObject_140444F50 status=cleaned name=RSON_FormatObject subsys=rendering
extern "C" void RSON_FormatObject_140444F50(RsonNode* node, int depth)
{
    TLS_FormatAppend_140437D00("{");
    int count = 0;
    while (node && count < 6)
    {
        if (count > 0)
            TLS_FormatAppend_140437D00(", ");
        TLS_FormatAppend_140437D00("%s = ", node->key);
        RSON_FormatValue_140444FE0(&node->val, depth + 1);
        node = node->next;
        ++count;
    }
    if (node)
        TLS_FormatAppend_140437D00(", ...");
    TLS_FormatAppend_140437D00("}");
}

extern "C" void RSON_FreeValue_140444890(RsonValue* val, IAllocator* alloc);

// Reverses an RSON linked list in place and frees each node's value, key string, and storage.
// @decomp va=0x1404447e0 symbol=RSON_FreeNodeList_1404447E0 status=cleaned name=RSON_FreeNodeList subsys=rendering
extern "C" void RSON_FreeNodeList_1404447E0(RsonNode** head, IAllocator* alloc)
{
    RsonNode* cur = *head;
    if (!cur)
        return;

    RsonNode* rev = nullptr;
    do
    {
        RsonNode* next = cur->next;
        cur->next = rev;
        rev = cur;
        cur = next;
    } while (cur);

    while (rev)
    {
        RsonNode* node = rev;
        rev = rev->next;
        RSON_FreeValue_140444890(&node->val, alloc);
        RsonStrRelease(node->key);
        alloc->Free(alloc, node);
    }
    *head = nullptr;
}

// Formats a named 64-bit integer for diagnostic dumping, selecting decimal, decimal+hex, or hex-only by magnitude.
// @decomp va=0x140447dc0 symbol=DumpInt_140447DC0 status=cleaned name=DumpInt subsys=rendering
extern "C" void DumpInt_140447DC0(void* ctx, const char* name, s64 val)
{
    s64 absVal = val < 0 ? -val : val;
    if (absVal < 0xf4240)
    {
        if (static_cast<int>(val) >= -128 && static_cast<u32>(val) <= 255u)
            DumpFmt_14043BC70(ctx, "\t%s = %-10i\n", name, static_cast<int>(val));
        else
            DumpFmt_14043BC70(ctx, "\t%s = %-6i // 0x%08X\n", name, static_cast<int>(val), static_cast<int>(val));
    }
    else if (static_cast<u64>(val) <= 0xFFFFFFFFull)
    {
        DumpFmt_14043BC70(ctx, "\t%s = 0x%08X\n", name, static_cast<u32>(val));
    }
    else
    {
        DumpFmt_14043BC70(ctx, "\t%s = 0x%016llX\n", name, static_cast<u64>(val));
    }
}

} // namespace RsonTreeUtils
} // namespace detail_rend2_rson_tree

// --- ren_math ---
namespace detail_ren_math
{
namespace JsonTypeNames
{

struct Vec3 { float x, y, z; };
struct Mat3x4 { float m[3][4]; };
struct Mat4x4 { float m[4][4]; };
struct Mat4x4V { __m128 r[4]; };

struct FogPlane
{
    float p[4]; // 0x141989d84..
};

extern "C" float g_vec_141989d84[3];
extern "C" float g_mat_141ab6b30[8];
extern "C" float g_out_141989ff0[8];
extern "C" u8 g_rcxBase_141989be0[0x130000];
extern "C" u32 g_maxIdx_141cfab80;
extern "C" int g_idxA_14198a158;
extern "C" int g_idxB_14198a164;
extern "C" __m128 g_stackA_14198a170[16][4];
extern "C" __m128 g_stackB_14198ad70[16][4];
extern "C" __m128 g_curA_14198b970[4];
extern "C" __m128 g_curB_14198ba30[4];
extern "C" __m128 g_diffA_14198a070[3];
extern "C" __m128 g_diffB_14198a0a0[3];
extern "C" float g_offA_141989d84[3];
extern "C" float g_offB_141989dd4[3];
extern "C" u32 g_dirtyFlags_141989d64;

}
using namespace JsonTypeNames;

// Maps a JSON type bitmask (with bit 12 indicating array-of-type) to its human-readable description string.
// @decomp va=0x1404449e0 symbol=Json_GetTypeName status=cleaned name=Json_GetTypeName subsys=rendering
extern "C" DECOMP_NOINLINE const char* Json_GetTypeName(u32 mask)
{
    unsigned long idx;
    u32 scalar = mask & ~(1u << 12);
    u32 pos = _BitScanReverse(&idx, scalar) ? static_cast<u32>(idx) : ~0u;
    const char* singleNames[9] = {
        "a null",
        "a string",
        "a value",
        "an object",
        "a bool",
        "an integer",
        "a signed integer",
        "an unsigned integer",
        "a double"
    };
    const char* arrayNames[9] = {
        "an array of nulls",
        "an array of strings",
        "an array of values",
        "an array of objects",
        "an array of bools",
        "an array of integers",
        "an array of signed integers",
        "an array of unsigned integers",
        "an array of doubles"
    };
    const char** table = ((mask >> 12) & 1) ? arrayNames : singleNames;
    return table[static_cast<s64>(pos)];
}
} // namespace detail_ren_math

