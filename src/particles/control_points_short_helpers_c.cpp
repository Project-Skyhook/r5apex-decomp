// Particle operator control-point index clamping and mask helpers
#include "tier0/platform.h"
#include <intrin.h>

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

// @decomp va=0x140ab83f0 symbol=C_INIT_CreateAlongPath_ClampControlPoints_AB83F0 status=cleaned name=C_INIT_CreateAlongPath::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_INIT_CreateAlongPath_ClampControlPoints_AB83F0(u8* op)
{
    int* points = reinterpret_cast<int*>(op + 0x7c);
    points[0] = ClampControlPoint(points[0]);
    points[1] = ClampControlPoint(points[1]);
}

// @decomp va=0x140ad9c10 symbol=C_OP_PercentageBetweenCPsVector_ClampControlPoints_AD9C10 status=cleaned name=C_OP_PercentageBetweenCPsVector::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_PercentageBetweenCPsVector_ClampControlPoints_AD9C10(u8* op)
{
    int* points = reinterpret_cast<int*>(op + 0x94);
    points[0] = ClampControlPoint(points[0]);
    points[1] = ClampControlPoint(points[1]);
}

// @decomp va=0x140ae2150 symbol=C_OP_PositionBetweenCPs_ClampControlPoints_AE2150 status=cleaned name=C_OP_PositionBetweenCPs::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_PositionBetweenCPs_ClampControlPoints_AE2150(u8* op)
{
    int* points = reinterpret_cast<int*>(op + 0x84);
    points[0] = ClampControlPoint(points[0]);
    points[1] = ClampControlPoint(points[1]);
}

// @decomp va=0x140ac8a90 symbol=Particle_ControlPointMask_AC8A90 status=cleaned name=shared_vfunc_ac8a90 subsys=particles
extern "C" DECOMP_NOINLINE u64 Particle_ControlPointMask_AC8A90(const u8* op)
{
    int point = *reinterpret_cast<const int*>(op + 0x84);
    if (point >= 0)
        return 1ull << point;
    return 0;
}

// @decomp va=0x140ade6f0 symbol=Particle_ControlPointMask_ADE6F0 status=cleaned name=C_OP_MaxVelocity::vfunc_9 subsys=particles
extern "C" DECOMP_NOINLINE u64 Particle_ControlPointMask_ADE6F0(const u8* op)
{
    int point = *reinterpret_cast<const int*>(op + 0x74);
    if (point >= 0)
        return 1ull << point;
    return 0;
}

// @decomp va=0x140acf9b0 symbol=C_OP_GraphVector_ReadMask_ACF9B0 status=cleaned name=C_OP_GraphVector::vfunc_8 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_GraphVector_ReadMask_ACF9B0(const u8* op)
{
    auto fields = reinterpret_cast<const u32*>(op + 0x17c);
    u32 mask = fields[1] == 3 || fields[1] == 4 ? 1u << fields[0] : 0;
    return mask | 0x102;
}

// @decomp va=0x140acfbe0 symbol=C_OP_GraphScalar_ReadMask_ACFBE0 status=cleaned name=C_OP_GraphScalar::vfunc_8 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_GraphScalar_ReadMask_ACFBE0(const u8* op)
{
    auto fields = reinterpret_cast<const u32*>(op + 0xfc);
    u32 mask = fields[1] == 3 || fields[1] == 4 ? 1u << fields[0] : 0;
    return mask | 0x102;
}
