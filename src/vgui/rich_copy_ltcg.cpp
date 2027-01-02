// @decomp-ltcg
#include "tier0/platform.h"
#include "tier0/pointer_bits.h"
#include <intrin.h>

namespace src_m3 {
// Source Tier1: CUtlMemory / CUtlVector growth and append template instantiations

struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

// Share the engine allocator for buffer growth and release.
extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

template <size_t ElemSize, s64 InitCount>
struct CUtlMemorySized
{
    u8* m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = InitCount;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (u8*)GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)GetMemAlloc()->Alloc(nBytes);
        }
    }

    FORCEINLINE void Grow(s64 num)
    {
        EnsureCapacity(m_nAllocationCount + num);
    }
};

template <size_t ElemSize, s64 InitCount>
struct CUtlVectorSized
{
    CUtlMemorySized<ElemSize, InitCount> m_Memory; // +0x00
    s32                                  m_Size;   // +0x18

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
        m_Size += num;
    }

};

// @decomp va=0x1403a6e30 symbol=FileVector_Append16 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void FileVector_Append16(CUtlVectorSized<2, 16>* self, s32 count)
{
    self->AddMultipleToTail(count);
}
} // namespace src_m3

namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
extern "C" Object* Clipboard_14D40B370;

struct Vector : src_m3::CUtlVectorSized<2, 16>
{
    FORCEINLINE wchar_t* Data() const { return reinterpret_cast<wchar_t*>(m_Memory.m_pMemory); }
    FORCEINLINE void Append(const wchar_t& ch)
    {
        int index = m_Size;
        src_m3::FileVector_Append16(this, 1);
        Data()[index] = ch;
    }
    FORCEINLINE void Purge()
    {
        if (Data())
        {
            src_m3::GetMemAlloc()->Free(Data());
            m_Memory.m_pMemory = nullptr;
        }
    }
};

struct RichText
{
    void** methods;
    byte pad[0x290 - 8];
    Vector text;
};
}

// @decomp va=0x1404dea90 symbol=RichCopy_1404DEA90 status=cleaned name=RichText::CopySelected subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichCopy_1404DEA90(RichText* self)
{
    int first, end;
    if (Call<0x8f8, bool>(self, &first, &end))
    {
        Vector buffer;
        buffer.m_Memory.m_pMemory = nullptr;
        buffer.m_Memory.m_nAllocationCount = 0;
        buffer.m_Memory.m_nGrowSize = 0;
        buffer.m_Size = 0;
        for (int i = first; i < end; ++i)
        {
            if (i < 0 || i >= self->text.m_Size)
                continue;
            if (self->text.Data()[i] == L'\n')
                buffer.Append(L'\r');
            buffer.Append(self->text.Data()[i]);
        }
        int i = buffer.m_Size;
        src_m3::FileVector_Append16(&buffer, 1);
        wchar_t* data = PointerOps::ThroughSimd(buffer.Data());
        Object* clipboard = Clipboard_14D40B370;
        data[i] = 0;
        Call<0x40, void>(clipboard, data, s64(buffer.m_Size - 1));

        if (buffer.m_Memory.m_nGrowSize >= 0 && PointerOps::ThroughCarry(buffer.Data()))
        {
            // The explicit purge clears the pointer before destructor cleanup.
            buffer.Purge();
            _ReadBarrier();
            buffer.Purge();
        }
    }
    Call<0x78, void>(self, false);
}
