// @decomp-ltcg
// Client entity destructor (LTCG).
#include "tier0/platform.h"

namespace AgNm1ClientLtcg
{
struct MemAllocVtbl
{
    void* m_pad[5];
    void (*Free)(void* self, void* ptr); // +0x28
};

struct MemAlloc
{
    MemAllocVtbl* vtbl;
};
} // namespace AgNm1ClientLtcg

extern "C" void* g_p72CVtbl00_141428820;
extern "C" void* g_p72CVtbl10_14142AC30;
extern "C" AgNm1ClientLtcg::MemAlloc* g_pMemAlloc_14D40B538;
extern "C" AgNm1ClientLtcg::MemAlloc* MemAlloc_Get_140462930();
extern "C" void Unlink72C_14072F3B0(void* a, void* self);
extern "C" void Base72C_14072E010(void* self);
extern "C" void List72C_Clear_1406B3190(void* list);
extern "C" void Anim72C_Dtor_140715BB0(void* self);

// @decomp va=0x14072ca20 symbol=Obj72C_Dtor_14072CA20 status=cleaned name=sub_14072ca20 subsys=client_entities
extern "C" DECOMP_NOINLINE void Obj72C_Dtor_14072CA20(u8* self)
{
    *reinterpret_cast<void**>(self) = &g_p72CVtbl00_141428820;
    *reinterpret_cast<void**>(self + 0x10) = &g_p72CVtbl10_14142AC30;
    void* obj = *reinterpret_cast<void**>(self + 0xA8);
    if (obj)
        Unlink72C_14072F3B0(obj, self);
    Base72C_14072E010(self);
    u8* list = self + 0xF8;
    List72C_Clear_1406B3190(list);
    if (*reinterpret_cast<s64*>(list + 0x10) >= 0)
    {
        if (*reinterpret_cast<void**>(list))
        {
            AgNm1ClientLtcg::MemAlloc* alloc = g_pMemAlloc_14D40B538;
            if (!alloc)
            {
                alloc = MemAlloc_Get_140462930();
                g_pMemAlloc_14D40B538 = alloc;
            }
            alloc->vtbl->Free(alloc, *reinterpret_cast<void**>(list));
            *reinterpret_cast<void**>(list) = nullptr;
        }
        *reinterpret_cast<u64*>(list + 0x08) = 0;
    }
    Anim72C_Dtor_140715BB0(self);
}
