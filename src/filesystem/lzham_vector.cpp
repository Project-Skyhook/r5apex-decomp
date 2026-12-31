// @decomp-ltcg
// LZHAM vector storage and adaptive Huffman model assignment.
#include "tier0/platform.h"
#include <new>
#include <string.h>

extern "C" {
__declspec(dllimport) void __stdcall OutputDebugStringA(const char* str);
__declspec(dllimport) s32 __stdcall IsDebuggerPresent();
__declspec(dllimport) void __stdcall DebugBreak();
__declspec(dllimport) void __stdcall RaiseException(u32 code, u32 flags, u32 nArgs, const void* args);

struct IMemAllocObj
{
    void** vtbl;
};

extern IMemAllocObj* g_pMemAlloc_14D40B538;
IMemAllocObj* __cdecl CreateGlobalMemAlloc();                              // 0x140462930

s32 __cdecl V_snprintf_A(char* buf, u32 size, const char* fmt, ...);       // 0x1402700d0
void __cdecl Engine_Printf_1401E0860(const char* fmt, const char* msg);    // 0x1401e0860
__declspec(noreturn) void __cdecl sub_1411bf4c8(s32 code);                 // 0x1411bf4c8
extern u8 g_bLzhamRaiseOnFail_1671061C5;                                             // 0x1671061c5
}

namespace lzham {

static FORCEINLINE IMemAllocObj* get_mem_alloc()
{
    IMemAllocObj* a = g_pMemAlloc_14D40B538;
    if (!a)
    {
        a = CreateGlobalMemAlloc();
        g_pMemAlloc_14D40B538 = a;
    }
    return a;
}

static FORCEINLINE void* lzham_realloc_mem(void* p, size_t size, size_t& actual_size, bool /*movable*/)
{
    void* pNew;
    if (!p)
    {
        IMemAllocObj* a = get_mem_alloc();
        typedef void* (__fastcall *AllocFn)(IMemAllocObj*, size_t);
        pNew = reinterpret_cast<AllocFn>(a->vtbl[1])(a, size);
        if (pNew)
        {
            IMemAllocObj* a2 = get_mem_alloc();
            typedef size_t (__fastcall *GetSizeFn)(IMemAllocObj*, void*);
            actual_size = reinterpret_cast<GetSizeFn>(a2->vtbl[6])(a2, pNew);
        }
        else
            actual_size = 0;
        return pNew;
    }
    if (!size)
    {
        IMemAllocObj* a = get_mem_alloc();
        typedef void (__fastcall *FreeFn)(IMemAllocObj*, void*);
        reinterpret_cast<FreeFn>(a->vtbl[5])(a, p);
        actual_size = 0;
        return nullptr;
    }
    IMemAllocObj* a = get_mem_alloc();
    typedef void* (__fastcall *ReallocFn)(IMemAllocObj*, void*, size_t);
    pNew = reinterpret_cast<ReallocFn>(a->vtbl[3])(a, p, size);

    if (pNew)
    {
        IMemAllocObj* a = get_mem_alloc();
        typedef size_t (__fastcall *GetSizeFn)(IMemAllocObj*, void*);
        actual_size = reinterpret_cast<GetSizeFn>(a->vtbl[6])(a, pNew);
    }
    else
    {
        actual_size = 0;
    }
    return pNew;
}

static inline bool is_power_of_2(u64 x)
{
    return x && ((x & (x - 1ULL)) == 0ULL);
}

static inline u64 next_pow2(u64 val)
{
    val--;
    val |= val >> 32;
    val |= val >> 16;
    val |= val >> 8;
    val |= val >> 4;
    val |= val >> 2;
    val |= val >> 1;
    return val + 1;
}

static FORCEINLINE void lzham_fail(const char* pExp, const char* pFile, u32 line)
{
    char buf[512];
    V_snprintf_A(buf, sizeof(buf), "%s(%u): Failure: \"%s\"\n", pFile, line, pExp);
    OutputDebugStringA(buf);
    Engine_Printf_1401E0860("%s", buf);
    if (IsDebuggerPresent())
        DebugBreak();
    if (g_bLzhamRaiseOnFail_1671061C5)
        RaiseException(0x100, 0, 0, nullptr);
    else
        sub_1411bf4c8(1);
}

struct elemental_vector
{
    void* m_p;
    u32   m_size;
    u32   m_capacity;
};

} // namespace lzham

