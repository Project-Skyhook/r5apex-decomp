#include "tier0/pointer_bits.h"
// @decomp-flags /GA
// @decomp-remove-flags /GT
// Squirrel script class binding registration for CTitanSoul.
#include <intrin.h>
#include "tier0/platform.h"

namespace TitanSoulServerScript
{
struct IMemAlloc
{
    virtual void* Unused0() = 0;
    virtual void* Alloc(u64 nSize) = 0;
    virtual void* Unused2() = 0;
    virtual void* Realloc(void* pMem, u64 nSize) = 0;
    virtual void* Unused4() = 0;
    virtual void  Free(void* pMem) = 0;
};
extern "C" IMemAlloc* g_pMemAlloc;
extern "C" IMemAlloc* CreateGlobalMemAlloc();
extern "C" void Reserve_140317430(void* vec, s64 cap);
extern "C" void Grow_1401E9C50(void* vec, s64 num);

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

struct Arguments
{
    int* memory;
    s64  capacity;
    s64  growth;
    s32  count;
    s32  pad;
    FORCEINLINE void SetCount(s64 n) { growth = 1; Reserve(n); }
    void Reserve(s64 n);
    void Grow(s64 num);
    FORCEINLINE void AddToTail(int v)
    {
        int elem = count;
        s64 num = (s64)(elem + 1) - capacity;
        if (num > 0) Grow(num);
        count++;
        memory[elem] = v;
    }
};
inline void Arguments::Reserve(s64 n) { Reserve_140317430(this, n); }
inline void Arguments::Grow(s64 num) { Grow_1401E9C50(this, num); }

struct Entry
{
    const char* name;
    const char* native;
    const char* help;
    const char* returnType;
    const char* params;
    u8          flags;
    u8          optional;
    u8          pad_2a[2];
    s32         paramCount;
    u64         signature;
    s32         code;
    s32         type;
    Arguments   args;
    void (*callback)();

    FORCEINLINE Entry()
    {
        args.memory = nullptr;
        args.capacity = 0;
        args.growth = 0;
        args.count = 0;
        native = nullptr;
        help = nullptr;
        returnType = nullptr;
        params = nullptr;
        flags = 1;
        optional = 0;
        type = 0x21;
        signature = 0;
        code = 0;
    }
};
static_assert(sizeof(Entry) == 0x68, "Entry size");
}

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

namespace TitanSoulServerScript
{
template<typename T>
struct CUtlVector
{
    T*  m_pMemory;
    s64 m_nAllocCount;
    s64 m_nGrowSize;
    s32 m_nSize;
    u32 pad_1c;

    template<bool growFirst>
    static FORCEINLINE s64 CalcNewAllocCount(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            u64 result;
            if (growFirst)
                _addcarry_u64(0, nGrowSize - (nNewSize - 1) % nGrowSize, nNewSize - 1, &result);
            else
            {
                s64 base = nNewSize - 1;
                _addcarry_u64(0, base - _mm_cvtsi128_si64(_mm_cvtsi64_si128(base)) % nGrowSize, nGrowSize, &result);
            }
            nAllocationCount = result;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    template<bool growFirst>
    FORCEINLINE void EnsureCapacity(s64 nAllocationRequested)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nNew = CalcNewAllocCount<growFirst>(m_nAllocCount, m_nGrowSize, nAllocationRequested, (s64)sizeof(T));
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
        }
        m_nAllocCount = nNew;
        if (m_pMemory)
            m_pMemory = (T*)GetMemAlloc()->Realloc(m_pMemory, (u64)m_nAllocCount * sizeof(T));
        else
        {
            u64 nBytes = (u64)m_nAllocCount * sizeof(T);
            m_pMemory = (T*)GetMemAlloc()->Alloc(nBytes);
        }
    }

