#pragma once

#include "mathlib/vector.h"

struct SurfTexEntry264;

struct SurfDrawCharParam
{
    s32 m_nX00;                   // +0x00
    s32 m_nY04;                   // +0x04
    Vector4D* m_pVerts08;         // +0x08
    s32 m_nTexture10;             // +0x10
    s32 m_nPad14;
    s32 m_nAdvA18;                // +0x18
    s32 m_nAdvB1C;                // +0x1C
    s32 m_nAdvance20;
    u8 m_Pad24[4];
    s32 m_nFlags28;
    u8 m_Pad2C[2];
    u8 m_bDraw2E;                 // +0x2E
    u8 m_bHasQuad2F;              // +0x2F
};

static_assert(sizeof(SurfDrawCharParam) == 0x30, "Character layout");

struct CMatSurfObj2
{
    u8 m_Pad00[0x3C];
    Color32 m_TextColor;          // +0x3C
    s32 m_nTextX40;               // +0x40
    s32 m_nTextY44;               // +0x44
    u8 m_Pad48[0x08];
    void* m_pDefaultMat50;        // +0x50
    u8 m_Pad58[0x68];
    void* m_pHwndC0;              // +0xC0
    u8 m_PadC8[0x5C];
    s32 m_nCurTexId124;           // +0x124
    u8 m_BatchBuf128[0x10000];    // +0x128
    s32 m_nBatchCount10128;       // +0x10128
    s32 m_nOrtho0_1012C;          // +0x1012C
    s32 m_nOrtho1_10130;          // +0x10130
    s32 m_nOrtho2_10134;          // +0x10134
    s32 m_nOrtho3_10138;          // +0x10138
    u32 m_nPad1013C;
    u8 m_nFlags10140;             // +0x10140
    u8 m_Pad10141[0x5F];
    s32 m_nWinX101A0;             // +0x101A0
    s32 m_nWinY101A4;             // +0x101A4
    s32 m_nInsetX101A8;           // +0x101A8
    s32 m_nInsetY101AC;           // +0x101AC
    SurfTexEntry264* m_pTexList101B0; // +0x101B0
    u8 m_Pad101B8[0x10];
    s32 m_nTexCount101C8;         // +0x101C8
    u8 m_Pad101CC[0xB4];
    u8 m_bOverride10280;          // +0x10280
    u8 m_Pad10281[3];
    s32 m_nOverrideW10284;        // +0x10284
    s32 m_nOverrideH10288;        // +0x10288
    u8 m_Pad1028C[0x0C];
    u8 m_FontMap10298[8];         // +0x10298
    void* m_pFontArr102A0;        // +0x102A0
};
static_assert(__builtin_offsetof(CMatSurfObj2, m_pFontArr102A0) == 0x102A0, "m_pFontArr102A0");

extern "C" void CMatSystemSurface_vfunc135(CMatSurfObj2* surface, SurfDrawCharParam* params);
