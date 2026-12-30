#include <intrin.h>
#include "game/server/entity_handle_lookup.h"

namespace
{
static FORCEINLINE u8* ResolveHandle(u32 h)
{
    if (h != ~0u)
    {
        const auto& info = ServerHandles::g_EntInfoList_14241F1A8[u16(h)];
        if (info.serial == h >> 16)
            return info.entity;
    }
    return nullptr;
}
}

extern "C" u8* g_pModelInfo_14D4EC360;
extern "C" const char g_EmptyStr_141324120[];
extern "C" void LockStudioHdr_140B4F170(u8*);
extern "C" bool LoadParameters_140BD5E70(void*, void*, void*, s32);
extern "C" void* InitPhysicsBody_140B5D9A0(void*, const void*);

// @decomp va=0x140d7bb90 size=314 symbol=CBoneFollower_VFunc173_140D7BB90 status=cleaned name=CBoneFollower::vfunc_173 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CBoneFollower_VFunc173_140D7BB90(u8* self)
{
    // Bone followers require an animating owner with a valid studio header.
    u8* owner;
    void* ent = ResolveHandle(*reinterpret_cast<u32*>(self + 0x3a0));
    if (ent)
        owner = static_cast<u8*>((*reinterpret_cast<void* (**)(void*)>(*reinterpret_cast<u8**>(ent) + 0x188))(ent));
    else
        owner = nullptr;
    if (!*reinterpret_cast<void**>(owner + 0xfd8))
    {
        s32 modelIdx = *reinterpret_cast<s16*>(owner + 0xde);
        if ((*reinterpret_cast<void* (**)(void*, s32)>(*reinterpret_cast<u8**>(g_pModelInfo_14D4EC360) + 8))(
            g_pModelInfo_14D4EC360, modelIdx))
            LockStudioHdr_140B4F170(owner);
    }
    u8* hdr = *reinterpret_cast<u8**>(owner + 0xfd8);
    if (!hdr || !*reinterpret_cast<void**>(hdr + 8))
        hdr = nullptr;
    u8* studio = *reinterpret_cast<u8**>(hdr + 8);
    s64 idx = *reinterpret_cast<s32*>(self + 0xb14);
    s32 bone = *reinterpret_cast<s32*>(studio + *reinterpret_cast<s32*>(studio + 0xa4) + idx * 0xb8 + 0xa0);
    u8 buf[0x660];
    s32 modelIdx = *reinterpret_cast<s16*>(owner + 0xde);
    void* mdl = (*reinterpret_cast<void* (**)(void*, s32)>(*reinterpret_cast<u8**>(g_pModelInfo_14D4EC360) + 0x28))(
        g_pModelInfo_14D4EC360, modelIdx);
    if (mdl)
        LoadParameters_140BD5E70(buf, owner, mdl, bone);
    *reinterpret_cast<void**>(buf + 0x640) = self;
    const char* name = *reinterpret_cast<const char**>(owner + 0x68);
    const char* text = name;
    if (!text)
        text = g_EmptyStr_141324120;
    _ReadWriteBarrier();
    *reinterpret_cast<const char**>(buf + 0x638) = text;
    (*reinterpret_cast<void (**)(u8*)>(*reinterpret_cast<u8**>(self) + 0x570))(self);
    InitPhysicsBody_140B5D9A0(self, buf);
    return true;
}
