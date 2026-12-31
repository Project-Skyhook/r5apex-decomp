#pragma once

#include "tier0/platform.h"
#include <stddef.h>

namespace Datacenters
{
struct Entry
{
    char displayName[64];
    char name[64];
    int region;
    byte reserved84[0x18];
    int minimumPing;
    byte reservedA0[4];
    int averagePing;
    int sent;
    int received;
    float last;
};

struct Directory
{
    int count;
    Entry entries[128];
    byte reserved5A04[4];
    int best[29];
    int selected;
    int preferred;
    bool ready;
};

static_assert(sizeof(Entry) == 0xb4, "Datacenter entry stride");
static_assert(offsetof(Entry, name) == 0x40, "Datacenter name offset");
static_assert(offsetof(Entry, region) == 0x80, "Datacenter region offset");
static_assert(offsetof(Entry, minimumPing) == 0x9c, "Minimum ping offset");
static_assert(offsetof(Entry, averagePing) == 0xa4, "Average ping offset");
static_assert(offsetof(Entry, sent) == 0xa8, "Sent sample count offset");
static_assert(offsetof(Entry, received) == 0xac, "Received sample count offset");
static_assert(offsetof(Entry, last) == 0xb0, "Last ping time offset");
static_assert(offsetof(Directory, entries) == 4, "Datacenter table offset");
static_assert(offsetof(Directory, selected) == 0x5a7c, "Selected datacenter offset");
static_assert(offsetof(Directory, ready) == 0x5a84, "Datacenter readiness offset");

extern "C" Directory g_Centers_16068CCC0;
extern "C" float Datacenter_GetLoss(int index);
}
