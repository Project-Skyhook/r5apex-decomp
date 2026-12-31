#pragma once

#include "tier0/platform.h"

namespace KeyValueTree
{
struct System
{
    virtual void Slot0();
    virtual void* Alloc(int);
    virtual void Free(void*);
    virtual int Symbol(const char*, bool);
    virtual const char* GetStringForSymbol(int);
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual int GetSymbol(int*, const char*, bool);
};
extern "C" byte g_KeyValues_141F105C0[];

static FORCEINLINE System* GetSystem()
{
    return reinterpret_cast<System*>(g_KeyValues_141F105C0);
}
}
