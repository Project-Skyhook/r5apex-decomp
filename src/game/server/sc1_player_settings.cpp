#include "vscript/script_instance.h"

// Server Squirrel bindings for reading player setting float and int values.
namespace PlayerSettingsQuery
{
using namespace ScriptBinding;

struct PlayerObj
{
    u8 pad00[0x5f08];
    void* m_pSettings;
    void** m_ppHandle;
};

extern "C" bool SQ_GetNetEntity_1410586E0(VM*, PlayerObj**);
extern "C" float GetPlayerSettingFloat_1408EB730(void*, void*, const char*);
extern "C" int GetPlayerSettingInt_1408EB6A0(void*, void*, const char*);
} // namespace PlayerSettingsQuery

using namespace PlayerSettingsQuery;

// @decomp va=0x140e75310 symbol=SQ_GetPlayerSettingFloat_140E75310 status=cleaned name=sub_140e75310 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetPlayerSettingFloat_140E75310(VM* vm)
{
    PlayerObj* ent;
    if (!SQ_GetNetEntity_1410586E0(vm, &ent))
        return -1;
    const char* name = static_cast<volatile VM*>(vm)->args[1].stringObject + 0x40;
    Value out;
    std::memset(&out.object, 0, sizeof(out.object));
    out.tag = 0x5000004;
    out.number = GetPlayerSettingFloat_1408EB730(ent->m_pSettings, *ent->m_ppHandle, name);
    return Push(vm, out);
}

// @decomp va=0x140e753e0 symbol=SQ_GetPlayerSettingInt_140E753E0 status=cleaned name=sub_140e753e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetPlayerSettingInt_140E753E0(VM* vm)
{
    PlayerObj* ent;
    if (!SQ_GetNetEntity_1410586E0(vm, &ent))
        return -1;
    const char* name = static_cast<volatile VM*>(vm)->args[1].stringObject + 0x40;
    Value out;
    std::memset(&out.object, 0, sizeof(out.object));
    out.tag = 0x5000002;
    out.integer = GetPlayerSettingInt_1408EB6A0(ent->m_pSettings, *ent->m_ppHandle, name);
    return Push(vm, out);
}
