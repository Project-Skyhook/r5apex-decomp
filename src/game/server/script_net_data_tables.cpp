// @decomp-flags /GA
// SendTable property initializers for DT_ScriptNetData_* entity tables.
#include "tier0/platform.h"

namespace ScriptNet
{
struct Table;
using Proxy = void (*)();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" void Proxy_140E05E90();
extern "C" void Proxy_1401B3280();
extern "C" Table Base_14238CFB0;
struct Property
{
    int type, bits;
    Table* owner;
    u64 padding;
    void* extra;
    Proxy length;
    int count, stride;
    u8 reserved[16];
    const char* name;
    int size;
    u8 pad[8];
    byte encoding;
    int flags;
    Proxy proxy;
    Proxy tableProxy;
    Table* table;
    int offset, unused, index;

    FORCEINLINE void Reset()
    {
        Clear_14119FFD0(this, 0, 128);
        count = 1;
        stride = -1;
        index = -1;
    }
    FORCEINLINE Property(const char* label, int at, int width, int nbits, int options, Proxy fn, int kind = 0)
    {
        Reset();
        type = kind;
        if (kind == 9)
        {
            name = label;
            offset = at;
            bits = nbits;
            size = width;
            flags = options;
            encoding = 128;
            return;
        }

        if (nbits == 24)
        {
            size = width;
            name = label;
        }
        else
        {
            name = label;
            size = width;
        }
        offset = at;
        bits = nbits;
        flags = options;
        if (!fn)
        {
            proxy = nullptr;
            encoding = 128;
            return;
        }

        encoding = nbits == 24 ? 96 : 128;
        if (fn == Proxy_14034F770 && options)
            proxy = Proxy_14034F7A0;
        else if (fn == Proxy_14034F780 && options)
            proxy = Proxy_14034F7B0;
        else
            proxy = fn;
    }
    FORCEINLINE Property(const char* label, int elements, int bytes)
    {
        Reset();
        type = 5;
        count = elements;
        stride = bytes;
        name = label;
        proxy = Proxy_1401B3280;
        extra = nullptr;
        length = nullptr;
        encoding = 128;
    }
    FORCEINLINE Property(const char* label)
    {
        Reset();
        type = 10;
        name = label;
        offset = 0;
        table = &Base_14238CFB0;
        tableProxy = Proxy_14034F7D0;
        flags |= 0x500;
        encoding = 128;
    }
};
static_assert(sizeof(Property) == 136, "Send property layout");
struct Table
{
    Property* properties;
    int count;
    u8 pad[0x4b0 - 12];
    int state;
    const char* name;
    void* precalc;
    u64 storage[6];
    int index;
    int unused;
    byte flags;
    void* data;
};
extern "C" Table SendTable_142391830;
extern "C" Table SendTable_14238EBE0;
extern "C" Table SendTable_14238DE30;
extern "C" Table SendTable_142391DC0;
extern "C" Table SendTable_142389420;
}
using namespace ScriptNet;

// @decomp va=0x140c15a20 symbol=Init_DT_ScriptNetData_SNDC_GLOBAL status=cleaned name=DT_ScriptNetData_SNDC_GLOBAL::InitSendTable subsys=server_and_world
extern "C" DECOMP_NOINLINE int Init_DT_ScriptNetData_SNDC_GLOBAL()
{
    static Property props[] = {
        { "should_never_see_this", 0, 4, 32, 0, nullptr },
        { "DT_ScriptNetData_SNDC_GLOBAL" },
        { "m_bools", 0xb10, 1, 1, 1, Proxy_14034F770 },
        { "m_bools", 16, 1 },
        { "m_ranges", 0xb20, 2, 10, 1, Proxy_14034F780 },
        { "m_ranges", 32, 2 },
        { "m_int32s", 0xb60, 4, 32, 1, nullptr },
        { "m_int32s", 8, 4 },
        { "m_times", 0xb80, 4, 32, 0, nullptr, 9 },
        { "m_times", 24, 4 },
        { "m_entities", 0xbe0, 4, 24, 1, Proxy_140E05E90 },
        { "m_entities", 16, 4 }
    };
    auto& table = SendTable_142391830;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 11;
    table.name = "DT_ScriptNetData_SNDC_GLOBAL";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    for (int i = 1; i < 12; ++i)
        props[i].owner = &table;
    return 1;
}

