// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include "vscript/script_registration.h"
#include <intrin.h>

namespace FileNotificationsScript
{
struct alignas(16) Entry : ScriptRegistration::StaticBinding
{
    FORCEINLINE Entry()
    {
        _ReadWriteBarrier();
        _mm_store_si128((__m128i*)&m_ParamVec.m_Memory.m_pMemory, _mm_setzero_si128());
        m_ParamVec.m_Memory.m_nGrowSize = 0;
        m_ParamVec.m_Size = 0;
        m_pszFunction = nullptr;
        _mm_store_si128((__m128i*)&m_pszDescription, _mm_setzero_si128());
        m_pszArgTypes = nullptr;
        m_b28 = 1;
        m_bIsStatic = 0;
        m_nReturnType = 33;
        m_pParamTypes = nullptr;
        m_nParamCount = 0;
    }
};

extern "C" void* g_ServerVM_14D4EA680;
}

extern "C" void Callback_1407AEC60();

// @decomp va=0x140e48370 symbol=RegisterFileNotifications_140E48370 status=cleaned name=RegisterFileNotifications subsys=server_and_world
extern "C" DECOMP_NOINLINE void RegisterFileNotifications_140E48370()
{
    using namespace FileNotificationsScript;
    void* vm = (void*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)g_ServerVM_14D4EA680));
    {
        static Entry entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Tells the file system that a file at the exact path provided must exist in the currently loading VPK.";
        entry.m_pszScriptName = "VPKNotifyFile";
        entry.m_pszFunction = "VPKNotifyFile";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_ParamVec.ReserveParameters(1);
        entry.m_ParamVec.AddParameter(34);
        entry.m_pAdapter = (void*)&Callback_1407AEC60;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
