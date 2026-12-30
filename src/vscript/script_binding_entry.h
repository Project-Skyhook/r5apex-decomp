#pragma once
#include "vscript/script_registration.h"

namespace ScriptRegistration
{
struct DefaultBinding : StaticBinding
{
    DefaultBinding()
    {
        m_b28 = 1;
        m_nReturnType = 0x21;
    }
};

extern "C" void InitArguments_1401E9980(ParamVec*, int, int);

struct RuntimeBinding : DefaultBinding
{
    RuntimeBinding()
    {
        InitArguments_1401E9980(&m_ParamVec, 0, 0);
        m_ParamVec.m_Size = 0;
        m_pszFunction = nullptr;
        m_pszDescription = nullptr;
        m_pszReturnType = nullptr;
        m_pszArgTypes = nullptr;
        m_b28 = 1;
        m_bIsStatic = 0;
        m_nReturnType = 0x21;
        m_pParamTypes = nullptr;
        m_nParamCount = 0;
    }
};
}
