#include "tier0/platform.h"
namespace RecordedAnimation {
struct CAnimHandle
{
    u8 pad00[0x58];
    u64 m_tag;
    u32 m_id;
};

struct CAnimWrapper
{
    u8 pad00[0x08];
    CAnimHandle* m_pHandle;
};

struct CRecordedAnim
{
    u8 pad00[0x328];
    u32 m_id;
};

extern "C" CRecordedAnim* g_recordedAnims_14D4EBF50[];
extern "C" bool SQ_GetUserdata_141061510(void* vm, s32 idx, u32 typeMask, CAnimWrapper** outPtr);
}

// @decomp va=0x140cbe920 symbol=GetRecordedAnimationFromCurrentStack_140CBE920 status=cleaned name=ServerScript_GetRecordedAnimationFromCurrentStack subsys=server_and_world
extern "C" DECOMP_NOINLINE RecordedAnimation::CRecordedAnim* GetRecordedAnimationFromCurrentStack_140CBE920(void* vm)
{
    using namespace RecordedAnimation;
    alignas(16) CAnimWrapper* wrapper = nullptr;
    if (!SQ_GetUserdata_141061510(vm, 2, 0x0a000080u, &wrapper))
        return nullptr;
    CAnimHandle* handle = wrapper->m_pHandle;
    if (handle->m_tag != 0xfff7fff700000002ull)
        return nullptr;
    const u32 id = handle->m_id;
    CRecordedAnim** cursor = g_recordedAnims_14D4EBF50;
    for (s32 i = 0; i < 0x80; ++i, ++cursor)
    {
        CRecordedAnim* anim = *cursor;
        if (anim && anim->m_id == id)
        {
            if (i < 0)
                return nullptr;
            return g_recordedAnims_14D4EBF50[i];
        }
    }
    return nullptr;
}
