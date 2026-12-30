#pragma once
#include "tier0/platform.h"

struct SQObjectEx;
struct SQTypeTag;
extern "C" void* SQUserData_CastType(void*, const SQObjectEx*, const SQTypeTag*);

namespace ScriptNative
{
// The caller chooses the native pointer type associated with the script class tag.
template<class T>
FORCEINLINE T* Cast(void* context, const void* object, const void* tag)
{
    return static_cast<T*>(SQUserData_CastType(context, static_cast<const SQObjectEx*>(object),
                                               static_cast<const SQTypeTag*>(tag)));
}
}
