#include "tier0/pointer_bits.h"
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Value
{
    const char* key;
    unsigned type;
    union { int integer; s64 number; const char* text; const Value* children; };
    const Value* next;
};

extern "C" int Compare_1411BE9F4(const char*, const char*);

static FORCEINLINE const Value* Find(const Value* entry, const char* key)
{
    while (entry)
    {
        if (!Compare_1411BE9F4(entry->key, key))
            break;
        entry = entry->next;
    }
    return entry;
}
}

namespace
{
struct Counter
{
    s64 latest;
    s64 lastRead;
    bool unread, changed;
    byte reserved[102];
};
struct Lock { void* value; };
extern "C" Lock g_Lock_14C063640;
extern "C" Counter g_Counters_167105B88[];
extern "C" const char* g_Names_141301180[];
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(Lock*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(Lock*);
extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" void Refresh_14031D8E0();
}

// @decomp va=0x14031e480 symbol=UpdateMessageState_14031E480 status=cleaned name=sub_14031e480 subsys=network
extern "C" DECOMP_NOINLINE void UpdateMessageState_14031E480(const Value* root)
{
    AcquireSRWLockExclusive(&g_Lock_14C063640);
    bool changed = false;
    Counter* cursor = PointerOps::ThroughSimd(g_Counters_167105B88);
    const char** name = g_Names_141301180;
    for (size_t remaining = 3; remaining; --remaining, ++name, ++cursor)
    {
        Counter& counter = *cursor;
        const char* label = *name;
        counter.unread = false;
        char key[32];
        Format_14047CBE0(key, sizeof(key), "latest%sNum", label);
        if (const Value* v = Find(root->children, key))
        {
            s64 number = v->integer;
            s64 latest = counter.latest;
            if (latest > number)
            {
                counter.changed = true;
                changed = true;
                counter.latest = latest = number;
            }
            u64 compared;
            _addcarry_u64(0, latest, 0, &compared);
            if (s64(compared) < number)
            {
                counter.changed = true;
                changed = true;
                counter.latest = number;
            }
        }
        Format_14047CBE0(key, sizeof(key), "lastRead%sNum", *name);
        if (const Value* v = Find(root->children, key))
        {
            counter.lastRead = v->number;
        }
        _ReadBarrier();
        if (counter.lastRead < counter.latest)
            counter.unread = true;
    }
    if (changed)
        Refresh_14031D8E0();
    ReleaseSRWLockExclusive(&g_Lock_14C063640);
}
