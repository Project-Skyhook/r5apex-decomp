// @decomp-remove-flags /GT
// @decomp-flags /GA
// Source Engine VPK asynchronous read path with LZHAM block decompression.
#include "tier0/platform.h"
#include "tier0/job_tls.h"

#include <cstring>
#include <intrin.h>

extern "C" {
__declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
__declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* lock);
__declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* lock);
__declspec(dllimport) void __stdcall WakeConditionVariable(void* cv);
__declspec(dllimport) void __stdcall WakeAllConditionVariable(void* cv);
__declspec(dllimport) void* __stdcall TlsGetValue(u32 tlsIndex);
__declspec(dllimport) int __stdcall TlsSetValue(u32 tlsIndex, void* val);
__declspec(dllimport) u32 __stdcall GetCurrentThreadId();
__declspec(dllimport) void __stdcall Sleep(u32 ms);
__declspec(dllimport) u32 __stdcall timeBeginPeriod(u32 period);
}

namespace
{
#pragma pack(push, 1)
struct VpkChunk
{
    u16 m_archiveIndex; // +0x00 (0xFFFF sentinel)
    u16 m_pad02;
    u32 m_pad04;
    u64 m_entryOffset;  // +0x08
    u64 m_entryLength;  // +0x10
    u64 m_decompLength; // +0x18
};
static_assert(sizeof(VpkChunk) == 0x20, "VpkChunk");

struct VpkEntry
{
    u8 m_pad00[6];
    VpkChunk m_chunks[1]; // +0x06
};
#pragma pack(pop)

struct VpkFileHandle
{
    u32 m_archiveIndex; // +0x00
    u32 m_pad04;
    u64 m_baseOffset;   // +0x08
    u64 m_fileSize;     // +0x10
    u64 m_curOffset;    // +0x18
    u8 m_pad20[0x18];
    VpkEntry* m_pEntry; // +0x38
    bool m_bTextMode;   // +0x40
};

struct VpkArchiveHandle
{
    u32 m_pad00;
    u32 m_ioHandle;      // +0x04
    u64 m_lastEndOffset; // +0x08
    u8 m_cs[0x28];       // +0x10
};

struct lzham_decompress_params
{
    u32 m_struct_size;
    u32 m_dict_size_log2;
    u32 m_decompress_flags;
    u32 m_num_seed_bytes;
    const u8* m_pSeed_bytes;
};
static_assert(sizeof(lzham_decompress_params) == 0x18, "lzham_decompress_params");

struct lzham_decompressor
{
    u8 m_pad00[0x558];
    const u8* m_pIn_buf;             // +0x558
    size_t* m_pIn_buf_size;          // +0x560
    u8* m_pOut_buf;                  // +0x568
    size_t* m_pOut_buf_size;         // +0x570
    u8 m_no_more_input_bytes_flag;   // +0x578
    u8 m_pad579[7];
    u8* m_pOrig_out_buf;             // +0x580
    size_t m_orig_out_buf_size;      // +0x588
    lzham_decompress_params m_params; // +0x590
};

struct VpkReadSlot
{
    u64 m_firstChunkIdx;          // +0x00
    u64 m_numChunks;              // +0x08
    u64 m_firstChunkOffset;       // +0x10
    u64 m_bUninit18;              // +0x18
    volatile s64 m_mask;          // +0x20
    u32 m_chunksLeft;             // +0x28
    u32 m_pad2C;
    u64 m_pad30;
    VpkFileHandle* m_pFile;       // +0x38
    VpkArchiveHandle* m_pArchive; // +0x40
    lzham_decompressor* m_pDecomp;// +0x48
    lzham_decompress_params m_params; // +0x50
    u8 m_pad68[0x18];
    u8 m_srwLock[8];              // +0x80
    u8 m_pad88[0x38];
    u8 m_condVar[8];              // +0xC0
    volatile s32 m_pendingCount;  // +0xC8
    u8 m_padCC[0x34];
};
static_assert(sizeof(VpkReadSlot) == 0x100, "VpkReadSlot");

struct VpkCacheEntry
{
    const VpkChunk* m_pChunk;     // +0x00
    VpkCacheEntry* m_pNext;       // +0x08
    u8 m_pad10[0x08];
    u64 m_fileOffset;             // +0x18
    u8 m_pad20[0x08];
    u8 m_bCompressed;             // +0x28
    u8 m_pad29[3];
    volatile s32 m_bReady;        // +0x2C
    u8* m_pBuffer;                // +0x30
    volatile s64 m_waitMask;      // +0x38
    u8 m_pad40[0x10];
};
static_assert(sizeof(VpkCacheEntry) == 0x50, "VpkCacheEntry");

struct VpkAsyncState
{
    u8 m_pad00[0x08];
    u8 m_cs[0x28];                // +0x08
    u8 m_pad30[0x08];
    volatile s32 m_bShutdown;     // +0x38
    u32 m_pad3C;
    u32 m_numCacheEntries;        // +0x40
    u8 m_pad44[0x3C];
    VpkReadSlot m_slots[35];      // +0x80 (0x23 slots)
    VpkCacheEntry* m_pCacheEntries; // +0x2380
};

struct ConVarInt
{
    u8 m_pad00[0x6C];
    u32 m_nValue;
};

struct EngineIface
{
    struct VTable
    {
        u8 m_pad[0x58];
        void (*Transition)(EngineIface* self, s32 a, s32 b);
    };
    VTable* m_vtable;
};

struct JobEntry
{
    u8 m_slotIndex;
    u8 m_pad[0x3F];
};
static_assert(sizeof(JobEntry) == 0x40, "JobEntry");

typedef u8* (*VpkAllocFn)(void* pCtx);
} // namespace

