// Source Engine: CClientState::ProcessClassInfo parses server class info entries and builds receive decoders.

#include "tier0/platform.h"
#include "tier0/pointer_bits.h"

static FORCEINLINE u64 IndexThroughCarry(u64 value)
{
    u64 out;
    _addcarry_u64(0, value, 0, &out);
    return out;
}

struct Allocator
{
    struct VTable
    {
        void* pad0[1];
        void* (*Alloc)(Allocator*, size_t);         // 0x08
        void* pad1[3];
        void (*Free)(Allocator*, void*);             // 0x28
    }* vtable;
};

struct ClassInfoEntry
{
    int m_nClassID;        // 0x000
    char m_szClassName[0x100]; // 0x004
    char m_szTableName[0x100]; // 0x104
};
static_assert(sizeof(ClassInfoEntry) == 0x204, "ClassInfoEntry size");

struct SVC_ClassInfo
{
    u8 pad00[0x20];
    bool m_bCreateOnDemand;    // 0x20
    u8 pad21[7];
    ClassInfoEntry* m_pClasses; // 0x28
    u8 pad30[0x10];
    int m_nNumClasses;         // 0x40
    u8 pad44[4];
    int m_nNumServerClasses;   // 0x48
};

struct ServerClassEntry
{
    u64 m_p00;                 // 0x00
    char* m_pTableName;        // 0x08
    char* m_pClassName;        // 0x10
    u32 m_nFlags;              // 0x18
    u32 pad1c;                 // 0x1c

    FORCEINLINE ServerClassEntry()
        : m_pTableName(nullptr)
        , m_pClassName(nullptr)
        , m_nFlags(0xffff)
    {
    }
    FORCEINLINE ~ServerClassEntry() {}

    static FORCEINLINE void* operator new[](size_t bytes);
};
static_assert(sizeof(ServerClassEntry) == 0x20, "ServerClassEntry size");

struct CClientStateBase
{
    struct VTable
    {
        void* pad0[0x70 / 8];
        bool (*LinkClasses)(CClientStateBase*);   // 0x70
    }* vtable;
};

struct CClientState
{
    u8 pad00[0x31c];
    bool m_b31C;                     // 0x31c
    u8 pad31d[3];
    ServerClassEntry* m_pClasses;    // 0x320
    int m_nNumClasses;               // 0x328
};

struct DecoderNode
{
    void* m_pObj;          // 0x00
    u16 pad08;             // 0x08
    u16 m_Next;            // 0x0a
    u32 pad0c;             // 0x0c
};
static_assert(sizeof(DecoderNode) == 0x10, "DecoderNode size");

struct DecoderList
{
    DecoderNode* m_pMemory;    // 0x141732e70
    s64 m_nAllocationCount;    // 0x141732e78
    s64 m_nGrowSize;           // 0x141732e80
    u16 m_Head;                // 0x141732e88
    u16 pad1a;                 // 0x141732e8a
    u16 m_FreeHead;            // 0x141732e8c
    u16 pad1e;                 // 0x141732e8e
    u16 m_NumElements;         // 0x141732e90
    u16 m_LastAlloc;           // 0x141732e92
    u32 pad24;                 // 0x141732e94
    u64 m_p28;                 // 0x141732e98
};

extern "C" Allocator* g_Global_14D40B538;
extern "C" DecoderList g_Global_141732E70;

extern "C" Allocator* GetAllocator_140462930();
extern "C" bool ProcessClassInfo_CreateOnDemand_1402BDFE0(CClientStateBase*, SVC_ClassInfo*);
extern "C" void DeleteClasses_140216050(ServerClassEntry*);
extern "C" char* CopyString_140210BD0(const char*);
extern "C" void DecoderDtor_140223440(void*);
extern "C" void FreeSized_14117FCF0(void*, size_t);
extern "C" void DecoderCleanup_140223B00();
extern "C" void DecoderFinalize_1402231C0();
extern "C" bool CreateDecoders_14021AB00();
extern "C" void ConMsg_14022F9A0(int, const char*, ...);
extern "C" void PostClassInfo_1402DA1C0();
extern "C" char* strncpy_1411BD6D0(char*, const char*, size_t);

static FORCEINLINE void* Alloc(size_t size)
{
    Allocator* a = g_Global_14D40B538;
    if (!a)
    {
        a = GetAllocator_140462930();
        g_Global_14D40B538 = a;
    }
    return a->vtable->Alloc(a, size);
}

static FORCEINLINE void FreeMem(void* p)
{
    Allocator* a = g_Global_14D40B538;
    if (!a)
    {
        a = GetAllocator_140462930();
        g_Global_14D40B538 = a;
    }
    a->vtable->Free(a, p);
}

FORCEINLINE void* ServerClassEntry::operator new[](size_t bytes)
{
    return Alloc(bytes);
}

static FORCEINLINE ServerClassEntry* AllocClassArray(s64 count)
{
    return new ServerClassEntry[count];
}

