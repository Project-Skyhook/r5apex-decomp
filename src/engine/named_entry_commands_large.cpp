// Source Engine: Case-insensitive command dispatchers applying update callbacks across 16 SRW-locked entries.

#include "tier0/platform.h"

namespace
{
struct Arguments
{
    int source, argc;
    u8 data[0x400];
    const char* argv[64];
};

struct Entry
{
    const char* name;
    u8 state[0x1b0];
};

struct Lock
{
    u8 state[0x40];
};
}

extern "C" Entry g_entries_14D40BB20[16];
extern "C" Lock g_locks_1641E4480[16];
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(Lock*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(Lock*);
extern "C" int FoldCase_1411BC5AC(int);
extern "C" void Update_140468E10(Entry*);
extern "C" void Update_140468EC0(Entry*);
extern "C" void Update_140468F70(Entry*);

template<void (*Update)(Entry*)>
static FORCEINLINE void ApplyToMatches(const Arguments* args)
{
    if (args->argc != 2)
        return;
    const char* pattern = args->argv[1];
    Entry* entry = g_entries_14D40BB20;
    for (int i = 0; i < 16; ++i, ++entry)
    {
        AcquireSRWLockExclusive(&g_locks_1641E4480[i]);
        const char* name = entry->name;
        if (name)
        {
            const char* p = pattern;
            for (char ch = *p++; ch && ch != '*'; ch = *p++)
            {
                char current = *name++;
                if (FoldCase_1411BC5AC(ch) != FoldCase_1411BC5AC(current))
                    goto next;
            }
            Update(entry);
        }
    next:
        ReleaseSRWLockExclusive(&g_locks_1641E4480[i]);
    }
}

// @decomp va=0x14023d7c0 symbol=ApplyToMatches_14023D7C0 status=cleaned name=ApplyToMatches_14023D7C0 subsys=engine_core
extern "C" DECOMP_NOINLINE void ApplyToMatches_14023D7C0(const Arguments* args)
{
    ApplyToMatches<Update_140468E10>(args);
}

// @decomp va=0x14023d8b0 symbol=ApplyToMatches_14023D8B0 status=cleaned name=ApplyToMatches_14023D8B0 subsys=engine_core
extern "C" DECOMP_NOINLINE void ApplyToMatches_14023D8B0(const Arguments* args)
{
    ApplyToMatches<Update_140468EC0>(args);
}

// @decomp va=0x14023d9a0 symbol=ApplyToMatches_14023D9A0 status=cleaned name=ApplyToMatches_14023D9A0 subsys=engine_core
extern "C" DECOMP_NOINLINE void ApplyToMatches_14023D9A0(const Arguments* args)
{
    ApplyToMatches<Update_140468F70>(args);
}
