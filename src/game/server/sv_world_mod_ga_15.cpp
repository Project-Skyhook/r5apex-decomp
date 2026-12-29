// @decomp-flags /GA
// @decomp-remove-flags /GT
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

// --- Merged from zq2s_light_datamap.cpp ---
namespace src_m0 {
namespace LightDataMap
{
struct Memory
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t size) = 0;
};
extern "C" Memory* g_pMemAlloc_14D40B538;
extern "C" Memory* CreateGlobalMemAlloc_140462930();
extern "C" void AppendName_1401B4AA0(char*** list, char** name);

struct Names
{
    const char* className;
    u64 length;
    char** entries;
    s64 capacity;
    s64 growSize;
    int count;

    ~Names();

    template<size_t N>
    __forceinline const char* Get(char*& value, const char (&name)[N])
    {
        u64 size = length + N;
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
        value = static_cast<char*>(g_pMemAlloc_14D40B538->Alloc(size));
        u64 address;
        _addcarry_u64(0, 0, u64(value), &address);
        char* out = reinterpret_cast<char*>(address);
        strcpy(out, className);
        strcat(out, name);
        AppendName_1401B4AA0(&entries, &value);
        return value;
    }
};

struct Map;
using Input = void (*)();
struct alignas(16) Field
{
    int type;
    const char* name;
    int offset;
    u16 count;
    int flags;
    const char* external;
    void* ops;
    Input input;
    Map* embedded;
    int bytes;
    byte packed;
    int alignment;
    void* overrideField;
    int overrideCount;
    float tolerance;
    int flatOffsets[2];
    u16 tag;
};
static_assert(sizeof(Field) == 112, "Field layout");

struct Map
{
    Field* fields;
    int count;
    byte pad[28];
    Map* parent;
};

extern "C" Map g_Map_141727070;
extern "C" Map g_Map_141726FB0;
extern "C" void Input_140C95070();
extern "C" void Input_140C94EB0();
extern "C" void Input_140C94F40();
extern "C" void Input_140C94E90();
extern "C" void Input_140C94E70();
extern "C" void Input_140C94E80();
}
using namespace LightDataMap;

// @decomp va=0x140c94820 symbol=GetLightDataMap status=cleaned name=CLight::GetDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetLightDataMap(char* storage)
{
    static Names names = { "CLight", 6, nullptr, 0, 0, 0 };
    g_Map_141726FB0.parent = &g_Map_141727070;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iStyle", 0xb10, 1, 6, "style", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iDefaultStyle", 0xb14, 1, 6, "defaultstyle", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszPattern", 0xb18, 1, 6, "pattern", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_iCurrentFade", 0xb20, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_iTargetFade", 0xb21, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "FadeThink"), 0, 1, 32, nullptr, nullptr, Input_140C95070 },
        { 2, "InputSetPattern", 0, 1, 8, "SetPattern", nullptr, Input_140C94EB0 },
        { 2, "InputFadeToPattern", 0, 1, 8, "FadeToPattern", nullptr, Input_140C94F40 },
        { 0, "InputToggle", 0, 1, 8, "Toggle", nullptr, Input_140C94E90 },
        { 0, "InputTurnOn", 0, 1, 8, "TurnOn", nullptr, Input_140C94E70 },
        { 0, "InputTurnOff", 0, 1, 8, "TurnOff", nullptr, Input_140C94E80 },
    };
    g_Map_141726FB0.count = 11;
    g_Map_141726FB0.fields = fields + 1;
    return &g_Map_141726FB0;
}
} // namespace src_m0

// --- Merged from zq2s_movie_display_bindings.cpp ---
namespace src_m1 {
// Server world: registers the CMovieDisplay entity script class description.

namespace ServerClass_CMovieDisplay
{

static FORCEINLINE u64 ByteOffset(u64 n)
{
    u64 result;
    _addcarry_u64(0, 0, n, &result);
    return result;
}

struct IMemAlloc
{
    virtual void* Unused0() = 0;
    virtual void* Alloc(u64 nSize) = 0;
    virtual void* Unused2() = 0;
    virtual void* Realloc(void* pMem, u64 nSize) = 0;
    virtual void* Unused4() = 0;
    virtual void  Free(void* pMem) = 0;
};

extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc();
extern "C" void EnsureCapacity_140317430(void* vec, s64 cap);
extern "C" void UtlMem4_Grow(void* vec, s64 num);

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc();
    return g_pMemAlloc_14D40B538;
}

struct ParamTypeVec
{
    int* m_pMemory;
    s64  m_nCapacity;
    s64  m_nGrowSize;
    s32  m_Size;
    s32  m_pad;

