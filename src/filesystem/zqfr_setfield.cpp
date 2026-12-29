// Persistence: sets a named persistence field value for a client from string arguments.
// @decomp-ltcg
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

namespace
{
extern "C" {
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

}

struct Field
{
    const char* name;
    int type;
    byte reserved[0x1c];
    size_t info;
};
struct Entry
{
    Field* field;
    size_t offset;
    size_t index;
    size_t flags;
};
struct Enumeration { byte data[40]; };
struct Schema
{
    byte reserved[0x20728];
    Enumeration enums[192];
};
struct Client
{
    byte reserved[0x3b0];
    int status;
    byte pad3b4[0x5bc - 0x3b4];
    int signon;
    byte pad5c0[0x616 - 0x5c0];
    byte data[0x4a4c0 - 0x616];
};
extern "C" {
extern Client g_Clients_16073B200[];
extern Schema g_Schema_1634F4630;
extern Entry g_Entries_1635172E8[];
bool Find_140360E90(Schema*, const char*, size_t*);
bool LookupObjectIndex_14035D930(Schema*, Enumeration*, const char*, size_t*);
bool IsNumeric_14035DF40(const char*);
double Atof_1411B2F0C(const char*);
int Atoi_1411ADD80(const char*);
void Copy_1405A0620(char*, const char*, size_t);
void Persist_SendIntVar(Client*, size_t, int);
void Persist_SendFloatVar(Client*, size_t, float);
void Persist_SendStringVar(Client*, size_t, const char*);
void Persist_SendEnumVar(Client*, size_t, size_t);
void Persist_SendBoolVar_140360FA0(Client*, size_t, int);
}
}

// @decomp va=0x1403626a0 symbol=SetPersistenceField_1403626A0 status=cleaned name=SetPersistenceField subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void SetPersistenceField_1403626A0(int clientIndex, const char** args, int argc)
{
    auto client = &g_Clients_16073B200[clientIndex];
    if (!client || client->status < 2 || client->signon < 5)
        return;
    auto data = client->data;
    if (!data || argc < 2)
        return;
    size_t handle;
    if (!Find_140360E90(&g_Schema_1634F4630, args[1], &handle))
        return;
    size_t index = handle;
    auto& entry = g_Entries_1635172E8[index];
    if (argc < 3)
        return;
    auto field = entry.field;
    auto value = args[2];
    switch (field->type)
    {
    case 0:
    {
        bool flag = false;
        if (!Compare_140466D30(value, "true") || !strcmp(value, "1"))
            flag = true;
        auto offset = entry.offset;
        u32 value32 = _mm_cvtsi128_si32(_mm_cvtsi32_si128(flag));
        _ReadWriteBarrier();
        u64 addr;
        _addcarry_u64(0, u64(data), offset, &addr);
        *reinterpret_cast<byte*>(addr) = flag;
        Persist_SendBoolVar_140360FA0(client, index, value32);
        break;
    }
    case 1:
        if (IsNumeric_14035DF40(value))
        {
            int number = Atoi_1411ADD80(value);
            *reinterpret_cast<int*>(data + entry.offset) = number;
            Persist_SendIntVar(client, index, number);
        }
        break;
    case 2:
        if (IsNumeric_14035DF40(value))
        {
            float number = float(Atof_1411B2F0C(value));
            *reinterpret_cast<float*>(data + entry.offset) = number;
            Persist_SendFloatVar(client, index, number);
        }
        break;
    case 3:
    {
        char* dest = reinterpret_cast<char*>(data + entry.offset);
        if (*value)
            Copy_1405A0620(dest, value, field->info);
        else
            *dest = 0;
        Persist_SendStringVar(client, index, value);
        break;
    }
    case 4:
    {
        u64 off;
        _addcarry_u64(0, entry.offset, 0, &off);
        auto dest = data + off;
        bool found = LookupObjectIndex_14035D930(&g_Schema_1634F4630, &g_Schema_1634F4630.enums[field->info], value, &handle);
        auto result = handle;
        if (found)
            *dest = byte(result);
        Persist_SendEnumVar(client, index, result);
        break;
    }
    }
}

extern "C" DECOMP_NOINLINE __declspec(dllexport) int ComparePersistenceText(const char* a, const char* b)
{
    return Compare_140466D30(a, b);
}
