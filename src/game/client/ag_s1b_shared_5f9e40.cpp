// Sets a networked symbol index field with client prediction validation.
#include "tier0/platform.h"

namespace Shared5F9E40Impl
{
struct CGlobalVars
{
    u8 m_pad00[0x34];
    s32 m_nMaxClients; // +0x34
};

struct C_BaseEntity
{
    u8 m_pad00[0x520];
    u8 m_bFlag520;     // +0x520
    u8 m_pad521[0x2DB];
    u8 m_bPredictable; // +0x7FC
    u8 m_pad7FD[0x64F];
    u16 m_nSymbol;     // +0xE4C
};

extern "C" CGlobalVars* g_pGlobals_14D4D9700;
extern "C" u8 g_bInPrediction_1423312E8;
extern "C" void ScriptError_1408DDB70(const char* msg);
extern "C" void Entity_OnSymbolChanged_14061A4D0(C_BaseEntity* self);
extern "C" u16 HashStringAligned_14046CD60(const char* str);
extern "C" u16 HashStringUnaligned_14046CD70(const char* str);
} // namespace Shared5F9E40Impl

using namespace Shared5F9E40Impl;

// @decomp va=0x1405f9e40 symbol=Entity_SetSymbolField_1405F9E40 status=cleaned name=sub_1405f9e40 subsys=client_entities
extern "C" DECOMP_NOINLINE void Entity_SetSymbolField_1405F9E40(C_BaseEntity* self, const char* str)
{
    if (g_pGlobals_14D4D9700->m_nMaxClients > 0)
    {
        if (self->m_bPredictable)
        {
            if (!g_bInPrediction_1423312E8)
            {
                ScriptError_1408DDB70("This field may be set on the client only in prediction.");
                return;
            }
        }
        else if (!self->m_bFlag520)
        {
            ScriptError_1408DDB70(
                "This is a non-predicted server entity. This field may be set on the client only on predicted entities, in prediction.");
            return;
        }
    }

    u16 (*hashFn)(const char*) = ((reinterpret_cast<uintptr_t>(str) & 3u) != 0)
        ? &HashStringUnaligned_14046CD70
        : &HashStringAligned_14046CD60;
    u16 sym = hashFn(str);
    if (self->m_nSymbol != sym)
    {
        self->m_nSymbol = sym;
        Entity_OnSymbolChanged_14061A4D0(self);
    }
}
