#include "tier0/platform.h"
#include <string.h>

// ---------------------------------------------------------------------------
// Source Engine client entity helpers, bitset/list utilities, and heap ops
// ---------------------------------------------------------------------------

struct CClientEntInfo
{
    void* m_pEntity;     // +0x00
    int m_SerialNumber;  // +0x08
    int m_pad0c;
    u8 m_pad10[0x10];
};

extern CClientEntInfo g_ClientEntityList[];
extern int g_nTrackedEntCount;
extern u32* g_pTrackedEnts;
extern u32 g_hCurrentTrackedEnt;
extern u8 g_CollisionRuleData[];
extern u8* g_pClientGlobals;

struct NamedIntEntry
{
    const char* name;
    int value;
};
extern NamedIntEntry g_ParticleQueryNameMap[4];

struct ClientLinkedNode
{
    u8 pad_00[0x08];
    u16 prev; // +0x08
    u16 next; // +0x0a
    u8 pad_0c[0x04];
};

struct ClientGlobalLinkedList
{
    ClientLinkedNode* m_pMemory; // +0x00
    u16 m_nCapacity;             // +0x08
    u8 pad_0a[0x0e];
    u16 m_Head;                  // +0x18
    u16 m_Tail;                  // +0x1a
    u16 pad_1c;
    u16 m_Count;                 // +0x1e
    u16 pad_20;
    u16 m_nMaxUsed;              // +0x22
};
extern ClientGlobalLinkedList g_GlobalLinkedList;

struct ClientMemberNode
{
    u8 pad_00[0x0c];
    u16 prev; // +0x0c
    u16 next; // +0x0e
};

struct ClientMemberList
{
    ClientMemberNode* m_pMemory; // +0x00
    u16 m_nCapacity;             // +0x08
    u8 pad_0a[0x0e];
    u16 m_Head;                  // +0x18
    u16 m_Tail;                  // +0x1a
    u16 pad_1c;
    u16 m_Count;                 // +0x1e
    u16 pad_20;
    u16 m_nMaxUsed;              // +0x22
};

struct ClientHashEntry
{
    u64 key;      // +0x00
    u64 pad_08;   // +0x08
    u8* value;    // +0x10
    u64 pad_18;   // +0x18
};
extern u8 g_ClientHashTable[];
extern const char g_szEmptyHashStr[];

struct ClientTable50
{
    char name[0x50];
};
extern int g_nTable50Count;
extern ClientTable50 g_Table50[];

struct ClientTable30
{
    char name[0x30];
};
extern int g_nTable30Count;
extern ClientTable30 g_Table30[];

extern const char** g_pIndirectStringTable;

extern int g_nGameMoveHullOffset;
extern int g_nGameMoveHullStride;

struct ClientHeapPair
{
    int lo;
    int hi;
};

struct ClientDirtyBucket
{
    u32 start;
    u32 count;
};

struct ClientDirtySlot
{
    ClientDirtyBucket buckets[32768]; // +0x00000
    u32 count;                        // +0x40000
};
extern ClientDirtySlot g_DirtySlots[28];
extern u32* g_pDirtyIndexList;
extern u64* g_pDirtyBitset;

struct ClientHeapState
{
    u8 pad_00[0x12df0];
    u16 weights[1]; // +0x12df0
};
extern ClientHeapState g_HeapState;

static inline void* ClientResolveHandle(u32 handle)
{
    if (handle == 0xFFFFFFFFu)
        return nullptr;
    CClientEntInfo* info = &g_ClientEntityList[handle & 0xFFFFu];
    if (info->m_SerialNumber == (int)(handle >> 16))
        return info->m_pEntity;
    return nullptr;
}

static inline int ClientToLower(int c)
{
    return (unsigned int)(c - 'A') <= 25u ? (c + 32) : c;
}

static inline int ClientStricmp(const char* s1, const char* s2)
{
    for (;;)
    {
        int c1 = (unsigned char)s1[0];
        int c2 = (unsigned char)s2[0];
        if (c1 != c2)
        {
            if (c2 == 0)
                return c1 - c2;
            int l1 = ClientToLower(c1);
            int l2 = ClientToLower(c2);
            if (l1 != l2)
                return l1 - l2;
        }
        else if (c1 == 0)
        {
            return 0;
        }

        c1 = (unsigned char)s1[1];
        c2 = (unsigned char)s2[1];
        s1 += 2;
        s2 += 2;
        if (c1 != c2)
        {
            if (c2 == 0)
                return c1 - c2;
            int l1 = ClientToLower(c1);
            int l2 = ClientToLower(c2);
            if (l1 != l2)
                return l1 - l2;
        }
        else if (c1 == 0)
        {
            return 0;
        }
    }
}










