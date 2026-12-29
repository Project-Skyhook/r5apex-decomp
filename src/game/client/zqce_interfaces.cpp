// Client entities: compact interface dispatch, index storage, and query helpers.
#include "tier0/platform.h"

extern "C" {
    extern void* g_ClientInterface_0x14d4138f0;
    extern void* g_ClientInterface_0x14d415040;
    extern void* g_ClientInterface_0x14d40b380;
    extern void* g_ClientObject_1422D0710;
    extern void* g_ClientObject_1417406D0;
    extern int g_ClientCounter_14D4138D4;
    extern u8 (*g_ClientQuery_14D410A80)();
}

namespace
{
    template<unsigned Offset, typename... Args>
    inline void Invoke(void* self, Args... args)
    {
        using Method = void (*)(void*, Args...);
        auto methods = *static_cast<Method**>(self);
        methods[Offset / sizeof(Method)](self, args...);
    }
}

// @decomp va=0x1405f0b50 symbol=ClientStorePreviousIndex status=cleaned subsys=client_entities
extern "C" void ClientStorePreviousIndex(int* self)
{
    self[0xe94 / sizeof(int)] = g_ClientCounter_14D4138D4 - 1;
}

// @decomp va=0x140759460 symbol=ClientDispatch_759460 status=cleaned subsys=client_entities
extern "C" void ClientDispatch_759460()
{
    Invoke<0xf0>(g_ClientInterface_0x14d4138f0, 3.0f);
}

// @decomp va=0x1407729d0 symbol=ClientDispatch_7729D0 status=cleaned subsys=client_entities
extern "C" void ClientDispatch_7729D0(float value)
{
    Invoke<0x248>(&g_ClientObject_1422D0710, value);
}

// @decomp va=0x140786660 symbol=ClientDispatch_786660 status=cleaned subsys=client_entities
extern "C" void ClientDispatch_786660(u8 value)
{
    Invoke<0x138>(g_ClientInterface_0x14d40b380, int(value));
}

// @decomp va=0x140787bd0 symbol=ClientDispatch_787BD0 status=cleaned subsys=client_entities
extern "C" void ClientDispatch_787BD0(int value)
{
    Invoke<0x398>(g_ClientInterface_0x14d415040, value);
}

// @decomp va=0x140789700 symbol=ClientDispatch_789700 status=cleaned subsys=client_entities
extern "C" void ClientDispatch_789700(int value)
{
    Invoke<0x270>(g_ClientInterface_0x14d415040, __int64(value));
}

// @decomp va=0x140789de0 symbol=ClientDispatch_789DE0 status=cleaned subsys=client_entities
extern "C" void ClientDispatch_789DE0(int value)
{
    Invoke<0x118>(g_ClientInterface_0x14d415040, value);
}

// @decomp va=0x1407915b0 symbol=ClientDispatch_7915B0 status=cleaned subsys=client_entities
extern "C" void ClientDispatch_7915B0(int value)
{
    Invoke<0xdd0>(g_ClientInterface_0x14d415040, value);
}

// @decomp va=0x14082d790 symbol=ClientDispatch_82D790 status=cleaned subsys=client_entities
extern "C" void ClientDispatch_82D790(int first, int second)
{
    Invoke<0x4a0>(g_ClientInterface_0x14d415040, first, second);
}

// @decomp va=0x14083c370 symbol=ClientDispatch_83C370 status=cleaned subsys=client_entities
extern "C" void ClientDispatch_83C370(void* first, void* second)
{
    Invoke<0x70>(&g_ClientObject_1417406D0, first, second);
}

// @decomp va=0x140722950 symbol=ClientQuery_722950 status=cleaned subsys=client_entities
extern "C" bool ClientQuery_722950()
{
    return g_ClientQuery_14D410A80() != 0;
}

