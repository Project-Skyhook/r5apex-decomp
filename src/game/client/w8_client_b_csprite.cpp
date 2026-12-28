#include "tier0/platform.h"
#pragma float_control(precise, on)

// ---------------------------------------------------------------------------
// Source Engine client C_Sprite and C_SpriteOriented virtual methods
// ---------------------------------------------------------------------------

struct CS_Vec3
{
    float x, y, z;
};

struct CS_GlobalVars
{
    u8 pad_00[0x10];
    int m_nTickCount; // +0x10
};

struct CS_Model
{
    int m_nType;     // +0x00
    int m_nWidth;    // +0x04
    int m_nHeight;   // +0x08
};

struct CS_IModelInfo
{
    u8 pad_00[0x68];
};

struct CS_CEntInfo
{
    void* m_pEntity;    // +0x00
    int m_SerialNumber; // +0x08
    int m_pad0c;
    u8 pad_10[0x10];
};

struct CS_Sprite
{
    u8 pad_00[0xa18];
    int m_nFrame;        // +0xa18
    int m_pad_a1c;       // +0xa1c
    float m_flScale;     // +0xa20
    float m_flPad_a24;   // +0xa24
    float m_flWorldSize; // +0xa28
    float m_flGlowSize;  // +0xa2c
    u8 m_bWorldSpace;    // +0xa30
    u8 pad_a31[0x0b];
    float m_flOldScale1; // +0xa3c
    float m_flOldScale2; // +0xa40
    float m_flMinSize;   // +0xa44
    float m_flMaxSize;   // +0xa48
    int m_nOldFrame;     // +0xa4c
};

struct CS_SpriteOriented
{
    u8 pad_00[0xa10];
    int m_nBrightness;      // +0xa10
    int m_pad_a14;          // +0xa14
    float m_flScale;        // +0xa18 (also handle in vfunc_46)
    int m_nAttachment;      // +0xa1c
    u8 pad_a20[0x14];
    float m_flStartScale;   // +0xa34
    float m_flLastScale;    // +0xa38
    int m_nScaleChangeTick; // +0xa3c
    int m_nStartBright;     // +0xa40 (also u8 m_bWorldSpace in vfunc_80)
    int m_nLastBright;      // +0xa44
    int m_nBrightChangeTick;// +0xa48
};

struct CS_SpriteOriented46
{
    u8 pad_00[0xa18];
    u32 m_hAttachedTo;   // +0xa18
    int m_nAttachment;   // +0xa1c
};

extern void* g_pCSModelInfo;
extern CS_GlobalVars* g_pCSGlobalVars;
extern CS_CEntInfo g_CSEntList[];

extern "C" void CS_BasePostDataUpdate(u8* self, int updateType);
extern "C" void CS_BaseOnDataChanged(u8* self, int flags);

static __forceinline void* CS_GetRenderableModel(void* self)
{
    typedef void* (__fastcall* Fn58)(void*);
    return (*(Fn58*)(*(u8**)self + 0x58))(self);
}

static __forceinline const CS_Vec3* CS_GetRenderOrigin(void* self)
{
    typedef const CS_Vec3* (__fastcall* Fn40)(void*);
    return (*(Fn40*)(*(u8**)self + 0x40))(self);
}



// @decomp va=0x14089b470 symbol=C_Sprite_vfunc7 status=cleaned name=C_Sprite::vfunc_7 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_Sprite_vfunc7(u8* self, int updateType)
{
    CS_BasePostDataUpdate(self, updateType);
    if (updateType == 1)
    {
        float scale = *(float*)(self + 0xa20);
        int frame = *(int*)(self + 0xa18);
        *(float*)(self + 0xa40) = scale;
        *(float*)(self + 0xa3c) = scale;
        *(int*)(self + 0xa4c) = frame;
        *(int*)(self + 0xa48) = frame;
    }

    u8* pEnt = self - 0x18;
    typedef void (__fastcall* Fn328)(void*);
    (*(Fn328*)(*(u8**)pEnt + 0x328))(pEnt);

    float curScale = *(float*)(self + 0xa20);
    float flVal;
    if (curScale == *(float*)(self + 0xa40) && *(int*)(self + 0xa18) == *(int*)(self + 0xa4c))
        flVal = -1.0f;
    else
        flVal = -1293.0f;

    typedef void (__fastcall* Fn3A0)(void*, float);
    (*(Fn3A0*)(*(u8**)pEnt + 0x3a0))(pEnt, flVal);
}

// @decomp va=0x14089b510 symbol=C_SpriteOriented_vfunc2 status=cleaned name=C_SpriteOriented::vfunc_2 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_SpriteOriented_vfunc2(CS_SpriteOriented* self)
{
    bool bUnchanged = true;
    CS_GlobalVars* pGlobals = g_pCSGlobalVars;
    float curScale = self->m_flScale;
    float lastScale = self->m_flLastScale;
    if (curScale != lastScale)
    {
        self->m_flStartScale = lastScale;
        self->m_flLastScale = curScale;
        self->m_nScaleChangeTick = pGlobals->m_nTickCount;
        bUnchanged = false;
    }

    int curBright = self->m_nBrightness;
    int lastBright = self->m_nLastBright;
    if (curBright != lastBright)
    {
        self->m_nStartBright = lastBright;
        self->m_nLastBright = curBright;
        self->m_nBrightChangeTick = pGlobals->m_nTickCount;
        bUnchanged = false;
    }

    u8* pEnt = (u8*)self - 0x20;
    CS_BaseOnDataChanged(pEnt, 0x10);
    if (bUnchanged)
    {
        typedef void (__fastcall* Fn3A0)(void*, float);
        (*(Fn3A0*)(*(u8**)pEnt + 0x3a0))(pEnt, -1.0f);
    }
}