// @decomp va=0x14037cd40 linkage=internal symbol=ElementalVec_IncreaseCap_14037CD40 status=cleaned name=elemental_vector::increase_capacity subsys=files_and_rpak
static DECOMP_NOINLINE bool ElementalVec_IncreaseCap_14037CD40(
    lzham::elemental_vector* self,
    u32 min_new_capacity,
    bool grow_hint,
    u32 element_size,
    void* /*pMover*/,
    bool nofail)
{
    if (self->m_capacity >= min_new_capacity)
        return true;

    size_t new_capacity = static_cast<size_t>(min_new_capacity);
    if (grow_hint && !lzham::is_power_of_2(static_cast<u64>(new_capacity)))
        new_capacity = lzham::next_pow2(static_cast<u64>(new_capacity));

    const size_t desired_size = static_cast<size_t>(element_size) * new_capacity;
    size_t actual_size;
    void* new_p = lzham::lzham_realloc_mem(self->m_p, desired_size, actual_size, true);
    if (!new_p)
    {
        if (nofail)
            return false;

        char buf[256];
        V_snprintf_A(buf, sizeof(buf), "vector: lzham_realloc() failed allocating %llu bytes", desired_size);
        lzham::lzham_fail(
            "buf",
            "c:\\depot\\r5launch\\src\\utils\\lzham\\lzhamdecomp\\lzham_vector.cpp",
            0x29);
    }

    self->m_p = new_p;
    if (actual_size > desired_size)
        self->m_capacity = static_cast<u32>(actual_size / element_size);
    else
        self->m_capacity = static_cast<u32>(new_capacity);

    return true;
}

extern "C" {
void __fastcall ZeroMem_14119ffd0(void* dst, s32 val, size_t bytes);
}

// @decomp va=0x140368ae0 symbol=LzhamVec8_Resize status=cleaned name=sub_140368ae0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool LzhamVec8_Resize(lzham::elemental_vector* self, u32 newSize)
{
    u32 oldSize = self->m_size;
    if (oldSize == newSize)
        return true;
    if (newSize >= oldSize)
    {
        if (newSize > self->m_capacity)
        {
            if (!ElementalVec_IncreaseCap_14037CD40(self, newSize, newSize == oldSize + 1, 1, nullptr, true))
                return false;
        }
        ZeroMem_14119ffd0(static_cast<u8*>(self->m_p) + self->m_size, 0, newSize - self->m_size);
    }
    self->m_size = newSize;
    return true;
}

// @decomp va=0x14037cb90 symbol=LzhamVec16_Resize status=cleaned name=sub_14037cb90 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool LzhamVec16_Resize(lzham::elemental_vector* self, u32 newSize)
{
    u32 oldSize = self->m_size;
    if (oldSize == newSize)
        return true;
    if (newSize >= oldSize)
    {
        if (newSize > self->m_capacity)
        {
            if (!ElementalVec_IncreaseCap_14037CD40(self, newSize, newSize == oldSize + 1, 2, nullptr, true))
                return false;
        }
        ZeroMem_14119ffd0(static_cast<u16*>(self->m_p) + self->m_size, 0, static_cast<size_t>(newSize - self->m_size) * 2);
    }
    self->m_size = newSize;
    return true;
}

extern "C" {
void* __cdecl MemAlloc_AllocAlign4_ag(size_t size, size_t* pActualSize);   // 0x14037a640
void __fastcall ReleaseTable_14037BC50(void* pTable);                      // 0x14037bc50
bool __fastcall DecoderTables_Assign_14037BD30(void* self, const void* rhs); // 0x14037bd30

void __fastcall File_ReleaseAligned(void* self);                           // 0x140368c10
void __fastcall ResetStream_14037C2D0(void* self);                         // 0x14037c2d0

}

