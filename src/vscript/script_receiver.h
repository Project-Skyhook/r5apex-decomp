#pragma once
#include "vscript/script_instance.h"

namespace ScriptBinding
{
template<class Method>
static FORCEINLINE int CallReceiver(VM* v, Method method)
{
    void* pEnt;
    if (!SQ_GetReceiver_1410586E0(v, &pEnt))
        return -1;
    method(pEnt);
    return Finish(v, 0);
}

template<class Method>
static FORCEINLINE int CallReceiverFloat(VM* v, Method method)
{
    void* pEnt;
    if (!SQ_GetReceiver_1410586E0(v, &pEnt))
        return -1;
    Value* pBase = v->args;
    f32 flVal = (pBase[1].type == 0x5000004u) ? pBase[1].number : (f32)pBase[1].integer;
    method(pEnt, flVal);
    return Finish(v, 0);
}

template<class Method>
static FORCEINLINE int QueryReceiverBool(VM* v, Method method)
{
    void* pEnt;
    if (!SQ_GetReceiver_1410586E0(v, &pEnt))
        return -1;
    SQ_PushBool_141061CD0(v, method(pEnt));
    return Finish(v, 1);
}

template<class Method, class Push>
static FORCEINLINE int PushReceiverResult(VM* v, Method method, Push push)
{
    void* pEnt;
    if (!SQ_GetReceiver_1410586E0(v, &pEnt))
        return -1;
    push(v, method(pEnt));
    return Finish(v, 1);
}

template<class Method>
static FORCEINLINE int CallReceiverInt(VM* v, Method method)
{
    void* pEnt;
    if (!SQ_GetReceiver_1410586E0(v, &pEnt))
        return -1;
    Value* pBase = v->args;
    s32 nVal = (pBase[1].type == 0x5000002u) ? pBase[1].integer : (s32)pBase[1].number;
    method(pEnt, nVal);
    return Finish(v, 0);
}
}
