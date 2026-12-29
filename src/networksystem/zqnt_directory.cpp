// @decomp-ltcg
// Network directory update.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Packet
{
    byte data[0x5140];
    int read, write;

    template<class T>
    FORCEINLINE T Read()
    {
        if (read + sizeof(T) > u32(write))
        {
            read = write;
            return 0;
        }
        T value = *reinterpret_cast<T *>(data + read);
        read += sizeof(T);
        return value;
    }
};
struct Entry
{
    bool active;
    byte data[215];
};
extern "C"
{
extern void *g_DirectoryLock_14C063640;
extern Entry g_Entries_14C11DF60[2048];
extern Entry *g_Visible_14C18A018[2048];
extern int g_State_14C11DC50, g_Count_14C18A008, g_Versions_14C189F60[];
__declspec(dllimport) void AcquireSRWLockExclusive(void **);
__declspec(dllimport) void ReleaseSRWLockExclusive(void **);
void ReadEntryFields(Packet *, Entry *);
int CompareEntries_14034E090(const void *, const void *);
void Sort_1411BBEE0(void *, size_t, size_t, int (*)(const void *, const void *));
}

struct Unused {};
static DECOMP_NOINLINE void ReadEntry_14034E140(Unused, Packet *packet, Entry *entry)
{
    ReadEntryFields(packet, entry);
}

static FORCEINLINE void ClearEntries(int first, int end)
{
    for (int i = first; i < end; ++i)
        if (g_Entries_14C11DF60[i].active)
            g_Entries_14C11DF60[i].active = false;
}
}

// @decomp va=0x14034e570 symbol=UpdateDirectory_14034E570 status=cleaned name=UpdateDirectory subsys=network
extern "C" DECOMP_NOINLINE void UpdateDirectory_14034E570(Packet *packet)
{
    byte page = packet->Read<byte>();
    int version = packet->Read<int>();
    int start = page * 50;
    int last = start - 1;
    int index = packet->Read<short>();
    AcquireSRWLockExclusive(&g_DirectoryLock_14C063640);
    while (index >= 0)
    {
        if (index > 2048 || packet->read >= packet->write)
        {
            ReleaseSRWLockExclusive(&g_DirectoryLock_14C063640);
            return;
        }
        ClearEntries(last + 1, index);
        ReadEntry_14034E140({}, packet, &g_Entries_14C11DF60[index]);
        last = index;
        index = packet->Read<short>();
    }
    ClearEntries(last + 1, start + 50);
    int state = *static_cast<volatile int *>(&g_State_14C11DC50);
    if (state != 1)
        state = 3;
    g_State_14C11DC50 = state;
    g_Versions_14C189F60[page] = version;
    Entry **visible = g_Visible_14C18A018;
    _ReadWriteBarrier();
    int total = 0; g_Count_14C18A008 = 0;
    _ReadWriteBarrier();
    for (int i = 0; i < 2048; ++i)
        if (g_Entries_14C11DF60[i].active)
        {
            ++total;
            *visible++ = &g_Entries_14C11DF60[i];
        }
    g_Count_14C18A008 = total;
    Sort_1411BBEE0(g_Visible_14C18A018, g_Count_14C18A008, sizeof(Entry *), CompareEntries_14034E090);
    ReleaseSRWLockExclusive(&g_DirectoryLock_14C063640);
}

