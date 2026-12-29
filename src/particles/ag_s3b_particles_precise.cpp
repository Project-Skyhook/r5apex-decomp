// @decomp-flags /fp:precise
// Particle, weapon, math, and physics helpers requiring strict IEEE float semantics.
#include "tier0/platform.h"
#include <cmath>

struct TreeNode28
{
    u8  pad_00[0x08];
    u32 key;    // +0x08
    u8  pad_0c[0x10];
    s32 left;   // +0x1c
    s32 right;  // +0x20
    u32 pad24;
};
static_assert(sizeof(TreeNode28) == 0x28, "TreeNode28 size");

struct TreeWrap
{
    u8          pad_00[0x18];
    TreeNode28* nodes; // +0x18
};

struct PlayerCheckEnt
{
    void** vtbl;
};

extern "C" float floorf_141201848(float x);
extern "C" void  Tri_GetCoords_140f4da20(void* a, void* b, void* c, void* d, void* e, float* out3);
extern "C" float Float_CompareTol_1411b2860(float target, float val);
extern "C" void  Warning_1408ddb70(const char* fmt, ...);
extern "C" bool  Player_CheckDistances_140bfecd0(void* player, float dGround, float dWall, float dHoverTank);

// @decomp va=0x140b528e0 symbol=Weapon_CacheMuzzleAttachments_140B528E0 status=cleaned name=sub_140b528e0 subsys=particles
extern "C" DECOMP_NOINLINE void Weapon_CacheMuzzleAttachments_140B528E0(u8* self)
{
    typedef s32 (*LookupFn)(u8*, const char*);
    void** vtbl = *reinterpret_cast<void***>(self);
    s32 a1 = reinterpret_cast<LookupFn>(vtbl[0x1b0 / 8])(self, "muzzle_flash");
    if (a1 == 0)
        a1 = -1;
    *reinterpret_cast<s32*>(self + 0x1784) = a1;
    if (a1 != -1)
    {
        vtbl = *reinterpret_cast<void***>(self);
        s32 a2 = reinterpret_cast<LookupFn>(vtbl[0x1b0 / 8])(self, "muzzle_flash2");
        if (a2 == 0)
            a2 = -1;
        *reinterpret_cast<s32*>(self + 0x1788) = a2;
    }
}

// @decomp va=0x140f79be0 symbol=AngleNormalizeRad_140F79BE0 status=cleaned name=sub_140f79be0 subsys=particles
extern "C" DECOMP_NOINLINE float AngleNormalizeRad_140F79BE0(float x)
{
    const float kPi = 3.14159274f;
    if (static_cast<float>(fabs(static_cast<double>(x))) > kPi)
    {
        x += kPi;
        float turns = floorf_141201848(x * (1.0f / 6.28318548f));
        x = (x - turns * 6.28318548f) - kPi;
    }
    return x;
}

// @decomp va=0x140f4dc50 symbol=Tri_CheckSum3_140F4DC50 status=cleaned name=sub_140f4dc50 subsys=particles
extern "C" DECOMP_NOINLINE bool Tri_CheckSum3_140F4DC50(
    void* a, void* b, void* c, void* d, void* e)
{
    float vals[3];
    Tri_GetCoords_140f4da20(a, b, c, d, e, vals);
    float sum = 0.0f;
    for (s32 i = 0; i < 3; ++i)
        sum += Float_CompareTol_1411b2860(1.0f, vals[i] + 1.0e-4f);
    return sum == 3.0f;
}

// @decomp va=0x140bff360 symbol=Player_ValidateAndCheckDistances_140BFF360 status=cleaned name=sub_140bff360 subsys=particles
extern "C" DECOMP_NOINLINE bool Player_ValidateAndCheckDistances_140BFF360(
    PlayerCheckEnt* ent, float maxDistGround, float maxDistWall, float maxDistHoverTank)
{
    if (!ent || !reinterpret_cast<bool (*)(PlayerCheckEnt*)>(ent->vtbl[0x2e8 / 8])(ent))
    {
        Warning_1408ddb70("Given entity is not a player");
        return false;
    }
    if (0.0f >= maxDistGround)
    {
        Warning_1408ddb70("Given maxDistanceFromGround must be greater than zero");
        return false;
    }
    if (0.0f >= maxDistWall)
    {
        Warning_1408ddb70("Given maxDistanceFromWall must be greater than zero");
        return false;
    }
    if (0.0f >= maxDistHoverTank)
    {
        Warning_1408ddb70("Given maxDistanceFromHoverTank must be greater than zero");
        return false;
    }
    return Player_CheckDistances_140bfecd0(ent, maxDistGround, maxDistWall, maxDistHoverTank);
}

// @decomp va=0x140f79f40 symbol=Tree_FindClosestKey_140F79F40 status=cleaned name=sub_140f79f40 subsys=particles
extern "C" DECOMP_NOINLINE void Tree_FindClosestKey_140F79F40(
    TreeWrap* self, s32 nodeIdx, u64 targetKey, s32* outBestIdx, u64* ioBestKey)
{
    for (;;)
    {
        TreeNode28* node = &self->nodes[nodeIdx];
        u64 key = node->key & 0x7fffffffu;
        if (key >= targetKey && key < *ioBestKey)
        {
            *outBestIdx = nodeIdx;
            *ioBestKey = key;
        }
        if (key > targetKey && node->left > 0)
            Tree_FindClosestKey_140F79F40(self, node->left, targetKey, outBestIdx, ioBestKey);
        if (key >= *ioBestKey || node->right <= 0)
            break;
        nodeIdx = node->right;
    }
}