static FORCEINLINE void CleanupClassInfo(CClientState* self, ServerClassEntry* classes)
{
    if (classes)
        DeleteClasses_140216050(classes);
    self->m_pClasses = nullptr;
    self->m_nNumClasses = 0;

    for (u16 i = g_Global_141732E70.m_Head; i != 0xffff; )
    {
        void* obj = PointerOps::ThroughCarry(g_Global_141732E70.m_pMemory[i].m_pObj);
        i = g_Global_141732E70.m_pMemory[i].m_Next;
        if (obj)
        {
            DecoderDtor_140223440(obj);
            FreeSized_14117FCF0(obj, 0x40e8);
        }
    }

    DecoderCleanup_140223B00();
    if (g_Global_141732E70.m_nGrowSize >= 0)
    {
        if (g_Global_141732E70.m_pMemory)
        {
            Allocator* a = g_Global_14D40B538;
            if (!a)
            {
                a = GetAllocator_140462930();
                g_Global_14D40B538 = a;
            }
            a->vtable->Free(a, g_Global_141732E70.m_pMemory);
            g_Global_141732E70.m_pMemory = nullptr;
        }
        g_Global_141732E70.m_nAllocationCount = 0;
    }
    g_Global_141732E70.m_FreeHead = 0xffff;
    *reinterpret_cast<u32*>(&g_Global_141732E70.m_NumElements) = 0xffff0000u;
    g_Global_141732E70.m_p28 = reinterpret_cast<u64>(g_Global_141732E70.m_pMemory);
    DecoderFinalize_1402231C0();
}

static FORCEINLINE void DupString(char*& out, const char* src)
{
    const char* s = PointerOps::ThroughCarry(src);
    s64 len = -1;
    do
    {
        ++len;
    } while (s[len] != '\0');
    Allocator* a = g_Global_14D40B538;
    if (!a)
    {
        a = GetAllocator_140462930();
        g_Global_14D40B538 = a;
    }
    s64 allocLen = static_cast<s64>(static_cast<int>(len)) + 1;
    char* dst = reinterpret_cast<char*>(a->vtable->Alloc(a, static_cast<size_t>(allocLen)));
    out = dst;
    strncpy_1411BD6D0(dst, s, static_cast<size_t>(allocLen));
    if (allocLen > 0)
        dst[IndexThroughCarry(allocLen) - 1] = '\0';
}

// @decomp va=0x14028d670 symbol=CClientState_ProcessClassInfo_14028D670 status=cleaned name=CClientState::ProcessClassInfo subsys=engine_core
extern "C" DECOMP_NOINLINE bool CClientState_ProcessClassInfo_14028D670(CClientState* self, SVC_ClassInfo* msg)
{
    if (msg->m_bCreateOnDemand)
        return ProcessClassInfo_CreateOnDemand_1402BDFE0(reinterpret_cast<CClientStateBase*>(reinterpret_cast<u8*>(self) - 0x10), msg);

    if (self->m_pClasses)
    {
        int count = msg->m_nNumServerClasses;
        DeleteClasses_140216050(self->m_pClasses);
        self->m_pClasses = new ServerClassEntry[count];

        for (int i = 0; i < count; ++i)
        {
            ClassInfoEntry* entry = &msg->m_pClasses[i];
            char* tableName = CopyString_140210BD0(entry->m_szTableName);
            self->m_pClasses[entry->m_nClassID].m_pTableName = tableName;
            char* className = CopyString_140210BD0(entry->m_szClassName);
            self->m_pClasses[entry->m_nClassID].m_pClassName = className;
        }

        CClientStateBase* base = reinterpret_cast<CClientStateBase*>(reinterpret_cast<u8*>(self) - 0x10);
        if (!base->vtable->LinkClasses(base))
        {
            CleanupClassInfo(self, self->m_pClasses);
            ConMsg_14022F9A0(1, "ProcessClassInfo: LinkClasses failed\n");
            return false;
        }

        for (int i = 0; i < self->m_nNumClasses; ++i)
        {
            int id = msg->m_pClasses[i].m_nClassID;
            if (id >= self->m_nNumClasses)
            {
                ConMsg_14022F9A0(1, "ProcessClassInfo: invalid class index (%d).\n", id);
                return false;
            }
            PointerOps::ThroughCarry(self->m_pClasses)[id].m_nFlags = 0xffff;
        }
    }
    else
    {
        int count = msg->m_nNumClasses;
        self->m_nNumClasses = count;
        self->m_pClasses = new ServerClassEntry[count];

        for (int i = 0; i < self->m_nNumClasses; ++i)
        {
            ClassInfoEntry* entry = &msg->m_pClasses[i];
            ServerClassEntry* classes = self->m_pClasses;
            int id = entry->m_nClassID;
            if (id >= self->m_nNumClasses)
            {
                CleanupClassInfo(self, classes);
                ConMsg_14022F9A0(1, "ProcessClassInfo: invalid class index (%d).\n", entry->m_nClassID);
                return false;
            }
            ServerClassEntry* dst = &classes[id];
            DupString(dst->m_pTableName, entry->m_szTableName);
            DupString(dst->m_pClassName, entry->m_szClassName);
        }

        CClientStateBase* base = reinterpret_cast<CClientStateBase*>(reinterpret_cast<u8*>(self) - 0x10);
        if (!base->vtable->LinkClasses(base))
        {
            CleanupClassInfo(self, self->m_pClasses);
            ConMsg_14022F9A0(1, "ProcessClassInfo: LinkClasses failed\n");
            return false;
        }
    }

    if (!self->m_b31C)
    {
        if (!CreateDecoders_14021AB00())
        {
            CleanupClassInfo(self, self->m_pClasses);
            ConMsg_14022F9A0(1, "CL_ParseClassInfo_EndClasses: CreateDecoders failed.\n");
            return false;
        }
        self->m_b31C = true;
        PostClassInfo_1402DA1C0();
    }

    return true;
}
