// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <windows.h>
#include <cstring>
#include <string.h>

// --- Merged from zqnt_devshot.cpp ---
namespace src_m0 {
namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

struct ProfileEntry
{
    byte reserved[8];
    const char* name;
    int depth;
    byte pad14[4];
    bool nested;
};

struct Profile
{
    struct Methods
    {
        void* reserved[2];
        void (*End)(Profile*);
    }* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" void* g_DevShotEntries_160676EC8;
extern "C" void* g_DevShotStorage_160676ED0;
extern "C" void CloseDevShotOutput_140299500();
extern "C" volatile int g_ProfileEntryCount_16069FA80;
extern "C" ProfileEntry** volatile g_ProfileEntries_16069FA90;
extern "C" Profile g_Profile_1417330E8;

static FORCEINLINE int CompareName(const char* left, const char* right)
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

static DECOMP_NOINLINE int DevShotCompare_140466D30(const char* left, const char* right)
{
    return CompareName(left, right);
}

}

// @decomp va=0x140344460 symbol=DevShotGenerator_Shutdown_140344460 status=cleaned name=DevShotGenerator_Shutdown subsys=network
extern "C" DECOMP_NOINLINE void DevShotGenerator_Shutdown_140344460()
{
    constexpr const char* scopeName = "DevShotGenerator_Shutdown()";
    auto* allocator = g_Allocator_14D40B538;
    auto* entries = g_DevShotEntries_160676EC8;
    if (!allocator)
    {
        allocator = GetAllocator_140462930();
        g_Allocator_14D40B538 = allocator;
    }
    allocator->methods->Free(allocator, entries);
    allocator = g_Allocator_14D40B538;
    auto* storage = g_DevShotStorage_160676ED0;
    if (!allocator)
    {
        allocator = GetAllocator_140462930();
        g_Allocator_14D40B538 = allocator;
    }
    allocator->methods->Free(allocator, storage);
    CloseDevShotOutput_140299500();

    int count = g_ProfileEntryCount_16069FA80;
    if (count)
    {
        int i = 0;
        if (count > 0)
        {
            ProfileEntry* entry;
            int depth;
            auto* cursor = g_ProfileEntries_16069FA90;
            do
            {
                entry = *cursor;
                depth = _mm_cvtsi128_si32(_mm_cvtsi32_si128(entry->depth));
                if (depth)
                    break;
                ++i;
                ++cursor;
            } while (i < count);

            if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(depth)) && DevShotCompare_140466D30(entry->name, scopeName) && !entry->nested)
            {
                static_cast<volatile ProfileEntry*>(entry)->nested = true;
                count = g_ProfileEntryCount_16069FA80;
            }
        }

        if (count > 0)
        {
            auto* cursor = g_ProfileEntries_16069FA90;
            for (int j = 0; j < count; ++j, ++cursor)
            {
                auto* profile = *cursor;
                if (!CompareName(profile->name, scopeName))
                {
                    --profile->depth;
                    break;
                }
            }
        }
    }
    g_Profile_1417330E8.methods->End(&g_Profile_1417330E8);
}


extern "C" __declspec(dllexport) int DevShotCompareNames(const char* a, const char* b)
{
    return DevShotCompare_140466D30(a, b);
}
} // namespace src_m0

// --- Merged from zqnt_directory.cpp ---
namespace src_m1 {
// Network directory update.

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
} // namespace src_m1

// --- Merged from zqnt_fields.cpp ---
namespace src_m2 {
// Network: implements ReadMessageFields, ReadVariant.

static const u32 g_BitMasks_141314490[] = {
    0x0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff,
    0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x7fff, 0xffff,
    0x1ffff, 0x3ffff, 0x7ffff, 0xfffff, 0x1fffff, 0x3fffff, 0x7fffff, 0xffffff,
    0x1ffffff, 0x3ffffff, 0x7ffffff, 0xfffffff, 0x1fffffff, 0x3fffffff, 0x7fffffff, 0xffffffff
};

struct MessageReader
{
    byte pad[8];
    bool overflow;
    byte reserved[7];
    s64 bitCount;
    int byteCount, reserved2;
    u32 word;
    int available;
    const u32* next;
    const u32* end;
    const u32* start;

