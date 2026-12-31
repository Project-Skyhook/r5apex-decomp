#pragma once
#include "tier0/platform.h"
#include <stddef.h>

namespace DeferredTrace
{
struct Trace
{
    byte prefix[0x30];
    float fraction;
    byte beforeEntity[0x2c];
    void* entity;
    byte data[0x13c];
    u32 handle;
    byte tail[0x18];
};

struct Request
{
    int index;
    int state;
    volatile long refs;
    byte pad[0x34];
    byte lock[0x40];
    Trace result;
};
static_assert(sizeof(Request) == 0x240, "request stride");

struct TracePool
{
    byte pad[0x10040];
    Request requests[8192];
};

static_assert(offsetof(TracePool, requests) + offsetof(Request, state) == 0x10044, "Trace state offset");
static_assert(offsetof(Request, result) == 0x80, "Trace result offset");
extern "C" TracePool g_Pool_1647D8C00;
}
