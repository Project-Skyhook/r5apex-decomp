// Additional server-side entity scalar deleting destructors.

#include "tier0/platform.h"
#include <string.h>

struct IMemAllocSD2
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAllocSD2* g_pMemAlloc;
extern "C" IMemAllocSD2* CreateGlobalMemAlloc();
extern "C" void operator_delete_sized(void* ptr, size_t sz);
extern "C" void operator_delete_unsized(void* ptr);

static FORCEINLINE IMemAllocSD2* GetMemAllocSD2()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

static FORCEINLINE void FreeEntitySD2(void* self, u32 flags, size_t sz)
{
    if (flags & 1)
    {
        if ((flags & 4) == 0)
            GetMemAllocSD2()->Free(self);
        else
            operator_delete_sized(self, sz);
    }
}

struct EntInfoS_SD2
{
    void* m_pEntity;
    s32 m_nSerial;
    u8 pad[0x24];
}; // 0x30

struct CameraLinkNode
{
    void* m_pEnt;          // +0x00
    u64 m_Pad08;           // +0x08
    CameraLinkNode* m_pNext; // +0x10
};

struct PathNode_SD2
{
    u64 m_Pad00;
    PathNode_SD2* m_pNext; // +0x08
};

struct PathList_SD2
{
    PathNode_SD2* m_pTail; // +0x00
    PathNode_SD2* m_pHead; // +0x08
};

struct UtlVecHandle_SD2
{
    u32* m_pMemory;        // +0x00
    s64 m_nAlloc;          // +0x08
    s64 m_nGrow;           // +0x10
    s32 m_Size;            // +0x18
};

extern "C" EntInfoS_SD2 g_ServerEntInfo[];
extern "C" CameraLinkNode* g_pCamLinkActive;
extern "C" CameraLinkNode* g_pCamLinkFree;
extern "C" void* g_vft_CInfoCameraLink;
extern "C" void* g_vft_CAI_Path;
extern "C" void* g_vft_CAI_Path_Base;
extern "C" void* g_vft_CGib;
extern "C" void* g_vft_CWorld;

extern "C" void CBaseEntity_Dtor_140cc5120(void* p);
extern "C" void CBaseEntity_Dtor2_140ce49c0(void* p);
extern "C" void CamLink_Unlink_140d87d00(void* unused, CameraLinkNode* node);
extern "C" void LinkedPool_FreeChain_140cbcbb0(void* p);

// @decomp va=0x140c97020 symbol=CAI_Path_ScalarDtor status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CAI_Path_ScalarDtor(u8* self, u32 flags)
{
    *reinterpret_cast<void**>(self) = &g_vft_CAI_Path;
    LinkedPool_FreeChain_140cbcbb0(*reinterpret_cast<void**>(self + 0x10));
    PathList_SD2* listA = reinterpret_cast<PathList_SD2*>(self + 0x28);
    while (listA->m_pHead)
    {
        PathNode_SD2* p = listA->m_pHead;
        listA->m_pHead = p->m_pNext;
        operator_delete_sized(p, 0x18);
    }
    listA->m_pTail = nullptr;
    PathList_SD2* listB = reinterpret_cast<PathList_SD2*>(self + 0x48);
    while (listB->m_pHead)
    {
        PathNode_SD2* p = listB->m_pHead;
        listB->m_pHead = p->m_pNext;
        operator_delete_sized(p, 0x18);
    }
    listB->m_pTail = nullptr;
    *reinterpret_cast<void**>(self) = &g_vft_CAI_Path_Base;
    FreeEntitySD2(self, flags, 0x108);
    return self;
}

struct CHandleS_SD2
{
    u32 m_Index;
    FORCEINLINE void* Get() const
    {
        if (m_Index == 0xffffffffu)
            return nullptr;
        EntInfoS_SD2* info = &g_ServerEntInfo[m_Index & 0xffff];
        if (info->m_nSerial == static_cast<s32>(m_Index >> 16))
            return info->m_pEntity;
        return nullptr;
    }
    FORCEINLINE bool operator==(const CHandleS_SD2& other) const
    {
        void* a = other.Get();
        void* b = Get();
        return b == a;
    }
};

struct UtlVecCHandle_SD2
{
    CHandleS_SD2* m_pMemory; // +0x00
    s64 m_nAlloc;            // +0x08
    s64 m_nGrow;             // +0x10
    s32 m_Size;              // +0x18

    FORCEINLINE s32 Find(const CHandleS_SD2& src) const
    {
        for (s32 i = 0; i < m_Size; ++i)
        {
            if (m_pMemory[i] == src)
                return i;
        }
        return -1;
    }

    FORCEINLINE void Remove(s32 elem)
    {
        s32 numToMove = m_Size - elem - 1;
        if (numToMove > 0)
            memmove(&m_pMemory[elem], &m_pMemory[elem + 1], static_cast<size_t>(numToMove) * sizeof(CHandleS_SD2));
        m_Size--;
    }

    FORCEINLINE bool FindAndRemove(const CHandleS_SD2& src)
    {
        s32 elem = Find(src);
        if (elem != -1)
        {
            Remove(elem);
            return true;
        }
        return false;
    }
};

extern "C" UtlVecCHandle_SD2 g_GibList;
extern "C" s32 g_nGibCountLimit;