    FORCEINLINE void SetCount(s64 n) { m_nGrowSize = 1; Reserve(n); }
    FORCEINLINE void Reserve(s64 n) { EnsureCapacity_140317430(this, n); }
    FORCEINLINE void Grow(s64 num) { UtlMem4_Grow(this, num); }
    FORCEINLINE void AddToTail(int v)
    {
        int elem = m_Size;
        s64 num = (s64)(m_Size + 1) - m_nCapacity;
        if (num > 0) Grow(num);
        m_Size++;
        m_pMemory[elem] = v;
    }
};

extern "C" ParamTypeVec* InitIntVectorStorage_1401E9980(ParamTypeVec*, int, s64);

struct ScriptFuncBinding
{
    const char*  m_pszScriptName;
    const char*  m_pszFunction;
    const char*  m_pszDescription;
    const char*  m_pszReturnType;
    const char*  m_pszArgTypes;
    u8           m_b28;
    u8           m_bIsStatic;
    u8           pad_2a[2];
    s32          m_nFlags;
    const char*  m_pParamTypes;
    s32          m_nParamCount;
    s32          m_nReturnType;
    ParamTypeVec m_ParamVec;
    void*        m_pAdapter;

    static FORCEINLINE void Init(ScriptFuncBinding* entry, bool initialize = false)
    {
        if (!initialize)
        {
            entry->m_ParamVec.m_pMemory = nullptr;
            entry->m_ParamVec.m_nCapacity = 0;
            entry->m_ParamVec.m_nGrowSize = 0;
            entry->m_ParamVec.m_Size = 0;
        }
        entry->m_pszFunction = nullptr;
        entry->m_pszDescription = nullptr;
        entry->m_pszReturnType = nullptr;
        entry->m_pszArgTypes = nullptr;
        entry->m_b28 = 1;
        entry->m_bIsStatic = 0;
        entry->m_nReturnType = 0x21;
        entry->m_pParamTypes = nullptr;
        entry->m_nParamCount = 0;
    }
};

} // namespace ServerClass_CMovieDisplay

namespace ServerClass_CMovieDisplay
{

enum BindingInit { Direct, IndexedOffset, InitParamStorage };

template<typename T>
struct CUtlVector
{
    T*  m_pMemory;
    s64 m_nAllocCount;
    s64 m_nGrowSize;
    s32 m_nSize;
    u32 pad_1c;

    template<bool alignRemainder>
    static FORCEINLINE s64 CalcNewAllocCount(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            unsigned __int64 result;
            if (alignRemainder)
            {
                nAllocationCount = nGrowSize - (nNewSize - 1) % nGrowSize;
                _addcarry_u64(0, nAllocationCount, nNewSize - 1, &result);
            }
            else
            {
                nAllocationCount = nNewSize - 1;
                nAllocationCount -= nAllocationCount % nGrowSize;
                _addcarry_u64(0, nAllocationCount, nGrowSize, &result);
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

    template<bool alignRemainder>
    FORCEINLINE void EnsureCapacity(s64 nAllocationRequested)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nNew = CalcNewAllocCount<alignRemainder>(m_nAllocCount, m_nGrowSize, nAllocationRequested, (s64)sizeof(T));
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
        {
            m_pMemory = (T*)GetMemAlloc()->Realloc(m_pMemory, (u64)m_nAllocCount * sizeof(T));
        }
        else
        {
            u64 nBytes = (u64)m_nAllocCount * sizeof(T);
            m_pMemory = (T*)GetMemAlloc()->Alloc(nBytes);
        }
    }

    template<bool alignRemainder>
    FORCEINLINE T* AppendBinding(BindingInit initMode)
    {
        s32 idx = m_nSize;
        s64 required = idx + 1;
        if (required - m_nAllocCount > 0)
            EnsureCapacity<alignRemainder>(required);
        ++m_nSize;
        if (initMode == IndexedOffset)
        {
            size_t offset = size_t(idx) * sizeof(T);
            u64 storage;
            _addcarry_u64(0, 0, u64(m_pMemory), &storage);
            T::Init(reinterpret_cast<T*>(storage + offset));
            u64 current;
            _addcarry_u64(0, 0, u64(m_pMemory), &current);
            return reinterpret_cast<T*>(current + offset);
        }
        T* memory = m_pMemory;
        if (initMode == InitParamStorage)
        {
            auto* location = reinterpret_cast<T*>(ByteOffset(size_t(idx) * sizeof(T) + u64(memory)));
            InitIntVectorStorage_1401E9980(&location->m_ParamVec, 0, 0);
            location->m_ParamVec.m_Size = 0;
            T::Init(reinterpret_cast<T*>(ByteOffset(u64(memory)) + ByteOffset(size_t(idx) * sizeof(T))), true);
        }
        else
            T::Init(&memory[idx]);
        T* current = m_pMemory;
        return &current[idx];
    }
};

struct ScriptClassDesc
{
    const char*                   m_pszScriptName;
    const char*                   m_pszClassName;
    const char*                   m_pszDescription;
    ScriptClassDesc*              m_pBaseClass;
    CUtlVector<ScriptFuncBinding> m_Functions;
    CUtlVector<ScriptFuncBinding> m_ManualFunctions;
    u8                            m_pad60[0x10];
    void*                         m_pNext;
};

extern "C" int Append_140697E40(CUtlVector<ScriptFuncBinding>*);
extern "C" void SQ_InsertHashPair(u64, ScriptClassDesc*);
extern "C" bool g_Registered_16A329BD0;
extern "C" ScriptClassDesc g_Class_14241E530;
extern "C" ScriptClassDesc g_Base_1423A29D0;
extern "C" ScriptClassDesc g_Next_1423A31D8;
extern "C" void Adapter_140D86CE0();
extern "C" void Adapter_140D86C90();
extern "C" void Adapter_140D86C40();
extern "C" void Adapter_140D86BE0();
extern "C" void Adapter_140D86B90();
extern "C" void Adapter_140D86B30();
extern "C" void Adapter_140D86AC0();
extern "C" void Adapter_140D86A60();
extern "C" void Adapter_140D869F0();
extern "C" void Adapter_140D86980();
extern "C" void Adapter_140D86910();
extern "C" void Adapter_140D868A0();
}
using namespace ServerClass_CMovieDisplay;

using Method = void (*)();
template<BindingInit Indexed, bool Inline, bool UseAlternate, int type, int count, int... Args>
static FORCEINLINE void AddMethod(const char* methodName, const char* nativeName, const char* help,
                                  const char* ret, const char* params, Method callback)
{
    ScriptClassDesc& desc = g_Class_14241E530;
    ScriptFuncBinding& b = Inline ? *desc.m_Functions.AppendBinding<!UseAlternate>(Indexed)
                                  : desc.m_Functions.m_pMemory[Append_140697E40(&desc.m_Functions)];
    b.m_pszDescription = help;
    if (!ret)
    {
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
    }
    else
    {
        b.m_b28 = 0;
    }
    b.m_pszReturnType = ret;
    b.m_pszArgTypes = params;
    b.m_pszScriptName = methodName;
    b.m_pszFunction = nativeName;
    b.m_nFlags = count;
    if (type != 33)
        b.m_nReturnType = type;
    if (sizeof...(Args))
    {
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, sizeof...(Args));
        int added[] = { 0, (b.m_ParamVec.AddToTail(Args), 0)... };
    }
    b.m_pAdapter = reinterpret_cast<void*>(callback);
}

