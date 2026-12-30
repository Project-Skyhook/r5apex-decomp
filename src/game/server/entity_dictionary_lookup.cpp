#include "entity_dictionary.h"

using namespace EntityDictionary;

// @decomp va=0x140c95e10 size=256 symbol=EntityDictionary_FindValue_140C95E10 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE int EntityDictionary_FindValue_140C95E10(Dictionary* self, void* key)
{
    u16 i = key ? Find(self->tree, key) : invalid;
    Tree* tree = self->tree;
    if (i >= u16(tree->m_nNumAllocated) || i > tree->m_LastAlloc || NodeAt_1401B5460(tree, i)->m_Left == i)
        return -1;
    return reinterpret_cast<const Entry*>(self->tree->m_pElements[i].m_pad)->value;
}