extern "C" {
extern u32 g_FileDepthSlot_1635A3F8C;
extern u8 g_ReadLock_14C199F00[];
extern u8 g_ReadCondVar_14C199EC0[];
extern bool g_ReadWakeFlag_14C199F40;
extern u32 g_GameThread_14171BC88;
extern u8 g_JobFlag_14C198A9A;
extern ConVarInt* g_JobHelpMode_141F075A8;
extern JobEntry g_JobTable_167EE3E10[];
extern EngineIface g_Engine_141741310;
extern bool g_TimerActive_1696CC5B9;

VpkArchiveHandle* VPK_OpenArchive_140395A40(void* pPack, u32 archiveIndex);
void File_PopThreadDepth_14039A300();
bool AsyncJob_IsComplete_140398160(void* pSlot);
bool HelpWithJobs_14045BAC0(bool (*fn)(void*), void* arg, u64 mask1, u64 mask2);
void lzham_decompressor_decompress_unbuf_14036A9D0(lzham_decompressor* pState);
void lzham_decompressor_decompress_buf_140372070(lzham_decompressor* pState);
void* lzham_lib_decompress_reinit_14036A6E0(lzham_decompressor* pState, const lzham_decompress_params* pParams);
}

static FORCEINLINE void Thread_PushDepth()
{
    u32 depth = g_FileDepthSlot_1635A3F8C != ~0u
        ? static_cast<u32>(reinterpret_cast<uintptr_t>(TlsGetValue(g_FileDepthSlot_1635A3F8C)))
        : 0;
    void* val = nullptr;
    *reinterpret_cast<u32*>(&val) = depth + 1;
    if (g_FileDepthSlot_1635A3F8C != ~0u)
        TlsSetValue(g_FileDepthSlot_1635A3F8C, val);
}

static FORCEINLINE void Thread_PopDepth()
{
    u32 slot = g_FileDepthSlot_1635A3F8C;
    uintptr_t depth = slot != ~0u
        ? reinterpret_cast<uintptr_t>(TlsGetValue(slot))
        : 0;
    void* val = nullptr;
    *reinterpret_cast<u32*>(&val) = static_cast<u32>(depth) - 1;
    slot = g_FileDepthSlot_1635A3F8C;
    if (slot != ~0u)
        TlsSetValue(slot, val);
}

static FORCEINLINE void SignalReadThread()
{
    AcquireSRWLockExclusive(g_ReadLock_14C199F00);
    g_ReadWakeFlag_14C199F40 = true;
    ReleaseSRWLockExclusive(g_ReadLock_14C199F00);
    WakeConditionVariable(g_ReadCondVar_14C199EC0);
}

static FORCEINLINE void SleepOneMs()
{
    if (!g_TimerActive_1696CC5B9)
    {
        g_TimerActive_1696CC5B9 = true;
        timeBeginPeriod(1);
    }
    Sleep(1);
}

