// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientWeaponClassEvent
{
struct TeamList
{
    byte** teams;
    byte gap[16];
    int count;
};
extern "C" TeamList g_Teams_16447CB18;
template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

template<bool Identity> static FORCEINLINE byte* Team(byte* entity)
{
    for (int i = 0; i < g_Teams_16447CB18.count; ++i)
        if (Field<int>(g_Teams_16447CB18.teams[i], 0xa14) == Field<int>(entity, 0x3f0))
            return Identity ? (byte*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)g_Teams_16447CB18.teams[i])) : g_Teams_16447CB18.teams[i];
    return nullptr;
}

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[20];
};
union Handle { unsigned value; struct { u16 index,serial; }; };
extern "C" Entry g_ClientEntries_141F33F58[];
extern "C" volatile Handle g_Player_14172E9CC;
extern "C" void* g_Event_141721CC8;
extern "C" byte* g_Classes_14D415010;
extern "C" void* volatile g_VM_14D4D9700;
extern "C" void* ScriptHandle_1407D9330(byte*);
extern "C" void Warning_1408DDB70(const char*,...);

struct ScriptArg
{
    const void* value;
    int length, type;
};
extern "C" void Call_141055BF0(void*,void*,ScriptArg*,int,void*,void*);
static DECOMP_NOINLINE void Dispatch_1407A6080(void* vm, void* cb, int, int, int, void* entity, const char* name)
{
    ScriptArg args[2];
    args[0].value = entity;
    args[0].type = 0x230000;
    args[1].value = name;
    args[1].type = 0x220000;
    Call_141055BF0(vm,cb,args,2,nullptr,nullptr);
}

static FORCEINLINE byte* Local()
{
    unsigned handle = g_Player_14172E9CC.value;
    if (handle != ~0u)
    {
        const Entry& e = g_ClientEntries_141F33F58[u16(handle)];
        if (e.serial == g_Player_14172E9CC.serial)
            return e.entity;
    }
    return nullptr;
}

static FORCEINLINE byte* Owner(const unsigned& other)
{
    if (other != ~0u)
    {
        const Entry& e = g_ClientEntries_141F33F58[int(other & 65535)];
        if (e.serial == (other >> 16))
            return e.entity;
    }
    return nullptr;
}

// @decomp va=0x140a5c540 symbol=WeaponClassEvent_140A5C540 status=cleaned name=WeaponClassEvent subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void WeaponClassEvent_140A5C540(byte* self, int index)
{
    void* cb = g_Event_141721CC8;
    if (!cb)
        return;
    byte* data = Field<byte*>(self,0x1330);
    if (!data[0x68f])
        return;
    byte* player = Local();
    byte* owner = Owner(Field<unsigned>(self,0x43c));
    if (owner == player)
    {
        if (!data[0x690])
            return;
    }
    else
    {
        byte* team = Team<true>(self);
        if (team == Team<false>(player))
            return;
    }
    const char* name;
    if (index == 65535 || index == 255)
        name = "";
    else
    {
        using Lookup = const char* (*)(byte*,int);
        name = Field<Lookup*>(g_Classes_14D415010,0)[0x50/8](g_Classes_14D415010,index);
    }
    if (!name || !*name)
        Warning_1408DDB70("Invalid weapon class index");
    Dispatch_1407A6080(g_VM_14D4D9700,cb,0,0,0,ScriptHandle_1407D9330(self),name);
}
}


