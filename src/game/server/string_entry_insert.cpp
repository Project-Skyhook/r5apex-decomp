// @decomp-ltcg
// Store a copy of the entity name and reserve space for soundscape key expansion.
#include <cassert>
#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include <string.h>

namespace
{
struct StringEntry
{
    char* name;       // +0x00
    char* buf;      // +0x08
    u64 f10;        // +0x10
    s32 allocSize;  // +0x18
    u8 f1c;         // +0x1c
    u8 pad1d[3];    // +0x1d
    u64 f20;        // +0x20
    s32 tag;        // +0x28
    s32 pad2c;      // +0x2c
};
static_assert(sizeof(StringEntry) == 0x30, "StringEntry size");

struct BaseEntity
{
    u8 pad00[0x238];
    const char* name; // +0x238
};

struct StringEntryVector
{
    StringEntry** m_pMemory;    // +0x00
    s64 m_nAllocationCount;     // +0x08
    s64 m_nGrowSize;            // +0x10
    s32 m_Size;                 // +0x18

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            s64 cur = nNewSize - 1;
            nAllocationCount = cur - cur % nGrowSize + nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + sizeof(StringEntry*)) / sizeof(StringEntry*);
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void GrowVector(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, num);
        if (nNew < num)
        {
            if (nNew == 0 && num < 0)
                nNew = -1;
            else
            {
                while (nNew < num)
                    nNew = (nNew + num) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = static_cast<StringEntry**>(
                MemAlloc_Get()->ReallocImpl(m_pMemory, static_cast<size_t>(m_nAllocationCount) * sizeof(StringEntry*)));
        }
        else
        {
            size_t bytes = static_cast<size_t>(nNew) * sizeof(StringEntry*);
            m_pMemory = static_cast<StringEntry**>(MemAlloc_Get()->AllocImpl(bytes));
        }
    }
};

extern "C"
{
    extern const char g_EmptyStr_141324120[];
    extern StringEntryVector g_StringEntries_165D2D4C0;

    char* Duplicate_1401B3310(const char* s);
    s32 CountSoundscapeKeys_140BBF750(const char* s);
}
}

static DECOMP_NOINLINE s32 StringEntryVec_AddToTail_140E5D460(StringEntryVector* self, StringEntry* const* src)
{
    s64 idx = self->m_Size;
    s64 nNewSize = static_cast<s32>(idx + 1);
    if (nNewSize - self->m_nAllocationCount > 0)
        self->GrowVector(nNewSize);
    StringEntry* val = *src;
    ++self->m_Size;
    assert(self->m_pMemory && idx < self->m_nAllocationCount);
    self->m_pMemory[idx] = val;
    return static_cast<s32>(idx);
}

// @decomp va=0x140e1a1e0 symbol=StringEntry_Insert_140E1A1E0 size=283 status=cleaned name=StringEntry_Insert subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 StringEntry_Insert_140E1A1E0(BaseEntity* self, const char* str, s32 len, s32 tag)
{
    const char* name = self->name ? self->name : g_EmptyStr_141324120;
    if (strlen(name))
    {
        StringEntry* p = static_cast<StringEntry*>(MemAlloc_Get()->AllocImpl(sizeof(StringEntry)));
        StringEntry* entry = p;
        assert(entry && str && len >= 0);
        entry->tag = tag;
        entry->name = Duplicate_1401B3310(name);

        s32 extra = CountSoundscapeKeys_140BBF750(str);
        s32 allocSize = extra * 6 + (len + 1);
        entry->allocSize = allocSize;
        s64 allocBytes = allocSize;

        char* buf = static_cast<char*>(MemAlloc_Get()->AllocImpl(allocBytes));
        assert(buf);
        entry->buf = buf;
        memcpy(buf, str, static_cast<s64>(len + 1));
        entry->buf[len] = 0;
        entry->f10 = 0;
        entry->f1c = 0;
        entry->f20 = 0;
        return StringEntryVec_AddToTail_140E5D460(&g_StringEntries_165D2D4C0, &p);
    }
    return -1;
}
