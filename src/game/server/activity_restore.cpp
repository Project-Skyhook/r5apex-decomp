// @decomp-flags /d2SSAOptimizer-
#include "entity_dictionary.h"

using namespace EntityDictionary;

namespace
{
struct Activity { int id; u16 index; };
extern "C" Tree* g_Tree_1657895E0;
extern "C" Activity* g_Activities_1657892E8;

struct Restore
{
    struct Methods
    {
        void* pad[14];
        u32 (*ReadInt)(Restore*);
        void* pad78[5];
        void (*ReadString)(Restore*, char*, int, int);
    }* methods;
};
}

// @decomp va=0x140b3d230 size=397 symbol=RestoreActivity status=cleaned subsys=server_and_world
extern "C" void RestoreActivity(void*, int** field, Restore* restore)
{
    int* out = *field;
    u32 value = restore->methods->ReadInt(restore);
    if ((value & 0xffff0000) != 0x80800000)
    {
        *out = value;
        return;
    }

    char text[1024];
    restore->methods->ReadString(restore, text, sizeof(text), u16(value));
    u16 i = Find(g_Tree_1657895E0, text);
    Tree* tree = g_Tree_1657895E0;
    int index = -1;
    if (i < u16(tree->m_nNumAllocated) && i <= tree->m_LastAlloc && NodeAt_1401B5460(tree, i)->m_Left != i)
        index = reinterpret_cast<const Entry*>(g_Tree_1657895E0->m_pElements[i].m_pad)->value;
    Activity* activity = index < 0 ? nullptr : &g_Activities_1657892E8[index];
    int id = activity ? activity->id : -1;
    *out = id < 0 ? 0 : id;
}