    FORCEINLINE s64 Position() const
    {
        if (!start) return 0;
        s64 bits = 8 * ((byteCount & 3) + (next - start) * 4 - 4) + (32 - available);
        return bits < bitCount ? bits : bitCount;
    }

    FORCEINLINE void Grab(bool immediate)
    {
        if (next == end)
        {
            available = 1;
            word = 0;
            ++next;
            if (immediate) overflow = true;
        }
        else if (next > end)
        {
            if (!overflow) overflow = true;
            word = 0;
        }
        else
            word = *next++;
    }

    FORCEINLINE int One()
    {
        int result = word & 1;
        if (--available == 0)
        {
            available = 32;
            Grab(false);
        }
        else
            word >>= 1;
        return result;
    }

    FORCEINLINE u32 Read(int bits)
    {
        if (available >= bits)
        {
            u32 result = word & g_BitMasks_141314490[bits];
            available -= bits;
            if (available)
                word >>= bits;
            else
            {
                available = 32;
                Grab(false);
            }
            return result;
        }
        else
        {
            u32 result = word;
            bits -= available;
            Grab(true);
            if (overflow)
                return 0;
            result |= (word & g_BitMasks_141314490[bits]) << available;
            available = 32 - bits;
            word >>= bits;
            return result;
        }
    }
};


extern "C" {
static DECOMP_NOINLINE bool BitRead_ReadString(MessageReader* reader, char* output, int capacity, bool, int* length)
{
    bool truncated = false;
    int count = 0;
    while (char c = char(reader->Read(8)))
    {
        if (count < capacity - 1)
            output[count++] = c;
        else
            truncated = true;
    }
    output[count] = 0;
    if (length)
        *length = count;
    return !reader->overflow && !truncated;
}

}

struct MessageFields
{
    byte header[32];
    int fields[4];
    char text[256];
};

// @decomp va=0x140351eb0 symbol=ReadMessageFields_140351EB0 status=cleaned name=ReadMessageFields subsys=network
extern "C" DECOMP_NOINLINE bool ReadMessageFields_140351EB0(MessageFields* msg, MessageReader* reader)
{
    msg->fields[2] = reader->Read(32);
    msg->fields[0] = reader->Read(32);
    msg->fields[1] = reader->Read(32);
    msg->fields[3] = reader->Read(32);
    BitRead_ReadString(reader, msg->text, 256, false, nullptr);
    return !reader->overflow;
}

struct VariantMessage
{
    byte header[32];
    s64 index;
    int type;
    union
    {
        bool flag;
        int number;
        float real;
        const char* string;
        byte character;
    } value;
    char text[256];
};

// @decomp va=0x140355c50 symbol=ReadVariant_140355C50 status=cleaned name=ReadVariant subsys=network
extern "C" DECOMP_NOINLINE bool ReadVariant_140355C50(VariantMessage* msg, MessageReader* reader)
{
    msg->index = short(reader->Read(16));
    msg->type = byte(reader->Read(8));
    switch (msg->type)
    {
    case 0:
        msg->value.flag = reader->One() != 0;
        break;
    case 1:
        msg->value.number = reader->Read(32);
        break;
    case 2:
    {
        unsigned bits = reader->Read(32);
        msg->value.real = *reinterpret_cast<float*>(&bits);
        break;
    }
    case 3:
        BitRead_ReadString(reader, msg->text, 256, false, nullptr);
        msg->value.string = msg->text;
        break;
    case 4:
        msg->value.character = byte(reader->Read(8));
        break;
    default:
        return false;
    }
    return true;
}

// Keep the shared string reader callable with variable capacities and lengths.
extern "C" DECOMP_NOINLINE __declspec(dllexport) bool ReadFieldString(MessageReader* reader, char* dest, int size, int* length)
{
    return BitRead_ReadString(reader, dest, size, false, length);
}
} // namespace src_m2