// @decomp va=0x140875f30 symbol=Client_CopyFieldString13 status=cleaned name=Client_CopyFieldString13 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_CopyFieldString13(u8* pData, u8* pStruct, char* pOut)
{
    int seqOff;
    if (pOut == (char*)(pStruct + 0xbdc))      seqOff = 0xf1c;
    else if (pOut == (char*)(pStruct + 0xc1c)) seqOff = 0xf20;
    else if (pOut == (char*)(pStruct + 0xc5c)) seqOff = 0xf24;
    else if (pOut == (char*)(pStruct + 0xc9c)) seqOff = 0xf28;
    else if (pOut == (char*)(pStruct + 0xcdc)) seqOff = 0xf2c;
    else if (pOut == (char*)(pStruct + 0xd1c)) seqOff = 0xf30;
    else if (pOut == (char*)(pStruct + 0xd5c)) seqOff = 0xf34;
    else if (pOut == (char*)(pStruct + 0xd9c)) seqOff = 0xf38;
    else if (pOut == (char*)(pStruct + 0xddc)) seqOff = 0xf3c;
    else if (pOut == (char*)(pStruct + 0xe1c)) seqOff = 0xf40;
    else if (pOut == (char*)(pStruct + 0xe5c)) seqOff = 0xf44;
    else if (pOut == (char*)(pStruct + 0xe9c)) seqOff = 0xf48;
    else if (pOut == (char*)(pStruct + 0xedc)) seqOff = 0xf4c;
    else                                       seqOff = 0xf1c;

    int* pSeq = (int*)(pStruct + seqOff);
    *pSeq = (*pSeq + 1) % 256;

    u8* pProp = *(u8**)(pData + 0x38);
    int maxLen = *(int*)(pProp + 0x18);
    if (maxLen > 0)
    {
        int i = 0;
        if (maxLen - 1 > 0)
        {
            do
            {
                char c = (*(const char**)(pData + 0x20))[i];
                pOut[i] = c;
                if (!c)
                    break;
                ++i;
            } while (i < *(int*)(*(u8**)(pData + 0x38) + 0x18) - 1);
        }
        pOut[*(int*)(*(u8**)(pData + 0x38) + 0x18) - 1] = '\0';
    }
}


// @decomp va=0x14087bd00 symbol=Client_CopyFieldString4 status=cleaned name=Client_CopyFieldString4 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_CopyFieldString4(u8* pData, u8* pStruct, char* pOut)
{
    if (pOut == (char*)(pStruct + 0xb30))
        *(int*)(pStruct + 0xbb0) = (*(int*)(pStruct + 0xbb0) + 1) % 256;
    else if (pOut == (char*)(pStruct + 0xb70))
        *(int*)(pStruct + 0xbb4) = (*(int*)(pStruct + 0xbb4) + 1) % 256;
    else if (pOut == (char*)(pStruct + 0xbb8))
        *(int*)(pStruct + 0xcb8) = (*(int*)(pStruct + 0xcb8) + 1) % 256;
    else if (pOut == (char*)(pStruct + 0xc38))
        *(int*)(pStruct + 0xcbc) = (*(int*)(pStruct + 0xcbc) + 1) % 256;

    u8* pProp = *(u8**)(pData + 0x38);
    int maxLen = *(int*)(pProp + 0x18);
    if (maxLen > 0)
    {
        int i = 0;
        if (maxLen - 1 > 0)
        {
            do
            {
                char c = (*(const char**)(pData + 0x20))[i];
                pOut[i] = c;
                if (!c)
                    break;
                ++i;
            } while (i < *(int*)(*(u8**)(pData + 0x38) + 0x18) - 1);
        }
        pOut[*(int*)(*(u8**)(pData + 0x38) + 0x18) - 1] = '\0';
    }
}



// @decomp va=0x1408dfdb0 symbol=Client_FindTableStringExact status=cleaned name=Client_FindTableStringExact subsys=client_entities
extern "C" DECOMP_NOINLINE int Client_FindTableStringExact(const char* pName)
{
    if (!pName[0])
        return -1;

    for (int i = 1; i < g_nTable50Count; ++i)
    {
        if (strcmp(pName, g_Table50[i].name) == 0)
            return i;
    }
    return -1;
}






// @decomp va=0x14091cf00 symbol=Heap_Adjust_U16Weighted status=cleaned name=Heap_Adjust_U16Weighted subsys=client_entities
extern "C" DECOMP_NOINLINE void Heap_Adjust_U16Weighted(u16* pFirst, ptrdiff_t holeIndex, ptrdiff_t bottom, u16* pVal)
{
    ptrdiff_t topIndex = holeIndex;
    ptrdiff_t idx = holeIndex;
    ptrdiff_t half = (bottom - 1) >> 1;

    while (idx < half)
    {
        idx = 2 * idx + 2;
        if (g_HeapState.weights[pFirst[idx]] < g_HeapState.weights[pFirst[idx - 1]])
            --idx;
        pFirst[holeIndex] = pFirst[idx];
        holeIndex = idx;
    }
    if (idx == half && (bottom & 1) == 0)
    {
        pFirst[holeIndex] = pFirst[bottom - 1];
        holeIndex = bottom - 1;
    }

    for (ptrdiff_t parent = (holeIndex - 1) >> 1; topIndex < holeIndex; holeIndex = parent, parent = (holeIndex - 1) >> 1)
    {
        if (g_HeapState.weights[pFirst[parent]] >= g_HeapState.weights[*pVal])
            break;
        pFirst[holeIndex] = pFirst[parent];
    }
    pFirst[holeIndex] = *pVal;
}