// @decomp va=0x140d6c4b0 symbol=Register_CMovieDisplay status=cleaned name=sub_140d6c4b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Register_CMovieDisplay()
{
    if (g_Registered_16A329BD0)
        return;
    g_Registered_16A329BD0 = true;
    ScriptClassDesc& desc = g_Class_14241E530;
    desc.m_pszDescription = "Movie Display entity.";
    desc.m_pszScriptName = "CMovieDisplay";
    desc.m_pszClassName = "CMovieDisplay";
    desc.m_pBaseClass = &g_Base_1423A29D0;
    desc.m_pNext = &g_Next_1423A31D8;

    u64 hash = 0;
    for (const char* p = "CMovieDisplay"; *p; ++p)
    {
        hash += *p;
        hash += hash << 10;
        hash ^= hash >> 6;
    }
    SQ_InsertHashPair(hash, &desc);

    AddMethod<Direct, true, true, 0, 0>("EnableMovie", "Enable", "Play movie (and show it if visibility is true).", nullptr, nullptr, Adapter_140D86CE0);
    AddMethod<IndexedOffset, true, false, 0, 0>("DisableMovie", "Disable", "Stop movie (and hide it).", nullptr, nullptr, Adapter_140D86C90);
    AddMethod<IndexedOffset, true, false, 0, 0>("ToggleMovieEnabled", "ToggleEnabled", "Toggle between enabled and disabled states.", nullptr, nullptr, Adapter_140D86C40);
    AddMethod<IndexedOffset, true, true, 0, 0, 6>("SetMovieVisibility", "ScreenVisible", "When set true, makes movie visible (if the movie is enabled).", nullptr, nullptr, Adapter_140D86BE0);
    AddMethod<IndexedOffset, true, true, 0, 0>("ToggleMovieVisibility", "ToggleVisibility", "Toggle between visibility states.", nullptr, nullptr, Adapter_140D86B90);
    AddMethod<IndexedOffset, true, false, 0, 0, 34>("SetMovie", "SetMovie", "Sets the movie to display.", nullptr, nullptr, Adapter_140D86B30);
    AddMethod<Direct, true, false, 0, 0, 34, 34>("SetMovieAndExternalAudio", "SetMovieAndExternalAudio", "Sets the movie and external audio to play.", nullptr, nullptr, Adapter_140D86AC0);
    AddMethod<Direct, true, false, 0, 0, 6>("SetUseCustomUVs", "SetUseCustomUVs", "Use custom UVs.", nullptr, nullptr, Adapter_140D86A60);
    AddMethod<Direct, true, false, 0, 0, 1>("SetUMin", "SetUMin", "Set the minimum U.", nullptr, nullptr, Adapter_140D869F0);
    AddMethod<Direct, true, false, 0, 0, 1>("SetVMin", "SetVMin", "Set the minimum V.", nullptr, nullptr, Adapter_140D86980);
    AddMethod<InitParamStorage, true, false, 0, 0, 1>("SetUMax", "SetUMax", "Set the maximum U.", nullptr, nullptr, Adapter_140D86910);
    AddMethod<Direct, false, false, 0, 0, 1>("SetVMax", "SetVMax", "Set the maximum V.", nullptr, nullptr, Adapter_140D868A0);
}
} // namespace src_m1
