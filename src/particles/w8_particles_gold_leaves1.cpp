// Pure-leaf particle, physics, bounds, handle-list, and math helper functions.
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include <math.h>
#include <intrin.h>

struct Vec3GL1
{
    f32 x, y, z;
};

struct EntInfoGL1
{
    void* m_pEntity;
    u32 m_nSerial;
    u8 _pad0c[0x24];
}; // size 0x30

struct Mat3x4GL1
{
    f32 m[3][4];
};

struct CGlobalVarsGL1
{
    u8 _pad00[0x10];
    f32 curtime;      // +0x10
    u8 _pad14[0x14];
    f32 fl28;         // +0x28
    u8 _pad2c[0x04];
    f32 fl30;         // +0x30
    u8 _pad34[0x10];
    f32 fl44;         // +0x44
};

struct CCollisionSweepGL1
{
    f32 pos[3];       // +0x00
    f32 radius;       // +0x0c
};

struct CBoxOutGL1
{
    f32 mins[3];      // +0x00
    f32 maxs[3];      // +0x0c
};

struct CCapsuleGL1
{
    f32 origin[3];    // +0x00
    f32 radius;       // +0x0c
    f32 dirScaled[3]; // +0x10
    f32 halfHeight;   // +0x1c
    f32 dir[3];       // +0x20
    f32 rSq;          // +0x2c
    f32 col0[3];      // +0x30
    f32 col1[3];      // +0x3c
};

struct CStdStringGL1
{
    union {
        char buf[16];
        const char* ptr;
    } u;              // +0x00
    size_t len;       // +0x10
    size_t cap;       // +0x18

    __forceinline const char* c_str() const
    {
        return (cap < 16) ? u.buf : u.ptr;
    }
};

struct CStrMapNodeGL1
{
    CStrMapNodeGL1* left;   // +0x00
    CStrMapNodeGL1* parent; // +0x08
    CStrMapNodeGL1* right;  // +0x10
    u8 color;               // +0x18
    u8 isNil;               // +0x19
    u8 _pad1a[6];
    CStdStringGL1 key;      // +0x20
};

struct CStrMapGL1
{
    CStrMapNodeGL1* head;
};

struct CFreeNodeGL1
{
    u32 handle;         // +0x00
    u32 _pad04;
    CFreeNodeGL1* next; // +0x08
};

struct CFreeListGL1
{
    s32 count;          // +0x00
    u32 _pad04;
    CFreeNodeGL1* head; // +0x08
};

struct CEntLinkGL1
{
    void* pEnt;         // +0x00
    u32 serial;         // +0x08
    u32 _pad0c;
    CEntLinkGL1* next;  // +0x10
    CEntLinkGL1* prev;  // +0x18
    u8 _pad20[0x10];
}; // size 0x30

struct CPartLinkGL1
{
    CPartLinkGL1* pEnt; // +0x00
    u8 _pad08[0x08];
    CPartLinkGL1* next; // +0x10
};

struct CPartOwnerGL1
{
    u8 _pad00[0x48];
    CPartLinkGL1* head; // +0x48
};

struct CPartNodeGL1
{
    u8 _pad00[0x40];
    CPartOwnerGL1* a;   // +0x40
    void* pa;           // +0x48
    u8 _pad50[0x08];
    CPartOwnerGL1* b;   // +0x58
    void* pb;           // +0x60
};

struct CShortNodeGL1
{
    u8 _pad00[0x08];
    u16 prev;           // +0x08
    u16 next;           // +0x0a
    u8 _pad0c[0x04];
}; // size 0x10

struct CPhysPairGL1
{
    u8 _pad00[0x98];
    Vec3GL1 a;          // +0x98
    Vec3GL1 b;          // +0xa4
};

struct CMoveEntLinkGL1
{
    u8 _pad00[0xa0];
    CMoveEntLinkGL1* next; // +0xa0
    CMoveEntLinkGL1* prev; // +0xa8
    s16 bucket;            // +0xb0
};

