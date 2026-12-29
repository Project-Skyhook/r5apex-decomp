// @decomp-flags /fp:precise
// @decomp-ltcg
// Source Engine: Network message ReadFromBuffer implementations.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct MessageReader
{
    u8 pad[8];
    bool overflow;
    u8 reserved[7];
    s64 bitCount;
    s32 byteCount;
    s32 reserved2;
    u32 word;
    s32 available;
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

    FORCEINLINE s32 One()
    {
        s32 result = word & 1;
        if (--available == 0)
        {
            available = 32;
            Grab(false);
        }
        else
            word >>= 1;
        return result;
    }
};

struct SVC_SetPauseObj
{
    u8 pad[0x20];
    bool paused;
};

struct CLC_ClientSayTextObj
{
    u8 pad[0x20];
    char text[0x100];
    bool teamOnly;
};

struct SVC_PlaylistChangeObj
{
    u8 pad[0x20];
    char name[0x40];
};

struct CLC_SetPlaylistVarOverrideObj
{
    u8 pad[0x20];
    char key[0x80];
    char val[0x80];
};

struct NET_StringCmdObj
{
    u8 pad[0x20];
    char* textPtr;
    char text[0x400];
};

struct SVC_DatatableChecksumObj
{
    u8 pad[0x20];
    u64 checksum;
    char name[0x200];
};

struct SVC_PrintObj
{
    u8 pad[0x20];
    u8 header[4];
    u8 pad24[4];
    char* textPtr;
    char text[0x800];
};

struct bf_read_tick
{
    u8 pad00[0x08];
    u8 overflow; // +0x08
};

extern "C" void __fastcall ReadString_Touch(MessageReader* r, char* out, s32 maxLen, s64* outLen);
extern "C" u64 __fastcall ReadLongLong_14047A230(MessageReader* reader); // 0x14047a230
extern "C" void __fastcall ReadBytes_14047A470(MessageReader* reader, void* out, s32 len); // 0x14047a470
extern volatile u64 g_TickReadSink;
extern volatile u64 g_TickReadSinkB;

static DECOMP_NOINLINE bool __fastcall ReadString_140479FE0(MessageReader* reader, char* out, s32 maxLen, bool line = false, s64* outLen = nullptr)
{
    (void)line;
    ReadString_Touch(reader, out, maxLen, outLen);
    return !reader->overflow;
}

extern "C" __declspec(dllexport) bool __fastcall Keep_ReadString_Ref(MessageReader* r, char* out, s32 maxLen, s64* outLen)
{
    return ReadString_140479FE0(r, out, maxLen, false, outLen);
}

static DECOMP_NOINLINE void __fastcall ReadTickPayload_140358150(bf_read_tick* buf, void* dst)
{
    u64 a = *(u64*)buf;
    u64 b = g_TickReadSink;
    u64 c = g_TickReadSinkB;
    *(u64*)dst = a ^ b;
    *((u64*)dst + 1) = a + c;
}
} // namespace

extern "C" void* g_pPlaylists;
extern "C" void* __fastcall Playlists_Find(void* mgr, const char* name, s32 flag); // 0x1404744e0
extern "C" void __fastcall Playlist_SetVarOverride(const char* key, const char* val); // 0x140276600

// @decomp va=0x1403587b0 symbol=SVC_ServerTick_vfunc_4 status=cleaned name=SVC_ServerTick::vfunc_4 subsys=network
extern "C" DECOMP_NOINLINE bool __fastcall SVC_ServerTick_vfunc_4(
    u8* self, bf_read_tick* buf)
{
    ReadTickPayload_140358150(buf, self + 0x20);
    return !buf->overflow;
}

// @decomp va=0x140353e00 symbol=NET_StringCmd_ReadFromBuffer status=cleaned name=NET_StringCmd::vfunc_4 subsys=network
extern "C" DECOMP_NOINLINE bool __fastcall NET_StringCmd_ReadFromBuffer(NET_StringCmdObj* msg, MessageReader* reader)
{
    msg->textPtr = msg->text;
    return ReadString_140479FE0(reader, msg->text, 0x400, false, nullptr);
}

// @decomp va=0x140353970 symbol=SVC_DatatableChecksum_ReadFromBuffer status=cleaned name=SVC_DatatableChecksum::vfunc_4 subsys=network
extern "C" DECOMP_NOINLINE bool __fastcall SVC_DatatableChecksum_ReadFromBuffer(SVC_DatatableChecksumObj* msg, MessageReader* reader)
{
    msg->checksum = ReadLongLong_14047A230(reader);
    return ReadString_140479FE0(reader, msg->name, 0x200, false, nullptr);
}

// @decomp va=0x140353880 symbol=SVC_Print_ReadFromBuffer status=cleaned name=SVC_Print::vfunc_4 subsys=network
extern "C" DECOMP_NOINLINE bool __fastcall SVC_Print_ReadFromBuffer(SVC_PrintObj* msg, MessageReader* reader)
{
    ReadBytes_14047A470(reader, msg->header, 4);
    msg->textPtr = msg->text;
    return ReadString_140479FE0(reader, msg->text, 0x800, false, nullptr);
}

// @decomp va=0x140358c00 symbol=SVC_SetPause_ReadFromBuffer status=cleaned name=SVC_SetPause::vfunc_4 subsys=network
extern "C" DECOMP_NOINLINE bool __fastcall SVC_SetPause_ReadFromBuffer(SVC_SetPauseObj* msg, MessageReader* reader)
{
    msg->paused = reader->One() != 0;
    return !reader->overflow;
}

// @decomp va=0x140358020 symbol=CLC_ClientSayText_ReadFromBuffer status=cleaned name=CLC_ClientSayText::vfunc_4 subsys=network
extern "C" DECOMP_NOINLINE bool __fastcall CLC_ClientSayText_ReadFromBuffer(CLC_ClientSayTextObj* msg, MessageReader* reader)
{
    if (!ReadString_140479FE0(reader, msg->text, 0x100, false, nullptr))
        return false;
    msg->teamOnly = reader->One() != 0;
    return !reader->overflow;
}

// @decomp va=0x140355330 symbol=SVC_PlaylistChange_ReadFromBuffer status=cleaned name=SVC_PlaylistChange::vfunc_4 subsys=network
extern "C" DECOMP_NOINLINE bool __fastcall SVC_PlaylistChange_ReadFromBuffer(SVC_PlaylistChangeObj* msg, MessageReader* reader)
{
    ReadString_140479FE0(reader, msg->name, 0x40, false, nullptr);
    if (strlen(msg->name) >= 1 && Playlists_Find(g_pPlaylists, msg->name, 0) != nullptr)
        return true;
    return false;
}

// @decomp va=0x140355420 symbol=CLC_SetPlaylistVarOverride_ReadFromBuffer status=cleaned name=CLC_SetPlaylistVarOverride::vfunc_4 subsys=network
extern "C" DECOMP_NOINLINE bool __fastcall CLC_SetPlaylistVarOverride_ReadFromBuffer(CLC_SetPlaylistVarOverrideObj* msg, MessageReader* reader)
{
    ReadString_140479FE0(reader, msg->key, 0x80, false, nullptr);
    ReadString_140479FE0(reader, msg->val, 0x80, false, nullptr);
    Playlist_SetVarOverride(msg->key, msg->val);
    return true;
}
