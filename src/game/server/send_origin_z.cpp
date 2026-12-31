// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include "mathlib/vector.h"

namespace
{
struct Entity
{
    byte pad[0x22c];
    unsigned flags;
    byte gap[0x308 - 0x230];
    byte mode;
    byte unused[0x554 - 0x309];
    Vector origin;
};
struct Snapshot
{
    int id;
    bool overrideOrigin;
    byte reserved[0xc4 - 5];
    Vector origin;
};
struct Manager
{
    virtual void Reserved() = 0;
    virtual Snapshot* GetSnapshot() = 0;
};
extern "C" bool g_Enabled_14D4EBF4C;
extern "C" Manager* g_Provider_14238DC98;
extern "C" void Update_140D03560(Entity*, Snapshot*);

static FORCEINLINE bool Override(Entity* const& entity, const Vector*& origin)
{
    if (g_Enabled_14D4EBF4C && entity->mode == 3 && (byte(entity->flags >> 2) & 1))
    {
        // Recorded entities require a valid snapshot during the send pass.
        Snapshot* state;
        if (!g_Provider_14238DC98)
            state = nullptr;
        else
            state = g_Provider_14238DC98->GetSnapshot();
        Update_140D03560(entity, state);
        origin = &state->origin;
        return state->overrideOrigin;
    }
    return false;
}

static FORCEINLINE const Vector& GetOrigin(Entity* entity)
{
    const Vector* origin;
    const bool useOverride = Override(entity, origin);
    const auto* base = &entity->origin;
    return *(useOverride ? origin : base);
}
}

// @decomp va=0x140ce07f0 size=142 symbol=SendOriginZ_140CE07F0 status=cleaned name=sub_140ce07f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SendOriginZ_140CE07F0(void*, Entity* __restrict entity, const void*, float* result)
{
    const Vector& origin = GetOrigin(entity);
    result[0] = origin.z;
}