// --- Merged from zqnt_fsclose.cpp ---
namespace src_m3 {
namespace
{
struct ProfileEntry
{
    byte reserved[8];
    const char* name;
    int depth;
    byte pad14[4];
    bool nested;
};
struct MaterialSystem
{
    struct Methods
    {
        void* reserved[0x88 / 8];
        void (*Shutdown)(MaterialSystem*);
        void* reserved1[(0x400 - 0x90) / 8];
        void (*RunOnRenderThread)(MaterialSystem*, void (*)());
    }* methods;
};
struct WindowSystem
{
    struct Methods
    {
        void* reserved[9];
        void (*Destroy)(WindowSystem*, void**);
    }* methods;
};
struct Client
{
    struct Methods
    {
        void* reserved;
        void (*Close)(Client*);
    }* methods;
};
extern "C" MaterialSystem* g_MaterialSystem_14D40B378;
extern "C" WindowSystem* g_Windows_14D40B350;
extern "C" Client g_Client_14180A080;
extern "C" void* g_MainWindowState_14B383388;
extern "C" HWND g_MainWindow_141741E60;
extern "C" HINSTANCE g_AppInstance_141741E68;
extern "C" bool g_ExternalWindow_141741E8A;
extern "C" void* g_RenderWindow_141741E98;
extern "C" volatile int g_ProfileEntryCount_16069FA80;
extern "C" ProfileEntry** volatile g_ProfileEntries_16069FA90;
extern "C" void FlushRenderWindow_1402803A0();
extern "C" void CGame_DetachFromWindow_140299470();

static FORCEINLINE int CompareName(const char* left, const char* right)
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

static DECOMP_NOINLINE int FileSystemCompare_140466D30(const char* left, const char* right)
{
    return CompareName(left, right);
}

}

// @decomp va=0x140343be0 symbol=ShutdownGameFileSystem_140343BE0 status=cleaned name=ShutdownGameFileSystem subsys=network
extern "C" DECOMP_NOINLINE void ShutdownGameFileSystem_140343BE0()
{
    if (g_MainWindowState_14B383388)
    {
        g_MaterialSystem_14D40B378->methods->RunOnRenderThread(g_MaterialSystem_14D40B378, FlushRenderWindow_1402803A0);
        if (!g_ExternalWindow_141741E8A)
        {
            CGame_DetachFromWindow_140299470();
            if (g_MainWindow_141741E60)
            {
                DestroyWindow(g_MainWindow_141741E60);
                g_MainWindow_141741E60 = nullptr;
            }
            UnregisterClassW(L"Respawn001", g_AppInstance_141741E68);
        }
        else
        {
            g_MainWindow_141741E60 = nullptr;
            g_ExternalWindow_141741E8A = false;
        }
    }

    if (g_RenderWindow_141741E98)
        g_Windows_14D40B350->methods->Destroy(g_Windows_14D40B350, &g_RenderWindow_141741E98);
    g_AppInstance_141741E68 = nullptr;
    g_MaterialSystem_14D40B378->methods->Shutdown(g_MaterialSystem_14D40B378);

    constexpr const char* scopeName = "COM_ShutdownFileSystem()";
    int count = g_ProfileEntryCount_16069FA80;
    if (count)
    {
        int i = 0;
        if (count > 0)
        {
            ProfileEntry* entry;
            int depth;
            auto* cursor = g_ProfileEntries_16069FA90;
            do
            {
                entry = *cursor;
                depth = _mm_cvtsi128_si32(_mm_cvtsi32_si128(entry->depth));
                if (depth)
                    break;
                ++i;
                ++cursor;
            } while (i < count);

            if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(depth)) && FileSystemCompare_140466D30(entry->name, scopeName) && !entry->nested)
            {
                static_cast<volatile ProfileEntry*>(entry)->nested = true;
                count = g_ProfileEntryCount_16069FA80;
            }
        }

