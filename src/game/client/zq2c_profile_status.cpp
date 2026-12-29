#include <intrin.h>
#include "vscript/script_numeric.h"

namespace ClientProfile
{
using namespace ScriptNumeric;

struct Profile
{
    int type;
    u8 reserved[0x174];
    int count;
    u8 data[0x83];
    char active;
    u8 pad[0xf2b4-0x200];
    int capacity;
};

extern "C"
{
    extern char g_Enabled_1634F1690;
    extern int g_Pending_1634F16A8;
    extern void* g_Context_1634F16B0;
    extern char g_Ready_1634F1695;
    extern int g_Mode_141809DDC;
    extern char g_Name_1634F30D8[];
    extern char g_Title_1634F31D8[];
    extern int g_State_14180A128;
    extern char g_Initialized_1634F3FA4;
    extern int g_Phase_1634F3FA0;
    extern Profile g_Profile_1418510E8;
}

static FORCEINLINE Profile* GetProfile()
{
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(g_Profile_1418510E8.count)) && g_Profile_1418510E8.type == 1)
        return &g_Profile_1418510E8;
    return nullptr;
}

static FORCEINLINE int CheckStatus(u64 zero)
{
    if (g_Enabled_1634F1690 == (char)zero)
        return 1001;
    if (g_Pending_1634F16A8 != (int)zero)
        return 1002;
    if (g_Context_1634F16B0 == reinterpret_cast<void*>(zero) || g_Ready_1634F1695 == (char)zero ||
        (g_Mode_141809DDC == 1 && (*g_Name_1634F30D8 == (char)zero || *g_Title_1634F31D8 == (char)zero)))
        return 1004;
    if (g_State_14180A128 != 8)
        return 1005;
    if (g_Mode_141809DDC != 1 && g_Mode_141809DDC != 2)
        return 1006;
    if (g_Initialized_1634F3FA4 == (char)zero)
        return 1007;
    if (g_Phase_1634F3FA0 != 6 && g_Phase_1634F3FA0 != 7)
        return 1008;
    // The ready phases require an active profile.
    if (GetProfile()->active == (char)zero)
        return 1009;
    int delta = GetProfile()->capacity - GetProfile()->count;
    const s64 success = _mm_cvtsi128_si32(_mm_cvtsi32_si128((u32)zero));
    const s64 failure = 1010;
    return static_cast<int>(delta <= 0 ? failure : success);
}

// @decomp va=0x1407a95a0 symbol=ScriptCheckStatus_1407A95A0 status=cleaned name=ScriptCheckStatus subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptCheckStatus_1407A95A0(VM* vm)
{
    u64 zero;
    _addcarry_u64(0, 0, 0, &zero);
    int status = CheckStatus(zero);
    Value result;
    result.object = reinterpret_cast<RefCounted*>(zero);
    result.tag = 0x05000002;
    result.integer = status;
    return Push(vm, result);
}
}
