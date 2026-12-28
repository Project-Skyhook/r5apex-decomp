#include "tier0/platform.h"
#pragma float_control(precise, on)

// ---------------------------------------------------------------------------
// Source Engine client 1-call wrappers, bit writers, and entity callbacks
// ---------------------------------------------------------------------------

struct OC1_Entry { int id; u16 idx; u16 pad; };
struct OC1_VecEntry
{
    OC1_Entry* m_pMemory;
    s64        m_nAlloc;
    s64        m_nGrow;
    int        m_Size;
};
struct OC1_VecInt
{
    int* m_pMemory;
    s64  m_nAlloc;
    s64  m_nGrow;
    int  m_Size;
};
struct OC1_PoolNode { void* a; void* b; void* c; };
struct OC1_Pool
{
    u8            pad_00[0x08];
    OC1_PoolNode* m_pNodes;
    u16           m_nCount;
    u8            pad_12[0x14];
    u16           m_nMax;
};
struct OC1_BitBuf
{
    u8* m_pData;
    u32 pad08;
    int m_nMaxBits;
    int m_nCurBit;
    u8  m_bOverflow;
};
struct OC1_EntInfo
{
    u8* m_pEntity;
    int m_SerialNumber;
    int m_pad0c;
    u8  pad_10[0x10];
};
struct OC1_VObj { void* vtbl; };

extern OC1_VecEntry g_OC1Vec_7BA;
extern OC1_Pool*    g_pOC1Pool_7BA;
extern void*        g_pOC1Default_7BA;
extern OC1_VecInt   g_OC1Vec_87A;
extern u8*          g_pOC1Mgr_93F;
extern int          g_nOC1Count_91A;
extern int          g_nOC1Limit_91A;
extern u8           g_OC1Arr_91A[];
extern u32          g_uOC1LocalHandle;
extern u16          g_wOC1LocalSerial;
extern OC1_EntInfo  g_OC1EntList[];
extern u8           g_OC1TeamValid[4];
struct OC1_TeamData { int a; int b; u64 c; u64 d; };
extern OC1_TeamData g_OC1TeamData[4];
struct OC1_VecPtr
{
    void** m_pMemory;
    s64    m_nAlloc;
    s64    m_nGrow;
    int    m_Size;
};
extern OC1_VecPtr   g_OC1Teams;
extern const char   g_szOC1FmtA[];
extern const char   g_szOC1FmtB[];
extern const char   g_szOC1FmtC[];
extern const char   g_szOC1Empty[];
extern char         g_szOC1Buf[0x40];
extern const char   g_szOC1Warn1[];
extern const char   g_szOC1Warn2[];
extern const char   g_szOC1Warn3[];
extern const char   g_szOC1Warn4[];
extern OC1_VObj*    g_pOC1SoundMgr;

extern "C" u16* OC1_Call_1B5460(OC1_Pool* pool, u16 idx);
extern "C" void OC1_Call_1E9C50(OC1_VecInt* vec);
extern "C" void OC1_Call_1F9620(OC1_BitBuf* buf, int val, int bits);
extern "C" int  OC1_Call_229970(int key, int slot);
extern "C" void OC1_Call_4A7CF0(u8* self, int key);
extern "C" void OC1_Call_45BF20(int a, int b, int c);
extern "C" void OC1_Error(const char* fmt, ...);
extern "C" void OC1_Warning(const char* fmt, ...);
extern "C" void OC1_Call_46D090(OC1_BitBuf* buf, int val, int bits);
extern "C" void OC1_Call_46D130(OC1_BitBuf* buf, const float* pVal, int bits);
extern "C" int  OC1_Vsnprintf(char* dst, size_t n, const char* fmt, u64 arg);
extern "C" void OC1_Call_49F920(u8* self);
extern "C" void OC1_Call_78E990(u8 a, u64 b);
extern "C" void OC1_Call_4C6FD0(u8* self, int x, int y);
extern "C" bool OC1_Call_5BDC20(void* p, const char* name);
extern "C" bool OC1_Call_5C37E0(const char* name);
extern "C" void OC1_Call_5F5FC0(u8* self);
extern "C" void OC1_Call_88E9C0(u8* self);
extern "C" void OC1_Call_5F65F0(u8* self);
extern "C" void OC1_Call_7D7E40(u8* self, int flags);



static __forceinline void OC1_WriteBit(OC1_BitBuf* buf, int bit)
{
    if (buf->m_nCurBit + 1 > buf->m_nMaxBits)
    {
        buf->m_bOverflow = 1;
        return;
    }
    if (!buf->m_bOverflow)
    {
        s64 cur = buf->m_nCurBit;
        u8* p = &buf->m_pData[cur >> 3];
        if (bit)
            *p |= (u8)(1u << (cur & 7));
        else
            *p &= (u8)~(1u << (cur & 7));
        ++buf->m_nCurBit;
    }
}




static __forceinline u8* OC1_FindTeam(int id)
{
    for (int i = 0; i < g_OC1Teams.m_Size; ++i)
    {
        u8* p = (u8*)g_OC1Teams.m_pMemory[i];
        if (*(int*)(p + 0xa14) == id)
            return p;
    }
    return nullptr;
}

static __forceinline u8* OC1_GetLocalEnt(void)
{
    u32 h = g_uOC1LocalHandle;
    if (h == 0xFFFFFFFFu)
        return nullptr;
    OC1_EntInfo* info = &g_OC1EntList[(u16)h];
    if (info->m_SerialNumber != (int)g_wOC1LocalSerial)
        return nullptr;
    return info->m_pEntity;
}



// @decomp va=0x140903b50 symbol=OC1_903B50 status=cleaned name=sub_140903b50 subsys=client_entities
extern "C" DECOMP_NOINLINE int OC1_903B50(int t)
{
    if (t == 2)
        return 3;
    if (t == 3)
        return 2;
    OC1_Error(g_szOC1FmtA, g_szOC1FmtB, t, 2, 3);
    return 0;
}




// @decomp va=0x140936530 symbol=ChatRoomList_vfunc103 status=cleaned name=CHorizontalCommunityChatRoomList::vfunc_103 subsys=client_entities
extern "C" DECOMP_NOINLINE void ChatRoomList_vfunc103(u8* self)
{
    OC1_Call_49F920(self);
    self[0x35d] = 1;
    if (self[0x360])
        OC1_Call_78E990(self[0x3cc], *(u64*)(self + 0x400));
    else
        OC1_Call_78E990(8, 0);
}

// @decomp va=0x1409363b0 symbol=ChatRoomList_vfunc107 status=cleaned name=CHorizontalCommunityChatRoomList::vfunc_107 subsys=client_entities
extern "C" DECOMP_NOINLINE void ChatRoomList_vfunc107(u8* self, int x, int y)
{
    OC1_Call_4C6FD0(self, x, y);
    if (self[0x35d])
    {
        *(int*)(self + 0x350) = x;
        *(int*)(self + 0x354) = y;
        self[0x35c] = 0;
    }
}


// @decomp va=0x1408b26a0 symbol=OC1_8B26A0 status=cleaned name=sub_1408b26a0 subsys=client_entities
extern "C" DECOMP_NOINLINE void OC1_8B26A0(const char* name)
{
    if (!name || !name[0])
    {
        OC1_Warning(g_szOC1Warn3);
        return;
    }
    if (!OC1_Call_5C37E0(name))
        OC1_Warning(g_szOC1Warn4, name);
}


