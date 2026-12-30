#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ClientStateVtblMed
{
    u8 pad00[0x28];
    s32 (__fastcall* GetPlayerSlot)(void* self); // +0x28
    u8 pad30[0x50];
    bool (__fastcall* IsConnected)(void* self);  // +0x80
};

struct ClientViewState
{
    ClientStateVtblMed* vtbl;
    u8 pad08[0x18d18];
    u32 savedVec[3];   // +0x18d20
    u32 pad18d2c;
    u32 curVec[3];     // +0x18d30
    u32 seq;           // +0x18d3c
    s32 tag;           // +0x18d40
    s32 minSeq;        // +0x18d44
    u8 pad18d48[0x1bce0];
};

extern "C" ClientViewState g_ClientStateSlots_14180A080[];
extern "C" s32 g_LocalViewSeqs_14B3A3750[];
}

// @decomp va=0x140203e60 symbol=CEngineClient_vfunc_55 status=cleaned name=CEngineClient::vfunc_55 subsys=engine_core
extern "C" DECOMP_NOINLINE bool __fastcall CEngineClient_vfunc_55(
    void* /*self*/, u32* outVec, u32* outSeq, s32 tag)
{
    s32 slot = g_ClientStateSlots_14180A080[0].vtbl->GetPlayerSlot(&g_ClientStateSlots_14180A080[0]);
    if (tag != g_ClientStateSlots_14180A080[slot].tag)
        return false;

    s32 curSeqInput = g_LocalViewSeqs_14B3A3750[tag];
    unsigned curSeqBits;
    _addcarry_u32(0, static_cast<unsigned>(curSeqInput), 0, &curSeqBits);
    s32 curSeq = static_cast<s32>(curSeqBits);
    if (curSeq < g_ClientStateSlots_14180A080[slot].minSeq)
        return false;

    outVec[0] = g_ClientStateSlots_14180A080[slot].curVec[0];
    outVec[1] = g_ClientStateSlots_14180A080[slot].curVec[1];
    outVec[2] = g_ClientStateSlots_14180A080[slot].curVec[2];
    g_ClientStateSlots_14180A080[slot].savedVec[0] = g_ClientStateSlots_14180A080[slot].curVec[0];
    g_ClientStateSlots_14180A080[slot].savedVec[1] = g_ClientStateSlots_14180A080[slot].curVec[1];
    g_ClientStateSlots_14180A080[slot].savedVec[2] = g_ClientStateSlots_14180A080[slot].curVec[2];
    *outSeq = g_ClientStateSlots_14180A080[slot].seq;
    return true;
}
