#include "tier0/index_bits.h"
// @decomp-ltcg
#include "tier0/pointer_bits.h"
namespace {
struct RenderableSlot { void* object; u16 next; u16 pad; u32 flags; };
struct LeafSystem {
    byte pad[0x2c];
    unsigned firstFree, wordCount;
    byte pad34[4];
    u64 occupied[128];
    byte pad438[0x2c38 - 0x438];
    RenderableSlot slots[8192];
};
extern "C" LeafSystem g_LeafSystem_16434FF20;
extern "C" u8 g_Lock_164323518[];
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
static DECOMP_NOINLINE void ReleaseHandle_1405C8870(void*, u16 id)
{
    EnterCriticalSection(g_Lock_164323518);
    auto& list = g_LeafSystem_16434FF20;
    unsigned word = id >> 6;
    list.slots[id].next = 0xffff;
    list.occupied[word] &= ~(1ull << (id & 63));
    if (word == list.wordCount - 1)
        while (list.wordCount && !list.occupied[list.wordCount - 1])
            --list.wordCount;
    if (id < list.firstFree)
        list.firstFree = id;
    LeaveCriticalSection(g_Lock_164323518);
}
struct Ent5e1
{
    void** vtbl00;
    u8     m_pad08[0x08];
    void** vtbl10;
    void** vtbl18;
    void** vtbl20;
    void** vtbl28;
    u8     m_pad30[0x742 - 0x30];
    u16    m_wId742;
    u8     m_pad744[0xA00 - 0x744];
    s32    m_nA00;
    u8     m_bA04;
    u8     m_padA05[0x03];
    void*  m_pA08;
    u8     m_padA10[0x14];
    u8     m_bA24;
    u8     m_padA25[0x03];
    s32    m_nA28;
    u8     m_padA2C[0x04];
    void*  m_pA30;
    void*  m_pA38;
    void*  m_pA40;
    s32    m_nA48;
    u8     m_padA4C[0x04];
    u64    m_qA50;
};

extern "C" {
    extern void* g_vtbl_5e10_1413d6360;
    extern void* g_vtbl_5e11_1413d33b0;
    extern void* g_vtbl_5e12_1413e6af0;
    extern void* g_vtbl_5e13_1413dfb38;
    extern void* g_vtbl_5e14_1413dd2d0;
    extern void       BaseEnt_Ctor_1406161B0(void* self);
}
}

// @decomp va=0x1405e17e0 symbol=Ent5e1_Ctor_1405E17E0 status=cleaned name=sub_1405e17e0 subsys=client_entities
extern "C" DECOMP_NOINLINE Ent5e1* Ent5e1_Ctor_1405E17E0(Ent5e1* self)
{
    BaseEnt_Ctor_1406161B0(self);
    self->vtbl00 = &g_vtbl_5e10_1413d6360;
    self->vtbl10 = &g_vtbl_5e11_1413d33b0;
    self = reinterpret_cast<Ent5e1*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<unsigned __int64>(self))));
    self->vtbl18 = &g_vtbl_5e12_1413e6af0;
    self->vtbl20 = &g_vtbl_5e13_1413dfb38;
    self->vtbl28 = &g_vtbl_5e14_1413dd2d0;
    self->m_nA28 = -1;
    self->m_pA30 = nullptr;
    self->m_pA38 = nullptr;
    (*PointerOps::ThroughCarry(&self->m_pA40)) = nullptr;
    PointerOps::ThroughCarry(self)->m_nA48 = 0;
    const u16 id = self->m_wId742;
    if (static_cast<u16>(id + 3) & 0xFFFDu)
        ReleaseHandle_1405C8870(self, id);
    self->m_wId742 = 0xFFFDu;
    self->m_qA50 = 0x11cb22cb33cb4402ULL;
    self->m_pA08 = nullptr;
    self->m_nA00 = 0;
    self->m_bA04 = 1;
    self->m_bA24 = 0;
    self->m_nA28 = -1;
    return self;
}
