// @decomp-flags /d2SSAOptimizer-
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/memalloc.h"

extern "C" s32 g_ivpMinHashCounter_1427D7D50;

struct IVP_U_Min_Hash_Link
{
    IVP_U_Min_Hash_Link* next; // 0x00
    float value;                  // 0x08
    s32 id;                       // 0x0c
    void* elem;                   // 0x10
};

struct IVP_U_Min_Hash
{
    u32 size;                         // 0x00
    IVP_U_Min_Hash_Link** tree;  // 0x08
    IVP_U_Min_Hash_Link** min_per_array_pos; // 0x10
    IVP_U_Min_Hash_Link** elems;   // 0x18
    s32 counter;                      // 0x20

    DECOMP_NOINLINE void add(void* elem, float value);
};

// @decomp va=0x140589f60 size=263 status=cleaned symbol=?add@IVP_U_Min_Hash@@QEAAXPEAXM@Z name=IVP_U_Min_Hash::add subsys=physics
void IVP_U_Min_Hash::add(void* elem, float value)
{
    u32 h = static_cast<u32>(reinterpret_cast<uintptr_t>(elem));
    s32 i = ((h * 1001u) + ((h * 101u) >> 8)) & (size - 1);

    IVP_U_Min_Hash_Link* link = static_cast<IVP_U_Min_Hash_Link*>(
        MemAlloc_Get()->AllocImpl(sizeof(IVP_U_Min_Hash_Link)));
    s32 id = g_ivpMinHashCounter_1427D7D50;
    link->id = id;
    link->elem = elem;
    g_ivpMinHashCounter_1427D7D50 = id + 1;
    link->next = elems[i];
    elems[i] = link;
    link->value = value;
    counter++;

    IVP_U_Min_Hash_Link* cur_min = min_per_array_pos[i];
    if (!cur_min || value < cur_min->value)
    {
        const float weight = link->value;
        s32 idx = size + i;
        tree[idx] = link;
        u32 mask = size >> 1;
        while (mask)
        {
            idx >>= 1;
            IVP_U_Min_Hash_Link* other = tree[idx];
            if (other && weight >= other->value)
                break;
            tree[idx] = link;
            mask >>= 1;
        }
    }
}