        if (count > 0)
        {
            auto* cursor = g_ProfileEntries_16069FA90;
            for (int j = 0; j < count; ++j, ++cursor)
            {
                auto* profile = *cursor;
                if (!CompareName(profile->name, scopeName))
                {
                    --profile->depth;
                    break;
                }
            }
        }
    }
    return g_Client_14180A080.methods->Close(&g_Client_14180A080);
}

extern "C" __declspec(dllexport) int FileSystemCompareNames(const char* a, const char* b)
{
    return FileSystemCompare_140466D30(a, b);
}
} // namespace src_m3

// --- Merged from zqnt_member.cpp ---
namespace src_m4 {
namespace
{
struct ConVar
{
    struct Methods
    {
        void* pad[14];
        void (*SetText)(ConVar*, const char*);
        void* reserved;
        void (*SetInt)(ConVar*, int);
    }* methods;
    byte pad[80];
    const char* text;
    byte tail[12];
    int enabled;
};
struct Member
{
    bool active;
    byte reserved[0x11f];
    char name[0xb8];
};
struct Join { bool pending, failed, ready; };
// The shared join request reserves the fifth argument slot.
struct Unused {};
extern "C" {
extern ConVar *g_Clear_141872B18, *g_Reset_14173E758, *g_Config_1418707A8, *g_First_141742488, *g_Second_1418404F8;
extern int g_ConfigFlags_141870798, g_FirstFlags_141742478, g_SecondFlags_1418404E8;
extern byte g_Search_14B37C530[452];
extern bool g_Active_1418512E7;
extern int g_Party_1418510E8;
extern Join g_Join_141845E62;
extern u64 g_Changes_14185FEF8;
extern char g_Error_1418463C1[512], g_ID_16710A748[];
extern Member g_Members_1418512F8[128];
void UpdatePartySearchStatus_140332360(const void*);
void LeaveParty_140333E20(int*, bool);
void Disconnect_140334430();
char* CopyText_1411BD6D0(char*, const char*, size_t);
void Notify_140275880(const char*, const char*, const char**, int);
void JoinMember(const char*, const char*, const char*, const char*, byte, const char*, const char*);
static DECOMP_NOINLINE void JoinMember_1403334C0(const char* id, const char* first, const char* second,
    const char* name, Unused, byte mode, const char* arg1, const char* arg2)
{
    JoinMember(id, first, second, name, mode, arg1, arg2);
}
}
extern "C" __declspec(dllexport) void Party_SubmitJoin(const char* id, const char* first, const char* second,
    const char* name, byte mode, const char* arg1, const char* arg2)
{
    JoinMember_1403334C0(id, first, second, name, {}, mode, arg1, arg2);
}

static FORCEINLINE const char* ConfigText()
{
    const char* text = g_Config_1418707A8->text;
    u64 address = reinterpret_cast<u64>(text ? text : "");
    return reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(address)));
}

static FORCEINLINE const char* Text(ConVar* var, int flags)
{
    if (flags & 0x1000)
        return "FCVAR_NEVER_AS_STRING";
    return var->text ? var->text : "";
}
}

// @decomp va=0x1403338c0 symbol=RequestMember_1403338C0 status=cleaned name=RequestMember subsys=network
extern "C" DECOMP_NOINLINE void RequestMember_1403338C0(const char* name, byte mode, const char* a, const char* b)
{
    g_Clear_141872B18->methods->SetInt(g_Clear_141872B18, 0);
    g_Reset_14173E758->methods->SetInt(g_Reset_14173E758, 0);
    memset(g_Search_14B37C530, 0, sizeof(g_Search_14B37C530));
    UpdatePartySearchStatus_140332360(g_Search_14B37C530);
    if (g_Active_1418512E7)
        LeaveParty_140333E20(&g_Party_1418510E8, true);
    Disconnect_140334430();
    g_Join_141845E62.pending = true;
    g_Join_141845E62.failed = false;
    g_Changes_14185FEF8 = 0;
    g_Join_141845E62.ready = false;
    if (!(g_ConfigFlags_141870798 & 0x1000) && !*ConfigText())
    {
        CopyText_1411BD6D0(g_Error_1418463C1, "#PARTY_JOIN_FAILED", 512);
        g_Error_1418463C1[511] = 0;
        g_Join_141845E62.failed = true;
        return;
    }
    const char* first = Text(g_First_141742488, g_FirstFlags_141742478);
    const char* second = Text(g_Second_1418404F8, g_SecondFlags_1418404E8);
    JoinMember_1403334C0(g_ID_16710A748, first, second, name, {}, mode, a, b);
    const char* members[128];
    int count = 0;
    int i = 0;
    const char** dest = members;
    for (; i < 128 && g_Members_1418512F8[i].active; ++i)
    {
        _addcarry_u32(0, count, 1, reinterpret_cast<unsigned*>(&count));
        *dest++ = g_Members_1418512F8[i].name;
    }
    Notify_140275880("request_member", name, members, count);
}
} // namespace src_m4

