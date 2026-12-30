// @decomp-ltcg
#include "tier1/stricmp.h"
#include "entity_list_iteration.h"

using namespace ServerEntityIteration;

namespace
{
struct Command
{
    int source;
    int count;
    u8 reserved[0x418 - 8];
    const char* arg1;
    FORCEINLINE const char* Query() const
    {
        const char* value = "";
        if (count > 1)
            value = arg1;
        return value;
    }
};
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}
extern "C" void RemoveEntity_140E37010(void*);
}

// @decomp va=0x140cfe630 size=270 symbol=RemoveMatchingEntities_140CFE630 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void RemoveMatchingEntities_140CFE630(const Command& args)
{
    if (args.count < 2)
        return;
    u8* entity = nullptr;
    for (;;)
    {
        CEntInfo48* info;
        if (!entity)
            info = g_pFirstEnt_14271F1A8;
        else
        {
            auto* current = SlotFor(entity);
            if (!current)
                break;
            info = current->m_pNext;
        }
        if (!info)
            break;
        entity = info->m_pEntity;
        if (!entity)
            break;
        const char* name = *reinterpret_cast<const char**>(entity + 0x238);
        const char* type;
        if (name && !Compare_140466D30(args.Query(), name))
            goto remove;
        type = *reinterpret_cast<const char**>(entity + 0x78);
        if (type && !Compare_140466D30(args.Query(), type))
            goto remove;
        const char* value;
        _ReadBarrier();
        value = type ? type : "";
        if (Compare_140466D30(args.Query(), value))
            continue;
    remove:
        RemoveEntity_140E37010(entity + 0x40);
    }
}
