// Source Engine: Net channel message dispatch helper with scoped SRW lock guard.
#include "tier0/platform.h"

extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);

namespace
{
struct CNetChan;

struct INetMessage
{
    virtual void Slot0();
    virtual void SetNetChannel(CNetChan* chan);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual bool IsReliable();
    virtual void Slot7();
    virtual s32 GetType();
};

struct NetChanStream
{
    u8 pad[12];
    s32 maxBits;
    s32 curBit;
    u8 reserved[36];
};

struct CNetChan
{
    u8 pad[0x20];
    void* lock;
    NetChanStream reliable;
    NetChanStream unreliable;
    NetChanStream voice;
    u8 padD0[0x1ab0 - 0xd0];
    s32 addressType;
};

struct ScopedSRWLockExclusive
{
    void* lock;
    DECOMP_FORCEINLINE explicit ScopedSRWLockExclusive(void* p) : lock(p)
    {
        AcquireSRWLockExclusive(lock);
    }
    DECOMP_FORCEINLINE ~ScopedSRWLockExclusive()
    {
        ReleaseSRWLockExclusive(lock);
    }
};

extern "C" bool NetChan_WriteMessage_140350F50(INetMessage* msg, NetChanStream* stream);
} // namespace

// Dispatches an INetMessage to the voice, reliable, or unreliable stream under the channel SRW lock.
// @decomp va=0x1402632e0 symbol=NetChan_SendMessage status=cleaned name=sub_1402632e0 subsys=engine_core
extern "C" DECOMP_NOINLINE bool NetChan_SendMessage(CNetChan* chan, INetMessage* msg, bool forceReliable, bool voice)
{
    if (!chan->addressType)
        return true;

    NetChanStream* stream = &chan->unreliable;
    const bool reliable = msg->IsReliable() || forceReliable;
    if (voice)
        stream = &chan->voice;
    else if (reliable)
        stream = &chan->reliable;

    if (stream == &chan->unreliable && ((stream->maxBits - stream->curBit) & ~7) < 2048)
        return true;

    ScopedSRWLockExclusive guard(&chan->lock);
    return NetChan_WriteMessage_140350F50(msg, stream);
}