// --- Merged from zqnt_menu.cpp ---
namespace src_m5 {
// Reads a SVC_Menu message type, length, and KeyValues payload from a bit-stream reader.

static const u32 g_BitMasks_141314490[] = {
    0x0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff,
    0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x7fff, 0xffff,
    0x1ffff, 0x3ffff, 0x7ffff, 0xfffff, 0x1fffff, 0x3fffff, 0x7fffff, 0xffffff,
    0x1ffffff, 0x3ffffff, 0x7ffffff, 0xfffffff, 0x1fffffff, 0x3fffffff, 0x7fffffff, 0xffffffff
};

struct MessageReader
{
    void* vtable;
    bool overflow;
    byte reserved[7];
    s64 bitCount;
    int byteCount, reserved2;
    u32 word;
    int available;
    const u32* next;
    const u32* end;
    const u32* start;

    FORCEINLINE void Grab(bool immediate)
    {
        if (next == end)
        {
            available = 1;
            word = 0;
            ++next;
            if (immediate) overflow = true;
        }
        else if (next > end)
        {
            if (!overflow) overflow = true;
            word = 0;
        }
        else
            word = *next++;
    }

    FORCEINLINE u32 Read(int bits)
    {
        if (available >= bits)
        {
            u32 result = word & g_BitMasks_141314490[bits];
            available -= bits;
            if (available)
                word = bits == 32 ? 0 : word >> bits;
            else
            {
                available = 32;
                Grab(false);
            }
            return result;
        }
        else
        {
            u32 result = word;
            bits -= available;
            Grab(true);
            if (overflow)
                return 0;
            result |= (word & g_BitMasks_141314490[bits]) << available;
            available = 32 - bits;
            word >>= bits;
            return result;
        }
    }
};

namespace
{
struct KeyValues
{
    unsigned symbol : 24;
    unsigned low : 8;
    char* text;
    wchar_t* wide;
    union { s64 value; int number; };
    size_t reserved;
    union
    {
        unsigned flags;
        struct
        {
            byte type, options;
            u16 high;
        };
    };
    KeyValues* peer;
    KeyValues* child;
    KeyValues* chain;
    size_t extra;
};
static_assert(sizeof(KeyValues) == 80, "KeyValues layout");
struct KeySystem
{
    struct Methods
    {
        void* reserved;
        KeyValues* (*Alloc)(KeySystem*, size_t);
        void (*Free)(KeySystem*, KeyValues*);
        void* slot3;
        const char* (*Name)(KeySystem*, int);
        void* slots[5];
        int (*GetSymbol)(KeySystem*, int*, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_Keys_141F105C0;
extern "C" void Destroy_140473210(KeyValues*);

static FORCEINLINE KeyValues* NewKey(const char* name)
{
    KeyValues* key = g_Keys_141F105C0.methods->Alloc(&g_Keys_141F105C0, sizeof(KeyValues));
    if (key)
    {
        key->symbol = 0;
        reinterpret_cast<byte*>(key)[3] = 0;
        key->type = 0;
        key->options = 0;
        key->high = 0;
        key->child = nullptr;
        key->peer = nullptr;
        key->chain = nullptr;
        key->text = nullptr;
        key->wide = nullptr;
        key->value = 0;
        int symbol = -1;
        int code = g_Keys_141F105C0.methods->GetSymbol(&g_Keys_141F105C0, &symbol, name, true);
        key->symbol = symbol;
        reinterpret_cast<byte*>(key)[3] = byte(code);
        key->high = u16(code >> 8);
    }
    else
        key = nullptr;
    return key;
}

struct Buffer
{
    byte* data;
    ptrdiff_t capacity, grow, get, put;
    byte error, flags;
    int tabs;
    ptrdiff_t maxPut, offset;
    bool (*getOverflow)(Buffer*, ptrdiff_t);
    bool (*putOverflow)(Buffer*, ptrdiff_t);

    unsigned swap : 1;
    unsigned bigEndian : 1;

    FORCEINLINE bool CheckPut(ptrdiff_t size)
    {
        if ((error & 1) || (flags & 8))
            return false;
        if (put < offset || capacity < put - offset + size)
        {
            if (!putOverflow(this, size))
            {
                error |= 1;
                return false;
            }
        }
        return true;
    }

    FORCEINLINE void Terminate(ptrdiff_t end)
    {
        if (end > maxPut)
        {
            if (!(flags & 8) && !(error & 1))
            {
                if (CheckPut(1))
                    *(reinterpret_cast<byte*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)data - offset))) + end) = 0;
                else
                    error &= ~1;
            }
            maxPut = end;
        }
    }
};
}
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_MemAlloc_14D40B538;
}

