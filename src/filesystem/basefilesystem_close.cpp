// @decomp-ltcg
#include "tier1/stricmp.h"
#include "tier1/utlvector.h"
#include <intrin.h>
#include <windows.h>

namespace
{
struct FileTimingEntry
{
    u64 startTicks;    // +0x00
    void* fileHandle;  // +0x08
    char name[0x108];  // +0x10
};

struct FileTimingSummary
{
    char name[0x104]; // +0x00
    s32 count;        // +0x104
    float totalMs;    // +0x108
};

struct OpenFileEntry
{
    u64 reserved;
    const char* name;
};

struct FileSystemObj
{
    u8 pad00[0xe8];
    CUtlVector<FileTimingEntry*> m_timing;
    CRITICAL_SECTION m_timingCS;
    byte reserved130[0x60];
    CRITICAL_SECTION lock;
    byte padding[8];
    OpenFileEntry* entries;
    byte storage[0x10];
    s32 count;
    u32 reserved1dc;
    s32 warnLevel;
};
static_assert(offsetof(FileSystemObj, lock) == 0x190, "Open file lock offset");
static_assert(offsetof(FileSystemObj, entries) == 0x1C0, "Open file list offset");
static_assert(offsetof(FileSystemObj, warnLevel) == 0x1E0, "Warning level offset");
static_assert(offsetof(FileSystemObj, m_timing) == 0xe8, "Timing vector offset");
static_assert(offsetof(FileSystemObj, m_timingCS) == 0x108, "Timing lock offset");

struct FileHandleVtbl
{
    void (__fastcall* Destroy)(void* self, s32 flags);
};

struct FileHandleObj
{
    FileHandleVtbl* vtbl;
};

extern "C"
{
void __fastcall PointerVector_Remove_14038D5C0(CUtlVector<FileTimingEntry*>* vec, s32 idx);
void __fastcall DeleteSized_14117FCF0(void* ptr, size_t size);
extern u8* g_pPerfMode_141876D88;
extern CRITICAL_SECTION g_fileTimingCS_1635A3BE8;
extern s32 g_fileTimingCount_1635A3BB8;
extern void** g_fileTimingArr_1635A3BA0;
extern double g_cyclesToMs_14D40BAC8;

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}
}

struct ScopedCriticalSection
{
    CRITICAL_SECTION* const cs;

    ScopedCriticalSection(const ScopedCriticalSection&) = delete;
    ScopedCriticalSection& operator=(const ScopedCriticalSection&) = delete;

    FORCEINLINE explicit ScopedCriticalSection(CRITICAL_SECTION* lock) : cs(lock) { EnterCriticalSection(cs); }
    FORCEINLINE ~ScopedCriticalSection() { LeaveCriticalSection(cs); }
};
}

// @decomp va=0x140387350 symbol=CBaseFileSystem_Close status=cleaned name=CBaseFileSystem::Close subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CBaseFileSystem_Close(FileSystemObj* self, FileHandleObj* file)
{
    if (!file)
        return;

    if (*reinterpret_cast<u32*>(g_pPerfMode_141876D88 + 0x6c) > 0)
    {
        FileTimingEntry* found = nullptr;
        {
            const ScopedCriticalSection lock(&self->m_timingCS);
            for (s32 i = self->m_timing.Count() - 1; i >= 0; --i)
            {
                FileTimingEntry* e = self->m_timing[i];
                if (e && e->fileHandle == file)
                {
                    found = e;
                    PointerVector_Remove_14038D5C0(&self->m_timing, i);
                    break;
                }
            }
        }

        if (found)
        {
            found->startTicks = __rdtsc() - found->startTicks;
            EnterCriticalSection(&g_fileTimingCS_1635A3BE8);
            for (s32 i = 0; i < g_fileTimingCount_1635A3BB8; ++i)
            {
                FileTimingSummary* s = static_cast<FileTimingSummary*>(g_fileTimingArr_1635A3BA0[i]);
                if (Compare_140466D30(found->name, s->name) == 0)
                {
                    if (s->count > 1)
                    {
                        double elapsed = static_cast<double>(found->startTicks);
                        s->totalMs += static_cast<float>(elapsed * g_cyclesToMs_14D40BAC8);
                    }
                    break;
                }
            }
            LeaveCriticalSection(&g_fileTimingCS_1635A3BE8);
            DeleteSized_14117FCF0(found, sizeof(FileTimingEntry));
        }
    }

    file->vtbl->Destroy(file, 1);
}

// @decomp va=0x14038be20 linkage=internal caller=CBaseFileSystem_CheckOpenFiles symbol=CBaseFileSystem_Warning_14038BE20 status=cleaned name=CBaseFileSystem__Warning subsys=files_and_rpak
static DECOMP_NOINLINE void CBaseFileSystem_Warning_14038BE20(void* self, int level, const char* fmt, ...)
{
}

// @decomp va=0x14037fb50 symbol=CBaseFileSystem_CheckOpenFiles status=cleaned name=CBaseFileSystem::CheckOpenFiles subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CBaseFileSystem_CheckOpenFiles(FileSystemObj* self)
{
    const ScopedCriticalSection lock(&self->lock);
    s32 index = 0;
    if (index < self->count)
    {
        do
        {
            if (self->warnLevel >= 1)
            {
                const auto* entry = &self->entries[index];
                const char* name = entry->name;
                CBaseFileSystem_Warning_14038BE20(self, 1, "File %s was never closed\n", name ? name : "???");
            }
            ++index;
        } while (index < self->count);
    }
}
