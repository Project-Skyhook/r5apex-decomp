// vphysics: animated texture proxy init and IVP hash table lookup.
#include "tier0/platform.h"
#include <string.h>

namespace PhysIvpW3L {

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
};

struct IVP_Hash_Elem {
    IVP_Hash_Elem* next;  // 0x00
    void* elem;           // 0x08
    u8 key[1];            // 0x10
};

struct IVP_Hash {
    s32 size_key;           // 0x00
    u32 pad04;
    void* not_found_value;  // 0x08
    IVP_Hash_Elem** elems;  // 0x10
};

extern "C" {
const char* __fastcall KV_GetString_140474AE0_w3l(void* kv, const char* key, const char* def);
float __fastcall KV_GetFloat_140474A20_w3l(void* kv, const char* key, float def);
s32 __fastcall KV_GetInt_1404748F0_w3l(void* kv, const char* key, s32 def);
s32 __fastcall IVP_Hash_calc_index_140589870_w3li(IVP_Hash* self, const void* key);
}

} // namespace PhysIvpW3L

using namespace PhysIvpW3L;

// @decomp va=0x1405b47f0 size=235 status=cleaned symbol=CAnimatedTextureProxy_Init_w3l
extern "C" DECOMP_NOINLINE bool CAnimatedTextureProxy_Init_w3l(CAnimatedTextureProxy* self, IMaterial* pMaterial, void* pKeyValues) {
    const char* texVarName = KV_GetString_140474AE0_w3l(pKeyValues, "animatedTextureVar", "");
    if (!texVarName) {
        return false;
    }
    self->m_nVar = static_cast<s16>(pMaterial->FindVarIndex(texVarName, 8, 0));
    if (self->m_nVar == -1) {
        return false;
    }
    const char* frameVarName = KV_GetString_140474AE0_w3l(pKeyValues, "animatedTextureFrameNumVar", "");
    if (!frameVarName) {
        return false;
    }
    self->m_nFrameVar = static_cast<s16>(pMaterial->FindVarIndex(frameVarName, 0, 0));
    if (self->m_nFrameVar == -1) {
        return false;
    }
    self->m_pMat = pMaterial;
    self->m_flRate = KV_GetFloat_140474A20_w3l(pKeyValues, "animatedTextureFrameRate", 15.0f);
    self->m_bWrap = KV_GetInt_1404748F0_w3l(pKeyValues, "animationNoWrap", 0) == 0;
    return true;
}

// @decomp va=0x140589a20 size=127 status=cleaned symbol=IVP_Hash_find_elem_w3l
extern "C" DECOMP_NOINLINE void* IVP_Hash_find_elem_w3l(IVP_Hash* self, const void* key) {
    s32 idx = IVP_Hash_calc_index_140589870_w3li(self, key);
    IVP_Hash_Elem* e = self->elems[idx];
    while (e) {
        if (memcmp(e->key, key, self->size_key) == 0) {
            break;
        }
        e = e->next;
    }
    if (e) {
        return e->elem;
    }
    return self->not_found_value;
}