extern "C" bool GetOverflow_1401F9930(Buffer*, ptrdiff_t);
extern "C" bool PutOverflow_14047F000(Buffer*, ptrdiff_t);

extern "C" {
static DECOMP_NOINLINE Buffer* InitBuffer_14047DAB0(Buffer* b, ptrdiff_t, ptrdiff_t size, int flags)
{
    b->data = nullptr;
    b->capacity = size;
    b->grow = 0;
    if (size)
        b->data = static_cast<byte*>(Memory()->Alloc(size));
    b->error = 0;
    _ReadWriteBarrier();
    b->swap = false;
    b->bigEndian = false;
    b->get = 0;
    b->put = 0;
    b->tabs = 0;
    b->offset = 0;
    b->flags = byte(flags);
    if (size && !(flags & 8))
    {
        b->maxPut = -1;
        b->Terminate(0);
    }
    else
        b->maxPut = 0;
    b->getOverflow = GetOverflow_1401F9930;
    b->putOverflow = PutOverflow_14047F000;
    return b;
}
}

extern "C" void ReadBits_14047A470(MessageReader*, void*, int);
extern "C" bool ReadBinary_1404773D0(KeyValues*, Buffer*);

struct MenuMessage
{
    byte header[32];
    KeyValues* data;
    int type, length;
};

// @decomp va=0x14035c390 symbol=ReadMenu_14035C390 status=cleaned name=SVC_Menu::ReadFromBuffer subsys=network
extern "C" DECOMP_NOINLINE bool ReadMenu_14035C390(MenuMessage* msg, MessageReader* reader)
{
    msg->type = short(reader->Read(16));
    msg->length = reader->Read(16);
    Buffer b;
    InitBuffer_14047DAB0(&b, 0, msg->length, 0);
    ReadBits_14047A470(reader, b.data, msg->length * 8);
    ptrdiff_t length = msg->length;
    b.putOverflow(&b, ~length);
    b.put = length;
    b.Terminate(length);
    if (auto* old = msg->data)
    {
        Destroy_140473210(old);
        g_Keys_141F105C0.methods->Free(&g_Keys_141F105C0, old);
    }
    msg->data = NewKey("menu");
    ReadBinary_1404773D0(msg->data, &b);
    bool success = !reader->overflow;
    if (b.grow >= 0 && b.data)
        Memory()->Free(b.data);
    return success;
}

extern "C" __declspec(dllexport) Buffer* InitMenuBuffer(Buffer* buffer, ptrdiff_t length, int flags)
{
    return InitBuffer_14047DAB0(buffer, 0, length, flags);
}
} // namespace src_m5

