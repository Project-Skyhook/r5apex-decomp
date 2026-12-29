// Weapons and combat: updates traversal pose parameters from the loaded model header.
// @decomp-ltcg
#include "tier0/platform.h"

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

namespace
{
struct ModelSystem
{
    virtual void Reserved() = 0;
    virtual void* GetModel(int) = 0;
};
using Lookup = int(*)(byte*, const char*);
}

extern "C" ModelSystem* g_ModelSystem_14D4EC360;
extern "C" void LoadModel_140B4F170(byte*);
extern "C" void OnModelChanged_140CC9790(byte*);
extern "C" bool Valid_14033D9C0(byte*);
extern "C" int PoseCount_14033DD60(byte*);
extern "C" byte* PoseData_14033DD80(byte*, int);
extern "C" int Compare_140466D30(const char*, const char*);

static FORCEINLINE byte* GetHeader(byte* self)
{
    if (!Field<byte*>(self, 0xfd8) && g_ModelSystem_14D4EC360->GetModel(Field<short>(self, 0xde)))
        LoadModel_140B4F170(self);
    byte* header = Field<byte*>(self, 0xfd8);
    return header && Field<void*>(header, 8) ? header : nullptr;
}

static DECOMP_NOINLINE int FindPose_140CC6DD0(byte*, byte* header, const char* name)
{
    if (!header || !Valid_14033D9C0(header))
        return 0;
    for (int i = 0; i < PoseCount_14033DD60(header); ++i)
    {
        byte* pose = PoseData_14033DD80(header, i);
        if (!Compare_140466D30(reinterpret_cast<const char*>(pose) + Field<int>(pose, 0), name))
            return i;
    }
    return -1;
}

// @decomp va=0x140f93500 symbol=UpdateTraversalPose_140F93500 status=cleaned name=UpdateTraversalPose subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void UpdateTraversalPose_140F93500(byte* self)
{
    OnModelChanged_140CC9790(self);
    if (GetHeader(self))
    {
        Field<int>(self, 0x1200) = Field<Lookup*>(self, 0)[0x1b0 / 8](self, "ref");
        Field<int>(self, 0x1204) = Field<Lookup*>(self, 0)[0x1b0 / 8](self, "camera");
        Field<int>(self, 0x1208) = Field<Lookup*>(self, 0)[0x1b0 / 8](self, "camera_base");
        Field<int>(self, 0x120c) = Field<Lookup*>(self, 0)[0x1b0 / 8](self, "grapple_rope");
        if (Field<int>(self, 0x120c) <= 0)
            Field<int>(self, 0x120c) = Field<Lookup*>(self, 0)[0x1b0 / 8](self, "l_hand");
        Field<int>(self, 0x1210) = FindPose_140CC6DD0(self, GetHeader(self), "traversalPitch");
        Field<int>(self, 0x1214) = FindPose_140CC6DD0(self, GetHeader(self), "traversalYaw");
    }
    else
    {
        Field<int>(self, 0x1200) = 0;
        Field<int>(self, 0x1204) = 0;
        Field<int>(self, 0x1208) = 0;
        Field<int>(self, 0x120c) = 0;
        Field<u64>(self, 0x1210) = ~0ull;
    }
}
