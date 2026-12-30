#include "tier0/platform.h"

namespace
{
struct NetSchemaProp
{
    u8 pad0[0x8];
    s32 type; // 0x8
    u32 pad0c;
    u64 baseOffset; // 0x10
    u64 pad18;
    u64 elemSize; // 0x20
    u64 childIdx; // 0x28
};

struct NetSchemaTable
{
    u8 pad0[0x30];
};
static_assert(sizeof(NetSchemaTable) == 0x30, "NetSchemaTable");

extern "C" bool NetSchema_FindProp_14035F8C0(
    const char* path, void* schema, NetSchemaTable* tbl, u8 flag,
    NetSchemaProp** outProp, u64* outArrayIdx, u64* outConsumed); // 0x14035f8c0

}

// @decomp va=0x14035fcd0 symbol=NetSchema_ResolvePath_14035FCD0 status=cleaned name=NetSchema::ResolvePath subsys=network
extern "C" DECOMP_NOINLINE bool NetSchema_ResolvePath_14035FCD0(
    void* schema, const char* path, NetSchemaTable* tbl, u64 baseAddr,
    u8 flag, NetSchemaProp** outProp, u64* outAddr)
{
    if (!path[0])
        return false;

    NetSchemaProp* prop;
    struct PathPosition { u64 index, length; } pos;
    if (!NetSchema_FindProp_14035F8C0(path, schema, tbl, flag, &prop, &pos.index, &pos.length))
        return false;

    const char* rest = path + pos.length;
    u64 addr = baseAddr + prop->baseOffset + prop->elemSize * pos.index;
    if (!rest[0])
    {
        *outProp = prop;
        *outAddr = addr;
        return true;
    }
    if (prop->type != 5)
        return false;
    NetSchemaTable* childTbl = (NetSchemaTable*)((u8*)schema + (prop->childIdx + 0xb71) * 0x30);
    return NetSchema_ResolvePath_14035FCD0(schema, rest, childTbl, addr, flag, outProp, outAddr);
}
