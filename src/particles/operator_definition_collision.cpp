// Particle operator definition initializers (distance, impact point, sequential path)
#include "tier0/platform.h"
#include <intrin.h>

namespace {
struct ParticleSystem { u8 pad[0x1a0]; void*** query; };
using FindCollisionGroup = int (*)(void*, const char*);
}

extern "C" ParticleSystem* g_ParticleSystem_14D4E6D68;

static FORCEINLINE int CollisionGroup(const char* name)
{
    auto query = g_ParticleSystem_14D4E6D68->query;
    return reinterpret_cast<FindCollisionGroup>((*query)[20])(query, name);
}

static FORCEINLINE int ClampControlPoint(int point)
{
    if (point <= 63)
    {
        if (point < 0)
        {
            _ReadWriteBarrier();
            return 0;
        }
        return point;
    }
    return 63;
}

// @decomp va=0x140ad8f40 symbol=C_OP_DistanceBetweenCPs_Init_AD8F40 status=cleaned name=C_OP_DistanceBetweenCPs::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_DistanceBetweenCPs_Init_AD8F40(u8* op)
{
    *reinterpret_cast<int*>(op + 0x11c) = CollisionGroup(reinterpret_cast<const char*>(op + 0x8d));
    int& cp1 = *reinterpret_cast<int*>(op + 0x84);
    cp1 = ClampControlPoint(cp1);
    int& cp2 = *reinterpret_cast<int*>(op + 0x88);
    cp2 = ClampControlPoint(cp2);
}

// @decomp va=0x140ae0a10 symbol=C_OP_SetControlPointToImpactPoint_Init_AE0A10 status=cleaned name=C_OP_SetControlPointToImpactPoint::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_SetControlPointToImpactPoint_Init_AE0A10(u8* op)
{
    *reinterpret_cast<int*>(op + 0x110) = CollisionGroup(reinterpret_cast<const char*>(op + 0x90));
    int& cp1 = *reinterpret_cast<int*>(op + 0x74);
    cp1 = ClampControlPoint(cp1);
    int& cp2 = *reinterpret_cast<int*>(op + 0x70);
    cp2 = ClampControlPoint(cp2);
}

// @decomp va=0x140ada170 symbol=C_OP_DistanceToCP_Init_ADA170 status=cleaned name=C_OP_DistanceToCP::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_DistanceToCP_Init_ADA170(u8* op)
{
    *reinterpret_cast<int*>(op + 0x118) = CollisionGroup(reinterpret_cast<const char*>(op + 0x89));
    int& cp1 = *reinterpret_cast<int*>(op + 0x84);
    cp1 = ClampControlPoint(cp1);
}

// @decomp va=0x140aba8f0 symbol=CreateSequentialPath_Init_ABA8F0 status=cleaned name=C_INIT_CreateSequentialPath::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CreateSequentialPath_Init_ABA8F0(u8* op)
{
    int* points = reinterpret_cast<int*>(op + 0x78);
    int start = points[0] = ClampControlPoint(points[0]);
    const int point = static_cast<volatile int*>(points)[1];
    int end = 0;
    if (point <= 63)
    {
        if (point >= 0)
            end = point;
    }
    else
        end = 63;
    points[1] = end;
    if (op[0x96] && start > end)
    {
        points[0] = end;
        points[1] = start;
        op[0x98] = 1;
    }
    else
        op[0x98] = 0;
}