static FORCEINLINE void lzham_decompress_step(
    lzham_decompressor* pState,
    const u8* pInBuf,
    size_t* pInBufSize,
    u8* pOutBuf,
    size_t* pOutBufSize)
{
    if (!pState || !pState->m_params.m_dict_size_log2)
        return;
    if (*pInBufSize && !pInBuf)
        return;
    if (*pOutBufSize && !pOutBuf)
        return;

    pState->m_pIn_buf = pInBuf;
    pState->m_pIn_buf_size = pInBufSize;
    pState->m_pOut_buf = pOutBuf;
    pState->m_pOut_buf_size = pOutBufSize;
    pState->m_no_more_input_bytes_flag = 1;

    if (pState->m_params.m_decompress_flags & 1)
    {
        if (!pState->m_pOrig_out_buf)
        {
            pState->m_pOrig_out_buf = pOutBuf;
            pState->m_orig_out_buf_size = *pOutBufSize;
            lzham_decompressor_decompress_unbuf_14036A9D0(pState);
        }
        else if (pState->m_pOrig_out_buf == pOutBuf && pState->m_orig_out_buf_size == *pOutBufSize)
        {
            lzham_decompressor_decompress_unbuf_14036A9D0(pState);
        }
    }
    else
    {
        lzham_decompressor_decompress_buf_140372070(pState);
    }
}

