#include <cstddef>
#include <cstdint>

namespace lzham_reinit
{
typedef unsigned char uint8;
typedef unsigned int uint32;
typedef unsigned int uint;

enum
{
    LZHAM_DECOMP_FLAG_OUTPUT_UNBUFFERED = 1,
    cMinDictSizeLog2 = 15,
    cMaxDictSizeLog2 = 29,
};

struct lzham_decompress_params
{
    uint32 m_struct_size;
    uint32 m_dict_size_log2;
    uint32 m_decompress_flags;
    uint32 m_num_seed_bytes;
    const uint8* m_pSeed_bytes;
};

static_assert(sizeof(lzham_decompress_params) == 0x18, "params size");

struct lzham_decompressor
{
    uint8 m_pad0[0x538];
    uint32 m_raw_decomp_buf_size;
    uint32 m_pad1;
    uint8* m_pRaw_decomp_buf;
    uint8* m_pDecomp_buf;
    uint8 m_pad2[0x40];
    lzham_decompress_params m_params;
};

static_assert(offsetof(lzham_decompressor, m_raw_decomp_buf_size) == 0x538, "raw_decomp_buf_size");
static_assert(offsetof(lzham_decompressor, m_pRaw_decomp_buf) == 0x540, "pRaw_decomp_buf");
static_assert(offsetof(lzham_decompressor, m_pDecomp_buf) == 0x548, "pDecomp_buf");
static_assert(offsetof(lzham_decompressor, m_params) == 0x590, "params");

struct IMemAlloc
{
    virtual void* Alloc(size_t nSize) = 0; // slot 0? check below
    virtual void* Alloc1(size_t nSize) = 0;
    virtual void* Slot2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0;
    virtual void Slot4() = 0;
    virtual void Free(void* pMem) = 0;
};

extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();
extern "C" lzham_decompressor* lzham_lib_decompress_init_14036A4D0(const lzham_decompress_params* pParams);
extern "C" void lzham_free_14037A710(void* p);
extern "C" void lzham_decompressor_init_1403695C0(lzham_decompressor* pState);

static __forceinline void* lzham_realloc(void* p, size_t size)
{
    if (!p)
    {
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
        return g_pMemAlloc_14D40B538->Alloc1(size);
    }
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538->Realloc(p, size);
}

static __forceinline bool check_params(const lzham_decompress_params* pParams)
{
    if ((!pParams) || (pParams->m_struct_size != sizeof(lzham_decompress_params)))
        return false;

    if ((pParams->m_dict_size_log2 < cMinDictSizeLog2) || (pParams->m_dict_size_log2 > cMaxDictSizeLog2))
        return false;

    if (pParams->m_num_seed_bytes)
    {
        if (((pParams->m_decompress_flags & LZHAM_DECOMP_FLAG_OUTPUT_UNBUFFERED) != 0) || (!pParams->m_pSeed_bytes))
            return false;
        if (pParams->m_num_seed_bytes > (1U << pParams->m_dict_size_log2))
            return false;
    }
    return true;
}

template<typename T>
static __forceinline T align_up_pointer(T p, size_t alignment)
{
    uintptr_t mask = alignment - 1;
    return reinterpret_cast<T>((reinterpret_cast<uintptr_t>(p) + mask) & ~mask);
}
} // namespace lzham_reinit

// @decomp va=0x14036a6e0 symbol=lzham_lib_decompress_reinit_14036A6E0 status=cleaned name=lzham_lib_decompress_reinit subsys=files_and_rpak
extern "C" __declspec(noinline) void* lzham_lib_decompress_reinit_14036A6E0(void* p, const lzham_reinit::lzham_decompress_params* pParams)
{
    using namespace lzham_reinit;

    if (!p)
        return lzham_lib_decompress_init_14036A4D0(pParams);

    lzham_decompressor* pState = static_cast<lzham_decompressor*>(p);

    if (!check_params(pParams))
        return nullptr;

    if (pState->m_params.m_decompress_flags & LZHAM_DECOMP_FLAG_OUTPUT_UNBUFFERED)
    {
        lzham_free_14037A710(pState->m_pRaw_decomp_buf);
        pState->m_pRaw_decomp_buf = nullptr;
        pState->m_raw_decomp_buf_size = 0;
        pState->m_pDecomp_buf = nullptr;
    }
    else
    {
        uint32 new_dict_size = 1U << pState->m_params.m_dict_size_log2;
        if ((!pState->m_pRaw_decomp_buf) || (pState->m_raw_decomp_buf_size < new_dict_size))
        {
            uint8* pNew_dict = static_cast<uint8*>(lzham_realloc(pState->m_pRaw_decomp_buf, new_dict_size + 15));
            if (!pNew_dict)
                return nullptr;
            pState->m_pRaw_decomp_buf = pNew_dict;
            pState->m_raw_decomp_buf_size = new_dict_size;
            pState->m_pDecomp_buf = align_up_pointer(pState->m_pRaw_decomp_buf, 16);
        }
    }

    pState->m_params = *pParams;

    lzham_decompressor_init_1403695C0(pState);

    return pState;
}
