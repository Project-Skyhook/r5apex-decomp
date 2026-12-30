#include "tier0/platform.h"
#include <cstring>

namespace ClientAnimatedTexture
{
struct TextureName
{
    char* data;
    s64 capacity;
    s64 growSize;
    s64 length;
};


struct IMaterial {
    void** vtbl;
    FORCEINLINE s32 FindVarIndex(const char* name, s32 flags, s32 unk) {
        return reinterpret_cast<s32(__fastcall*)(IMaterial*, const char*, s32, s32)>(vtbl[0x318 / 8])(this, name, flags, unk);
    }
};

struct CAnimatedTextureProxy {
    void** vtbl;        // 0x00
    IMaterial* m_pMat;  // 0x08
    s16 m_nVar;         // 0x10
    s16 m_nFrameVar;    // 0x12
    float m_flRate;     // 0x14
    u8 m_bWrap;         // 0x18
    u8 pad[7];
    TextureName m_OnlyAnimateOnTexture;
};

extern "C" {
void AssignTextureName_14047FA30(TextureName*, const char*, u64);
const char* __fastcall KV_GetString_140474AE0(void* kv, const char* key, const char* def);
float __fastcall KV_GetFloat_140474A20(void* kv, const char* key, float def);
s32 __fastcall KV_GetInt_1404748F0(void* kv, const char* key, s32 def);
}
}

using namespace ClientAnimatedTexture;

static FORCEINLINE bool LoadAnimation(CAnimatedTextureProxy* self, IMaterial* pMaterial, void* pKeyValues)
{
    const char* texVarName = KV_GetString_140474AE0(pKeyValues, "animatedTextureVar", "");
    if (!texVarName) {
        return false;
    }
    self->m_nVar = static_cast<s16>(pMaterial->FindVarIndex(texVarName, 8, 0));
    if (self->m_nVar == -1) {
        return false;
    }
    const char* frameVarName = KV_GetString_140474AE0(pKeyValues, "animatedTextureFrameNumVar", "");
    if (!frameVarName) {
        return false;
    }
    self->m_nFrameVar = static_cast<s16>(pMaterial->FindVarIndex(frameVarName, 0, 0));
    if (self->m_nFrameVar == -1) {
        return false;
    }
    self->m_pMat = pMaterial;
    self->m_flRate = KV_GetFloat_140474A20(pKeyValues, "animatedTextureFrameRate", 15.0f);
    self->m_bWrap = KV_GetInt_1404748F0(pKeyValues, "animationNoWrap", 0) == 0;
    return true;
}

// @decomp va=0x1405b4540 symbol=ConditionalTexture_Init_1405B4540 status=cleaned name=CConditionalTextureProxy::Init subsys=client_entities
extern "C" DECOMP_NOINLINE bool ConditionalTexture_Init_1405B4540(CAnimatedTextureProxy* self, IMaterial* pMaterial, void* pKeyValues) {
    const char* texture = KV_GetString_140474AE0(pKeyValues, "onlyAnimateOnTexture", "");
    if (!texture)
        return false;
    AssignTextureName_14047FA30(&self->m_OnlyAnimateOnTexture, texture, strlen(texture) + 1);

    return LoadAnimation(self, pMaterial, pKeyValues);
}