// @decomp va=0x140398180 symbol=VPK_ReadFile_140398180 size=1866 status=cleaned name=VPK_ReadFile subsys=files_and_rpak
extern "C" DECOMP_NOINLINE s64 VPK_ReadFile_140398180(
    void* pPack,
    VpkAsyncState* pState,
    VpkFileHandle* pFile,
    u64 readSize,
    u8* pDestArg,
    VpkAllocFn pAllocFn)
{
    u8* pDest = pAllocFn ? nullptr : pDestArg;
    u32 threadIdx = g_JobThreadIndex;

    EnterCriticalSection(pState->m_cs);
    if (pState->m_bShutdown)
    {
        LeaveCriticalSection(pState->m_cs);
        return -1;
    }

    Thread_PushDepth();

    VpkArchiveHandle* pArchive = VPK_OpenArchive_140395A40(pPack, pFile->m_archiveIndex);
    EnterCriticalSection(pArchive->m_cs);

    if (readSize)
    {
        u64 startOff = pFile->m_curOffset;
        u64 fileSize = pFile->m_fileSize;
        u64 remaining = fileSize - startOff;
        if (readSize >= remaining)
            readSize = remaining;

        if (!readSize || static_cast<s64>(fileSize) <= static_cast<s64>(startOff))
            goto done_zero;

        u64 endOff = startOff + readSize;
        pFile->m_curOffset = endOff;
        pArchive->m_lastEndOffset = ~0ULL;
        LeaveCriticalSection(pArchive->m_cs);

        VpkReadSlot* pSlot = nullptr;
        do
        {
            for (u32 i = 0; i < 35; ++i)
            {
                if (_InterlockedCompareExchange64(&pState->m_slots[i].m_mask, 1ULL << static_cast<u64>(i), 0) == 0)
                {
                    pSlot = &pState->m_slots[i];
                    if (!threadIdx)
                        pSlot->m_bUninit18 = 1;
                    break;
                }
            }
        } while (!pSlot);

        LeaveCriticalSection(pState->m_cs);

        VpkEntry* pEntryBase = pFile->m_pEntry;
        const VpkChunk* pFirst = pEntryBase->m_chunks;
        u64 firstOff = 0;
        while (pFirst->m_archiveIndex != 0xFFFF)
        {
            if (startOff >= firstOff && startOff < firstOff + pFirst->m_decompLength)
                break;
            firstOff += pFirst->m_decompLength;
            ++pFirst;
        }

        const VpkChunk* pLast = pFirst;
        u64 curOff = firstOff;
        while (pLast->m_archiveIndex != 0xFFFF)
        {
            curOff += pLast->m_decompLength;
            if (endOff <= curOff)
                break;
            ++pLast;
        }

        pSlot->m_pFile = pFile;
        pSlot->m_pArchive = pArchive;
        pSlot->m_firstChunkIdx = pFirst - pEntryBase->m_chunks;
        _ReadWriteBarrier();
        pSlot->m_firstChunkOffset = firstOff;
        _ReadWriteBarrier();
        __faststorefence();

        s32 numChunks = static_cast<s32>(pLast - pFirst) + 1;
        pSlot->m_numChunks = static_cast<u32>(numChunks);
        pSlot->m_chunksLeft = numChunks;
        __faststorefence();

        SignalReadThread();

        while (pSlot->m_chunksLeft != 0)
        {
            if (threadIdx == 0 || GetCurrentThreadId() == g_GameThread_14171BC88)
            {
                u64 m1, m2;
                if (g_JobFlag_14C198A9A)
                {
                    m1 = 1ULL << g_JobFlag_14C198A9A;
                    m2 = m1;
                }
                else
                {
                    m1 = ~0ULL;
                    m2 = g_JobHelpMode_141F075A8->m_nValue != 0 ? ~0ULL : 0ULL;
                }
                HelpWithJobs_14045BAC0(AsyncJob_IsComplete_140398160, pSlot, m1, m2);
            }
            else if (threadIdx != 28)
            {
                u64 m2 = g_JobHelpMode_141F075A8->m_nValue != 0 ? ~0ULL : 0ULL;
                HelpWithJobs_14045BAC0(AsyncJob_IsComplete_140398160, pSlot, ~0ULL, m2);
            }

            for (VpkCacheEntry* pEntry = pState->m_pCacheEntries;
                 pEntry < pState->m_pCacheEntries + pState->m_numCacheEntries;
                 ++pEntry)
            {
                if (threadIdx != 28)
                {
                    u64 h = g_CurrentJobHandle;
                    if (static_cast<u32>(h))
                    {
                        u64 mask = (1ULL << g_JobTable_167EE3E10[h & 0xFFF].m_slotIndex) - 1;
                        HelpWithJobs_14045BAC0(nullptr, nullptr, mask, 0);
                    }
                }

                s64 waitMask = pEntry->m_waitMask;
                s64 slotMask = pSlot->m_mask;
                if ((waitMask & slotMask) && !pEntry->m_bReady)
                {
                    AcquireSRWLockExclusive(pSlot->m_srwLock);
                    --pSlot->m_pendingCount;
                    WakeAllConditionVariable(pSlot->m_condVar);
                    ReleaseSRWLockExclusive(pSlot->m_srwLock);

                    u64 entryOff = pEntry->m_fileOffset;
                    u64 entryEnd = entryOff + pEntry->m_pChunk->m_decompLength;
                    u64 copyStart = (entryOff > startOff) ? entryOff : startOff;
                    u64 copyEnd = (entryEnd >= endOff) ? endOff : entryEnd;

                    if (!pDest)
                        pDest = pAllocFn(pDestArg);

                    bool bComp = (pEntry->m_bCompressed != 0);
                    if (bComp)
                    {
                        VpkCacheEntry* pNext = pEntry->m_pNext;
                        u8* pOutBuf = pNext->m_pBuffer;
                        size_t outSize = pEntry->m_pChunk->m_decompLength;
                        size_t inSize = pEntry->m_pChunk->m_entryLength;
                        if (!threadIdx)
                            g_Engine_141741310.m_vtable->Transition(&g_Engine_141741310, -1, 0);

                        lzham_decompress_step(pSlot->m_pDecomp, pEntry->m_pBuffer, &inSize, pOutBuf, &outSize);
                        lzham_lib_decompress_reinit_14036A6E0(pSlot->m_pDecomp, &pSlot->m_params);
                        __faststorefence();
                        _InterlockedExchange64(&pEntry->m_waitMask, 0);
                        (void)pEntry->m_waitMask;
                        __faststorefence();
                        pEntry = pNext;
                    }

                    u8* pDst = pDest + (copyStart - startOff);
                    memcpy(pDst, pEntry->m_pBuffer + (copyStart - entryOff), copyEnd - copyStart);
                    __faststorefence();
                    _InterlockedAnd64(&pEntry->m_waitMask, ~pSlot->m_mask);
                    __faststorefence();
                    if (bComp)
                    {
                        pEntry->m_bReady = 1;
                        __faststorefence();
                    }

                    SignalReadThread();
                    if (--pSlot->m_chunksLeft == 0)
                        break;
                }
            }

            if (pSlot->m_chunksLeft == 0)
                break;

            if (threadIdx == 28)
            {
                SleepOneMs();
                _ReadWriteBarrier();
            }
            _ReadWriteBarrier();
            if (threadIdx == 0)
            {
                SleepOneMs();
            }
        }

        if (pFile->m_bTextMode)
        {
            u8 prev = 0;
            u8* pOut = pDest;
            u8* pSrc = pDest;
            u64 scanLen = (pDest > pDest + readSize) ? 0 : readSize;
            if (scanLen)
            {
                do
                {
                    if (prev == '\r' && *pSrc == '\n')
                    {
                        --pOut;
                        --readSize;
                    }
                    prev = *pSrc++;
                    *pOut++ = prev;
                } while (static_cast<u64>(pSrc - pDest) < scanLen);
            }
        }

        __faststorefence();
        __faststorefence();
        _InterlockedExchange64(&pSlot->m_mask, 0);
        (void)pSlot->m_mask;

        Thread_PopDepth();
        return static_cast<s64>(readSize);
    }

    if (!pDest)
        pAllocFn(pDestArg);
done_zero:
    LeaveCriticalSection(pState->m_cs);
    File_PopThreadDepth_14039A300();
    LeaveCriticalSection(pArchive->m_cs);
    return 0;
}
