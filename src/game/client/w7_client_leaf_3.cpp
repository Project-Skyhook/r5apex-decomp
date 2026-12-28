#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entity leaf helpers (batch 3)
// ---------------------------------------------------------------------------

struct Vec3L3
{
    float x, y, z;
};

struct TimeScaleL3
{
    u8    pad_00[0x68];
    float scale; // +0x68
};

struct GlobalsCurTimeL3
{
    u8    pad_00[0x10];
    float curtime; // +0x10
};

struct TimedVecObjL3
{
    void** vtbl;
    u8     pad_08[0x144];
    Vec3L3 m_vPrev; // +0x14c
    u8     pad_158[0x8ac];
    Vec3L3 m_vCur;  // +0xa04
};

struct ColorLerpL3
{
    u8    pad_00[0x38];
    float m_flDuration; // +0x38
    float m_flElapsed;  // +0x3c
    u8    pad_40[3];
    u8    m_bStart;     // +0x43
    u8    m_bEnd;       // +0x44
};

extern "C"
{
    extern TimeScaleL3*      g_pTimeScaleL3;
    extern GlobalsCurTimeL3* g_pGlobalsL3;
}

extern "C" {

// @decomp va=0x1406de070 symbol=ClientEnt_SetVecAndNotify status=cleaned name=ClientEnt_SetVecAndNotify subsys=client_entities
void ClientEnt_SetVecAndNotify(TimedVecObjL3* pThis, const Vec3L3* pVec)
{
    pThis->m_vCur.x = pVec->x;
    pThis->m_vCur.y = pVec->y;
    pThis->m_vCur.z = pVec->z;
    pThis->m_vPrev.x = pVec->x;
    pThis->m_vPrev.y = pVec->y;
    pThis->m_vPrev.z = pVec->z;
    float t = g_pTimeScaleL3->scale + g_pGlobalsL3->curtime;
    reinterpret_cast<void (*)(void*, float)>(pThis->vtbl[0x3a0 / 8])(pThis, t);
}

} // extern "C"
