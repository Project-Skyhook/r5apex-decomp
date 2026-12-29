// Source Engine: process pipe reader stream transfer.
#include "tier0/platform.h"

extern "C" {
    void* g_pMemAlloc;              // 0x14d40b538
    void* MemAlloc_Init_p_s4i();    // 0x140462930
}

struct IMemAllocVtbl_p_s4i
{
    u8 pad00[0x28];
    void (*Free)(void*, void*); // +0x28
};
struct IMemAllocObj_p_s4i { IMemAllocVtbl_p_s4i* vtbl; };

struct PipeInnerVtbl_s4i
{
    u8 pad00[0x10];
    bool (*IsEOF)(void*); // +0x10
};
struct PipeInner_s4i { PipeInnerVtbl_s4i* vtbl; };

struct PipeVtbl_s4i
{
    s64 (*GetAvailable)(void*);             // +0x00
    u8 pad08[0x08];
    void (*ReadChunk)(void*, void*, s64);   // +0x10
};

struct CProcessPipeReadObj_s4i
{
    PipeVtbl_s4i* vtbl;     // +0x00
    PipeInner_s4i* inner;   // +0x08
};

struct PipeChunkBuf_s4i
{
    void* mem;      // +0x00
    s64 alloc;      // +0x08
    s64 grow;       // +0x10
    s64 extra;      // +0x18
};

extern "C" {
    void PipeOut_Ensure_s4i(PipeChunkBuf_s4i* dst, s64 need);                   // 0x1401c8320
    void PipeOut_Append_s4i(PipeChunkBuf_s4i* dst, PipeChunkBuf_s4i* src);      // 0x14047fb90
    void Pipe_WaitData_s4i(CProcessPipeReadObj_s4i* self);                      // 0x14059ebe0
}

// @decomp va=0x14059e8e0 symbol=CProcessPipeRead_Read status=cleaned name=CProcessPipeRead::Read subsys=physics
extern "C" DECOMP_NOINLINE void CProcessPipeRead_Read(CProcessPipeReadObj_s4i* self, PipeChunkBuf_s4i* dst, s64 count)
{
    dst->extra = 0;
    s64 alloc = dst->alloc;
    if (alloc < 0)
    {
        PipeOut_Ensure_s4i(dst, -alloc);
        if (dst->alloc < 0)
            dst->extra = dst->alloc;
    }

    while (count > 0)
    {
        s64 avail = self->vtbl->GetAvailable(self);
        if (avail == 0)
        {
            if (self->inner->vtbl->IsEOF(self->inner))
                break;
            Pipe_WaitData_s4i(self);
        }
        else
        {
            s64 n = (count < avail) ? count : avail;
            PipeChunkBuf_s4i tmp;
            tmp.mem = nullptr;
            tmp.alloc = 0;
            tmp.grow = 0;
            tmp.extra = 0;
            self->vtbl->ReadChunk(self, &tmp, n);
            PipeOut_Append_s4i(dst, &tmp);
            count -= n;
            tmp.extra = 0;
            if (tmp.grow >= 0 && tmp.mem)
            {
                IMemAllocObj_p_s4i* ma = (IMemAllocObj_p_s4i*)g_pMemAlloc;
                if (!ma)
                {
                    ma = (IMemAllocObj_p_s4i*)MemAlloc_Init_p_s4i();
                    g_pMemAlloc = ma;
                }
                ma->vtbl->Free(ma, tmp.mem);
            }
        }
    }
}
