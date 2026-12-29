// FindEntityInSphere: walks global entity list and returns the first entity whose OBB intersects the sphere.
#include "tier0/platform.h"

namespace FindEntInSphere
{
struct Vector
{
    float x, y, z;
};

struct BaseEntity
{
    void** vtbl;
    u32 m_RefEHandle;      // +0x08
    byte pad0C[0x4c];
    s16 m_iEdict;          // +0x58
    byte pad5A[0x2ce];
    byte m_Collision[0x10];// +0x328
    byte m_vecMins[0x0c];  // +0x338
    byte m_vecMaxs[0x0c];  // +0x344
    byte pad350[0x5aec];
    u8 m_bFlag5E3C;        // +0x5e3c
};

struct CEntInfo
{
    BaseEntity* m_pEntity; // +0x00
    u32 m_SerialNumber;    // +0x08
    u32 pad0C;
    CEntInfo* m_pPrev;     // +0x10
    CEntInfo* m_pNext;     // +0x18
    byte pad20[0x10];
};

extern "C" CEntInfo g_EntInfoList_14241F1A8[];
extern "C" CEntInfo* g_pFirstEntInfo_14271F1A8;
extern "C" void WorldToLocal_140B380F0(void* col, const Vector* center, Vector* out);
extern "C" bool IsBoxIntersectingSphere_140318C50(void* mins, void* maxs, const Vector* localCenter, float radius);

using IsPlayerFn = bool (*)(BaseEntity*);
} // namespace FindEntInSphere

// @decomp va=0x140d37400 symbol=FindEntityInSphere_140D37400 status=cleaned name=sub_140d37400 subsys=server_and_world
extern "C" DECOMP_NOINLINE FindEntInSphere::BaseEntity* FindEntityInSphere_140D37400(
    void* unused, FindEntInSphere::BaseEntity* startEnt, const FindEntInSphere::Vector* center, float radius)
{
    using namespace FindEntInSphere;
    CEntInfo* info;
    if (startEnt)
    {
        u32 handle = startEnt->m_RefEHandle;
        u32 idx = (handle == 0xffffffffu) ? 0xffffu : (handle & 0xffffu);
        info = g_EntInfoList_14241F1A8[idx].m_pNext;
    }
    else
    {
        info = g_pFirstEntInfo_14271F1A8;
    }

    while (info)
    {
        BaseEntity* ent = info->m_pEntity;
        if (ent && ent->m_iEdict != -1)
        {
            if (!reinterpret_cast<IsPlayerFn>(ent->vtbl[0x2e8 / 8])(ent) || !ent->m_bFlag5E3C)
            {
                Vector localCenter;
                WorldToLocal_140B380F0(ent->m_Collision, center, &localCenter);
                if (IsBoxIntersectingSphere_140318C50(ent->m_vecMins, ent->m_vecMaxs, &localCenter, radius))
                    return ent;
            }
        }
        info = info->m_pNext;
    }
    return nullptr;
}
