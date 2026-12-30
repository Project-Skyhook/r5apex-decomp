// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

#include "game/shared/dx_geom_move.h"

using PhysicsSpace::Geometry;

static DECOMP_NOINLINE void MarkSpaceMoved_140A816D0(Geometry* space)
{
    PhysicsSpace::MarkMoved(space);
}

// @decomp va=0x140aa43a0 size=87 status=cleaned symbol=Phys_SweepSpaceAdd
extern "C" DECOMP_NOINLINE void Phys_SweepSpaceAdd(u8* space, u8* item) {
    *reinterpret_cast<u8**>(item + 0x30) = space;
    _WriteBarrier();
    u8** head = reinterpret_cast<u8**>(space + 0x2e98);
    u8** nextSlot = reinterpret_cast<u8**>(item + 0x20);
    *nextSlot = *head;
    *reinterpret_cast<u8***>(item + 0x28) = head;
    if (*head) {
        *reinterpret_cast<u8***>(*head + 0x28) = nextSlot;
    }
    *head = item;
    ++*reinterpret_cast<s32*>(space + 0x2e90);
    *reinterpret_cast<u64*>(space + 0x2ea8) = 0;
    *reinterpret_cast<u32*>(item + 0x38) |= 0x43u;
    MarkSpaceMoved_140A816D0(reinterpret_cast<Geometry*>(space));
    *reinterpret_cast<s32*>(item + 0x14) = -1;
}

namespace
{
struct SpaceElement
{
    void** vtbl;
    uint8_t pad_0008[0x18];
    SpaceElement* next;  // 0x20
    SpaceElement** prev; // 0x28
    void* owner;     // 0x30
};

struct SweepSpace
{
    void** vtbl;
    uint8_t pad_0008[0x28];
    void* m_pMgr;           // 0x30
    uint8_t pad_0038[0x88];
    void* m_pBuf;           // 0xc0
    uint8_t pad_00c8[0x2dc8];
    int32_t m_count;        // 0x2e90
    uint8_t pad_2e94[0x4];
    SpaceElement* m_head;       // 0x2e98
    int32_t m_bDelete;      // 0x2ea0
    uint8_t pad_2ea4[0x4];
    void* m_pCached;        // 0x2ea8
};
extern "C" void* g_VtblA_1414BDEB8;
extern "C" void* g_VtblB_1414BE238;
extern "C" void* g_VtblA_14159C2D0;
extern "C" void* g_VtblB_14159C5D0;
extern "C" void MemFree_14117FCF0(void*, size_t);

static FORCEINLINE void DestroySweepSpace(SweepSpace* self, void** spaceTable, void** baseTable)
{
    self->vtbl = spaceTable;
    SpaceElement* cur = self->m_head;
    if (self->m_bDelete)
    {
        while (cur)
        {
            SpaceElement* next = cur->next;
            reinterpret_cast<void (*)(void*, int32_t)>(cur->vtbl[0])(cur, 1);
            cur = next;
        }
    }
    else
    {
        while (cur)
        {
            SpaceElement* next = cur->next;
            if (cur->next)
                cur->next->prev = cur->prev;
            *cur->prev = cur->next;
            --self->m_count;
            cur->next = nullptr;
            cur->prev = nullptr;
            cur->owner = nullptr;
            self->m_pCached = nullptr;
            MarkSpaceMoved_140A816D0(reinterpret_cast<Geometry*>(self));
            cur = next;
        }
    }
    self->vtbl = baseTable;
    if (self->m_pMgr)
        reinterpret_cast<void (*)(void*, void*)>((*reinterpret_cast<void***>(self->m_pMgr))[0x28 / 8])(self->m_pMgr, self);
    if (self->m_pBuf)
        MemFree_14117FCF0(self->m_pBuf, 0xa0);
}
}

// @decomp va=0x140a817a0 size=232 symbol=Client_SweepSpaceDtor_140A817A0 status=cleaned name=sub_140a817a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Client_SweepSpaceDtor_140A817A0(SweepSpace* self)
{
    DestroySweepSpace(self, &g_VtblA_1414BDEB8, &g_VtblB_1414BE238);
}

// @decomp va=0x140f5c120 size=232 symbol=Server_SweepSpaceDtor_140F5C120 status=cleaned name=Server_SweepSpaceDtor subsys=particles
extern "C" DECOMP_NOINLINE void Server_SweepSpaceDtor_140F5C120(SweepSpace* self)
{
    DestroySweepSpace(self, &g_VtblA_14159C2D0, &g_VtblB_14159C5D0);
}