// --- Merged from zqnt_message_blocks.cpp ---
namespace src_m6 {
// Network: WriteToBuffer serializers for fixed-width CLC_ and SVC_ message blocks.

namespace
{
struct Writer
{
    unsigned* data;
    int bytes, bits, position;
    bool overflow;
};

extern "C" unsigned g_WriteMasks_14D40D6A0[32][33];

// The range-check arguments are unused for fixed-width message fields.
extern "C" {
static DECOMP_NOINLINE void WriteCheckedBits_1401F9620(Writer* writer, unsigned value, int bits, bool checkRange = false, const char* field = nullptr)
{
    if (writer->position + bits > writer->bits)
    {
        writer->position = writer->bits;
        writer->overflow = true;
        return;
    }
    unsigned word = writer->position >> 5;
    unsigned offset = writer->position & 31;
    unsigned& dest = writer->data[word];
    dest &= g_WriteMasks_14D40D6A0[offset][bits];
    dest |= value << offset;
    int available = 32 - offset;
    if (available < bits)
    {
        ++word;
        unsigned& next = writer->data[word];
        next &= g_WriteMasks_14D40D6A0[0][bits - available];
        next |= value >> available;
    }
    writer->position += bits;
}
}

extern "C" void WriteSigned_14046D090(Writer*, int, int);

extern "C" bool WriteString_14046DE30(Writer*, const char*);
extern "C" bool WriteBits_14046D130(Writer*, const void*, size_t);

struct Block
{
    byte header[32];
    int type, length;
    byte reserved[64];
    void* data;
    int capacity, bits, position;
};

struct Sounds
{
    byte header[36];
    int length, count;
    byte reserved[68];
    void* data;
    int capacity, bits, position;
};

struct Token
{
    byte header[32];
    void* data;
    byte storage[1024];
    u32 size;
};

struct Checksum
{
    byte header[32];
    u64 value;
    char name[1];
};

template<typename T>
struct Value
{
    byte header[32];
    T value;
};
}

// @decomp va=0x1403522f0 symbol=CLC_LoadingProgress_Write_3522F0 status=cleaned name=CLC_LoadingProgress::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool CLC_LoadingProgress_Write_3522F0(Value<int>* msg, Writer* writer)
{
    WriteCheckedBits_1401F9620(writer, msg->value, 8);
    return !writer->overflow;
}

// @decomp va=0x140353c00 symbol=CLC_GamepadMsg_Write_353C00 status=cleaned name=CLC_GamepadMsg::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool CLC_GamepadMsg_Write_353C00(Value<byte>* msg, Writer* writer)
{
    WriteCheckedBits_1401F9620(writer, msg->value, 8);
    return !writer->overflow;
}

// @decomp va=0x1403562d0 symbol=SVC_PersistenceNotifySaved_Write_3562D0 status=cleaned name=SVC_PersistenceNotifySaved::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool SVC_PersistenceNotifySaved_Write_3562D0(Value<int>* msg, Writer* writer)
{
    WriteCheckedBits_1401F9620(writer, msg->value, 16);
    return true;
}

// @decomp va=0x140353910 symbol=SVC_DatatableChecksum_Write_353910 status=cleaned name=SVC_DatatableChecksum::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool SVC_DatatableChecksum_Write_353910(Checksum* msg, Writer* writer)
{
    u64 value = msg->value;
    const volatile u32* words = reinterpret_cast<const u32*>(&value);
    WriteCheckedBits_1401F9620(writer, static_cast<u32>(value), 32);
    WriteCheckedBits_1401F9620(writer, words[1], 32);
    return WriteString_14046DE30(writer, msg->name);
}

// @decomp va=0x1403551c0 symbol=SVC_UseCachedPersistenceDefFile_Write_3551C0 status=cleaned name=SVC_UseCachedPersistenceDefFile::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool SVC_UseCachedPersistenceDefFile_Write_3551C0(Value<u64>* msg, Writer* writer)
{
    u64 value = msg->value;
    const volatile u32* words = reinterpret_cast<const u32*>(&value);
    WriteCheckedBits_1401F9620(writer, static_cast<u32>(value), 32);
    WriteCheckedBits_1401F9620(writer, words[1], 32);
    return true;
}

// @decomp va=0x1403524e0 symbol=CLC_PersistenceClientToken_Write_3524E0 status=cleaned name=CLC_PersistenceClientToken::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool CLC_PersistenceClientToken_Write_3524E0(Token* msg, Writer* writer)
{
    WriteCheckedBits_1401F9620(writer, msg->size, 16);
    WriteBits_14046D130(writer, msg->data, size_t(msg->size) * 8);
    return !writer->overflow;
}

// @decomp va=0x140358810 symbol=SVC_UserMessage_Write_358810 status=cleaned name=SVC_UserMessage::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool SVC_UserMessage_Write_358810(Block* msg, Writer* writer)
{
    msg->length = msg->position;
    WriteCheckedBits_1401F9620(writer, msg->type, 8);
    WriteCheckedBits_1401F9620(writer, msg->length, 12);
    return WriteBits_14046D130(writer, msg->data, msg->length);
}

// @decomp va=0x14035a280 symbol=SVC_Sounds_Write_35A280 status=cleaned name=SVC_Sounds::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool SVC_Sounds_Write_35A280(Sounds* msg, Writer* writer)
{
    msg->length = msg->position;
    WriteSigned_14046D090(writer, msg->count, 32);
    WriteCheckedBits_1401F9620(writer, msg->length, 8);
    return WriteBits_14046D130(writer, msg->data, msg->length);
}
} // namespace src_m6

