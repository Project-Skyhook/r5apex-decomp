#include "tier0/pointer_bits.h"
#include "tier0/platform.h"
namespace EntityTree
{
struct Entity
{
    struct Methods
    {
        void* reserved[0x98 / 8];
        void (*Detach)(Entity*, void*);
    }* methods;
    byte pad08[0x314 - 8];
    u32 firstChild;
    u32 nextSibling;
};
static_assert(offsetof(Entity, nextSibling) == 0x318, "Entity sibling handle");

struct CEntInfo
{
    Entity* m_pEntity;      // +0x00
    u32 m_SerialNumber; // +0x08
    u32 pad0C;
    CEntInfo* m_pPrev;  // +0x10
    CEntInfo* m_pNext;  // +0x18
    u8 pad20[0x10];
};

static_assert(sizeof(CEntInfo) == 0x30, "CEntInfo stride");

extern "C" CEntInfo g_EntInfoList_14241F1A8[];
extern "C" void UTIL_Remove_140E37010(u8* ent);
static FORCEINLINE Entity* ResolveHandle(u32 handle)
{
    if (handle != 0xffffffffu)
    {
        const u32 value = handle;
        if (g_EntInfoList_14241F1A8[static_cast<u16>(value)].m_SerialNumber == (value >> 16))
            return g_EntInfoList_14241F1A8[static_cast<u16>(value)].m_pEntity;
    }
    return nullptr;
}

}
// @decomp va=0x140cfbc00 symbol=DeleteEntityTree_140CFBC00 status=cleaned name=DeleteEntityTree subsys=server_and_world
extern "C" DECOMP_NOINLINE void DeleteEntityTree_140CFBC00(EntityTree::Entity* ent, void* ctx)
{
    using namespace EntityTree;
    const u32 head = ent->firstChild;
    if (head != 0xffffffffu)
    {
        Entity* child = ResolveHandle(head);
        while (PointerOps::ThroughCarry(child))
        {
            Entity* next = ResolveHandle(child->nextSibling);
            DeleteEntityTree_140CFBC00(child, ctx);
            child = next;
        }
    }
    ent->methods->Detach(ent, nullptr);
    UTIL_Remove_140E37010(reinterpret_cast<u8*>(ent) + 0x40);
}
