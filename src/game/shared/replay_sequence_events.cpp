// Replay sequence events up to the requested cycle on the client and server.
#ifdef _DEBUG
#include <cassert>
#endif

#include "tier0/platform.h"
#include "tier0/pointer_bits.h"
#include <intrin.h>
#include <string.h>
#include <stddef.h>

namespace ReplaySeqEvents
{
struct EventDesc
{
    float m_flCycle;     // 0x00
    int m_nEvent;        // 0x04
    int m_nType;         // 0x08
    char m_szOptions[0x104]; // 0x0c
};
static_assert(sizeof(EventDesc) == 0x110, "EventDesc size");

struct SeqDesc
{
    u8 pad00[0x0c];
    u32 m_nFlags;        // 0x0c
    u8 pad10[0x08];
    int m_nNumEvents;    // 0x18
    int m_nEventIndex;   // 0x1c
};

struct StudioHdrCore
{
    u8 pad00[0xc0];
    int m_nNumLocalSeq;  // 0xc0
    int m_nLocalSeqIndex;// 0xc4
};

struct VirtualModel
{
    u8 pad00[0x08];
    struct SeqEntry
    {
        void* m_pPad00;
        SeqDesc* m_pSeq; // 0x08
        void* m_pPad10;
    }* m_pSeqs;
};

struct StudioHdr
{
    u8 pad00[0x08];
    StudioHdrCore* m_pStudioHdr; // 0x08
    VirtualModel* m_pVModel;     // 0x10
};

// Each list has 0x80 bytes of pointers before its count. The sequence
// data must fit 16 entries per category and 63 characters per first token.
struct EventArray
{
    EventDesc* m_pItems[16]; // 0x00
    s64 m_nCount;            // 0x80

    FORCEINLINE void Add(EventDesc* ev)
    {
        s64 idx = m_nCount;
#ifdef _DEBUG
        assert(idx >= 0 && idx < 16);
#endif
        m_nCount = idx + 1;
        m_pItems[idx] = ev;
        _ReadWriteBarrier();
    }
};

static_assert(offsetof(EventArray, m_nCount) == 0x80, "Event list count");

struct ClientEnt
{
    u8 pad00[0xa2e];
    bool m_bEnabled;     // 0xa2e
    u8 pada2f[0x4fd];
    int m_nSequence;     // 0xf2c
};

struct ServerEnt
{
    u8 pad00[0xdc0];
    bool m_bEnabled;     // 0xdc0
    u8 paddc1[0x21f];
    int m_nSequence;     // 0xfe0
};

extern "C" StudioHdr* GetModelPtr_1405A7500(ClientEnt*);
extern "C" void LoadEvents_1407BF310(SeqDesc*);
extern "C" void DispatchEvent_1407CC560(ClientEnt*, const char*, float);
extern "C" void DispatchEventFrac_1407CB210(ClientEnt*, const char*, float);

extern "C" StudioHdr* GetModelPtr_140B38A40(ServerEnt*);
extern "C" void LoadEvents_140B401B0(SeqDesc*);
extern "C" void DispatchEvent_140B50C30(ServerEnt*, const char*, float);
extern "C" void DispatchEventFrac_140B4FB00(ServerEnt*, const char*, float);

static FORCEINLINE void CopyFirstToken(char* dst, const char* src)
{
    if (src && *src != '\0')
    {
#ifdef _DEBUG
        assert(strcspn(src, " ") < 64);
#endif
        for (;;)
        {
            char c = *src;
            if (c == ' ' || c == '\0')
                break;
            *dst++ = c;
            ++src;
        }
        *dst = '\0';
    }
    else
    {
        *dst = '\0';
    }
}

template<bool IsServer>
static FORCEINLINE int GetEventId(const EventDesc* ev)
{
    if (ev->m_nType & 0x400)
    {
        u16 part;
        memcpy(&part, reinterpret_cast<const u8*>(&ev->m_nEvent) + (IsServer ? 2 : 0), sizeof(part));
        return part;
    }
    return ev->m_nEvent;
}

template<bool IsServer, bool UseFrac, class Ent>
static FORCEINLINE void ReplayEvents(Ent* ent, float cycle)
{
    StudioHdr* hdr = IsServer
        ? GetModelPtr_140B38A40(reinterpret_cast<ServerEnt*>(ent))
        : GetModelPtr_1405A7500(reinterpret_cast<ClientEnt*>(ent));
    if (!hdr || !ent->m_bEnabled)
        return;

    int seqIdx = ent->m_nSequence;
    SeqDesc* seq;
    VirtualModel* vmodel = hdr->m_pVModel;
    if (!vmodel)
    {
        StudioHdrCore* core;
        int idx;
        if (UseFrac)
        {
            core = PointerOps::ThroughSimd(hdr)->m_pStudioHdr;
            idx = (static_cast<u32>(seqIdx) < static_cast<u32>(PointerOps::ThroughCarry(core)->m_nNumLocalSeq)) ? seqIdx : 0;
        }
        else
        {
            core = hdr->m_pStudioHdr;
            idx = (static_cast<u32>(seqIdx) < static_cast<u32>(core->m_nNumLocalSeq)) ? seqIdx : 0;
        }
        seq = reinterpret_cast<SeqDesc*>(reinterpret_cast<u8*>(core) + static_cast<s64>(idx) * 0xd0 + core->m_nLocalSeqIndex);
    }
    else
    {
        seq = vmodel->m_pSeqs[seqIdx].m_pSeq;
    }

    const u32 loadedFlag = IsServer ? 0x2000u : 0x10000u;
    if (!(seq->m_nFlags & loadedFlag))
    {
        if (IsServer)
            LoadEvents_140B401B0(seq);
        else
            LoadEvents_1407BF310(seq);
    }

    EventDesc* events = reinterpret_cast<EventDesc*>(reinterpret_cast<u8*>(seq) + seq->m_nEventIndex);
    EventArray starts;
    EventArray ends;
    EventArray futureEnds;
    starts.m_nCount = 0;
    ends.m_nCount = 0;
    futureEnds.m_nCount = 0;

    const int startId = UseFrac ? (IsServer ? 0x85 : 0x87) : (IsServer ? 0x8b : 0x89);
    const int endId = UseFrac ? (IsServer ? 0x86 : 0x88) : (IsServer ? 0x8c : 0x8a);

    for (int i = 0; i < seq->m_nNumEvents; ++i)
    {
        if (cycle >= events[i].m_flCycle)
        {
            if (GetEventId<IsServer>(&events[i]) == startId)
                starts.Add(&events[i]);
            else if (GetEventId<IsServer>(&events[i]) == endId)
                ends.Add(&events[i]);
        }
        else if (GetEventId<IsServer>(&events[i]) == endId)
        {
            futureEnds.Add(&events[i]);
        }
    }

    for (int i = 0; i < starts.m_nCount; ++i)
    {
        for (int j = 0; j < ends.m_nCount; ++j)
        {
            EventDesc* startEv = starts.m_pItems[i];
            EventDesc* endEv = ends.m_pItems[j];
            if (startEv->m_flCycle < endEv->m_flCycle)
            {
                char startTok[64];
                char endTok[64];
                CopyFirstToken(startTok, startEv->m_szOptions);
                CopyFirstToken(endTok, endEv->m_szOptions);
                if (strcmp(startTok, endTok) == 0)
                {
                    s64 rem = starts.m_nCount - i - 1;
                    if (rem > 0)
                        memmove(&starts.m_pItems[i], &starts.m_pItems[i] + 1, static_cast<size_t>(rem) * sizeof(EventDesc*));
                    --starts.m_nCount;
                }
            }
        }
    }

    for (int i = 0; i < starts.m_nCount; ++i)
    {
        EventDesc* startEv = UseFrac ? starts.m_pItems[i] : PointerOps::ThroughSimd(starts.m_pItems[i]);
        EventDesc* matchedEnd = nullptr;
        s64 nFut = futureEnds.m_nCount;
        for (int j = 0; j < nFut; ++j)
        {
            char tokA[64];
            char tokB[64];
            CopyFirstToken(tokA, startEv->m_szOptions);
            CopyFirstToken(tokB, futureEnds.m_pItems[j]->m_szOptions);
            if (strcmp(tokA, tokB) == 0)
                matchedEnd = futureEnds.m_pItems[j];
        }
        if (UseFrac)
        {
            float frac = 0.0f;
            if (matchedEnd)
                frac = (cycle - startEv->m_flCycle) / (matchedEnd->m_flCycle - startEv->m_flCycle);
            if (IsServer)
                DispatchEventFrac_140B4FB00(reinterpret_cast<ServerEnt*>(ent), startEv->m_szOptions, frac);
            else
                DispatchEventFrac_1407CB210(reinterpret_cast<ClientEnt*>(ent), startEv->m_szOptions, frac);
        }
        else
        {
            if (IsServer)
                DispatchEvent_140B50C30(reinterpret_cast<ServerEnt*>(ent), startEv->m_szOptions, startEv->m_flCycle);
            else
                DispatchEvent_1407CC560(reinterpret_cast<ClientEnt*>(ent), startEv->m_szOptions, startEv->m_flCycle);
        }
    }
    _ReadWriteBarrier();
}
} // namespace ReplaySeqEvents

