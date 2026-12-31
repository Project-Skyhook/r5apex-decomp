// @decomp-ltcg
#include "game/server/entity_handle_lookup.h"
#include "tier0/pointer_bits.h"

namespace
{
using namespace ServerHandles;

struct Save
{
    struct Methods
    {
        void* pad[6];
        void (*BeginBlock)(Save*);
        void* gap;
        void (*EndBlock)(Save*);
        void* reserved[5];
        void (*WriteData)(Save*, const bool*, s32);
    }* methods;
};
static_assert(offsetof(Save::Methods, WriteData) == 0x70, "Save data slot");

extern "C" u32 g_hActiveSkyCamera_141F071EC;
extern "C" s32 Entity_SaveFields_140CF9890(u8*, u8*);

static FORCEINLINE u8* ActiveCamera()
{
    const u32 h = g_hActiveSkyCamera_141F071EC;
    if (h == ~0u)
        return nullptr;
    const Entry& slot = g_EntInfoList_14241F1A8[u16(h)];
    _ReadBarrier();
    const u32 serial = g_hActiveSkyCamera_141F071EC >> 16;
    _ReadBarrier();
    if (slot.serial == serial)
        return slot.entity;
    return nullptr;
}

}

// @decomp va=0x140e06690 size=148 symbol=CSkyCamera_Save_140E06690 status=cleaned name=CSkyCamera::Save subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CSkyCamera_Save_140E06690(u8* self, u8* save)
{
    s32 res = Entity_SaveFields_140CF9890(self, save);
    u8* active = ActiveCamera();
    _ReadBarrier();
    bool isActive = (self == active);
    auto* writer = reinterpret_cast<Save*>(save);
    writer->methods->BeginBlock(writer);
    writer = PointerOps::ThroughSimd(writer);
    writer->methods->WriteData(writer, &isActive, 1);
    writer->methods->EndBlock(writer);
    return res;
}
