// @decomp-ltcg
// Serializes server send tables and class infos into the baseline storage buffer.
#include "tier0/platform.h"

namespace
{
struct Table;
struct Property
{
    int type;
    byte pad[0x70 - 4];
    Table* child;
    byte gap[16];
};
struct Table
{
    Property* props;
    int count;
    byte pad[0x500 - 12];
    byte flags;
    Table* next;
};
struct ServerClass
{
    const char* name;
    Table* table;
    ServerClass* next;
};
struct Game
{
    struct Methods
    {
        void* slots[12];
        ServerClass* (*GetAllClasses)(Game*);
    }* methods;
};
struct Writer
{
    void* data;
    int bytes, bits, position;
    bool overflow;
};
struct Storage
{
    void* data;
    size_t capacity;
    ptrdiff_t grow;
};

extern "C" {
extern Game* g_Game_141732048;
extern Writer g_Writer_1634DE420;
extern Storage g_Storage_1634DE440;
void EnsureByteCapacity_1401C78E0(Storage*, ptrdiff_t);
void WriteTable_14030BD30(Table*, Writer*, bool);
void WriteChildren_14030BE60(Table*, Writer*);
void WriteServerClasses_14030BED0(ServerClass*, Writer*);
void Warning_14022FAB0(const char*, ...);

static DECOMP_NOINLINE void CNetChan_SetTailFlag(Table* table, byte flag)
{
    for (Table* next = table->next; next; next = next->next)
        table = next;
    table->flags = (table->flags & 0xfd) | byte(flag * 2);
}

static DECOMP_NOINLINE void SendTable_ClearChangedFlags(Table* table);

static FORCEINLINE void Clear(Table* table)
{
    if (table->next)
        CNetChan_SetTailFlag(table->next, 0);
    else
        table->flags &= 0xfd;
    for (int i = 0; i < table->count; ++i)
        if (table->props[i].type == 10)
            SendTable_ClearChangedFlags(table->props[i].child);
}

static DECOMP_NOINLINE void SendTable_ClearChangedFlags(Table* table)
{
    if (table->next)
        CNetChan_SetTailFlag(table->next, 0);
    else
        table->flags &= 0xfd;
    for (int i = 0; i < table->count; ++i)
        if (table->props[i].type == 10)
            SendTable_ClearChangedFlags(table->props[i].child);
}
}
}

// @decomp va=0x140309240 symbol=CreateBaseline_140309240 status=cleaned name=SV_CreateBaseline subsys=network
extern "C" DECOMP_NOINLINE bool CreateBaseline_140309240()
{
    if (!g_Game_141732048)
        return false;
    ServerClass* classes = g_Game_141732048->methods->GetAllClasses(g_Game_141732048);
    EnsureByteCapacity_1401C78E0(&g_Storage_1634DE440, 0x40000);
    Writer& writer = g_Writer_1634DE420;
    size_t bytes = g_Storage_1634DE440.capacity & ~size_t(3);
    writer.data = g_Storage_1634DE440.data;
    writer.bytes = int(bytes);
    writer.position = 0;
    writer.overflow = false;
    writer.bits = int(bytes << 3);
    for (ServerClass* item = classes; item; item = item->next)
        Clear(item->table);
    for (ServerClass* item = classes; item; item = item->next)
        WriteTable_14030BD30(item->table, &writer, true);
    for (ServerClass* item = classes; item; item = item->next)
    {
        Table* table = item->table;
        WriteTable_14030BD30(table, &writer, false);
        for (int i = 0; i < table->count; ++i)
            if (table->props[i].type == 10)
                WriteChildren_14030BE60(table->props[i].child, &writer);
    }
    if (writer.overflow)
    {
        Warning_14022FAB0("SV_CreateBaseline: WriteSendTables overflow.\n");
        return false;
    }
    WriteServerClasses_14030BED0(classes, &writer);
    if (writer.overflow)
    {
        Warning_14022FAB0("SV_CreateBaseline: WriteClassInfos overflow.\n");
        return false;
    }
    return true;
}

extern "C" __declspec(dllexport) void SetTableFlag(Table* table, byte flag)
{
    CNetChan_SetTailFlag(table, flag);
}