extern "C" void* CopyBytes_14119E100(void*, const void*, size_t);

// @decomp va=0x14037cc00 symbol=lzham_vec16_assign_nm4 status=cleaned name=sub_14037cc00 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE lzham::elemental_vector* lzham_vec16_assign_nm4(lzham::elemental_vector* self, const lzham::elemental_vector* rhs)
{
    if (self == rhs)
        return self;

    if (self->m_capacity >= rhs->m_size)
    {
        LzhamVec16_Resize(self, 0);
    }
    else
    {
        File_ReleaseAligned(self);
        if (!ElementalVec_IncreaseCap_14037CD40(self, rhs->m_size, false, 2, nullptr, false))
        {
            lzham::lzham_fail(
                "\"lzham::vector operator=: Out of memory!\"",
                "c:\\depot\\r5launch\\src\\utils\\lzham\\lzhamdecomp\\lzham_vector.h",
                0x60);
            return self;
        }
    }

    CopyBytes_14119E100(self->m_p, rhs->m_p, static_cast<size_t>(rhs->m_size) * 2);
    self->m_size = rhs->m_size;
    return self;
}

// @decomp va=0x14037ca90 symbol=lzham_vec8_assign_nm4 status=cleaned name=sub_14037ca90 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE lzham::elemental_vector* lzham_vec8_assign_nm4(lzham::elemental_vector* self, const lzham::elemental_vector* rhs)
{
    if (self == rhs)
        return self;

    if (self->m_capacity >= rhs->m_size)
    {
        LzhamVec8_Resize(self, 0);
    }
    else
    {
        File_ReleaseAligned(self);
        if (!ElementalVec_IncreaseCap_14037CD40(self, rhs->m_size, false, 1, nullptr, false))
        {
            lzham::lzham_fail(
                "\"lzham::vector operator=: Out of memory!\"",
                "c:\\depot\\r5launch\\src\\utils\\lzham\\lzhamdecomp\\lzham_vector.h",
                0x60);
            return self;
        }
    }

    CopyBytes_14119E100(self->m_p, rhs->m_p, static_cast<size_t>(rhs->m_size));
    self->m_size = rhs->m_size;
    return self;
}

namespace lzham {

static FORCEINLINE void lzham_free_mem(void* p)
{
    if (p && (reinterpret_cast<uintptr_t>(p) & 0xf) == 0)
    {
        IMemAllocObj* a = g_pMemAlloc_14D40B538;
        if (!a)
        {
            a = CreateGlobalMemAlloc();
            g_pMemAlloc_14D40B538 = a;
        }
        typedef void (__fastcall *FreeFn)(IMemAllocObj*, void*);
        reinterpret_cast<FreeFn>(a->vtbl[5])(a, p);
    }
}

using vec_u16 = elemental_vector;

struct vec_u8 : elemental_vector
{
    inline vec_u8& operator=(const vec_u8& other)
    {
        if (this == &other)
            return *this;

        if (m_capacity >= other.m_size)
            LzhamVec8_Resize(this, 0);
        else
        {
            File_ReleaseAligned(this);
            if (!ElementalVec_IncreaseCap_14037CD40(this, other.m_size, false, 1, nullptr, false))
            {
                lzham_fail(
                    "\"lzham::vector operator=: Out of memory!\"",
                    "c:\\depot\\r5launch\\src\\utils\\lzham\\lzhamdecomp\\lzham_vector.h",
                    0x60);
                return *this;
            }
        }

        memcpy(m_p, other.m_p, other.m_size);
        m_size = other.m_size;
        return *this;
    }
};

struct decoder_tables
{
    u32 m_num_syms;
    u32 m_total_used_syms;
    u32 m_table_bits;
    u32 m_table_shift;
    u32 m_table_max_code;
    u32 m_decode_start_code_size;
    u8  m_min_code_size;
    u8  m_max_code_size;
    u32 m_max_codes[17];
    s32 m_val_ptrs[17];
    u32 m_cur_lookup_size;
    u32* m_lookup;
    u32 m_cur_sorted_symbol_order_size;
    u16* m_sorted_symbol_order;

