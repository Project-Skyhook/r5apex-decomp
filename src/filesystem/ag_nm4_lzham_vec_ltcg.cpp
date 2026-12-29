// @decomp-ltcg
// Source Engine filesystem: LZHAM vector assignment helpers.
#include "tier0/platform.h"

static volatile u64 g_lzhamSink_nm4;

extern "C" {
__declspec(dllimport) void __stdcall OutputDebugStringA(const char* str);
__declspec(dllimport) s32 __stdcall IsDebuggerPresent();
__declspec(dllimport) void __stdcall DebugBreak();
__declspec(dllimport) void __stdcall RaiseException(u32 code, u32 flags, u32 nArgs, const void* args);

void __fastcall sub_14037cb90(void* vec, u32 unused);
void __fastcall sub_140368ae0(void* vec, u32 unused);
void __fastcall sub_140368c10(void* vec);
void* __cdecl memcpy_crt(void* dst, const void* src, size_t n);
s32 __cdecl sub_1402700d0(char* buf, u32 size, const char* fmt, const char* file, u32 line, const char* msg);
void __cdecl sub_1401e0860(const char* fmt, const char* msg);
__declspec(noreturn) void __cdecl sub_1411bf4c8(s32 code);
extern u8 g_bLzhamRaiseOnFail;
}

static DECOMP_NOINLINE bool __fastcall sub_14037cd40(void* vec, u32 count, bool grow, u32 elemSize, void* /*unused*/, bool noThrow)
{
    g_lzhamSink_nm4 = reinterpret_cast<u64>(vec) + count + static_cast<u64>(grow) + elemSize + static_cast<u64>(noThrow);
    return g_lzhamSink_nm4 != 0;
}

struct LzhamVec
{
    void* m_p;
    u32 m_size;
    u32 m_capacity;
};

// @decomp va=0x14037cc00 symbol=lzham_vec16_assign_nm4 status=cleaned name=sub_14037cc00 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE LzhamVec* lzham_vec16_assign_nm4(LzhamVec* self, const LzhamVec* rhs)
{
    if (self == rhs)
        return self;

    if (self->m_capacity >= rhs->m_size)
    {
        sub_14037cb90(self, 0);
    }
    else
    {
        sub_140368c10(self);
        if (!sub_14037cd40(self, rhs->m_size, false, 2, nullptr, false))
        {
            char buf[512];
            sub_1402700d0(
                buf,
                sizeof(buf),
                "%s(%u): Failure: \"%s\"\n",
                "c:\\depot\\r5launch\\src\\utils\\lzham\\lzhamdecomp\\lzham_vector.h",
                0x60,
                "\"lzham::vector operator=: Out of memory!\"");
            OutputDebugStringA(buf);
            sub_1401e0860("%s", buf);
            if (IsDebuggerPresent())
                DebugBreak();
            if (g_bLzhamRaiseOnFail)
            {
                RaiseException(0x100, 0, 0, nullptr);
                return self;
            }
            sub_1411bf4c8(1);
        }
    }

    memcpy_crt(self->m_p, rhs->m_p, static_cast<size_t>(rhs->m_size) * 2);
    self->m_size = rhs->m_size;
    return self;
}

// @decomp va=0x14037ca90 symbol=lzham_vec8_assign_nm4 status=cleaned name=sub_14037ca90 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE LzhamVec* lzham_vec8_assign_nm4(LzhamVec* self, const LzhamVec* rhs)
{
    if (self == rhs)
        return self;

    if (self->m_capacity >= rhs->m_size)
    {
        sub_140368ae0(self, 0);
    }
    else
    {
        sub_140368c10(self);
        if (!sub_14037cd40(self, rhs->m_size, false, 1, nullptr, false))
        {
            char buf[512];
            sub_1402700d0(
                buf,
                sizeof(buf),
                "%s(%u): Failure: \"%s\"\n",
                "c:\\depot\\r5launch\\src\\utils\\lzham\\lzhamdecomp\\lzham_vector.h",
                0x60,
                "\"lzham::vector operator=: Out of memory!\"");
            OutputDebugStringA(buf);
            sub_1401e0860("%s", buf);
            if (IsDebuggerPresent())
                DebugBreak();
            if (g_bLzhamRaiseOnFail)
            {
                RaiseException(0x100, 0, 0, nullptr);
                return self;
            }
            sub_1411bf4c8(1);
        }
    }

    memcpy_crt(self->m_p, rhs->m_p, static_cast<size_t>(rhs->m_size));
    self->m_size = rhs->m_size;
    return self;
}

extern "C" __declspec(dllexport) void __keep_ag_nm4_lzham(LzhamVec* v, u32 c, bool grow, bool noThrow)
{
    sub_14037cd40(v, c, grow, 1, nullptr, noThrow);
}