    template<bool growFirst>
    FORCEINLINE void GrowVector(s32 num = 1)
    {
        s64 nAllocationRequested = (s64)(m_nSize + num);
        if (nAllocationRequested - m_nAllocCount > 0)
            EnsureCapacity<growFirst>(nAllocationRequested);
        m_nSize += num;
    }

    static FORCEINLINE u64 CarryU64(u64 v) { u64 r; _addcarry_u64(0, v, 0, &r); return r; }
    template<bool growFirst, int mode = 0>
    FORCEINLINE s32 AddToTail()
    {
        s32 idx = m_nSize;
        GrowVector<growFirst>(1);
        if (mode == 1)
            new ((void*)((s64)m_pMemory + (u64)idx * sizeof(T))) T();
        else if (mode == 3)
            new ((void*)(reinterpret_cast<byte*>(m_pMemory) + CarryU64((u64)idx * sizeof(T)))) T();
        else
            new (&m_pMemory[idx]) T();
        return idx;
    }
};

struct Descriptor
{
    const char* name;
    const char* native;
    const char* description;
    void* parent;
    CUtlVector<Entry> methods;
    CUtlVector<Entry> manualMethods;
    u8 pad[0x10];
    void* next;
};

extern "C" bool g_bTitanSoulServerRegistered_16A35DD21;
extern "C" Descriptor g_Desc_1427D6790;
extern "C" Descriptor g_Desc_1423A29D0;
extern "C" Descriptor g_Desc_1423A31D8;
extern "C" void RegisterDescriptor_1410987F0(u64 hash, Descriptor* desc);
extern "C" int Append_140697E40(CUtlVector<Entry>* vec);
extern "C" void SetupArgs_141036880(Entry* entry);
extern "C" void Fn_140FE39C0();
extern "C" void Fn_1410369D0();
extern "C" void Fn_141036A40();
extern "C" void Fn_141036B00();
extern "C" void Fn_141036BC0();
extern "C" void Fn_141036C80();
extern "C" void Fn_141036CF0();
extern "C" void Fn_141036D70();
extern "C" void Fn_141036DF0();
extern "C" void Fn_141036E80();
extern "C" void Fn_141036F00();
extern "C" void Fn_141036F80();
extern "C" void Fn_141036FF0();
extern "C" void Fn_1410370A0();
extern "C" void Fn_141037150();
extern "C" void Fn_141037200();
extern "C" void Fn_1410372B0();
extern "C" void Fn_141037360();
extern "C" void Fn_141037410();
extern "C" void Fn_1410374C0();
extern "C" void Fn_141037570();
extern "C" void Fn_141037620();
extern "C" void Fn_1410376B0();
extern "C" void Fn_141037710();
extern "C" void Fn_141037840();
extern "C" void Fn_141037940();
extern "C" void Fn_1410379D0();
extern "C" void Fn_141037A60();
extern "C" void Fn_141037AC0();
extern "C" void Fn_141037B20();
extern "C" void Fn_141037BB0();
extern "C" void Fn_141037C10();
extern "C" void Fn_141037CA0();
extern "C" void Fn_141037D30();
extern "C" void Fn_141037D90();
extern "C" void Fn_141037E70();
extern "C" void Fn_141037F10();
extern "C" void Fn_141037FC0();
}

