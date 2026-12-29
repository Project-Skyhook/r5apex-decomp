// Side A particles: CScriptDamageInfo script type registration

#include "tier0/platform.h"

namespace ScriptDamageInfoType_W14
{
struct SqTypeDesc
{
    const char* name;    // +0x00
    const char* doc;     // +0x08
    const char* clsName; // +0x10
    u64 field18;         // +0x18
    u8 pad20[0x48];
    u64 field68;         // +0x68
};

extern "C" u8 g_SqTypeInited_14A30B7E8;
extern "C" SqTypeDesc g_ScriptDamageInfoDesc_142348D70;

extern "C" void RegisterSqType_1410987F0(u64 hash, SqTypeDesc* desc);

} // namespace ScriptDamageInfoType_W14

using namespace ScriptDamageInfoType_W14;

// @decomp va=0x140bb2b50 symbol=RegisterScriptDamageInfoType_140BB2B50 status=cleaned name=sub_140bb2b50 subsys=particles
extern "C" DECOMP_NOINLINE void RegisterScriptDamageInfoType_140BB2B50()
{
    if (g_SqTypeInited_14A30B7E8)
        return;

    g_SqTypeInited_14A30B7E8 = 1;
    const char* cls = "CScriptDamageInfo";
    g_ScriptDamageInfoDesc_142348D70.doc = "Damage info";
    g_ScriptDamageInfoDesc_142348D70.name = cls;
    g_ScriptDamageInfoDesc_142348D70.clsName = cls;
    g_ScriptDamageInfoDesc_142348D70.field18 = 0;
    g_ScriptDamageInfoDesc_142348D70.field68 = 0;

    u64 h = 0;
    for (const char* p = cls; *p != '\0'; ++p)
    {
        h = (h + static_cast<s64>(*p)) * 0x401;
        h ^= h >> 6;
    }
    RegisterSqType_1410987F0(h, &g_ScriptDamageInfoDesc_142348D70);
}