struct CBucketGL1
{
    u8 _pad00[0x20];
    CMoveEntLinkGL1* head; // +0x20
    u8 _pad28[0x08];
}; // size 0x28

struct CIntHandlePairGL1
{
    s32 key;
    u32 handle;
};

struct CControlPointGL1
{
    Vec3GL1 pos;        // +0x00
    Vec3GL1 prevPos;    // +0x0c
    u8 _pad18[0x58];
}; // size 0x70

struct CPartCollGL1
{
    u8 _pad00[0x6c];
    f32 dt;             // +0x6c
    u8 _pad70[0xdc];
    s32 highestCP;      // +0x14c
    CControlPointGL1* cps; // +0x150
};

struct CAttachNodeGL1
{
    void* _p0;
    u8* raw;            // +0x08
    u8 _pad10[0x08];
}; // size 0x18

struct CAttachHolderGL1
{
    u8 _pad00[0x08];
    CAttachNodeGL1* nodes; // +0x08
    u8 _pad10[0x10];
    s32 count;             // +0x20
};

extern "C" {
extern EntInfoGL1 g_EntList_14241f1a8[];
extern CGlobalVarsGL1* g_pGlobals_14d4ec368;
extern const f32 g_flOne_1415bb7f0;
extern const f32 g_flHalf_1415bb59c;
extern const f32 g_flPad_1415bb3c0;
extern const f32 g_flEps_1415bb2a0;
extern const f32 g_flTwo_1415bbcb8;
extern const f32 g_flEps2_1415bb238;
extern const f32 g_flPointTwoFive_1415bc4b8;
extern const f64 g_dSignMask_1415bdce0;
extern CFreeListGL1* g_pFreeList_14d4ecbc0;
extern s32 g_nFreeCount_1423a218c;
extern CEntLinkGL1* g_pFreeHead_1423a21a0;
extern CEntLinkGL1* g_pActiveTail_14271f1a8;
extern CEntLinkGL1* g_pActiveHead_14271f1b0;
extern void* g_pEntMgr_14241f1a0;
extern u8* g_pEntMgrInst_14241f1a0_ptr;
extern u32 g_nOffBase_1423864ac;
extern u32 g_nOffA_142387e38;
extern u32 g_nOffB_142387d60;
extern u16 g_nMaxShort_14236f1b8;
extern u16 g_nCurShort_14236f1cc;
extern CShortNodeGL1* g_pShortNodes_14236f1b0;
extern u16 g_nShortHead_14236f1c8;
extern u16 g_nShortTail_14236f1ca;
extern u16 g_nShortCount_14236f1d0;
extern CBucketGL1* g_pBuckets_149587418;
extern const f32 g_flZeroVec_1427715060;
extern u8 g_bInit_142a30b7e8;
extern const char g_szClass_14143f318[];
extern const char g_szName_14143f328[];
extern u8 g_RegObj_142348d70[];
extern void RegInit_1410987f0(void*, void*);
extern void Msg_1408ddb70(const char*, ...);
extern void* g_pUnk1_14234a6c8;
extern const char g_szLog1_14143d770[];
extern const char* g_pszNames_14131af90[];
extern u8 g_FlagObj_141433428[];
extern void DirtyCall_140d36a30(void*);
extern void LeafCall_140cccca0(void*);
}

static __forceinline void* ResolveEntGL1(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    EntInfoGL1* p = &g_EntList_14241f1a8[h & 0xffffu];
    return (p->m_nSerial == (h >> 16)) ? p->m_pEntity : nullptr;
}