// @decomp va=0x1410327b0 symbol=Script_RegisterServerTitanSoulClassFuncs status=cleaned name=Script_RegisterServerTitanSoulClassFuncs subsys=server_and_world
extern "C" void Script_RegisterServerTitanSoulClassFuncs()
{
    using namespace TitanSoulServerScript;
    if (g_bTitanSoulServerRegistered_16A35DD21)
        return;
    g_bTitanSoulServerRegistered_16A35DD21 = true;
    Descriptor& desc = g_Desc_1427D6790;
    desc.description = "Titan Soul";
    desc.name = "CTitanSoul";
    desc.native = "CTitanSoul";
    desc.parent = &g_Desc_1423A29D0;
    desc.next = &g_Desc_1423A31D8;

    u64 hash = 0;
    for (const char* p = "CTitanSoul"; *p; ++p)
    {
        hash += *p;
        hash += hash << 10;
        hash ^= hash >> 6;
    }
    RegisterDescriptor_1410987F0(hash, &desc);

    {
        s32 i = desc.methods.AddToTail<true, 0>();
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Get last rodeo hit time";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "GetLastRodeoHitTime";
        e.native = "GetLastRodeoHitTime";
        e.paramCount = 0;
        e.type = 1;
        e.callback = Fn_140FE39C0;
    }
    {
        s32 i = desc.methods.AddToTail<false, 3>();
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Set last rodeo hit time";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "SetLastRodeoHitTime";
        e.native = "SetLastRodeoHitTime";
        e.paramCount = 0;
        e.type = 0;
        e.args.SetCount(1);
        e.args.AddToTail(1);
        e.callback = Fn_141037FC0;
    }
    {
        s32 i = desc.methods.AddToTail<false, 1>();
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "GetStance";
        e.native = "GetStance";
        e.paramCount = 0;
        e.type = 5;
        e.callback = Fn_141037F10;
    }
    {
        s32 i = desc.methods.AddToTail<false, 1>();
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "SetStance";
        e.native = "SetStance";
        e.paramCount = 0;
        e.type = 0;
        e.args.SetCount(1);
        e.args.AddToTail(5);
        e.callback = Fn_141037E70;
    }
    {
        s32 i = desc.methods.AddToTail<false, 1>();
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "GetPlayerSettingsName";
        e.native = "GetPlayerSettingsName";
        e.paramCount = 0;
        e.type = 41;
        e.callback = Fn_141037D90;
    }
    {
        s32 i = desc.methods.AddToTail<true, 0>();
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "SetPlayerSettingsName";
        e.native = "SetPlayerSettingsName";
        e.paramCount = 0;
        e.type = 0;
        e.args.SetCount(1);
        e.args.AddToTail(41);
        e.callback = Fn_141037D30;
    }
    {
        s32 i = desc.methods.AddToTail<true, 0>();
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "EnableDoomed";
        e.native = "EnableDoomed";
        e.paramCount = 0;
        e.type = 0;
        e.callback = Fn_141037CA0;
    }
    {
        s32 i = desc.methods.AddToTail<true, 0>();
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "DisableDoomed";
        e.native = "DisableDoomed";
        e.paramCount = 0;
        e.type = 0;
        e.callback = Fn_141037C10;
    }
    {
        s32 i = desc.methods.AddToTail<false, 0>();
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "IsDoomed";
        e.native = "IsDoomed";
        e.paramCount = 0;
        e.type = 6;
        e.callback = Fn_141037BB0;
    }
    {
        s32 i = desc.methods.AddToTail<false, 0>();
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "SetInvalidHealthBarEnt";
        e.native = "SetInvalidHealthBarEnt";
        e.paramCount = 0;
        e.type = 0;
        e.args.SetCount(1);
        e.args.AddToTail(6);
        e.callback = Fn_141037B20;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "GetInvalidHealthBarEnt";
        e.native = "GetInvalidHealthBarEnt";
        e.paramCount = 0;
        e.type = 6;
        e.callback = Fn_141037AC0;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "IsEjecting";
        e.native = "IsEjecting";
        e.paramCount = 0;
        e.type = 6;
        e.callback = Fn_141037A60;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = *PointerOps::ThroughCarry(&desc.methods.m_pMemory[i]);
        e.help = "";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "SetEjecting";
        e.native = "SetEjecting";
        e.paramCount = 0;
        e.type = 0;
        e.args.SetCount(1);
        e.args.AddToTail(6);
        e.callback = Fn_1410379D0;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Whether the Titan can be rodeo-ed by players or not";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "SetIsValidRodeoTarget";
        e.native = "SetIsValidRodeoTarget";
        e.paramCount = 0;
        e.type = 0;
        e.args.SetCount(1);
        e.args.AddToTail(6);
        e.callback = Fn_141037940;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Set active defensive placement information for AI to use";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "SetDefensivePlacement";
        e.native = "SetDefensivePlacement";
        e.paramCount = 0;
        SetupArgs_141036880(&e);
        e.callback = Fn_141037840;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Set active defensive attachment information for AI to use";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "SetDefensiveAttachment";
        e.native = "SetDefensiveAttachment";
        e.paramCount = 0;
        e.type = 0;
        e.args.SetCount(4);
        e.args.AddToTail(1);
        e.args.AddToTail(1);
        e.args.AddToTail(1);
        e.args.AddToTail(6);
        e.callback = Fn_141037710;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Returns if the titanSoul has a valid titan";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "HasValidTitan";
        e.native = "Script_HasValidTitan";
        e.paramCount = 0;
        e.type = 6;
        e.callback = Fn_1410376B0;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Gets the titan for this titanSoul entity";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "GetTitan";
        e.native = "Script_GetTitan";
        e.paramCount = 0;
        e.type = 13;
        e.callback = Fn_141037620;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "GetNextCoreChargeAvailable";
        e.native = "GetNextCoreChargeAvailable";
        e.paramCount = 0;
        e.type = 1;
        e.callback = Fn_141037570;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "SetNextCoreChargeAvailable";
        e.native = "SetNextCoreChargeAvailable";
        e.paramCount = 0;
        e.type = 0;
        e.args.SetCount(1);
        e.args.AddToTail(1);
        e.callback = Fn_1410374C0;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "GetCoreChargeExpireTime";
        e.native = "GetCoreChargeExpireTime";
        e.paramCount = 0;
        e.type = 1;
        e.callback = Fn_141037410;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "SetCoreChargeExpireTime";
        e.native = "SetCoreChargeExpireTime";
        e.paramCount = 0;
        e.type = 0;
        e.args.SetCount(1);
        e.args.AddToTail(1);
        e.callback = Fn_141037360;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "GetCoreChargeStartTime";
        e.native = "GetCoreChargeStartTime";
        e.paramCount = 0;
        e.type = 1;
        e.callback = Fn_1410372B0;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "SetCoreChargeStartTime";
        e.native = "SetCoreChargeStartTime";
        e.paramCount = 0;
        e.type = 0;
        e.args.SetCount(1);
        e.args.AddToTail(1);
        e.callback = Fn_141037200;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "GetCoreUseDuration";
        e.native = "GetCoreUseDuration";
        e.paramCount = 0;
        e.type = 1;
        e.callback = Fn_141037150;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "SetCoreUseDuration";
        e.native = "SetCoreUseDuration";
        e.paramCount = 0;
        e.type = 0;
        e.args.SetCount(1);
        e.args.AddToTail(1);
        e.callback = Fn_1410370A0;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Adds a spawn flag to the titan soul";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "AddTitanSoulSpawnFlag";
        e.native = "Script_AddTitanSoulSpawnFlag";
        e.paramCount = 0;
        e.type = 0;
        e.args.SetCount(1);
        e.args.AddToTail(5);
        e.callback = Fn_141036FF0;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Sets a bool network variable on the titan soul (see RegisterNetworkedVariable)";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "SetTitanSoulNetBool";
        e.native = "Script_SetTitanSoulNetBool";
        e.paramCount = 0;
        e.type = 0;
        e.args.SetCount(2);
        e.args.AddToTail(34);
        e.args.AddToTail(6);
        e.callback = Fn_141036F80;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Sets an int network variable on the titan soul (see RegisterNetworkedVariable)";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "SetTitanSoulNetInt";
        e.native = "Script_SetTitanSoulNetInt";
        e.paramCount = 0;
        e.type = 0;
        e.args.SetCount(2);
        e.args.AddToTail(34);
        e.args.AddToTail(5);
        e.callback = Fn_141036F00;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Sets a float network variable on the titan soul (see RegisterNetworkedVariable)";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "SetTitanSoulNetFloat";
        e.native = "Script_SetTitanSoulNetFloat";
        e.paramCount = 0;
        e.type = 0;
        e.args.SetCount(2);
        e.args.AddToTail(34);
        e.args.AddToTail(1);
        e.callback = Fn_141036E80;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Changes a float network variable on the titan soul gradually over time from its current value to the specified new value (see RegisterNetworkedVariable)";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "SetTitanSoulNetFloatOverTime";
        e.native = "Script_SetTitanSoulNetFloatOverTime";
        e.paramCount = 0;
        e.type = 0;
        e.args.SetCount(3);
        e.args.AddToTail(34);
        e.args.AddToTail(1);
        e.args.AddToTail(1);
        e.callback = Fn_141036DF0;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Sets a time (float) network variable on the titan soul (see RegisterNetworkedVariable)";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "SetTitanSoulNetTime";
        e.native = "Script_SetTitanSoulNetTime";
        e.paramCount = 0;
        e.type = 0;
        e.args.SetCount(2);
        e.args.AddToTail(34);
        e.args.AddToTail(1);
        e.callback = Fn_141036D70;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Sets an entity network variable on the titan soul (see RegisterNetworkedVariable)";
        e.signature = 0;
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "SetTitanSoulNetEnt";
        e.native = "Script_SetTitanSoulNetEnt";
        e.paramCount = 0;
        e.type = 0;
        e.args.SetCount(2);
        e.args.AddToTail(34);
        e.args.AddToTail(13);
        e.callback = Fn_141036CF0;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Gets a bool network variable on the titan soul (see RegisterNetworkedVariable)";
        _addcarry_u64(0, 0, 0, &e.signature);
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "GetTitanSoulNetBool";
        e.native = "Script_GetTitanSoulNetBool";
        e.paramCount = 0;
        e.type = 6;
        e.args.SetCount(1);
        e.args.AddToTail(34);
        e.callback = Fn_141036C80;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Gets an int network variable on the titan soul (see RegisterNetworkedVariable)";
        _addcarry_u64(0, 0, 0, &e.signature);
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "GetTitanSoulNetInt";
        e.native = "Script_GetTitanSoulNetInt";
        e.paramCount = 0;
        e.type = 5;
        e.args.SetCount(1);
        e.args.AddToTail(34);
        e.callback = Fn_141036BC0;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Gets a float network variable on the titan soul (see RegisterNetworkedVariable)";
        _addcarry_u64(0, 0, 0, &e.signature);
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "GetTitanSoulNetFloat";
        e.native = "Script_GetTitanSoulNetFloat";
        e.paramCount = 0;
        e.type = 1;
        e.args.SetCount(1);
        e.args.AddToTail(34);
        e.callback = Fn_141036B00;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Gets a time (float) network variable on the titan soul (see RegisterNetworkedVariable)";
        _addcarry_u64(0, 0, 0, &e.signature);
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "GetTitanSoulNetTime";
        e.native = "Script_GetTitanSoulNetTime";
        e.paramCount = 0;
        e.type = 1;
        e.args.SetCount(1);
        e.args.AddToTail(34);
        e.callback = Fn_141036A40;
    }
    {
        s32 i = Append_140697E40(&desc.methods);
        Entry& e = desc.methods.m_pMemory[i];
        e.help = "Gets an entity network variable on the titan soul (see RegisterNetworkedVariable)";
        _addcarry_u64(0, 0, 0, &e.signature);
        e.code = 0;
        e.optional = 0;
        e.returnType = nullptr;
        e.params = nullptr;
        e.name = "GetTitanSoulNetEnt";
        e.native = "Script_GetTitanSoulNetEnt";
        e.paramCount = 0;
        e.type = 13;
        e.args.SetCount(1);
        e.args.AddToTail(34);
        e.callback = Fn_1410369D0;
    }
}
