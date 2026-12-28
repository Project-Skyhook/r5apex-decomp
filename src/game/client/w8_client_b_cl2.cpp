#include "tier0/platform.h"
#pragma float_control(precise, on)

// ---------------------------------------------------------------------------
// Source Engine client entity helpers, linked lists, and virtual methods
// ---------------------------------------------------------------------------

struct CL2_VObj { void* vtbl; };

struct CL2_EntInfo
{
    u8* m_pEntity;
    int m_SerialNumber;
    int m_pad0c;
    u8  pad_10[0x10];
};
extern CL2_EntInfo g_CL2EntList[];

struct CL2_VecPtr
{
    void** m_pMemory;
    s64    m_nAlloc;
    s64    m_nGrow;
    int    m_Size;
};

struct CL2_Vec3 { float x, y, z; };

extern u8*        g_pCL2Head_8E8;
extern u8*        g_pCL2Head_8E9;
extern u8         g_CL2ClassTable[];
extern u32        g_CL2SlotIds[];
extern u64        g_CL2SlotStates[];
extern CL2_VecPtr g_CL2Vec_8CC;
extern CL2_VecPtr g_CL2Vec_788;
extern CL2_VecPtr g_CL2Vec_CBF;
extern u8*        g_pCL2ConVar_822;
extern float*     g_pCL2Globals;
extern u32        g_uCL2LocalHandle;
extern u16        g_wCL2LocalSerial;
extern u8         g_CL2NetTable[];
extern CL2_VObj*  g_pCL2NetTarget;
extern u8*        g_pCL2ConVar_869;
extern const char g_szCL2WarnA[];
extern const char g_szCL2WarnB[];
extern float      g_flCL2Default_868;
extern u8*        g_pCL2Table_88E;
extern u8*        g_pCL2Table_8AD;
extern void*      g_CL2Callbacks[];
extern CL2_VObj*  g_pCL2ParticleMgr;
extern const char g_szCL2Name_3FE[];
extern const char g_szCL2Case0[], g_szCL2Case1[], g_szCL2Case2[];

extern "C" void CL2_Msg_1057610(void* pObj, const char* fmt, ...);
extern "C" void CL2_Warning(const char* fmt, ...);
extern "C" void CL2_Call_9A8250(int idx);
extern "C" void CL2_Call_945050(u8* self, int key);

static __forceinline u8* CL2_ResolveHandle(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    CL2_EntInfo* info = &g_CL2EntList[(u16)h];
    if (info->m_SerialNumber != (int)(h >> 16))
        return nullptr;
    return info->m_pEntity;
}


struct CL2_NetRange { u16 start; u16 count; };

// @decomp va=0x14088e8e0 symbol=CL2_88E8E0 status=cleaned name=sub_14088e8e0 subsys=client_entities
extern "C" DECOMP_NOINLINE void CL2_88E8E0(u8* self)
{
    self[0x140c] = 0;
    u8* prev = *(u8**)(self + 0x1410);
    if (prev)
        *(u8**)(prev + 0x1418) = *(u8**)(self + 0x1418);
    u8* next = *(u8**)(self + 0x1418);
    if (next)
        *(u8**)(next + 0x1410) = *(u8**)(self + 0x1410);
    if (self == g_pCL2Head_8E8)
        g_pCL2Head_8E8 = *(u8**)(self + 0x1418);
    *(u8**)(self + 0x1418) = nullptr;
    *(u8**)(self + 0x1410) = nullptr;
}

// @decomp va=0x14088e950 symbol=CL2_88E950 status=cleaned name=sub_14088e950 subsys=client_entities
extern "C" DECOMP_NOINLINE void CL2_88E950(u8* self)
{
    self[0x1420] = 0;
    u8* prev = *(u8**)(self + 0x1428);
    if (prev)
        *(u8**)(prev + 0x1430) = *(u8**)(self + 0x1430);
    u8* next = *(u8**)(self + 0x1430);
    if (next)
        *(u8**)(next + 0x1428) = *(u8**)(self + 0x1428);
    if (self == g_pCL2Head_8E9)
        g_pCL2Head_8E9 = *(u8**)(self + 0x1430);
    *(u8**)(self + 0x1430) = nullptr;
    *(u8**)(self + 0x1428) = nullptr;
}







// @decomp va=0x1408d53c0 symbol=CL2_8D53C0 status=cleaned name=sub_1408d53c0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CL2_8D53C0(const float* mins1, const float* maxs1, const float* mins2, const float* maxs2)
{
    if (mins1[0] > maxs2[0] || mins2[0] > maxs1[0]) return false;
    if (mins1[1] > maxs2[1] || mins2[1] > maxs1[1]) return false;
    if (mins1[2] > maxs2[2] || mins2[2] > maxs1[2]) return false;
    return true;
}












// @decomp va=0x140869f40 symbol=CL2_869F40 status=cleaned name=sub_140869f40 subsys=client_entities
extern "C" DECOMP_NOINLINE void CL2_869F40(u8* self, u8* pEnt)
{
    if (!pEnt)
    {
        CL2_Msg_1057610(g_pCL2ConVar_869, g_szCL2WarnA);
        return;
    }
    typedef u8* (__fastcall* Fn)(u8*);
    u8* pSub = (*(Fn*)(*(u8**)pEnt + 0x110))(pEnt);
    if (!pSub)
    {
        CL2_Warning(g_szCL2WarnB);
        return;
    }
    *(u32*)(self + 0x2860) = *(u32*)(pSub + 0x08);
    *(float*)(self + 0x2864) = 0.3f;
    *(float*)(self + 0x2868) = 0.3f;
    self[0x286c] = 0;
}








// @decomp va=0x140932b70 symbol=PlayerListItem_vfunc110 status=cleaned name=PlayerListItem::vfunc_110 subsys=client_entities
extern "C" DECOMP_NOINLINE void PlayerListItem_vfunc110(u8* self, int key)
{
    if (self[0x6c9])
        return;
    if (key == 0x6d)
    {
        u8* pEnt = CL2_ResolveHandle(*(u32*)(self + 0x6c4));
        if (!pEnt)
            return;
        typedef u8* (__fastcall* ToPlayerFn)(u8*);
        u8* pPlayer = (*(ToPlayerFn*)(*(u8**)pEnt + 0x550))(pEnt);
        if (!pPlayer)
            return;
        CL2_Call_9A8250(*(int*)(pPlayer + 0x38) - 1);
        return;
    }
    CL2_Call_945050(self, key);
}


// @decomp va=0x1408adf80 symbol=CL2_8ADF80 status=cleaned name=sub_1408adf80 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CL2_8ADF80(u8* self, u8* other, u32 unused, int group)
{
    if (!self)
        return true;
    typedef bool (__fastcall* Fn)(u8*, u8*, int, u32);
    if (!(*(Fn*)(*(u8**)self + 0x668))(self, other, group, unused))
        return false;
    u32 mask = *(u32*)(g_pCL2Table_8AD + (s64)group * 4 + 0x40);
    return (mask & (1u << *(int*)(self + 0x4d8))) != 0;
}



