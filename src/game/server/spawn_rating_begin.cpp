// @decomp-ltcg
#include "vscript/script_instance.h"
#include "mathlib/vector.h"

namespace
{
struct CEntInfo48
{
    u8* m_pEntity;
    s32 m_SerialNumber;
    byte pad[36];
};

extern "C" CEntInfo48 g_EntList_14241F1A8[];
extern "C" bool g_bRatingSpawns_14D4ECC63;
extern "C" bool g_bHasSpawnPos_14D4ECC62;
extern "C" float g_flSpawnWeight_14172A658;
extern "C" Vector g_vecSpawnPos_165C56B30;
extern "C" u8* g_pSpawnEnt_14D4ECCC8;
extern "C" void LogError_1408DDB70(const char* fmt, ...);
extern "C" const Vector* EntGetAbsOrigin_140B38600(u8* self);

static inline u8* ResolveHandle(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    CEntInfo48& slot = g_EntList_14241F1A8[static_cast<u16>(h)];
    if (slot.m_SerialNumber == static_cast<s32>(h >> 16))
        return slot.m_pEntity;
    return nullptr;
}
}

using namespace ScriptBinding;
extern "C" SQTypeTag g_EntityType_1423A29D0;

static FORCEINLINE void BeginSpawnRating(u8* ent, float weight)
{
    u8* player = (ent && (*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x2e8))(ent)) ? ent : nullptr;
    if (g_bRatingSpawns_14D4ECC63)
    {
        LogError_1408DDB70("Already rating spawn points");
        return;
    }
    g_flSpawnWeight_14172A658 = weight;
    g_bRatingSpawns_14D4ECC63 = true;
    if (!player)
    {
        g_bHasSpawnPos_14D4ECC62 = false;
        g_pSpawnEnt_14D4ECCC8 = nullptr;
    }
    else
    {
        u8* ref = ResolveHandle(*reinterpret_cast<u32*>(player + 0x6344));
        if (ref)
        {
            g_bHasSpawnPos_14D4ECC62 = true;
            const Vector* pos = EntGetAbsOrigin_140B38600(ref);
            g_vecSpawnPos_165C56B30.x = pos->x;
            _ReadWriteBarrier();
            g_vecSpawnPos_165C56B30.y = pos->y;
            _ReadWriteBarrier();
            g_vecSpawnPos_165C56B30.z = pos->z;
        }
        else
        {
            g_bHasSpawnPos_14D4ECC62 = false;
        }
        g_pSpawnEnt_14D4ECCC8 = ResolveHandle(*reinterpret_cast<u32*>(player + 0x6d80));
    }
}

// @decomp va=0x140e19f60 size=281 symbol=SpawnRating_Begin_140E19F60 status=cleaned name=SpawnRating_Begin subsys=server_and_world
extern "C" DECOMP_NOINLINE void SpawnRating_Begin_140E19F60(u8* ent, float weight)
{
    BeginSpawnRating(ent, weight);
}

// @decomp va=0x140e63990 size=380 symbol=SQ_StartRatingSpawnPoints_140E63990 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_StartRatingSpawnPoints_140E63990(VM* vm)
{
    const Value& weightArg = vm->args[2];
    float weight = weightArg.type == 0x5000004 ? weightArg.number : static_cast<float>(weightArg.integer);
    Value arg = vm->args[1];
    u64 address;
    _addcarry_u64(0, reinterpret_cast<u64>(&g_EntityType_1423A29D0), 0, &address);
    u8* player = static_cast<u8*>(CastType(vm, &arg, reinterpret_cast<SQTypeTag*>(address)));
    BeginSpawnRating(player, weight);
    return Finish(vm, 0);
}