    decoder_tables(const decoder_tables& other)
        : m_table_shift(0)
        , m_table_max_code(0)
        , m_decode_start_code_size(0)
        , m_cur_lookup_size(0)
        , m_lookup(nullptr)
        , m_cur_sorted_symbol_order_size(0)
        , m_sorted_symbol_order(nullptr)
    {
        DecoderTables_Assign_14037BD30(this, &other);
    }

    ~decoder_tables()
    {
        if (m_lookup)
            ReleaseTable_14037BC50(m_lookup);
        if (m_sorted_symbol_order)
            ReleaseTable_14037BC50(m_sorted_symbol_order);
    }
};

struct quasi_adaptive_huffman_data_model
{
    vec_u16         m_initial_sym_freq;
    vec_u16         m_sym_freq;
    vec_u16         m_codes;
    vec_u8          m_code_sizes;
    decoder_tables* m_pDecode_tables;
    u32             m_total_syms;
    u32             m_max_cycle;
    u32             m_update_cycle;
    u32             m_symbols_until_update;
    u32             m_total_count;
    u8              m_decoder_table_bits;
    bool            m_encoding;
    bool            m_fast_updating;
    bool            m_use_polar_codes;
};

static FORCEINLINE lzham::decoder_tables* lzham_new_decoder_tables(const lzham::decoder_tables& other)
{
    lzham::decoder_tables* p = static_cast<lzham::decoder_tables*>(MemAlloc_AllocAlign4_ag(sizeof(lzham::decoder_tables), nullptr));
    if (!p)
        return nullptr;
    return new (static_cast<void*>(p)) lzham::decoder_tables(other);
}

} // namespace lzham

// @decomp va=0x14037c060 symbol=HuffModel_Assign_14037C060 status=cleaned name=quasi_adaptive_huffman_data_model::assign subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool HuffModel_Assign_14037C060(
    lzham::quasi_adaptive_huffman_data_model* self,
    const lzham::quasi_adaptive_huffman_data_model* rhs)
{
    self->m_total_syms = rhs->m_total_syms;
    self->m_max_cycle = rhs->m_max_cycle;
    self->m_update_cycle = rhs->m_update_cycle;
    self->m_symbols_until_update = rhs->m_symbols_until_update;
    self->m_total_count = rhs->m_total_count;

    lzham_vec16_assign_nm4(&self->m_sym_freq, &rhs->m_sym_freq);
    lzham_vec16_assign_nm4(&self->m_initial_sym_freq, &rhs->m_initial_sym_freq);
    lzham_vec16_assign_nm4(&self->m_codes, &rhs->m_codes);

    self->m_code_sizes = rhs->m_code_sizes;

    lzham::decoder_tables* pCur_tables = self->m_pDecode_tables;
    lzham::decoder_tables* pRhs_tables = rhs->m_pDecode_tables;
    if (pRhs_tables)
    {
        if (pCur_tables)
        {
            if (!DecoderTables_Assign_14037BD30(pCur_tables, pRhs_tables))
            {
                ResetStream_14037C2D0(self);
                return false;
            }
        }
        else
        {
            self->m_pDecode_tables = lzham::lzham_new_decoder_tables(*pRhs_tables);
            if (!self->m_pDecode_tables)
            {
                ResetStream_14037C2D0(self);
                return false;
            }
        }
    }
    else
    {
        if (pCur_tables)
        {
            pCur_tables->~decoder_tables();
            lzham::lzham_free_mem(pCur_tables);
            self->m_pDecode_tables = nullptr;
        }
    }

    self->m_decoder_table_bits = rhs->m_decoder_table_bits;
    self->m_encoding = rhs->m_encoding;
    self->m_fast_updating = rhs->m_fast_updating;
    self->m_use_polar_codes = rhs->m_use_polar_codes;
    return true;
}
