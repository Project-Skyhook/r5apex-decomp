#pragma once

#include "tier0/platform.h"

struct StudioMidBlock_t
{
    u8 data[0x50];
};

struct StudioConfigBlock_t
{
    u32 h00, h04, h08, h0C, h10, h14, h18, h1C, h20, h24, h28, h2C, h30, h34, h38, h3C, h40, h44;
    StudioMidBlock_t m_mid0; // +0x48..+0x97
    StudioMidBlock_t m_mid1; // +0x98..+0xE7
    StudioMidBlock_t m_mid2; // +0xE8..+0x137
    u32 t0, t1, t2, t3, t4, t5; // +0x138..+0x14F
};

struct StudioQueueBuf_t
{
    u64 m_pad00;
    u8* m_pData;   // +0x08
    u32 m_nOffset; // +0x10
};

struct StudioQueueDrawCmd_t
{
    void*               m_pFunc;  // +0x00
    void*               m_pCtx;   // +0x08
    StudioConfigBlock_t m_Config; // +0x10..+0x15F
    u32                 m_nArg9;  // +0x160
    u32                 m_pad164; // +0x164
    u64                 m_nArg5;  // +0x168
    u32                 m_nArg6;  // +0x170
    u32                 m_nArg7;  // +0x174
};
static_assert(sizeof(StudioConfigBlock_t) == 0x150, "Studio configuration size");
static_assert(sizeof(StudioQueueDrawCmd_t) == 0x178, "Studio command size");

extern "C" {
extern u8 g_StudioQueueDrawId_140458B70[1];
extern u8 g_StudioRenderObj_1641E4330[1];
extern StudioQueueBuf_t* (*g_pfnStudioQueueAlloc_14C1DF318)(void*, u32, u32);
extern void (*g_pfnStudioQueueSubmit_14C1DF328)(u32);
void* Studio_Clear_14119FFD0(void*, s32, size_t);
StudioConfigBlock_t* StudioConfigBlock_CopyAssign(StudioConfigBlock_t*, const StudioConfigBlock_t*);
}

static FORCEINLINE void Studio_EnqueueDraw(
    void* pFunc,
    void* /*pUnused*/,
    const StudioConfigBlock_t* pConfig,
    u32 nArg9,
    u64 nArg5,
    u32 nArg6,
    u32 nArg7)
{
    StudioQueueBuf_t* pBuf = g_pfnStudioQueueAlloc_14C1DF318(g_StudioQueueDrawId_140458B70, sizeof(StudioQueueDrawCmd_t), 7);
    StudioQueueDrawCmd_t* pCmd = (StudioQueueDrawCmd_t*)(pBuf->m_pData + pBuf->m_nOffset);
    Studio_Clear_14119FFD0(pCmd, 0, sizeof(StudioQueueDrawCmd_t));
    pCmd->m_pFunc = pFunc;
    pCmd->m_pCtx = g_StudioRenderObj_1641E4330;
    StudioConfigBlock_t tmp = *pConfig;
    StudioConfigBlock_CopyAssign(&pCmd->m_Config, &tmp);
    pCmd->m_nArg5 = nArg5;
    pCmd->m_nArg6 = nArg6;
    pCmd->m_nArg7 = nArg7;
    pCmd->m_nArg9 = nArg9;
    g_pfnStudioQueueSubmit_14C1DF328(sizeof(StudioQueueDrawCmd_t));
}
