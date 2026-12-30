#include <string.h>
#include "mathlib/vector.h"

namespace
{
struct CBaseEnt
{
    byte pad[0x230];
    u32 m_iEFlags;
    byte gap[0x45c - 0x234];
    Vector m_absAngles;
};
struct SQVMInner
{
    byte pad[0x4428];
    void* m_pErrorState;
    byte gap[8];
    s32 m_nErrorCount;
};
struct HSquirrelVM { byte pad[0x60]; SQVMInner* m_pInner; };
extern "C" bool sq_getentity_1410586E0(HSquirrelVM*, CBaseEnt**);
extern "C" void SQ_ReportError_141055B50(void*, HSquirrelVM*);
extern "C" void CalcAbsOrigin_140D00790(CBaseEnt*);
extern "C" void SetEntAngles_140DB85C0(CBaseEnt*, const Vector*);
}

// @decomp va=0x140e7a3d0 size=143 symbol=SQ_SyncEntAngles_140E7A3D0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_SyncEntAngles_140E7A3D0(HSquirrelVM* sqvm)
{
    CBaseEnt* ent;
    if (sq_getentity_1410586E0(sqvm, &ent))
    {
        CBaseEnt* e = ent;
        if (u8(e->m_iEFlags >> 11) & 1)
            CalcAbsOrigin_140D00790(e);
        Vector ang;
        double xy = *reinterpret_cast<const double*>(&e->m_absAngles);
        u32 z; memcpy(&z, &e->m_absAngles.z, 4);

        *reinterpret_cast<double*>(&ang) = xy;
        memcpy(&ang.z, &z, 4);
        SetEntAngles_140DB85C0(e, &ang);

        SQVMInner* inner = sqvm->m_pInner;
        if (inner->m_nErrorCount == 0)
            return 0;
        SQ_ReportError_141055B50(inner->m_pErrorState, sqvm);
    }
    return -1;
}