// @decomp va=0x140c162b0 symbol=Init_DT_ScriptNetData_SNDC_PLAYER_GLOBAL status=cleaned name=DT_ScriptNetData_SNDC_PLAYER_GLOBAL::InitSendTable subsys=server_and_world
extern "C" DECOMP_NOINLINE int Init_DT_ScriptNetData_SNDC_PLAYER_GLOBAL()
{
    static Property props[] = {
        { "should_never_see_this", 0, 4, 32, 0, nullptr },
        { "DT_ScriptNetData_SNDC_PLAYER_GLOBAL" },
        { "m_bools", 0xb10, 1, 1, 1, Proxy_14034F770 },
        { "m_bools", 8, 1 },
        { "m_ranges", 0xb18, 2, 10, 1, Proxy_14034F780 },
        { "m_ranges", 32, 2 },
        { "m_int32s", 0xb58, 4, 32, 1, nullptr },
        { "m_int32s", 12, 4 },
        { "m_times", 0xb88, 4, 32, 0, nullptr, 9 },
        { "m_times", 8, 4 },
        { "m_entities", 0xba8, 4, 24, 1, Proxy_140E05E90 },
        { "m_entities", 4, 4 }
    };
    auto& table = SendTable_14238EBE0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 11;
    table.name = "DT_ScriptNetData_SNDC_PLAYER_GLOBAL";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    for (int i = 1; i < 12; ++i)
        props[i].owner = &table;
    return 1;
}

// @decomp va=0x140c16a10 symbol=Init_DT_ScriptNetData_SNDC_PLAYER_EXCLUSIVE status=cleaned name=DT_ScriptNetData_SNDC_PLAYER_EXCLUSIVE::InitSendTable subsys=server_and_world
extern "C" DECOMP_NOINLINE int Init_DT_ScriptNetData_SNDC_PLAYER_EXCLUSIVE()
{
    static Property props[] = {
        { "should_never_see_this", 0, 4, 32, 0, nullptr },
        { "DT_ScriptNetData_SNDC_PLAYER_EXCLUSIVE" },
        { "m_bools", 0xb10, 1, 1, 1, Proxy_14034F770 },
        { "m_bools", 16, 1 },
        { "m_ranges", 0xb20, 2, 10, 1, Proxy_14034F780 },
        { "m_ranges", 32, 2 },
        { "m_int32s", 0xb60, 4, 32, 1, nullptr },
        { "m_int32s", 8, 4 },
        { "m_times", 0xb80, 4, 32, 0, nullptr, 9 },
        { "m_times", 8, 4 },
        { "m_entities", 0xba0, 4, 24, 1, Proxy_140E05E90 },
        { "m_entities", 8, 4 }
    };
    auto& table = SendTable_14238DE30;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 11;
    table.name = "DT_ScriptNetData_SNDC_PLAYER_EXCLUSIVE";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    for (int i = 1; i < 12; ++i)
        props[i].owner = &table;
    return 1;
}

// @decomp va=0x140c17240 symbol=Init_DT_ScriptNetData_SNDC_TITAN_SOUL status=cleaned name=DT_ScriptNetData_SNDC_TITAN_SOUL::InitSendTable subsys=server_and_world
extern "C" DECOMP_NOINLINE int Init_DT_ScriptNetData_SNDC_TITAN_SOUL()
{
    static Property props[] = {
        { "should_never_see_this", 0, 4, 32, 0, nullptr },
        { "DT_ScriptNetData_SNDC_TITAN_SOUL" },
        { "m_bools", 0xb10, 1, 1, 1, Proxy_14034F770 },
        { "m_bools", 8, 1 },
        { "m_ranges", 0xb18, 2, 10, 1, Proxy_14034F780 },
        { "m_ranges", 16, 2 },
        { "m_int32s", 0xb38, 4, 32, 1, nullptr },
        { "m_int32s", 2, 4 },
        { "m_times", 0xb40, 4, 32, 0, nullptr, 9 },
        { "m_times", 8, 4 },
        { "m_entities", 0xb60, 4, 24, 1, Proxy_140E05E90 },
        { "m_entities", 4, 4 }
    };
    auto& table = SendTable_142391DC0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 11;
    table.name = "DT_ScriptNetData_SNDC_TITAN_SOUL";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    for (int i = 1; i < 12; ++i)
        props[i].owner = &table;
    return 1;
}

// @decomp va=0x140c17ad0 symbol=Init_DT_ScriptNetData_SNDC_DEATH_BOX status=cleaned name=DT_ScriptNetData_SNDC_DEATH_BOX::InitSendTable subsys=server_and_world
extern "C" DECOMP_NOINLINE int Init_DT_ScriptNetData_SNDC_DEATH_BOX()
{
    static Property props[] = {
        { "should_never_see_this", 0, 4, 32, 0, nullptr },
        { "DT_ScriptNetData_SNDC_DEATH_BOX" },
        { "m_bools", 0xb10, 1, 1, 1, Proxy_14034F770 },
        { "m_bools", 2, 1 },
        { "m_ranges", 0xb12, 2, 10, 1, Proxy_14034F780 },
        { "m_ranges", 16, 2 },
        { "m_int32s", 0xb34, 4, 32, 1, nullptr },
        { "m_int32s", 1, 4 },
        { "m_times", 0xb38, 4, 32, 0, nullptr, 9 },
        { "m_times", 1, 4 },
        { "m_entities", 0xb3c, 4, 24, 1, Proxy_140E05E90 },
        { "m_entities", 1, 4 }
    };
    auto& table = SendTable_142389420;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 11;
    table.name = "DT_ScriptNetData_SNDC_DEATH_BOX";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    for (int i = 1; i < 12; ++i)
        props[i].owner = &table;
    return 1;
}