// @decomp va=0x140f6e480 symbol=PartNode_UnlinkBothGL1 status=cleaned name=sub_140f6e480 subsys=particles
extern "C" void PartNode_UnlinkBothGL1(CPartNodeGL1* pNode)
{
    if (pNode->a)
    {
        CPartLinkGL1* pPrev = nullptr;
        for (CPartLinkGL1* pCur = pNode->a->head; pCur; pCur = pCur->next)
        {
            if (pCur->pEnt == reinterpret_cast<CPartLinkGL1*>(pNode))
            {
                if (pPrev)
                    pPrev->next = pCur->next;
                else
                    pNode->a->head = pCur->next;
                break;
            }
            pPrev = pCur;
        }
    }
    if (pNode->b)
    {
        CPartLinkGL1* pPrev = nullptr;
        for (CPartLinkGL1* pCur = pNode->b->head; pCur; pCur = pCur->next)
        {
            if (pCur->pEnt == reinterpret_cast<CPartLinkGL1*>(pNode))
            {
                if (pPrev)
                    pPrev->next = pCur->next;
                else
                    pNode->b->head = pCur->next;
                break;
            }
            pPrev = pCur;
        }
    }
    pNode->a = nullptr;
    pNode->pa = nullptr;
    pNode->b = nullptr;
    pNode->pb = nullptr;
}




// @decomp va=0x140f779f0 symbol=PhysPair_SetType1GL1 status=cleaned name=sub_140f779f0 subsys=particles
extern "C" void PhysPair_SetType1GL1(void* pUnused, u64* pOut)
{
    (void)pUnused;
    *pOut = 1;
}


// @decomp va=0x140f77a40 symbol=PhysPair_SetType3GL1 status=cleaned name=sub_140f77a40 subsys=particles
extern "C" void PhysPair_SetType3GL1(void* pUnused, u64* pOut)
{
    (void)pUnused;
    *pOut = 3;
}











// @decomp va=0x140b48720 symbol=CallMode1GL1 status=cleaned name=sub_140b48720 subsys=particles
extern "C" void CallMode1GL1(void* pSelf, void* pArg)
{
    extern void ModeCall_140b48690(void*, void*, s32);
    ModeCall_140b48690(pSelf, pArg, 1);
}

// @decomp va=0x140b48730 symbol=CallMode2GL1 status=cleaned name=sub_140b48730 subsys=particles
extern "C" void CallMode2GL1(void* pSelf, void* pArg)
{
    extern void ModeCall_140b48690(void*, void*, s32);
    ModeCall_140b48690(pSelf, pArg, 2);
}

static __forceinline s32 StrCmpGL1(const char* a, const char* b)
{
    for (;;)
    {
        u8 ca = static_cast<u8>(*a);
        u8 cb = static_cast<u8>(*b);
        if (ca != cb)
            return (ca < cb) ? -1 : 1;
        if (!ca)
            return 0;
        ++a;
        ++b;
    }
}










// @decomp va=0x140b75320 symbol=CheckEntKindGL1 status=cleaned name=sub_140b75320 subsys=particles
extern "C" bool CheckEntKindGL1(u8* pSelf)
{
    u8 nKind = pSelf[0x2c];
    if (nKind == 0 || nKind == 2 || nKind == 10 || nKind == 11)
    {
        u8* pEnt = *reinterpret_cast<u8**>(pSelf + 8);
        if (!reinterpret_cast<bool(*)(u8*)>((*reinterpret_cast<void***>(pEnt))[0x2e8 / 8])(pEnt))
        {
            u8* pEnt2 = *reinterpret_cast<u8**>(pSelf + 8);
            reinterpret_cast<bool(*)(u8*)>((*reinterpret_cast<void***>(pEnt2))[0x230 / 8])(pEnt2);
        }
        if (pSelf[0x2c] == 11)
        {
            u8* pEnt3 = *reinterpret_cast<u8**>(pSelf + 8);
            if (reinterpret_cast<void*(*)(u8*)>((*reinterpret_cast<void***>(pEnt3))[0x298 / 8])(pEnt3))
                return true;
        }
        return false;
    }
    return true;
}

