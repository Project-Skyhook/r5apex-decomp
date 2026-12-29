#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

namespace
{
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
};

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
extern "C" {
extern ConVar* g_Tracking_141871068;
extern int g_Status_1418510E8;
extern double g_LastKeepAlive_1418604A0;
extern bool g_Pending_1418512E8;
double Time_140466C00();
bool WriteFormField_140328590(Buffer*, const char*, const char*);
void Print_14047EEA0(Buffer*, const char*, ...);
void SendTracking_140327BC0(Buffer*);
}
}

extern "C" {
extern ConVar *g_Private_14173D868, *g_Minimum_1418722F8, *g_Playlist_14173E118, *g_Reset_14173E758, *g_Refresh_141736478;
extern char g_Name_14186010C[64];
extern int g_UpdateCount_14185FEFC, g_ChangeNum_14185FEF8, g_PlaylistChanges_14185FF00;
extern int g_Size_1418600C8, g_Flags_14173E108, g_State_14180A128, g_Mode_14180A380;
extern bool g_Ready_1418512EA;
char* CopyText_1411BD6D0(char*, const char*, size_t);
byte PrivateSize_140279B60(const char*);
int PlaylistSize_140331F50(const char*);
const char* CurrentName_140245D50();
void Refresh_1402014C0(const char*, bool);
}

// @decomp va=0x140332070 symbol=UpdatePartyPlaylist_140332070 status=matched name=UpdatePartyPlaylist subsys=network
extern "C" DECOMP_NOINLINE void UpdatePartyPlaylist_140332070(const char* playlist)
{
    if (g_Status_1418510E8 > 0)
    {
        if (*playlist && !strcmp(g_Name_14186010C, "private_match") && g_Private_14173D868->enabled)
            return;
        if (!strcmp(playlist, "private_match"))
        {
            byte minimum = byte(static_cast<volatile ConVar*>(g_Minimum_1418722F8)->enabled);
            byte size = PrivateSize_140279B60(playlist);
            g_Size_1418600C8 = minimum < size ? size : minimum;
            _ReadWriteBarrier();
        }
        else
        {
            int minimum = static_cast<volatile ConVar*>(g_Minimum_1418722F8)->enabled;
            int size = PlaylistSize_140331F50(playlist);
            g_Size_1418600C8 = minimum < size ? size : minimum;
        }
        CopyText_1411BD6D0(g_Name_14186010C, playlist, 64);
        g_Name_14186010C[63] = 0;
        ++g_UpdateCount_14185FEFC;
        const char* current = g_Flags_14173E108 & 0x1000 ? "FCVAR_NEVER_AS_STRING" :
            (g_Playlist_14173E118->text ? g_Playlist_14173E118->text : "");
        if (strcmp(playlist, current))
        {
            ++g_PlaylistChanges_14185FF00;
            g_Ready_1418512EA = false;
            g_Reset_14173E758->methods->SetInt(g_Reset_14173E758, 0);
        }
        if (g_Tracking_141871068->enabled)
        {
            Buffer buffer;
            buffer.data = nullptr;
            buffer.capacity = 0;
            buffer.grow = 0;
            buffer.tabs = 0;
            buffer.getOverflow = GetOverflow_1401F9930;
            buffer.putOverflow = PutOverflow_14047F000;
            buffer.error = 0;
            buffer.flags = 5;
            buffer.swap = buffer.bigEndian = false;
            buffer.get = 0;
            buffer.put = 0;
            buffer.offset = 0;
            buffer.maxPut = -1;
            if (!PutOverflow_14047F000(&buffer, 1))
            {
                byte error;
                _addcarry_u8(0, buffer.error | 1, 0, &error);
                buffer.error = error & ~1;
            }
            else
                buffer.data[-buffer.offset] = 0;
            buffer.maxPut = 0;
            WriteFormField_140328590(&buffer, "trackingContext", "client:Party_UpdatePartyPlaylist");
            WriteFormField_140328590(&buffer, "t_info", "leader_updated_playlist");
            WriteFormField_140328590(&buffer, "t_playlist", playlist);
            s64 value = g_ChangeNum_14185FEF8;
            Print_14047EEA0(&buffer, "--------------0xKhTmLbOuNdArY\r\n");
            Print_14047EEA0(&buffer, "Content-Disposition: form-data; name=\"%s\"\r\n\r\n", "t_changeNum");
            Print_14047EEA0(&buffer, "%lld\r\n", value);
            if (g_Tracking_141871068->enabled)
                SendTracking_140327BC0(&buffer);
            if (buffer.grow >= 0 && buffer.data)
                Memory()->Free(buffer.data);
        }
    }
    g_Playlist_14173E118->methods->SetText(g_Playlist_14173E118, playlist);
    if (g_Refresh_141736478->enabled && (g_State_14180A128 < 2 || (g_State_14180A128 == 8 && g_Mode_14180A380 == 1)))
    {
        const char* name = CurrentName_140245D50();
        if (*name)
            Refresh_1402014C0(name, true);
    }
}
