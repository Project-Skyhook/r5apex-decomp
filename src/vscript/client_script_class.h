#pragma once

#include "server_script_binding.h"
#include <stddef.h>

namespace ClientScript
{
using ServerScriptBinding::ScriptClassDesc;
using ServerScriptBinding::ScriptFuncBinding;
using ScriptFuncVec = ServerScriptBinding::CUtlVector<ScriptFuncBinding>;

static_assert(offsetof(ScriptClassDesc, m_pBaseClass) == 0x18, "Script class inheritance");
static_assert(offsetof(ScriptClassDesc, m_Functions) == 0x20, "Script class methods");
static_assert(offsetof(ScriptClassDesc, m_ManualFunctions) == 0x40, "Manual script bindings");
static_assert(sizeof(ScriptClassDesc) == 0x78, "Script class descriptor size");

extern "C"
{
    extern ScriptClassDesc g_BaseEntityClassDesc_141F30CF0;
    extern ScriptClassDesc g_ClientAnimatingClassDesc_141F2E810;
    extern ScriptClassDesc g_ClientCombatCharacterClassDesc_1422B4510;
    extern ScriptClassDesc g_HudElemScriptClassDesc_142337A70;
}
}
