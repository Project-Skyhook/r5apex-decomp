#pragma once
#include "tier0/platform.h"
#include "game/shared/entity_handle.h"

namespace ServerHandles
{
struct Entry
{
    u8* entity;
    u32 serial;
    u8 reserved[36];
};
static_assert(sizeof(Entry) == 0x30, "Server entity slot stride");
extern "C" Entry g_EntInfoList_14241F1A8[];

using EntityHandles::IsAssigned;
}
