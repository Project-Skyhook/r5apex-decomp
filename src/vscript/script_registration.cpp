#include <intrin.h>
#include "vscript/script_registration.h"

namespace ScriptRegistration
{
// @decomp va=0x1402b34d0 symbol=??0ScriptFuncBinding@ScriptRegistration@@QEAA@XZ status=cleaned name=ScriptFuncBinding::ScriptFuncBinding subsys=engine_core
ScriptFuncBinding::ScriptFuncBinding()
{
    m_ParamVec.m_Memory.m_pMemory = nullptr;
    m_ParamVec.m_Memory.m_nAllocationCount = 0;
    m_ParamVec.m_Memory.m_nGrowSize = 0;
    m_ParamVec.m_Size = 0;
    m_pszFunction = nullptr;
    m_pszDescription = nullptr;
    m_pszReturnType = nullptr;
    m_pszArgTypes = nullptr;
    m_pParamTypes = nullptr;
    _ReadWriteBarrier();
    m_nParamCount = 0;
    m_b28 = 1;
    m_bIsStatic = 0;
    m_nReturnType = 0x21;
}
}
