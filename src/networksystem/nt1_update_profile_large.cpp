// Source Engine networksystem: UpdateProfile implementation.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Profile
{
    byte reserved[16];
    u64 uid;
    byte pad[0x44];
    char name[64];
    byte tail[0xec];
};
static_assert(sizeof(Profile) == 0x188, "Profile size");

struct Record
{
    int state;
    bool active;
    Profile profile;
    float lastUpdate;
    byte pad[12];
};
struct Lock { void* value; };

extern "C" bool ParseProfile_140320580(Profile*, void*);
extern "C" int FindSlot_14031C730(Profile*, u64, const char*);
extern "C" double Time_140466C00();
extern "C" Record g_Records_14184CFE8[];
extern "C" Lock g_Lock_14C063640;
extern "C" bool g_Changed_141845E65;
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(Lock*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(Lock*);
}

// @decomp va=0x140320d90 symbol=UpdateProfile_140320D90 status=cleaned name=UpdateProfile subsys=network
extern "C" DECOMP_NOINLINE void UpdateProfile_140320D90(void* source)
{
    Profile profile;
    if (ParseProfile_140320580(&profile, source))
    {
        int index = FindSlot_14031C730(&profile, profile.uid, profile.name);
        Record& record = g_Records_14184CFE8[index];
        memset(&record.profile, 0, sizeof(profile));
        record.state = 2;
        record.profile = profile;
        record.lastUpdate = float(Time_140466C00());
        record.active = true;
        AcquireSRWLockExclusive(&g_Lock_14C063640);
        g_Changed_141845E65 = true;
        ReleaseSRWLockExclusive(&g_Lock_14C063640);
    }
}