// --- Merged from zqnt_message_end.cpp ---
namespace src_m7 {
// Network: finalizes and dispatches the active filtered user message.

struct Filter
{
    bool (**vtable)(Filter*);
};

struct BitWriter
{
    byte pad[16];
    int position;
    bool overflow;
    byte reserved[11];
    byte debugName[16];
};

struct UserMessage
{
    void* vtable;
    int flags;
    byte reserved[20];
    int type;
    byte pad[0x44];
    BitWriter writer;
};

struct MessageState
{
    Filter* filter;
    bool reliable;
    UserMessage* current;
    int count;
    bool active;
    int index;
    void* data;
    UserMessage message;
};

extern "C" MessageState g_State_141843660;
extern "C" void Warning_140295820(const char*, ...);

struct ServerDLL
{
    bool (**vtable)(ServerDLL*, int, char*, int, int*);
};

extern "C" ServerDLL* g_ServerDLL_141732048;
extern "C" byte g_Server_16073AE00[];
extern "C" void SendFiltered_140312760(int, UserMessage*, Filter*);
extern "C" void SendAll_140312470(void*, UserMessage*, bool, bool);

// @decomp va=0x140314760 symbol=MessageEnd_140314760 status=cleaned name=MessageEnd subsys=network
extern "C" DECOMP_NOINLINE void MessageEnd_140314760(void*)
{
    auto& state = g_State_141843660;
    if (!state.active)
    {
        Warning_140295820("MESSAGE_END called with no active message\n");
        return;
    }

    if (state.current == &state.message)
    {
        char name[256];
        int size = -1;
        if (g_ServerDLL_141732048->vtable[20](g_ServerDLL_141732048, state.message.type, name, sizeof(name), &size))
        {
            int bytes = (state.message.writer.position + 7) >> 3;
            if (size == -1)
            {
                if (bytes <= 511)
                    goto valid;
                goto finish;
            }
            else if (size != bytes)
                goto finish;
valid:
            if (bytes >= 0)
            {
                if (state.filter)
                    SendFiltered_140312760(size, state.current, state.filter);
                else
                    SendAll_140312470(g_Server_16073AE00, state.current, true, state.reliable);
            }
        }
    }

finish:
    state.index = -1;
    state.current = nullptr;
    state.data = nullptr;
    state.active = false;
    state.count = 0;
    state.reliable = false;
    state.filter = nullptr;
}
} // namespace src_m7
