// Dispatch directory and voice updates.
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
        int n = size; if (n > capacity) n = capacity;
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
struct Setting { void **methods; };
extern "C"
{
extern char g_Expected_16710A7F8[64], g_Current_14C11DF1C[64];
extern int g_State_14C11DC50;
extern bool g_Enabled_141845E60, g_Ready_14C18A004, g_Dirty_141845E61;
extern byte g_Mode_14C18A006, g_Selected_14C18A007;
extern Setting *g_Setting_141875098;
char *CopyText_1411BD6D0(char *, const char *, size_t);
void UpdateDirectory_14034E570(Packet *);
void ReadVoicePacket_14034E7B0(Packet *);
void ResetDirectory_14034BFF0();
void SetActive_14034DE00(bool);
}
}

static FORCEINLINE bool SameName(const char *text)
{
    s64 left = 64;
    size_t i = 0;
    do
    {
        char ch = text[i];
        --left;
        if (ch != g_Expected_16710A7F8[i])
            return false;
        if (!ch)
            return true;
        ++i;
    } while (left > 0);
    return true;
}

// @decomp va=0x14034ea80 symbol=DispatchDirectory_14034EA80 status=cleaned name=DispatchDirectory subsys=network
extern "C" DECOMP_NOINLINE void DispatchDirectory_14034EA80(Packet *packet)
{
    for (int end = _mm_cvtsi128_si32(_mm_cvtsi32_si128(packet->write)); packet->read < end; end = _mm_cvtsi128_si32(_mm_cvtsi32_si128(packet->write)))
    {
        if (packet->Read<byte>() != 13)
            break;
        switch (packet->Read<byte>())
        {
        case 127:
        {
            char name[64];
            packet->ReadText(name, sizeof(name));
            if (SameName(name))
            {
                g_State_14C11DC50 = 2;
                CopyText_1411BD6D0(g_Current_14C11DF1C, name, 64);
                g_Current_14C11DF1C[63] = 0;
                g_Ready_14C18A004 = true;
                SetActive_14034DE00(g_Enabled_141845E60);
            }
            break;
        }
        case 128:
            UpdateDirectory_14034E570(packet);
            break;
        case 129:
            ReadVoicePacket_14034E7B0(packet);
            break;
        case 130:
            if (g_State_14C11DC50 > 1)
            {
                g_State_14C11DC50 = 1;
                ResetDirectory_14034BFF0();
            }
            break;
        case 136:
        {
            int selected = packet->Read<byte>();
            Setting *setting = g_Setting_141875098;
            reinterpret_cast<void (*)(Setting *, int)>(setting->methods[16])(setting, selected);
            g_Selected_14C18A007 = byte(selected);
            g_Dirty_141845E61 = true;
            byte mode = g_Mode_14C18A006;
            if (mode == selected) mode = 2;
            g_Mode_14C18A006 = byte(mode);
        }
        case 131: _ReadBarrier(); break;
        }
    }
}
