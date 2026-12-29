// @decomp-flags /fp:precise
// Particle sequence event query helper.
#include "tier0/platform.h"

namespace AgW4mSeqEvt
{
struct ModelInfo
{
    virtual void Unknown() = 0;
    virtual void* GetModel(s32) = 0;
};

struct AnimEvent
{
    s32 id;
    u8 reserved[12];
    f32 cycle;
    s32 reserved2;
    s32 flags;
    u8 reserved3[12];
};

extern "C" ModelInfo* g_models_14D4EC360;
extern "C" void LoadModel_140B4F170(u8*);
extern "C" s32 GetEvent_140B41750(u8*, s32, AnimEvent*, f32, f32, s32);

static FORCEINLINE u8* Header(u8* entity)
{
    if (!*reinterpret_cast<u64*>(entity + 0xfd8))
    {
        s32 model = *reinterpret_cast<short*>(entity + 0xde);
        if (g_models_14D4EC360->GetModel(model))
            LoadModel_140B4F170(entity);
    }
    u8* header = *reinterpret_cast<u8**>(entity + 0xfd8);
    return header && *reinterpret_cast<void**>(header + 8) ? header : nullptr;
}
} // namespace AgW4mSeqEvt

using namespace AgW4mSeqEvt;

// @decomp va=0x140b4c790 symbol=HasSequenceEvent_140B4C790 status=cleaned name=sub_140b4c790 subsys=particles
extern "C" DECOMP_NOINLINE bool HasSequenceEvent_140B4C790(u8* entity, s32 sequence, s32 event)
{
    u8* header = Header(entity);
    if (header)
    {
        AnimEvent current;
        s32 cursor = 0;
        s32 id;
        do
        {
            cursor = GetEvent_140B41750(header, sequence, &current, 0.0f, 1.0f, cursor);
            if (!cursor)
                return false;
            id = current.flags & 0x400 ? *reinterpret_cast<u16*>(reinterpret_cast<u8*>(&current) + 2) : current.id;
        } while (id != event);
        return true;
    }
    return false;
}
