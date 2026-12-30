#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct ClientEntity
{
    void** methods;
    byte pad[8];
    void** interfaces[4];
    byte pad2[0x1410 - 0x30];
    void* current;
    void* previous;
    byte pad3[0x20];
    bool active;
    byte pad4[0x1498 - 0x1441];
    s64 index;
    byte pad5[12];
    int first;
    byte pad6[8];
    int second;
    byte pad7[4];
    s64 slots[4];
    byte pad8[0x10];
    float angle;
    byte pad9[0x40];
    bool initialized;
    byte pad10[3];
    int handle;
};
extern "C" ClientEntity* BaseInit_1406961D0(ClientEntity*);
extern "C" void* g_Methods_1414569A8[];
extern "C" void* g_Methods_1414511F0[];
extern "C" void* g_Methods_141451368[];
extern "C" void* g_Methods_14144D760[];
extern "C" void* g_Methods_1414554A0[];
}

// @decomp va=0x14088ece0 symbol=InitClientEntity_14088ECE0 status=cleaned name=InitClientEntity subsys=client_entities
extern "C" ClientEntity* InitClientEntity_14088ECE0(ClientEntity* self)
{
    BaseInit_1406961D0(self);
    self->methods = g_Methods_1414569A8;
    self->interfaces[0] = g_Methods_1414511F0;
    self->interfaces[1] = g_Methods_141451368;
    self->interfaces[2] = g_Methods_14144D760;
    self->interfaces[3] = g_Methods_1414554A0;
    self->index = -1;
    self->first = -1;
    self->second = -1;
    self->slots[0] = -1;
    self->slots[1] = -1;
    self->slots[2] = -1;
    self->slots[3] = -1;
    self->handle = -1;
    self->current = nullptr;
    self->previous = nullptr;
    _ReadWriteBarrier();
    u64 address;
    _addcarry_u64(0, reinterpret_cast<u64>(self), 0, &address);
    self->initialized = false;
    self->active = false;
    self->angle = 90.f;
    return reinterpret_cast<ClientEntity*>(address);
}
