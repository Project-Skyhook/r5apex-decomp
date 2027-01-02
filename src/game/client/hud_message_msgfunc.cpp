// @decomp-ltcg
// Source Engine: CHudMessage::MsgFunc_HudMsg network message handler.

#include "tier0/platform.h"

namespace HudMessageRead
{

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
            if (immediate)
                overflow = true;
        }
        else if (next > end)
        {
            if (!overflow)
                overflow = true;
            word = 0;
        }
        else
        {
            word = *next++;
        }
    }

    FORCEINLINE u32 ReadUBitLong(s32 bits)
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

    FORCEINLINE u8 ReadByte()
    {
        return static_cast<u8>(ReadUBitLong(8));
    }

    FORCEINLINE float ReadFloat()
    {
        union { u32 u; float f; } v;
        v.u = ReadUBitLong(32);
        return v.f;
    }
};

struct ClientTextMessage
{
    s32 effect;           // +0x00
    u8 r1, g1, b1, a1;    // +0x04..+0x07
    u8 r2, g2, b2, a2;    // +0x08..+0x0b
    float x;              // +0x0c
    float y;              // +0x10
    float fadein;         // +0x14
    float fadeout;        // +0x18
    float holdtime;       // +0x1c
    float fxtime;         // +0x20
    u8 pad24[0x0c];
    const char* pName;    // +0x30
    char* pMessage;       // +0x38
};

struct EngineClientVtbl
{
    u8 pad00[0xd8];
    ClientTextMessage* (*TextMessageGet)(void*, s32); // +0xd8
};
struct EngineClient
{
    EngineClientVtbl* vtbl;
};

struct GlobalVars
{
    u8 pad00[0x10];
    float curtime; // +0x10
};

struct PanelVtbl
{
    u8 pad00[0x130];
    void (*SetVisible)(void*, bool); // +0x130
};
struct Panel
{
    PanelVtbl* vtbl;
};

struct HudMessage
{
    u8 pad00[0x50];
    Panel m_Panel;                        // +0x50
    u8 pad58[0x280];
    ClientTextMessage* m_pMessages[32];   // +0x2d8
    float m_flMessageTime[34];            // +0x3d8
    float m_flLastTime;                   // +0x460
    u8 pad464[0x5c];
    bool m_bActive;                       // +0x4c0
};

extern "C"
{
extern EngineClient* g_EngineClient_14D415040;
extern GlobalVars* g_Globals_14171F448;
}

static DECOMP_NOINLINE bool ReadString_140479FE0(MessageReader* reader, char* output, int capacity, bool, int* length)
{
    bool truncated = false;
    int count = 0;
    while (char c = char(reader->ReadByte()))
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

} // namespace HudMessageRead

using namespace HudMessageRead;

extern "C" __declspec(dllexport) bool __fastcall HudMessage_ReadString(MessageReader* r, char* out, s32 maxLen, int* outLen)
{
    if (!r || !out || maxLen <= 0)
        return false;
    return ReadString_140479FE0(r, out, maxLen, false, outLen);
}

// @decomp va=0x1407271f0 symbol=CHudMessage_MsgFunc_HudMsg_1407271F0 status=cleaned name=sub_1407271f0 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHudMessage_MsgFunc_HudMsg_1407271F0(HudMessage* self, MessageReader* reader)
{
    s32 channel = reader->ReadByte();
    ClientTextMessage* msg = g_EngineClient_14D415040->vtbl->TextMessageGet(g_EngineClient_14D415040, channel);
    if (msg && msg->pMessage)
    {
        msg->x = reader->ReadFloat();
        msg->y = reader->ReadFloat();
        msg->r1 = reader->ReadByte();
        msg->g1 = reader->ReadByte();
        msg->b1 = reader->ReadByte();
        msg->a1 = reader->ReadByte();
        msg->r2 = reader->ReadByte();
        msg->g2 = reader->ReadByte();
        msg->b2 = reader->ReadByte();
        msg->a2 = reader->ReadByte();
        msg->effect = reader->ReadByte();
        msg->fadein = reader->ReadFloat();
        msg->fadeout = reader->ReadFloat();
        msg->holdtime = reader->ReadFloat();
        msg->fxtime = reader->ReadFloat();
        msg->pName = "";
        ReadString_140479FE0(reader, msg->pMessage, 512, false, nullptr);

        float curtime = g_Globals_14171F448->curtime;
        self->m_pMessages[channel] = msg;
        self->m_flMessageTime[channel] = curtime;
        self->m_flLastTime = curtime;
        self->m_bActive = true;
        self->m_Panel.vtbl->SetVisible(&self->m_Panel, true);
    }
}
