// Decode one member of the network directory.
#include "tier0/platform.h"
#include <string.h>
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

    FORCEINLINE void ReadText(char *dest, int capacity)
    {
        int size = Read<short>();
        if (size < 0)
            return;
        int n = size > capacity ? capacity : size;
        int pos = read;
        if (pos + n > write)
        {
            read = write;
            return;
        }
        memcpy(dest, data + pos, n);
        read = pos + n;
        if (n && n != size)
            read = pos + size;
    }
};
struct Member
{
    byte active;
    int reserved, group;
    char name[24];
    wchar_t display[24];
    byte pad[24];
    byte type;
    char label[36];
    bool flag, local, muted, blocked, friendStatus;
    int platform;
    u64 id, last;
    byte state;
    char tag[16];
    byte tail[23];
};
static_assert(sizeof(Member) == 216, "Member size");
struct Mute { u64 id; byte data[88]; };
extern "C"
{
extern char g_Label_16710A748[36];
extern byte g_Dirty_1418465C1;
extern bool g_Active_14C18A00C;
extern Mute *g_Mutes_1634F16F8;
extern size_t g_Count_1634F1700;
char *CopyText_1411BD6D0(char *, const char *, unsigned);
u64 ParseNumber_1411ADDDC(const char *, char **, int);
u64 ParseID_1411ADD28(const char *);
int FriendStatus_14032CD20(u64);
void SetActive_14034DE00(bool);
__declspec(dllimport) int MultiByteToWideChar(u32, u32, const char *, int, wchar_t *, int);
}
}

static FORCEINLINE bool IsMuted(u64 id)
{
    for (size_t i = 0; i < g_Count_1634F1700; ++i)
        if (id == g_Mutes_1634F16F8[i].id)
            return true;
    return false;
}

// @decomp va=0x14034e140 symbol=ReadEntry_14034E140 status=cleaned name=ReadEntry subsys=network
extern "C" DECOMP_NOINLINE void ReadEntry_14034E140(int scratch, Packet *packet, Member *member)
{
    char label[36], name[24], tag[16];
    packet->ReadText(label, sizeof(label));
    *reinterpret_cast<byte *>(&scratch) = packet->Read<byte>();
    packet->ReadText(name, sizeof(name));
    int platform = packet->Read<byte>();
    bool flag = packet->Read<byte>() != 0;
    bool blocked = packet->Read<byte>() != 0;
    int group = packet->Read<byte>();
    char *out = tag;
    while (packet->read != packet->write)
    {
        char ch = packet->Read<char>();
        if (out - tag < 16)
            *out++ = ch;
        if (!ch)
            break;
    }
    byte state = packet->Read<byte>();
    if (packet->read >= packet->write)
        return;
    member->type = *reinterpret_cast<volatile byte *>(&scratch);
    char *labelDest = member->label;
    CopyText_1411BD6D0(labelDest, label, 36);
    labelDest[35] = 0;
    member->id = ParseNumber_1411ADDDC(label, nullptr, 0);
    char *nameDest = member->name;
    CopyText_1411BD6D0(nameDest, name, 24);
    nameDest[23] = 0;
    member->local = strcmp(labelDest, g_Label_16710A748) == 0;
    member->friendStatus = FriendStatus_14032CD20(ParseID_1411ADD28(labelDest)) == 1;
    u64 one;
    _addcarry_u64(0, 1, 0, &one);
    member->flag = flag;
    member->blocked = blocked;
    if (member->group != group)
        g_Dirty_1418465C1 = true;
    member->active = byte(one);
    member->group = group;
    member->last = 0;
    member->platform = platform;
    u64 dest;
    _addcarry_u64(0, u64(member), 0, &dest);
    CopyText_1411BD6D0(reinterpret_cast<Member *>(dest)->tag, tag, one + 15);
    member->tag[15] = 0;
    member->state = state;
    wchar_t *displayDest = member->display;
    const char *text = member->name;
    if (text)
    {
        displayDest[0] = 0;
        MultiByteToWideChar(65001, 0, text, -1, displayDest, 24);
        displayDest[23] = 0;
    }
    member->muted = IsMuted(member->id);
    if (member->local && g_Active_14C18A00C && member->group)
        SetActive_14034DE00(g_Active_14C18A00C);
}

