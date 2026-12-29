// @decomp-remove-flags /GT
// @decomp-flags /GA

#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct Base
{
    char data[0x40];
};

struct IConVar
{
    void* methods;
};

struct ConVar : Base, IConVar
{
    char data[0x20];
    float number;
    int value;
};

struct CvarSystem
{
    using Find = ConVar* (*)(CvarSystem*, const char*);
    Find* methods;
};

extern "C" CvarSystem* g_Cvars_14D40B348;
extern "C" ConVar g_EmptyCvar_141F0A360;
extern "C" bool g_WarnMissing_1427D7D3F;

struct ConVarRef
{
    IConVar* object;
    ConVar* variable;

    FORCEINLINE void Init(const char* name)
    {
        ConVar* found = g_Cvars_14D40B348
            ? g_Cvars_14D40B348->methods[16](g_Cvars_14D40B348, name)
            : &g_EmptyCvar_141F0A360;
        object = found;
        if (!object)
        {
            auto* missing = static_cast<IConVar*>(&g_EmptyCvar_141F0A360);
            object = reinterpret_cast<IConVar*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(s64(missing))));
        }
        variable = reinterpret_cast<ConVar*>(reinterpret_cast<char*>(object) - sizeof(Base));
        if (object == static_cast<IConVar*>(&g_EmptyCvar_141F0A360) && (g_Cvars_14D40B348 || g_WarnMissing_1427D7D3F))
            g_WarnMissing_1427D7D3F = false;
    }
};

extern "C" int Guard_16A2B2BA0;
extern "C" ConVarRef Console_16A2CC6C0;
extern "C" void InitHeader_14117F8E4(int*);
extern "C" void InitFooter_14117F884(int*);

struct Panel
{
    void** methods;
    byte pad[0x468 - 8];
    int mode, state;
};
extern "C" int Normalize_1402298B0(int);
extern "C" void BaseKey_1404C72B0(Panel*, int);
extern "C" void* Listener_1417200E8;
extern "C" void* Client_14D4151F0;
extern "C" void Notify_141055BF0(void*, void*, int, int, void*, void*);
}

// @decomp va=0x1407514c0 symbol=MovieKey_1407514C0 status=cleaned name=MoviePanel::OnKeyCodePressed subsys=client_entities
extern "C" DECOMP_NOINLINE void MovieKey_1407514C0(Panel* self, int key)
{
    int code = Normalize_1402298B0(key);
    bool cancel = code == 70 || code == 57;
    bool skip = cancel || code == 64 || code == 65 || code == 115 || code == 116 ||
                code == 117 || code == 118 || code == 121 || code == 122;
    auto& console = Console_16A2CC6C0;
    if (Guard_16A2B2BA0 > _Init_thread_epoch)
    {
        InitHeader_14117F8E4(&Guard_16A2B2BA0);
        if (Guard_16A2B2BA0 == -1)
        {
            console.Init("con_enable");
            InitFooter_14117F884(&Guard_16A2B2BA0);
        }
    }
    bool canCancel = console.object != static_cast<IConVar*>(&g_EmptyCvar_141F0A360) && console.variable->value;
    bool accept = canCancel && self->mode == 2 ? cancel : (self->mode == 1 && skip);
    if (accept)
    {
        Call<0x130, void>(self, false);
        self->state = 1;
        if (Listener_1417200E8)
            Notify_141055BF0(Client_14D4151F0, Listener_1417200E8, 0, 0, nullptr, nullptr);
    }
    else
        BaseKey_1404C72B0(self, key);
}