// @decomp va=0x1407c9650 symbol=ReplaySequenceEvents_1407C9650 status=cleaned name=C_BaseAnimating::ReplaySequenceEvents subsys=client_entities
extern "C" DECOMP_NOINLINE void ReplaySequenceEvents_1407C9650(ReplaySeqEvents::ClientEnt* ent, float cycle)
{
    ReplaySeqEvents::ReplayEvents<false, false>(ent, cycle);
}


// @decomp va=0x140b4e2a0 symbol=ReplaySequenceEvents_140B4E2A0 status=cleaned name=CBaseAnimating::ReplaySequenceEvents subsys=server_and_world
extern "C" DECOMP_NOINLINE void ReplaySequenceEvents_140B4E2A0(ReplaySeqEvents::ServerEnt* ent, float cycle)
{
    ReplaySeqEvents::ReplayEvents<true, false>(ent, cycle);
}

// @decomp va=0x1407c91d0 symbol=ReplaySequenceEventsFrac_1407C91D0 status=cleaned name=C_BaseAnimating::ReplaySequenceEventsFrac subsys=client_entities
extern "C" DECOMP_NOINLINE void ReplaySequenceEventsFrac_1407C91D0(ReplaySeqEvents::ClientEnt* ent, float cycle)
{
    ReplaySeqEvents::ReplayEvents<false, true>(ent, cycle);
}

// @decomp va=0x140b4de20 symbol=ReplaySequenceEventsFrac_140B4DE20 status=cleaned name=CBaseAnimating::ReplaySequenceEventsFrac subsys=server_and_world
extern "C" DECOMP_NOINLINE void ReplaySequenceEventsFrac_140B4DE20(ReplaySeqEvents::ServerEnt* ent, float cycle)
{
    ReplaySeqEvents::ReplayEvents<true, true>(ent, cycle);
}
