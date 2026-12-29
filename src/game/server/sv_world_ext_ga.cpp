// @decomp-flags /GA
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"

// --- Merged from sw1_ammo_enums_large.cpp ---
namespace src_u0 {
// Server ammo tables registration.

namespace AmmoEnums
{

struct SQRefCounted
{
    virtual void Dtor0() = 0;
    virtual void Release() = 0;
    u32 m_nRefCount; // +0x08
};

struct SQString : SQRefCounted
{
    u8    pad0c[0x14];
    void* m_pSharedState; // +0x28
};

struct SQObject
{
    u32   m_Type;   // +0x00
    s32   m_Pad04;  // +0x04
    union
    {
        s64           m_Raw64;
        s32           m_nInt;
        SQRefCounted* m_pRef;
    };              // +0x08
};

static_assert(sizeof(SQObject) == 0x10, "SQObject must be 0x10 bytes");

struct SQSharedState
{
    u8       pad00[0x4048];
    void*    m_pStringTable; // +0x4048
    u8       pad4050[0x98];
    SQObject m_Consts;       // +0x40e8
};

struct SQVM
{
    u8             pad00[0x60];
    SQSharedState* m_pSharedState; // +0x60
    u8             pad68[0x10];
    u32            m_nTop;         // +0x78
    u8             pad7c[0x0c];
    SQObject*      m_pStack;       // +0x88
};

extern "C" SQString* SQString_Create_140B34C60(void* pStringTable, const char* pszStr, s32 nLen);
extern "C" void SQ_PushString_141061A50(SQVM* v, const char* pszStr, s32 nLen);
extern "C" void SQ_PushInteger_141061C70(SQVM* v, s32 nVal);
extern "C" int SQ_NewSlot_141064250(SQVM* v, s32 idx);
extern "C" void SQ_PopConstTable_1410A2700(SQVM* v);

FORCEINLINE void AssignObj(SQObject& dst, const SQObject& src)
{
    if (src.m_Type & 0x08000000)
        ++src.m_pRef->m_nRefCount;
    if (dst.m_Type & 0x08000000)
    {
        SQRefCounted* pOld = dst.m_pRef;
        dst = src;
        if (!--pOld->m_nRefCount)
            pOld->Release();
    }
    else
    {
        dst = src;
    }
}

FORCEINLINE void PushObj(SQVM* v, const SQObject& obj)
{
    u32 idx = v->m_nTop;
    v->m_nTop = idx + 1;
    AssignObj(v->m_pStack[idx], obj);
}

FORCEINLINE void PushStringInline(SQVM* v, const char* pszStr)
{
    SQSharedState* ss = v->m_pSharedState;
    SQString* str = SQString_Create_140B34C60(ss->m_pStringTable, pszStr, -1);
    SQObject obj;
    obj.m_Type = 0x08000010;
    obj.m_Pad04 = 0;
    obj.m_pRef = str;
    str->m_pSharedState = ss;
    ++obj.m_pRef->m_nRefCount;
    PushObj(v, obj);
    if (!--obj.m_pRef->m_nRefCount)
        obj.m_pRef->Release();
}

FORCEINLINE void PushIntInline(SQVM* v, s32 val)
{
    SQObject obj;
    obj.m_Type = 0x05000002;
    obj.m_Pad04 = 0;
    obj.m_Raw64 = 0;
    obj.m_nInt = val;
    PushObj(v, obj);
}

extern "C" void SQ_NewTable_141061FB0(SQVM*);
extern "C" void Error_140464C60(const char*, ...);

struct ScriptVM
{
    void* methods;
    SQVM* vm;
    byte reserved[0x28];
    byte context;
};

struct EnumValues
{
    u16 count;
    const char* names[1];
};

struct EnumTable
{
    const char* name;
    byte reserved[10];
    byte mask;
    EnumValues* values;
};

extern "C" EnumTable g_Tables_142393940[2];
extern "C" void InitWeaponTables_140C72720(ScriptVM*);
extern "C" void SetTableName_141063790(SQVM*, const char*);

FORCEINLINE void Pop(SQVM* v)
{
    u32 top = v->m_nTop - 1;
    v->m_nTop = top;
    SQObject& o = v->m_pStack[top];
    if (o.m_Type & 0x08000000u)
    {
        o.m_Type = 0x01000001u;
        o.m_Pad04 = 0;
        SQRefCounted* p = o.m_pRef;
        o.m_Raw64 = 0;
        if (--p->m_nRefCount == 0)
            p->Release();
    }
    else
    {
        o.m_Type = 0x01000001u;
        o.m_Pad04 = 0;
        o.m_Raw64 = 0;
    }
}

}
using namespace AmmoEnums;

// @decomp va=0x140c729b0 symbol=RegisterAmmoTables_140C729B0 status=cleaned name=RegisterAmmoTables subsys=server_and_world
extern "C" DECOMP_NOINLINE void RegisterAmmoTables_140C729B0(ScriptVM* script)
{
    InitWeaponTables_140C72720(script);
    SQVM* v = script->vm;
    for (EnumTable& table : g_Tables_142393940)
    {
        if (!((table.mask >> script->context) & 1))
            continue;
        PushObj(v, v->m_pSharedState->m_Consts);
        SQ_PushString_141061A50(v, table.name, -1);
        SQ_NewTable_141061FB0(v);
        SetTableName_141063790(v, table.name);
        for (size_t i = 0; i < table.values->count; ++i)
        {
            const char* name = table.values->names[i];
            SQ_PushString_141061A50(v, name, -1);
            PushIntInline(v, int(i));
            if (SQ_NewSlot_141064250(v, -3) < 0)
                Error_140464C60("Error adding '%s' to '%s' table.", name, table.name);
        }
        if (SQ_NewSlot_141064250(v, -3) < 0)
            Error_140464C60("Error adding '%s' to const table.", table.name);
        Pop(v);
    }
}
} // namespace src_u0

// --- Merged from sw1_script_flags_large.cpp ---
namespace src_u1 {
// Server flag names registration.

namespace ServerFlagEnums
{

struct SQRefCounted
{
    virtual void Dtor0() = 0;
    virtual void Release() = 0;
    u32 m_nRefCount; // +0x08
};

struct SQObject
{
    u32   m_Type;   // +0x00
    s32   m_Pad04;  // +0x04
    union
    {
        s64           m_Raw64;
        s32           m_nInt;
        SQRefCounted* m_pRef;
    };              // +0x08
};

static_assert(sizeof(SQObject) == 0x10, "SQObject must be 0x10 bytes");

struct SQVM
{
    u8             pad00[0x60];
    void* m_pSharedState; // +0x60
    u8             pad68[0x10];
    u32            m_nTop;         // +0x78
    u8             pad7c[0x0c];
    SQObject*      m_pStack;       // +0x88
};

extern "C" void SQ_PushString_141061A50(SQVM* v, const char* pszStr, s32 nLen);
extern "C" int SQ_NewSlot_141064250(SQVM* v, s32 idx);

FORCEINLINE void AssignObj(SQObject& dst, const SQObject& src)
{
    if (src.m_Type & 0x08000000)
        ++src.m_pRef->m_nRefCount;
    if (dst.m_Type & 0x08000000)
    {
        SQRefCounted* pOld = dst.m_pRef;
        dst = src;
        if (!--pOld->m_nRefCount)
            pOld->Release();
    }
    else
    {
        dst = src;
    }
}

FORCEINLINE void PushObj(SQVM* v, const SQObject& obj)
{
    u32 idx = v->m_nTop;
    v->m_nTop = idx + 1;
    AssignObj(v->m_pStack[idx], obj);
}

FORCEINLINE void PushIntInline(SQVM* v, s32 val)
{
    SQObject obj;
    obj.m_Type = 0x05000002;
    obj.m_Pad04 = 0;
    obj.m_Raw64 = 0;
    obj.m_nInt = val;
    PushObj(v, obj);
}

extern "C" const char* g_WeaponTypeNames_14131B1C0[];
extern "C" const char* g_FlagNames_169509720[];
}
using namespace ServerFlagEnums;

// @decomp va=0x140c71410 symbol=RegisterFlagNames_140C71410 status=cleaned name=RegisterFlagNames subsys=server_and_world
extern "C" DECOMP_NOINLINE void RegisterFlagNames_140C71410(u16 type, SQVM* v, int count)
{
    for (int i = 0; i < count; ++i)
    {
        const char* name;
        switch (type)
        {
        case 0x90:
            name = g_FlagNames_169509720[i] ? g_FlagNames_169509720[i] : "";
            break;
        case 0x92:
            name = g_WeaponTypeNames_14131B1C0[i];
            break;
        default:
            name = "";
            break;
        }
        SQ_PushString_141061A50(v, name, -1);
        PushIntInline(v, 1u << i);
        SQ_NewSlot_141064250(v, -3);
    }
}
} // namespace src_u1

// --- Merged from sw1_script_indices_large.cpp ---
namespace src_u2 {
// Server entry indices registration.

namespace ServerScriptEnums
{

struct SQRefCounted
{
    virtual void Dtor0() = 0;
    virtual void Release() = 0;
    u32 m_nRefCount; // +0x08
};

struct SQObject
{
    u32   m_Type;   // +0x00
    s32   m_Pad04;  // +0x04
    union
    {
        s64           m_Raw64;
        s32           m_nInt;
        SQRefCounted* m_pRef;
    };              // +0x08
};

static_assert(sizeof(SQObject) == 0x10, "SQObject must be 0x10 bytes");

struct SQVM
{
    u8             pad00[0x60];
    void* m_pSharedState; // +0x60
    u8             pad68[0x10];
    u32            m_nTop;         // +0x78
    u8             pad7c[0x0c];
    SQObject*      m_pStack;       // +0x88
};

extern "C" void SQ_PushString_141061A50(SQVM* v, const char* pszStr, s32 nLen);
extern "C" int SQ_NewSlot_141064250(SQVM* v, s32 idx);

FORCEINLINE void AssignObj(SQObject& dst, const SQObject& src)
{
    if (src.m_Type & 0x08000000)
        ++src.m_pRef->m_nRefCount;
    if (dst.m_Type & 0x08000000)
    {
        SQRefCounted* pOld = dst.m_pRef;
        dst = src;
        if (!--pOld->m_nRefCount)
            pOld->Release();
    }
    else
    {
        dst = src;
    }
}

FORCEINLINE void PushObj(SQVM* v, const SQObject& obj)
{
    u32 idx = v->m_nTop;
    v->m_nTop = idx + 1;
    AssignObj(v->m_pStack[idx], obj);
}

FORCEINLINE void PushIntInline(SQVM* v, s32 val)
{
    SQObject obj;
    obj.m_Type = 0x05000002;
    obj.m_Pad04 = 0;
    obj.m_Raw64 = 0;
    obj.m_nInt = val;
    PushObj(v, obj);
}

struct ScriptVM
{
    void* methods;
    SQVM* vm;
};

struct Entry
{
    const char* name;
    byte reserved[0x118];
};

extern "C" void Initialize_140C38980(ScriptVM*);
extern "C" Entry* g_Entries_165C4D0E0;
extern "C" int g_Count_165C4D0F8;

}
using namespace ServerScriptEnums;

// @decomp va=0x140c38c80 symbol=RegisterEntryIndices_140C38C80 status=cleaned name=RegisterEntryIndices subsys=server_and_world
extern "C" DECOMP_NOINLINE void RegisterEntryIndices_140C38C80(ScriptVM* script)
{
    Initialize_140C38980(script);
    SQVM* v = script->vm;
    int count = g_Count_165C4D0F8;
    for (int i = 1; i < count; ++i)
    {
        const char* name = g_Entries_165C4D0E0[i].name;
        SQ_PushString_141061A50(v, name ? name : "", -1);
        PushIntInline(v, i);
        SQ_NewSlot_141064250(v, -3);
    }
}
} // namespace src_u2

// --- Merged from sw1_send_dt_playertasklist_large.cpp ---
namespace src_u3 {
// Server send init dt player tasklist.

namespace Send_DT_PlayerTasklist
{
struct Table;
using Proxy = void (*)();
extern "C" __declspec(noalias) void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" void Proxy_140E05E90();
extern "C" void Proxy_1401B3280();

struct Property
{
    int type, bits;
    Table* owner;
    float low, high;
    void* extra;
    Proxy length;
    int count, stride;
    u8 reserved[16];
    const char* name;
    int size;
    u32 pad;
    float mode;
    byte encoding;
    int flags;
    Proxy proxy;
    Proxy tableProxy;
    Table* table;
    int offset, unused, index;

    FORCEINLINE void Reset()
    {
        Clear_14119FFD0(this, 0, 128);
        count = 1;
        stride = -1;
        index = -1;
    }
    FORCEINLINE Property(const char* label, Table* child)
    {
        Reset();
        type = 10;
        name = label;
        offset = 0;
        tableProxy = Proxy_14034F7D0;
        table = child;
        flags |= 0x500;
        encoding = 128;
    }
    FORCEINLINE Property(const char* label, int at, int width, int nbits, int options, Proxy fn, int kind = 0, byte codec = 128, float lo = 0, float hi = 0, float scale = 0)
    {
        Reset();
        if (kind == 2)
        {
            type = kind;
            name = label;
            offset = at;
            if (codec <= 2)
                size = width;
            bits = nbits;
            if (codec > 2)
                size = width;
            flags = options;
            low = lo;
            high = hi;
            mode = scale;
            proxy = fn;
            encoding = codec;
            return;
        }
        if (kind == 1)
        {
            mode = scale;
            type = kind;
            name = label;
            offset = at;
            bits = nbits;
            size = width;
            flags = options;
            low = lo;
            high = hi;
            proxy = fn;
            encoding = codec;
            return;
        }
        if (kind == 4)
        {
            type = kind;
            name = label;
            offset = at;
            flags = options;
            proxy = fn;
            encoding = codec;
            return;
        }
        type = kind;
        if (kind == 9)
        {
            name = label;
            offset = at;
            bits = nbits;
            size = width;
            flags = options;
            encoding = codec;
            return;
        }

        size = width;
        name = label;
        offset = at;
        bits = nbits;
        flags = options;
        if (!fn)
        {
            proxy = nullptr;
            encoding = codec;
            return;
        }

        if (options) encoding = codec;
        if (fn == Proxy_14034F770 && options)
            proxy = Proxy_14034F7A0;
        else if (fn == Proxy_14034F780 && options)
            proxy = Proxy_14034F7B0;
        else
            proxy = fn;
        if (!options) encoding = codec;
    }
};
static_assert(sizeof(Property) == 136, "Send property layout");
struct Table
{
    Property* properties;
    int count;
    u8 pad[0x4b0 - 12];
    int state;
    const char* name;
    void* precalc;
    u64 storage[6];
    int index;
    int unused;
    byte flags;
    void* data;
};
extern "C" Property SendArray_140350190(const char*, int, int, int, Property, Proxy, byte);
extern "C" Table g_Base_1423A3C20;
extern "C" void Proxy_14034F7C0();
extern "C" Table SendTable_142390730;
}
using namespace Send_DT_PlayerTasklist;

// @decomp va=0x140c03d10 symbol=SendInit_DT_PlayerTasklist status=cleaned name=SendInit_DT_PlayerTasklist subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_PlayerTasklist()
{
    static Property props[] = {
        Property("should_never_see_this", 0x0, 4, 32, 0x0, nullptr, 0, 128),
        Property("DT_PlayerTasklist", &g_Base_1423A3C20),
        Property("m_notifyTime", 0xb10, 4, 32, 0x0, nullptr, 9, 128),
        Property("m_customInt", 0xb14, 4, 32, 0x0, nullptr, 0, 128),
        SendArray_140350190("m_taskStatus", 0xb18, 4, 13, Property("m_taskStatus", 0xb18, 4, 4, 0x1, nullptr, 0, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_taskType", 0xb4c, 4, 13, Property("m_taskType", 0xb4c, 4, 4, 0x1, nullptr, 0, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_taskCountGoal", 0xb80, 4, 13, Property("m_taskCountGoal", 0xb80, 4, 8, 0x1, nullptr, 0, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_taskCountNow", 0xbb4, 4, 13, Property("m_taskCountNow", 0xbb4, 4, 8, 0x1, nullptr, 0, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_taskFlags", 0xbe8, 4, 13, Property("m_taskFlags", 0xbe8, 4, 8, 0x1, nullptr, 0, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_taskGameTimes", 0xc1c, 4, 13, Property("m_taskGameTimes", 0xc1c, 4, 32, 0x0, nullptr, 9, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_taskInts", 0xc50, 4, 13, Property("m_taskInts", 0xc50, 4, 32, 0x0, nullptr, 0, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_taskFloats", 0xc84, 4, 13, Property("m_taskFloats", 0xc84, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f), Proxy_14034F7D0, 128),
        SendArray_140350190("m_taskEnts", 0xcb8, 4, 13, Property("m_taskEnts", 0xcb8, 4, 24, 0x1, Proxy_140E05E90, 0, 96), Proxy_14034F7D0, 128),
        Property("m_taskStringA", 0xcec, 0, 0, 0x0, Proxy_14034F7C0, 4, 128),
        Property("m_taskStringB", 0xd2c, 0, 0, 0x0, Proxy_14034F7C0, 4, 128),
        Property("m_taskStringC", 0xd6c, 0, 0, 0x0, Proxy_14034F7C0, 4, 128),
        Property("m_taskStringD", 0xdac, 0, 0, 0x0, Proxy_14034F7C0, 4, 128),
        Property("m_taskStringE", 0xdec, 0, 0, 0x0, Proxy_14034F7C0, 4, 128),
        Property("m_taskStringF", 0xe2c, 0, 0, 0x0, Proxy_14034F7C0, 4, 128),
        Property("m_taskStringG", 0xe6c, 0, 0, 0x0, Proxy_14034F7C0, 4, 128),
        Property("m_taskStringH", 0xeac, 0, 0, 0x0, Proxy_14034F7C0, 4, 128),
        Property("m_taskStringI", 0xeec, 0, 0, 0x0, Proxy_14034F7C0, 4, 128),
        Property("m_taskStringJ", 0xf2c, 0, 0, 0x0, Proxy_14034F7C0, 4, 128),
        Property("m_taskStringK", 0xf6c, 0, 0, 0x0, Proxy_14034F7C0, 4, 128),
        Property("m_taskStringL", 0xfac, 0, 0, 0x0, Proxy_14034F7C0, 4, 128),
        Property("m_taskStringM", 0xfec, 0, 0, 0x0, Proxy_14034F7C0, 4, 128)
    };
    auto& table = SendTable_142390730;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 25;
    table.name = "DT_PlayerTasklist";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    for (int i = 1; i < 26; ++i)
        props[i].owner = &table;
    return 1;
}
} // namespace src_u3

// --- Merged from sw1_send_dt_playerwaypoint_large.cpp ---
namespace src_u4 {
// Server send init dt player waypoint.

namespace Send_DT_PlayerWaypoint
{
struct Table;
using Proxy = void (*)();
extern "C" __declspec(noalias) void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" void Proxy_140E05E90();
extern "C" void Proxy_1401B3280();

struct Property
{
    int type, bits;
    Table* owner;
    float low, high;
    void* extra;
    Proxy length;
    int count, stride;
    u8 reserved[16];
    const char* name;
    int size;
    u32 pad;
    float mode;
    byte encoding;
    int flags;
    Proxy proxy;
    Proxy tableProxy;
    Table* table;
    int offset, unused, index;

    FORCEINLINE void Reset()
    {
        Clear_14119FFD0(this, 0, 128);
        count = 1;
        stride = -1;
        index = -1;
    }
    FORCEINLINE Property(const char* label, Table* child)
    {
        Reset();
        type = 10;
        name = label;
        offset = 0;
        tableProxy = Proxy_14034F7D0;
        table = child;
        flags |= 0x500;
        encoding = 128;
    }
    FORCEINLINE Property(const char* label, int at, int width, int nbits, int options, Proxy fn, int kind = 0, byte codec = 128, float lo = 0, float hi = 0, float scale = 0)
    {
        Reset();
        if (kind == 2)
        {
            type = kind;
            name = label;
            offset = at;
            if (codec <= 2)
                size = width;
            bits = nbits;
            if (codec > 2)
                size = width;
            flags = options;
            low = lo;
            high = hi;
            mode = scale;
            proxy = fn;
            encoding = codec;
            return;
        }
        if (kind == 1)
        {
            mode = scale;
            type = kind;
            name = label;
            offset = at;
            bits = nbits;
            size = width;
            flags = options;
            low = lo;
            high = hi;
            proxy = fn;
            encoding = codec;
            return;
        }
        if (kind == 4)
        {
            name = label;
            type = kind;
            offset = at;
            flags = options;
            proxy = fn;
            encoding = codec;
            return;
        }
        type = kind;
        if (kind == 9)
        {
            name = label;
            offset = at;
            bits = nbits;
            size = width;
            flags = options;
            encoding = codec;
            return;
        }

        size = width;
        name = label;
        offset = at;
        bits = nbits;
        flags = options;
        if (!fn)
        {
            proxy = nullptr;
            encoding = codec;
            return;
        }

        if (options) encoding = codec;
        if (fn == Proxy_14034F770 && options)
            proxy = Proxy_14034F7A0;
        else if (fn == Proxy_14034F780 && options)
            proxy = Proxy_14034F7B0;
        else
            proxy = fn;
        if (!options) encoding = codec;
    }
};
static_assert(sizeof(Property) == 136, "Send property layout");
struct Table
{
    Property* properties;
    int count;
    u8 pad[0x4b0 - 12];
    int state;
    const char* name;
    void* precalc;
    u64 storage[6];
    int index;
    int unused;
    byte flags;
    void* data;
};
extern "C" Property SendArray_140350190(const char*, int, int, int, Property, Proxy, byte);
extern "C" void Proxy_14034F7C0();
extern "C" void Proxy_140CE0880();
extern "C" void Proxy_140CE0910();
extern "C" void Proxy_140CE09A0();
extern "C" void Proxy_140CE0A30();
extern "C" void Proxy_140E06000();
extern "C" Table SendTable_14238E4A0;
}
using namespace Send_DT_PlayerWaypoint;

// @decomp va=0x140c081e0 symbol=SendInit_DT_PlayerWaypoint status=cleaned name=SendInit_DT_PlayerWaypoint subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_PlayerWaypoint()
{
    static Property props[] = {
        Property("should_never_see_this", 0x0, 4, 32, 0x0, nullptr, 0, 128),
        Property("m_cellX", 0x548, 4, 6, 0x1, Proxy_140CE0880, 0, 32),
        Property("m_cellY", 0x54c, 4, 6, 0x1, Proxy_140CE0910, 0, 32),
        Property("m_cellZ", 0x550, 4, 6, 0x1, Proxy_140CE09A0, 0, 32),
        Property("m_localOrigin", 0x500554, 12, 11, 0x2000, Proxy_140CE0A30, 2, 32, 0.0f, -121121.125f, 2047.0f),
        Property("m_iTeamNum", 0x594, 4, 7, 0x1, nullptr, 0, 128),
        Property("m_teamMemberIndex", 0x598, 4, 32, 0x0, nullptr, 0, 128),
        Property("m_hOwnerEntity", 0x3a0, 4, 24, 0x1, Proxy_140E05E90, 0, 96),
        Property("moveparent", 0x310, 4, 24, 0x1, Proxy_140E05E90, 0, 96),
        Property("m_parentAttachmentIndex", 0x2fc, 4, 8, 0x1, nullptr, 0, 128),
        Property("m_parentAttachmentModel", 0x304, 4, 13, 0x0, nullptr, 0, 128),
        Property("m_iSignifierName", 0x5c8, 0, 0, 0x0, Proxy_140E06000, 4, 128),
        Property("m_visibilityFlags", 0x4c4, 4, 6, 0x1, nullptr, 0, 128),
        Property("m_networkedFlags", 0xd8, 4, 25, 0x1, nullptr, 0, 128),
        Property("m_realmsBitMask", 0xae8, 8, 64, 0x1, nullptr, 7, 128),
        Property("m_waypointType", 0xb10, 4, 32, 0x0, nullptr, 0, 128),
        Property("m_waypointBitfield", 0xb14, 4, 32, 0x0, nullptr, 0, 128),
        SendArray_140350190("m_waypointEnts", 0xb18, 4, 8, Property("m_waypointEnts", 0xb18, 4, 24, 0x1, Proxy_140E05E90, 0, 96), Proxy_14034F7D0, 128),
        SendArray_140350190("m_waypointVectors", 0xb38, 12, 8, Property("m_waypointVectors", 0xb38, 12, 0, 0x4, nullptr, 2, 128, 0.0f, -121121.125f, 4294967296.0f), Proxy_14034F7D0, 128),
        SendArray_140350190("m_waypointGameTimes", 0xb98, 4, 8, Property("m_waypointGameTimes", 0xb98, 4, 32, 0x0, nullptr, 9, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_waypointInts", 0xbb8, 4, 8, Property("m_waypointInts", 0xbb8, 4, 32, 0x0, nullptr, 0, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_waypointFloats", 0xbd8, 4, 8, Property("m_waypointFloats", 0xbd8, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f), Proxy_14034F7D0, 128),
        Property("m_objectivePackedInt", 0xbf8, 4, 32, 0x0, nullptr, 0, 128),
        Property("m_waypointGroupName", 0xbfc, 0, 0, 0x0, Proxy_14034F7C0, 4, 128),
        Property("m_waypointGroupFlags", 0xc1c, 4, 32, 0x0, nullptr, 0, 128),
        Property("m_waypointCustomType", 0xc20, 0, 0, 0x0, Proxy_14034F7C0, 4, 128),
        Property("m_waypointStringA", 0xc40, 0, 0, 0x0, Proxy_14034F7C0, 4, 128),
        Property("m_waypointStringB", 0xc80, 0, 0, 0x0, Proxy_14034F7C0, 4, 128),
        Property("m_waypointAssetA", 0xcc0, 0, 0, 0x0, Proxy_14034F7C0, 4, 128),
        Property("m_waypointAssetB", 0xd40, 0, 0, 0x0, Proxy_14034F7C0, 4, 128)
    };
    auto& table = SendTable_14238E4A0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 29;
    table.name = "DT_PlayerWaypoint";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 30; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
} // namespace src_u4

// --- Merged from sw1_send_dt_scriptmoverlightweight_large.cpp ---
namespace src_u5 {
// Server send init dt script mover lightweight.

namespace Send_DT_ScriptMoverLightweight
{
struct Table;
using Proxy = void (*)();
extern "C" __declspec(noalias) void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" void Proxy_140E05E90();
extern "C" void Proxy_1401B3280();

struct Property
{
    int type, bits;
    Table* owner;
    float low, high;
    void* extra;
    Proxy length;
    int count, stride;
    u8 reserved[16];
    const char* name;
    int size;
    u32 pad;
    float mode;
    byte encoding;
    int flags;
    Proxy proxy;
    Proxy tableProxy;
    Table* table;
    int offset, unused, index;

    FORCEINLINE void Reset()
    {
        Clear_14119FFD0(this, 0, 128);
        count = 1;
        stride = -1;
        index = -1;
    }
    FORCEINLINE Property(const char* label, int at, int width, int nbits, int options, Proxy fn, int kind = 0, byte codec = 128, float lo = 0, float hi = 0, float scale = 0)
    {
        Reset();
        if (kind == 2)
        {
            type = kind;
            name = label;
            offset = at;
            if (codec <= 2 || options == 0x4000c)
                size = width;
            bits = nbits;
            if (codec > 2 && options != 0x4000c)
                size = width;
            flags = options;
            low = lo;
            high = hi;
            mode = scale;
            proxy = fn;
            encoding = codec;
            return;
        }
        if (kind == 1)
        {
            mode = scale;
            type = kind;
            name = label;
            offset = at;
            bits = nbits;
            size = width;
            flags = options;
            low = lo;
            high = hi;
            proxy = fn;
            encoding = codec;
            return;
        }
        if (kind == 4)
        {
            name = label;
            type = kind;
            offset = at;
            flags = options;
            proxy = fn;
            encoding = codec;
            return;
        }
        type = kind;
        if (kind == 9)
        {
            name = label;
            offset = at;
            bits = nbits;
            size = width;
            flags = options;
            encoding = codec;
            return;
        }

        size = width;
        name = label;
        offset = at;
        bits = nbits;
        flags = options;
        if (!fn)
        {
            proxy = nullptr;
            encoding = codec;
            return;
        }

        if (options) encoding = codec;
        if (fn == Proxy_14034F770 && options)
            proxy = Proxy_14034F7A0;
        else if (fn == Proxy_14034F780 && options)
            proxy = Proxy_14034F7B0;
        else
            proxy = fn;
        if (!options) encoding = codec;
    }
};
static_assert(sizeof(Property) == 136, "Send property layout");
struct Table
{
    Property* properties;
    int count;
    u8 pad[0x4b0 - 12];
    int state;
    const char* name;
    void* precalc;
    u64 storage[6];
    int index;
    int unused;
    byte flags;
    void* data;
};
extern "C" Property SendArray_140350190(const char*, int, int, int, Property, Proxy, byte);
extern "C" Property SendFloat_14034F860(const char*, int, int, int, int, float, float, Proxy, byte);
extern "C" Property SendVector_14034FA00(const char*, int, int, int, int, float, float, Proxy, byte);
extern "C" void Proxy_14034F6E0();
extern "C" void Proxy_140C29520();
extern "C" void Proxy_140C296C0();
extern "C" void Proxy_140CE0880();
extern "C" void Proxy_140CE0910();
extern "C" void Proxy_140CE09A0();
extern "C" Table g_Table_142389E40;

static DECOMP_NOINLINE void ConstructTable_140350580(Table* table, Property* props, int count, const char* name)
{
    table->flags &= 0xfc;
    table->name = name;
    table->data = nullptr;
    table->properties = props;
    table->count = count;
    table->precalc = nullptr;
    table->state = 0;
    table->index = -1;
    for (int i = 0; i < count; ++i)
        props[i].owner = table;
    table->storage[1] = 0;
    table->storage[0] = 0;
    table->storage[2] = 0;
    table->storage[4] = 0;
    table->storage[3] = 0;
    table->storage[5] = 0;
}
}
using namespace Send_DT_ScriptMoverLightweight;

// @decomp va=0x140c297d0 symbol=SendInit_DT_ScriptMoverLightweight status=cleaned name=SendInit_DT_ScriptMoverLightweight subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_ScriptMoverLightweight()
{
    static Property props[] = {
        Property("should_never_see_this", 0x0, 4, 32, 0x0, nullptr, 0, 128),
        Property("m_useNonPhysicsMoveInterpolation", 0x15e0, 1, 1, 0x1, Proxy_14034F770, 0, 128),
        Property("m_moveModeNonPhysics", 0x14dc, 4, 3, 0x1, nullptr, 0, 128),
        Property("m_moveModeIsLocal", 0x14e0, 1, 1, 0x1, Proxy_14034F770, 0, 128),
        SendVector_14034FA00("m_moveToStartPos", 0x1014e4, 12, 32, 0x4, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_moveToEndPos", 0x1014f0, 12, 32, 0x4, 0.0f, -121121.125f, nullptr, 128),
        Property("m_moveToTimeStart", 0x14fc, 4, 32, 0x0, nullptr, 9, 128),
        Property("m_moveToTimeEnd", 0x1500, 4, 32, 0x0, nullptr, 9, 128),
        Property("m_moveToTimeEaseIn", 0x1504, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_moveToTimeEaseOut", 0x1508, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        SendVector_14034FA00("m_moveVelocity", 0x10150c, 12, 32, 0x4, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_moveGravity", 0x101518, 12, 32, 0x4, 0.0f, -121121.125f, nullptr, 128),
        Property("m_trainStartTime", 0x1524, 4, 32, 0x0, nullptr, 9, 128),
        Property("m_trainStopTime", 0x1528, 4, 32, 0x0, nullptr, 9, 128),
        Property("m_trainStartDistance", 0x152c, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_trainCurrentNode", 0x1530, 4, 24, 0x1, Proxy_140E05E90, 0, 96),
        Property("m_trainStopNode", 0x1534, 4, 24, 0x1, Proxy_140E05E90, 0, 96),
        Property("m_trainInitialSpeed", 0x1538, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_trainGoalSpeed", 0x153c, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_trainAcceleration", 0x1540, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_trainLastNode", 0x1544, 4, 24, 0x1, Proxy_140E05E90, 0, 96),
        Property("m_trainLastDistance", 0x1548, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_trainLastSpeed", 0x154c, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_trainFollowMover", 0x1550, 4, 24, 0x1, Proxy_140E05E90, 0, 96),
        Property("m_trainFollowDistance", 0x1554, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        SendArray_140350190("m_trainBreadcrumb", 0x1558, 4, 8, Property("m_trainBreadcrumb", 0x1558, 4, 24, 0x1, Proxy_140E05E90, 0, 96), Proxy_14034F7D0, 128),
        Property("m_trainBreadcrumbBegin", 0x1578, 4, 32, 0x0, nullptr, 0, 128),
        Property("m_trainBreadcrumbCount", 0x157c, 4, 32, 0x0, nullptr, 0, 128),
        Property("m_trainAutoRollStrength", 0x1580, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_trainAutoRollLookAheadDistance", 0x1584, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_trainAutoRollMax", 0x1588, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_moverNetworkCellX", 0x15e4, 4, 6, 0x1, Proxy_140CE0880, 0, 32),
        Property("m_moverNetworkCellY", 0x15e8, 4, 6, 0x1, Proxy_140CE0910, 0, 32),
        Property("m_moverNetworkCellZ", 0x15ec, 4, 6, 0x1, Proxy_140CE09A0, 0, 32),
        Property("m_moverNetworkLocalOrigin", 0x5015f0, 12, 11, 0x2000, Proxy_140C29520, 2, 32, 0.0f, -121121.125f, 2047.0f),
        SendVector_14034FA00("m_moverNetworkLinearVelocity", 0x3015fc, 12, 512, 0x4, 0.0f, -121121.125f, nullptr, 128),
        Property("m_rotateModeNonPhysics", 0x158c, 4, 3, 0x1, nullptr, 0, 128),
        Property("m_scriptNameIndex", 0x240, 4, 12, 0x1, nullptr, 0, 128),
        Property("m_rotateModeIsLocal", 0x1590, 1, 1, 0x1, Proxy_14034F770, 0, 128),
        Property("m_rotateToTimeStart", 0x15ac, 4, 32, 0x0, nullptr, 9, 128),
        Property("m_rotateToTimeEnd", 0x15b0, 4, 32, 0x0, nullptr, 9, 128),
        Property("m_RotateToAnglesStart", 0x101594, 12, 32, 0x4000c, Proxy_14034F6E0, 2, 128, 0.0f, 360.0f, 11930465.0f),
        Property("m_RotateToAnglesEnd", 0x1015a0, 12, 32, 0x4000c, Proxy_14034F6E0, 2, 128, 0.0f, 360.0f, 11930465.0f),
        Property("m_rotateToTimeEaseIn", 0x15b4, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_rotateToTimeEaseOut", 0x15b8, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        SendVector_14034FA00("m_rotateAxis", 0x1015bc, 12, 32, 0x4, 0.0f, -121121.125f, nullptr, 128),
        Property("m_rotateSpeed", 0x15c8, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_moverNetworkLocalAngles", 0x301608, 12, 17, 0x40008, Proxy_140C296C0, 2, 1, 0.0f, 359.99725341796875f, 364.0888977050781f),
        SendVector_14034FA00("m_moverNetworkAngularVelocity", 0x1614, 12, 512, 0x4, 0.0f, -121121.125f, nullptr, 128),
        Property("moveparent", 0x310, 4, 24, 0x1, Proxy_140E05E90, 0, 96),
        Property("m_parentAttachmentType", 0x2f8, 4, 1, 0x1, nullptr, 0, 128),
        Property("m_parentAttachmentIndex", 0x2fc, 4, 8, 0x1, nullptr, 0, 128),
        Property("m_parentAttachmentHitbox", 0x300, 4, 8, 0x1, nullptr, 0, 128),
        Property("m_parentAttachmentModel", 0x304, 4, 13, 0x0, nullptr, 0, 128),
        Property("m_nModelIndex", 0xde, 2, 13, 0x0, Proxy_14034F780, 0, 128),
        SendFloat_14034F860("m_fadeDist", 0x5c4, 4, 0, 0x4, 0.0f, -121121.125f, nullptr, 128),
        Property("m_fEffects", 0xc8, 4, 16, 0x1, nullptr, 0, 128),
        Property("m_networkedFlags", 0xd8, 4, 25, 0x1, nullptr, 0, 128)
    };
    ConstructTable_140350580(&g_Table_142389E40, props + 1, 57, "DT_ScriptMoverLightweight");
    return 1;
}
} // namespace src_u5

// --- Merged from sw1_send_dt_statuseffectplugin_large.cpp ---
namespace src_u6 {
// Server send init dt status effect plugin.

namespace Send_DT_StatusEffectPlugin
{
struct Table;
using Proxy = void (*)();
extern "C" __declspec(noalias) void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" void Proxy_140E05E90();
extern "C" void Proxy_1401B3280();

struct Property
{
    int type, bits;
    Table* owner;
    float low, high;
    void* extra;
    Proxy length;
    int count, stride;
    u8 reserved[16];
    const char* name;
    int size;
    u32 pad;
    float mode;
    byte encoding;
    int flags;
    Proxy proxy;
    Proxy tableProxy;
    Table* table;
    int offset, unused, index;

    FORCEINLINE void Reset()
    {
        Clear_14119FFD0(this, 0, 128);
        count = 1;
        stride = -1;
        index = -1;
    }
    FORCEINLINE Property(const char* label, Table* child)
    {
        Reset();
        type = 10;
        name = label;
        offset = 0;
        tableProxy = Proxy_14034F7D0;
        table = child;
        flags |= 0x500;
        encoding = 128;
    }
    FORCEINLINE Property(const char* label, int at, int width, int nbits, int options, Proxy fn, int kind = 0, byte codec = 128, float lo = 0, float hi = 0, float scale = 0)
    {
        Reset();
        if (kind == 2)
        {
            type = kind;
            name = label;
            offset = at;
            if (codec <= 2)
                size = width;
            bits = nbits;
            if (codec > 2)
                size = width;
            flags = options;
            low = lo;
            high = hi;
            mode = scale;
            proxy = fn;
            encoding = codec;
            return;
        }
        if (kind == 1)
        {
            mode = scale;
            type = kind;
            name = label;
            offset = at;
            bits = nbits;
            size = width;
            flags = options;
            low = lo;
            high = hi;
            proxy = fn;
            encoding = codec;
            return;
        }
        if (kind == 4)
        {
            name = label;
            type = kind;
            offset = at;
            flags = options;
            proxy = fn;
            encoding = codec;
            return;
        }
        type = kind;
        if (kind == 9)
        {
            name = label;
            offset = at;
            bits = nbits;
            size = width;
            flags = options;
            encoding = codec;
            return;
        }

        size = width;
        name = label;
        offset = at;
        bits = nbits;
        flags = options;
        if (!fn)
        {
            proxy = nullptr;
            encoding = codec;
            return;
        }

        if (options) encoding = codec;
        if (fn == Proxy_14034F770 && options)
            proxy = Proxy_14034F7A0;
        else if (fn == Proxy_14034F780 && options)
            proxy = Proxy_14034F7B0;
        else
            proxy = fn;
        if (!options) encoding = codec;
    }
};
static_assert(sizeof(Property) == 136, "Send property layout");
struct Table
{
    Property* properties;
    int count;
    u8 pad[0x4b0 - 12];
    int state;
    const char* name;
    void* precalc;
    u64 storage[6];
    int index;
    int unused;
    byte flags;
    void* data;
};
extern "C" Property SendArray_140350190(const char*, int, int, int, Property, Proxy, byte);
extern "C" Table g_Base_14238C200;
extern "C" Table g_Base_142390C40;
extern "C" Table SendTable_1423930A0;
}
using namespace Send_DT_StatusEffectPlugin;

// @decomp va=0x140c37330 symbol=SendInit_DT_StatusEffectPlugin status=cleaned name=SendInit_DT_StatusEffectPlugin subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_StatusEffectPlugin()
{
    static Property props[] = {
        Property("should_never_see_this", 0x0, 4, 32, 0x0, nullptr, 0, 128),
        Property("m_hOwnerEntity", 0x3a0, 4, 24, 0x1, Proxy_140E05E90, 0, 96),
        SendArray_140350190("m_statusEffectsTimedPluginNV", 0xb10, 24, 1, Property(nullptr, &g_Base_142390C40), Proxy_14034F7D0, 128),
        SendArray_140350190("m_statusEffectsEndlessPluginNV", 0xb28, 16, 1, Property(nullptr, &g_Base_14238C200), Proxy_14034F7D0, 128)
    };
    auto& table = SendTable_1423930A0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 3;
    table.name = "DT_StatusEffectPlugin";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    for (int i = 1; i < 4; ++i)
        props[i].owner = &table;
    return 1;
}
} // namespace src_u6

// --- Merged from sw1_status_effects_large.cpp ---
namespace src_u7 {
// Server status effects registration.

namespace StatusEnums
{

struct SQRefCounted
{
    virtual void Dtor0() = 0;
    virtual void Release() = 0;
    u32 m_nRefCount; // +0x08
};

struct SQString : SQRefCounted
{
    u8    pad0c[0x14];
    void* m_pSharedState; // +0x28
};

struct SQObject
{
    u32   m_Type;   // +0x00
    s32   m_Pad04;  // +0x04
    union
    {
        s64           m_Raw64;
        s32           m_nInt;
        SQRefCounted* m_pRef;
    };              // +0x08
};

static_assert(sizeof(SQObject) == 0x10, "SQObject must be 0x10 bytes");

struct SQSharedState
{
    u8       pad00[0x4048];
    void*    m_pStringTable; // +0x4048
    u8       pad4050[0x98];
    SQObject m_Consts;       // +0x40e8
};

struct SQVM
{
    u8             pad00[0x60];
    SQSharedState* m_pSharedState; // +0x60
    u8             pad68[0x10];
    u32            m_nTop;         // +0x78
    u8             pad7c[0x0c];
    SQObject*      m_pStack;       // +0x88
};

extern "C" SQString* SQString_Create_140B34C60(void* pStringTable, const char* pszStr, s32 nLen);
extern "C" void SQ_PushString_141061A50(SQVM* v, const char* pszStr, s32 nLen);
extern "C" void SQ_PushInteger_141061C70(SQVM* v, s32 nVal);
extern "C" int SQ_NewSlot_141064250(SQVM* v, s32 idx);
extern "C" void SQ_PopConstTable_1410A2700(SQVM* v);

FORCEINLINE void AssignObj(SQObject& dst, const SQObject& src)
{
    if (src.m_Type & 0x08000000)
        ++src.m_pRef->m_nRefCount;
    if (dst.m_Type & 0x08000000)
    {
        SQRefCounted* pOld = dst.m_pRef;
        dst = src;
        if (!--pOld->m_nRefCount)
            pOld->Release();
    }
    else
    {
        dst = src;
    }
}

FORCEINLINE void PushObj(SQVM* v, const SQObject& obj)
{
    u32 idx = v->m_nTop;
    v->m_nTop = idx + 1;
    AssignObj(v->m_pStack[idx], obj);
}

FORCEINLINE void PushStringInline(SQVM* v, const char* pszStr)
{
    SQSharedState* ss = v->m_pSharedState;
    SQString* str = SQString_Create_140B34C60(ss->m_pStringTable, pszStr, -1);
    SQObject obj;
    obj.m_Type = 0x08000010;
    obj.m_Pad04 = 0;
    obj.m_pRef = str;
    str->m_pSharedState = ss;
    ++obj.m_pRef->m_nRefCount;
    PushObj(v, obj);
    if (!--obj.m_pRef->m_nRefCount)
        obj.m_pRef->Release();
}

FORCEINLINE void PushIntInline(SQVM* v, s32 val)
{
    SQObject obj;
    obj.m_Type = 0x05000002;
    obj.m_Pad04 = 0;
    obj.m_Raw64 = 0;
    obj.m_nInt = val;
    PushObj(v, obj);
}

extern "C" void SQ_NewTable_141061FB0(SQVM*);
extern "C" void Error_140464C60(const char*, ...);

struct ScriptVM
{
    void* methods;
    SQVM* vm;
};

extern "C" int g_EffectCount_14D4EB698;
extern "C" const char* g_EffectNames_169514B30[];
extern "C" void InitStatusEffects_140C329A0(ScriptVM*);

FORCEINLINE void EndTable(SQVM* v, const char* name)
{
    if (SQ_NewSlot_141064250(v, -3) < 0)
        Error_140464C60("Error adding '%s' to const table.", name);
}

FORCEINLINE void Pop(SQVM* v)
{
    u32 top = v->m_nTop - 1;
    v->m_nTop = top;
    SQObject& o = v->m_pStack[top];
    if (o.m_Type & 0x08000000u)
    {
        o.m_Type = 0x01000001u;
        o.m_Pad04 = 0;
        SQRefCounted* p = o.m_pRef;
        o.m_Raw64 = 0;
        if (--p->m_nRefCount == 0)
            p->Release();
    }
    else
    {
        o.m_Type = 0x01000001u;
        o.m_Pad04 = 0;
        o.m_Raw64 = 0;
    }
}

}
using namespace StatusEnums;

// @decomp va=0x140c32eb0 symbol=RegisterStatusEffects_140C32EB0 status=cleaned name=RegisterStatusEffects subsys=server_and_world
extern "C" DECOMP_NOINLINE void RegisterStatusEffects_140C32EB0(ScriptVM* script)
{
    InitStatusEffects_140C329A0(script);
    SQVM* v = script->vm;
    PushObj(v, v->m_pSharedState->m_Consts);
    PushStringInline(v, "eStatusEffect");
    SQ_NewTable_141061FB0(v);
    for (int i = 0; i < g_EffectCount_14D4EB698; ++i)
    {
        const char* name = g_EffectNames_169514B30[i] ? g_EffectNames_169514B30[i] : "";
        SQ_PushString_141061A50(v, name, -1);
        PushIntInline(v, i);
        if (SQ_NewSlot_141064250(v, -3) < 0)
            Error_140464C60("Error adding '%s' to '%s' table.", name, "eStatusEffect");
    }
    EndTable(v, "eStatusEffect");
    Pop(v);
}
} // namespace src_u7

// --- Merged from sw1_waypoint_enum_large.cpp ---
namespace src_u8 {
// Server player waypoint enums registration.

namespace ScriptEnums
{

struct SQRefCounted
{
    virtual void Dtor0() = 0;
    virtual void Release() = 0;
    u32 m_nRefCount; // +0x08
};

struct SQString : SQRefCounted
{
    u8    pad0c[0x14];
    void* m_pSharedState; // +0x28
};

struct SQObject
{
    u32   m_Type;   // +0x00
    s32   m_Pad04;  // +0x04
    union
    {
        s64           m_Raw64;
        s32           m_nInt;
        SQRefCounted* m_pRef;
    };              // +0x08
};

static_assert(sizeof(SQObject) == 0x10, "SQObject must be 0x10 bytes");

struct SQSharedState
{
    u8       pad00[0x4048];
    void*    m_pStringTable; // +0x4048
    u8       pad4050[0x98];
    SQObject m_Consts;       // +0x40e8
};

struct SQVM
{
    u8             pad00[0x60];
    SQSharedState* m_pSharedState; // +0x60
    u8             pad68[0x10];
    u32            m_nTop;         // +0x78
    u8             pad7c[0x0c];
    SQObject*      m_pStack;       // +0x88
};

extern "C" SQString* SQString_Create_140B34C60(void* pStringTable, const char* pszStr, s32 nLen);
extern "C" void SQ_PushString_141061A50(SQVM* v, const char* pszStr, s32 nLen);
extern "C" void SQ_PushInteger_141061C70(SQVM* v, s32 nVal);
extern "C" int SQ_NewSlot_141064250(SQVM* v, s32 idx);
extern "C" void SQ_PopConstTable_1410A2700(SQVM* v);

FORCEINLINE void AssignObj(SQObject& dst, const SQObject& src)
{
    if (src.m_Type & 0x08000000)
        ++src.m_pRef->m_nRefCount;
    if (dst.m_Type & 0x08000000)
    {
        SQRefCounted* pOld = dst.m_pRef;
        dst = src;
        if (!--pOld->m_nRefCount)
            pOld->Release();
    }
    else
    {
        dst = src;
    }
}

FORCEINLINE void PushObj(SQVM* v, const SQObject& obj)
{
    u32 idx = v->m_nTop;
    v->m_nTop = idx + 1;
    AssignObj(v->m_pStack[idx], obj);
}

FORCEINLINE void PushStringInline(SQVM* v, const char* pszStr)
{
    SQSharedState* ss = v->m_pSharedState;
    SQString* str = SQString_Create_140B34C60(ss->m_pStringTable, pszStr, -1);
    SQObject obj;
    obj.m_Type = 0x08000010;
    obj.m_Pad04 = 0;
    obj.m_pRef = str;
    str->m_pSharedState = ss;
    ++obj.m_pRef->m_nRefCount;
    PushObj(v, obj);
    if (!--obj.m_pRef->m_nRefCount)
        obj.m_pRef->Release();
}

FORCEINLINE void PushIntInline(SQVM* v, s32 val)
{
    SQObject obj;
    obj.m_Type = 0x05000002;
    obj.m_Pad04 = 0;
    obj.m_Raw64 = 0;
    obj.m_nInt = val;
    PushObj(v, obj);
}

extern "C" void SQ_NewTable_141061FB0(SQVM*);
extern "C" void Error_140464C60(const char*, ...);

struct ScriptVM
{
    void* methods;
    SQVM* vm;
};

FORCEINLINE void RegisterEntry(SQVM* v, const char* name, s32 value, const char* fullName)
{
    PushStringInline(v, name);
    PushIntInline(v, value);
    if (SQ_NewSlot_141064250(v, -3) < 0)
        Error_140464C60("Error adding entry '%s'.", fullName);
}

FORCEINLINE void Pop(SQVM* v)
{
    u32 top = v->m_nTop - 1;
    v->m_nTop = top;
    SQObject& o = v->m_pStack[top];
    if (o.m_Type & 0x08000000u)
    {
        o.m_Type = 0x01000001u;
        o.m_Pad04 = 0;
        SQRefCounted* p = o.m_pRef;
        o.m_Raw64 = 0;
        if (--p->m_nRefCount == 0)
            p->Release();
    }
    else
    {
        o.m_Type = 0x01000001u;
        o.m_Pad04 = 0;
        o.m_Raw64 = 0;
    }
}

}
using namespace ScriptEnums;

// @decomp va=0x140c06c20 symbol=RegisterPlayerWaypointEnums status=cleaned name=RegisterPlayerWaypointEnums subsys=server_and_world
extern "C" DECOMP_NOINLINE void RegisterPlayerWaypointEnums(ScriptVM* script)
{
    SQVM* v = script->vm;
    PushObj(v, v->m_pSharedState->m_Consts);
    PushStringInline(v, "eTrackingPOIPriority");
    SQ_NewTable_141061FB0(v);
    RegisterEntry(v, "VERY_LOW", 0, "eTrackingPOIPriority.VERY_LOW");
    RegisterEntry(v, "LOW", 1, "eTrackingPOIPriority.LOW");
    RegisterEntry(v, "NORMAL", 2, "eTrackingPOIPriority.NORMAL");
    RegisterEntry(v, "HIGH", 3, "eTrackingPOIPriority.HIGH");
    RegisterEntry(v, "VERY_HIGH", 4, "eTrackingPOIPriority.VERY_HIGH");
    RegisterEntry(v, "MAX", 5, "eTrackingPOIPriority.MAX");
    if (SQ_NewSlot_141064250(v, -3) < 0)
        Error_140464C60("Error adding '%s' to const table.", "eTrackingPOIPriority");
    Pop(v);
}
} // namespace src_u8

// --- Merged from sw1_weapon_enums_large.cpp ---
namespace src_u9 {
// Server weapon enums registration.

namespace WeaponEnums
{

struct SQRefCounted
{
    virtual void Dtor0() = 0;
    virtual void Release() = 0;
    u32 m_nRefCount; // +0x08
};

struct SQString : SQRefCounted
{
    u8    pad0c[0x14];
    void* m_pSharedState; // +0x28
};

struct SQObject
{
    u32   m_Type;   // +0x00
    s32   m_Pad04;  // +0x04
    union
    {
        s64           m_Raw64;
        s32           m_nInt;
        SQRefCounted* m_pRef;
    };              // +0x08
};

static_assert(sizeof(SQObject) == 0x10, "SQObject must be 0x10 bytes");

struct SQSharedState
{
    u8       pad00[0x4048];
    void*    m_pStringTable; // +0x4048
    u8       pad4050[0x98];
    SQObject m_Consts;       // +0x40e8
};

struct SQVM
{
    u8             pad00[0x60];
    SQSharedState* m_pSharedState; // +0x60
    u8             pad68[0x10];
    u32            m_nTop;         // +0x78
    u8             pad7c[0x0c];
    SQObject*      m_pStack;       // +0x88
};

extern "C" SQString* SQString_Create_140B34C60(void* pStringTable, const char* pszStr, s32 nLen);
extern "C" void SQ_PushString_141061A50(SQVM* v, const char* pszStr, s32 nLen);
extern "C" void SQ_PushInteger_141061C70(SQVM* v, s32 nVal);
extern "C" int SQ_NewSlot_141064250(SQVM* v, s32 idx);
extern "C" void SQ_PopConstTable_1410A2700(SQVM* v);

FORCEINLINE void AssignObj(SQObject& dst, const SQObject& src)
{
    if (src.m_Type & 0x08000000)
        ++src.m_pRef->m_nRefCount;
    if (dst.m_Type & 0x08000000)
    {
        SQRefCounted* pOld = dst.m_pRef;
        dst = src;
        if (!--pOld->m_nRefCount)
            pOld->Release();
    }
    else
    {
        dst = src;
    }
}

FORCEINLINE void PushObj(SQVM* v, const SQObject& obj)
{
    u32 idx = v->m_nTop;
    v->m_nTop = idx + 1;
    AssignObj(v->m_pStack[idx], obj);
}

FORCEINLINE void PushStringInline(SQVM* v, const char* pszStr)
{
    SQSharedState* ss = v->m_pSharedState;
    SQString* str = SQString_Create_140B34C60(ss->m_pStringTable, pszStr, -1);
    SQObject obj;
    obj.m_Type = 0x08000010;
    obj.m_Pad04 = 0;
    obj.m_pRef = str;
    str->m_pSharedState = ss;
    ++obj.m_pRef->m_nRefCount;
    PushObj(v, obj);
    if (!--obj.m_pRef->m_nRefCount)
        obj.m_pRef->Release();
}

FORCEINLINE void PushIntInline(SQVM* v, s32 val)
{
    SQObject obj;
    obj.m_Type = 0x05000002;
    obj.m_Pad04 = 0;
    obj.m_Raw64 = 0;
    obj.m_nInt = val;
    PushObj(v, obj);
}

extern "C" void SQ_NewTable_141061FB0(SQVM*);
extern "C" void Error_140464C60(const char*, ...);

struct ScriptVM
{
    void* methods;
    SQVM* vm;
};

FORCEINLINE void RegisterEntry(SQVM* v, const char* name, s32 value, const char* fullName)
{
    PushStringInline(v, name);
    PushIntInline(v, value);
    if (SQ_NewSlot_141064250(v, -3) < 0)
        Error_140464C60("Error adding entry '%s'.", fullName);
}

struct WeaponVar
{
    const char* name;
    byte data[24];
};
extern "C" WeaponVar g_Vars_165C41D60[984];

FORCEINLINE void RegisterOutline(SQVM* v, const char* name, s32 value, const char* fullName)
{
    SQ_PushString_141061A50(v, name, -1);
    SQ_PushInteger_141061C70(v, value);
    if (SQ_NewSlot_141064250(v, -3) < 0)
        Error_140464C60("Error adding entry '%s'.", fullName);
}

FORCEINLINE void EndTable(SQVM* v, const char* name)
{
    if (SQ_NewSlot_141064250(v, -3) < 0)
        Error_140464C60("Error adding '%s' to const table.", name);
}

FORCEINLINE void Pop(SQVM* v)
{
    u32 top = v->m_nTop - 1;
    v->m_nTop = top;
    SQObject& o = v->m_pStack[top];
    if (o.m_Type & 0x08000000u)
    {
        o.m_Type = 0x01000001u;
        o.m_Pad04 = 0;
        SQRefCounted* p = o.m_pRef;
        o.m_Raw64 = 0;
        if (--p->m_nRefCount == 0)
            p->Release();
    }
    else
    {
        o.m_Type = 0x01000001u;
        o.m_Pad04 = 0;
        o.m_Raw64 = 0;
    }
}

}
using namespace WeaponEnums;

// @decomp va=0x140c73cb0 symbol=RegisterWeaponEnums status=cleaned name=RegisterWeaponEnums subsys=server_and_world
extern "C" DECOMP_NOINLINE void RegisterWeaponEnums(ScriptVM* script)
{
    SQVM* v = script->vm;
    PushObj(v, v->m_pSharedState->m_Consts);
    PushStringInline(v, "eWeaponVar");
    SQ_NewTable_141061FB0(v);
    for (int i = 0; i < 984; ++i)
    {
        SQ_PushString_141061A50(v, g_Vars_165C41D60[i].name, -1);
        PushIntInline(v, i);
        if (SQ_NewSlot_141064250(v, -3) < 0)
            Error_140464C60("Error adding '%s' to '%s' table.", g_Vars_165C41D60[i].name, "eWeaponVar");
    }
    EndTable(v, "eWeaponVar");

    PushStringInline(v, "eWeaponFireMode");
    SQ_NewTable_141061FB0(v);
    RegisterEntry(v, "automatic", 0, "eWeaponFireMode.automatic");
    RegisterEntry(v, "offhand", 1, "eWeaponFireMode.offhand");
    RegisterEntry(v, "offhandInstant", 2, "eWeaponFireMode.offhandInstant");
    RegisterEntry(v, "offhandHybrid", 3, "eWeaponFireMode.offhandHybrid");
    RegisterEntry(v, "offhandMelee", 4, "eWeaponFireMode.offhandMelee");
    RegisterEntry(v, "offhandMeleeHybrid", 5, "eWeaponFireMode.offhandMeleeHybrid");
    EndTable(v, "eWeaponFireMode");

    PushStringInline(v, "eActiveInventorySlot");
    SQ_NewTable_141061FB0(v);
    RegisterEntry(v, "mainHand", 0, "eActiveInventorySlot.mainHand");
    RegisterEntry(v, "altHand", 1, "eActiveInventorySlot.altHand");
    RegisterEntry(v, "utility", 2, "eActiveInventorySlot.utility");
    EndTable(v, "eActiveInventorySlot");

    PushStringInline(v, "eWeaponHolsterType");
    SQ_NewTable_141061FB0(v);
    RegisterEntry(v, "defaultHolster", 0, "eWeaponHolsterType.defaultHolster");
    RegisterEntry(v, "rifle", 1, "eWeaponHolsterType.rifle");
    RegisterOutline(v, "pistol", 2, "eWeaponHolsterType.pistol");
    RegisterOutline(v, "antiTitan", 3, "eWeaponHolsterType.antiTitan");
    EndTable(v, "eWeaponHolsterType");

    SQ_PushString_141061A50(v, "eWeaponDamageFalloffType", -1);
    SQ_NewTable_141061FB0(v);
    RegisterOutline(v, "linear", 0, "eWeaponDamageFalloffType.linear");
    RegisterOutline(v, "inverse", 1, "eWeaponDamageFalloffType.inverse");
    EndTable(v, "eWeaponDamageFalloffType");

    SQ_PushString_141061A50(v, "eSmartAmmoHudType", -1);
    SQ_NewTable_141061FB0(v);
    RegisterOutline(v, "none", 0, "eSmartAmmoHudType.none");
    RegisterOutline(v, "smartPistol", 1, "eSmartAmmoHudType.smartPistol");
    RegisterOutline(v, "rocketLauncher", 2, "eSmartAmmoHudType.rocketLauncher");
    RegisterOutline(v, "homingRockets", 3, "eSmartAmmoHudType.homingRockets");
    RegisterOutline(v, "shoulderRockets", 4, "eSmartAmmoHudType.shoulderRockets");
    RegisterOutline(v, "arcTool", 5, "eSmartAmmoHudType.arcTool");
    RegisterOutline(v, "predatorCannon", 6, "eSmartAmmoHudType.predatorCannon");
    EndTable(v, "eSmartAmmoHudType");

    SQ_PushString_141061A50(v, "eSmartAmmoWeaponType", -1);
    SQ_NewTable_141061FB0(v);
    RegisterOutline(v, "bullet", 0, "eSmartAmmoWeaponType.bullet");
    RegisterOutline(v, "homingMissile", 1, "eSmartAmmoWeaponType.homingMissile");
    EndTable(v, "eSmartAmmoWeaponType");

    SQ_PushString_141061A50(v, "eSmartAmmoLockType", -1);
    SQ_NewTable_141061FB0(v);
    RegisterOutline(v, "none", 0, "eSmartAmmoLockType.none");
    RegisterOutline(v, "smallType", 1, "eSmartAmmoLockType.smallType");
    RegisterOutline(v, "large", 2, "eSmartAmmoLockType.large");
    RegisterOutline(v, "special", 3, "eSmartAmmoLockType.special");
    RegisterOutline(v, "anyType", 4, "eSmartAmmoLockType.anyType");
    EndTable(v, "eSmartAmmoLockType");

    SQ_PushString_141061A50(v, "eWeaponBallisticType", -1);
    SQ_NewTable_141061FB0(v);
    RegisterOutline(v, "bolt", 0, "eWeaponBallisticType.bolt");
    RegisterOutline(v, "hitscan", 1, "eWeaponBallisticType.hitscan");
    EndTable(v, "eWeaponBallisticType");
    Pop(v);
}
} // namespace src_u9

// --- Merged from sw2_send_140D4E1F0_large.cpp ---
namespace src_u10 {
// Server send init dt breakable surface.

namespace Send_DT_BreakableSurface
{
struct Table;
using Proxy = void (*)();
extern "C" __declspec(noalias) void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" void Proxy_140E05E90();
extern "C" void Proxy_1401B3280();
extern "C" void Proxy_140CE0620();
extern "C" void Proxy_14034F7E0();
struct Property
{
    int type, bits;
    Table* owner;
    float low, high;
    void* extra;
    Proxy length;
    int count, stride;
    u8 reserved[16];
    const char* name;
    int size;
    u32 pad;
    float mode;
    byte encoding;
    int flags;
    Proxy proxy;
    Proxy tableProxy;
    Table* table;
    int offset, unused, index;

    FORCEINLINE void Reset()
    {
        Clear_14119FFD0(this, 0, 128);
        count = 1;
        stride = -1;
        index = -1;
    }
    FORCEINLINE Property(const char* label, int at, int width, int nbits, int options, Proxy fn, int kind = 0, byte codec = 128, float lo = 0, float hi = 0, float scale = 0)
    {
        Reset();
        if (kind == 2)
        {
            type = kind;
            name = label;
            offset = at;
            if (codec <= 2)
                size = width;
            bits = nbits;
            if (codec > 2)
                size = width;
            flags = options;
            low = lo;
            high = hi;
            mode = scale;
            proxy = fn;
            encoding = codec;
            return;
        }
        if (kind == 1)
        {
            mode = scale;
            type = kind;
            name = label;
            offset = at;
            bits = nbits;
            size = width;
            flags = options;
            low = lo;
            high = hi;
            proxy = fn;
            encoding = codec;
            return;
        }
        if (kind == 4)
        {
            name = label;
            type = kind;
            offset = at;
            flags = options;
            proxy = fn;
            encoding = codec;
            return;
        }
        type = kind;
        if (kind == 9)
        {
            name = label;
            offset = at;
            bits = nbits;
            size = width;
            flags = options;
            encoding = codec;
            return;
        }

        size = width;
        name = label;
        offset = at;
        bits = nbits;
        flags = options;
        if (!fn)
        {
            proxy = nullptr;
            encoding = codec;
            return;
        }

        if (options) encoding = codec;
        if (fn == Proxy_14034F770 && options)
            proxy = Proxy_14034F7A0;
        else if (fn == Proxy_14034F780 && options)
            proxy = Proxy_14034F7B0;
        else
            proxy = fn;
        if (!options) encoding = codec;
    }
    FORCEINLINE Property(const char* label, Table* base, int at, int options)
    {
        Reset();
        type = 10;
        name = label;
        offset = at;
        table = base;
        tableProxy = Proxy_14034F7D0;
        flags |= options;
        encoding = 128;
    }
    FORCEINLINE Property(const char* label, Table* base, int at, Proxy fn)
    {
        Reset();
        int options = flags;
        name = label;
        type = 10;
        offset = at;
        table = base;
        tableProxy = fn;
        encoding = 128;
        if (fn == Proxy_14034F7D0 || fn == Proxy_14034F7E0)
            options |= 0x100;
        if (fn == Proxy_14034F7D0)
            options |= 0x400;
        flags = options;
    }
};
static_assert(sizeof(Property) == 136, "Send property layout");
struct Table
{
    Property* properties;
    int count;
    u8 pad[0x4b0 - 12];
    int state;
    const char* name;
    void* precalc;
    u64 storage[6];
    int index;
    int unused;
    byte flags;
    void* data;
};
extern "C" Property SendArray_140350190(const char*, int, int, int, Property, Proxy, byte);
extern "C" Table Base_1423A3C20;
extern "C" Property SendVector_14034FA00(const char*, int, int, int, int, float, float, Proxy, byte);
extern "C" Table SendTable_1423A6D20;
}
using namespace Send_DT_BreakableSurface;

// @decomp va=0x140d4e1f0 symbol=SendInit_DT_BreakableSurface status=cleaned name=SendInit_DT_BreakableSurface subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_BreakableSurface()
{
    static Property props[] = {
        Property("should_never_see_this", 0x0, 4, 32, 0x0, nullptr),
        Property("DT_BreakableSurface", &Base_1423A3C20, 0x0, 0x500),
        Property("m_nNumWide", 0xc10, 4, 8, 0x1, nullptr),
        Property("m_nNumHigh", 0xc14, 4, 8, 0x1, nullptr),
        Property("m_flPanelWidth", 0xc18, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_flPanelHeight", 0xc1c, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        SendVector_14034FA00("m_vNormal", 0x100c20, 12, -1, 4, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_vUp", 0x100c2c, 12, -1, 4, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_vCorner", 0x100c38, 12, -1, 2, 0.0f, -121121.125f, nullptr, 128),
        Property("m_bIsBroken", 0xc44, 1, 1, 0x1, Proxy_14034F770),
        Property("m_nSurfaceType", 0xc48, 4, 2, 0x1, nullptr),
        SendArray_140350190("m_RawPanelBitVec", 0x10b8, 1, 256, Property("m_RawPanelBitVec", 0x10b8, 1, 1, 0x1, Proxy_14034F770), Proxy_14034F7D0, 128)
    };
    auto& table = SendTable_1423A6D20;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 11;
    table.name = "DT_BreakableSurface";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    for (int i = 1; i < 12; ++i)
        props[i].owner = &table;
    return 1;
}
} // namespace src_u10

// --- Merged from sw2_send_entity_ipra_large.cpp ---
namespace src_u11 {
// Server send init dt base entity.

namespace Send_DT_BaseEntity
{
struct Table;
using Proxy = void (*)();
extern "C" __declspec(noalias) void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" void Proxy_140E05E90();
extern "C" void Proxy_1401B3280();
extern "C" void Proxy_140CE0620();
extern "C" void Proxy_14034F7E0();
struct Property
{
    int type, bits;
    Table* owner;
    float low, high;
    void* extra;
    Proxy length;
    int count, stride;
    u8 reserved[16];
    const char* name;
    int size;
    u32 pad;
    float mode;
    byte encoding;
    int flags;
    Proxy proxy;
    Proxy tableProxy;
    Table* table;
    int offset, unused, index;

    FORCEINLINE void Reset()
    {
        Clear_14119FFD0(this, 0, 128);
        count = 1;
        stride = -1;
        index = -1;
    }
    FORCEINLINE Property(const char* label, int at, int width, int nbits, int options, Proxy fn, int kind = 0, byte codec = 128, float lo = 0, float hi = 0, float scale = 0)
    {
        Reset();
        if (kind == 2)
        {
            type = kind;
            name = label;
            offset = at;
            if (codec <= 2 || (options & 0x40000))
                size = width;
            bits = nbits;
            if (codec > 2 && !(options & 0x40000))
                size = width;
            flags = options;
            low = lo;
            high = hi;
            mode = scale;
            proxy = fn;
            encoding = codec;
            return;
        }
        if (kind == 1)
        {
            mode = scale;
            type = kind;
            name = label;
            offset = at;
            bits = nbits;
            size = width;
            flags = options;
            low = lo;
            high = hi;
            proxy = fn;
            encoding = codec;
            return;
        }
        if (kind == 4)
        {
            type = kind;
            offset = at;
            name = label;
            flags = options;
            proxy = fn;
            encoding = codec;
            return;
        }
        type = kind;
        if (kind == 9)
        {
            name = label;
            offset = at;
            bits = nbits;
            size = width;
            flags = options;
            encoding = codec;
            return;
        }

        size = width;
        name = label;
        offset = at;
        bits = nbits;
        flags = options;
        if (!fn)
        {
            proxy = nullptr;
            encoding = codec;
            return;
        }

        if (options) encoding = codec;
        if (fn == Proxy_14034F770 && options)
            proxy = Proxy_14034F7A0;
        else if (fn == Proxy_14034F780 && options)
            proxy = Proxy_14034F7B0;
        else
            proxy = fn;
        if (!options) encoding = codec;
    }
    FORCEINLINE Property(const char* label, Table* base, int at, int options)
    {
        Reset();
        type = 10;
        name = label;
        offset = at;
        table = base;
        tableProxy = Proxy_14034F7D0;
        flags |= options;
        encoding = 128;
    }
    FORCEINLINE Property(const char* label, Table* base, int at, Proxy fn)
    {
        Reset();
        type = 10;
        name = label;
        offset = at;
        int options = flags;
        table = base;
        tableProxy = fn;
        encoding = 128;
        if (fn == Proxy_14034F7D0 || fn == Proxy_14034F7E0)
            options |= 0x100;
        if (!at && fn == Proxy_14034F7D0)
            options |= 0x400;
        flags = options;
    }
};
static_assert(sizeof(Property) == 136, "Send property layout");
extern "C" Property SendArray_140350190(const char*, int, int, int, Property, Proxy, byte);
extern "C" void Proxy_140CE0880();
extern "C" void Proxy_140CE0910();
extern "C" void Proxy_140CE09A0();
extern "C" void Proxy_140CE0A30();
extern "C" Table Base_14236ECA0;
extern "C" void Proxy_14034F790();
extern "C" Property SendVector_14034FA00(const char*, int, int, int, int, float, float, Proxy, byte);
extern "C" void Proxy_14034F6E0();
extern "C" void Proxy_140E06000();
extern "C" void Proxy_140CE0520();
extern "C" Table Base_1423A4ED0;
extern "C" void Proxy_140CE0670();
extern "C" Table Base_1423A5C20;
extern "C" void Proxy_140CE0690();
extern "C" Property SendFloat_14034F860(const char*, int, int, int, int, float, float, Proxy, byte);
struct Table
{
    Property* properties; // +0x00
    int              count; // +0x08
    u8              m_pad0C[0x4A4];
    u32             m_nVal4B0;  // +0x4B0
    u32             m_pad4B4;
    const char*        name;   // +0x4B8
    u64             m_u4C0;     // +0x4C0
    u64             m_u4C8;     // +0x4C8
    u64             m_u4D0;     // +0x4D0
    u64             m_u4D8;     // +0x4D8
    u64             m_u4E0;     // +0x4E0
    u64             m_u4E8;     // +0x4E8
    u64             m_u4F0;     // +0x4F0
    int              m_nIdx4F8;  // +0x4F8
    u32             m_pad4FC;
    u8              flags;// +0x500
    u8              m_pad501[7];
    u64             m_u508;     // +0x508
};

static DECOMP_NOINLINE void ConstructTable_140350580(Table* self, Property* slots, int count, const char* cb)
{
    self->flags &= 0xFC;
    self->name = cb;
    self->m_u508 = 0;
    self->properties = slots;
    self->count = count;
    self->m_u4C0 = 0;
    self->m_nVal4B0 = 0;
    self->m_nIdx4F8 = -1;
    for (int i = 0; i < count; ++i)
        slots[i].owner = self;
    self->m_u4D0 = 0;
    self->m_u4C8 = 0;
    self->m_u4D8 = 0;
    self->m_u4E8 = 0;
    self->m_u4E0 = 0;
    self->m_u4F0 = 0;
}


extern "C" Table SendTable_1423A3C20;
}
using namespace Send_DT_BaseEntity;

// @decomp va=0x140ce1530 symbol=SendInit_DT_BaseEntity status=cleaned name=SendInit_DT_BaseEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_BaseEntity()
{
    static Property props[] = {
        Property("should_never_see_this", 0x0, 4, 32, 0x0, nullptr),
        Property("m_cellX", 0x548, 4, 6, 0x1, Proxy_140CE0880, 0, 32),
        Property("m_cellY", 0x54c, 4, 6, 0x1, Proxy_140CE0910, 0, 32),
        Property("m_cellZ", 0x550, 4, 6, 0x1, Proxy_140CE09A0, 0, 32),
        Property("m_localOrigin", 0x500554, 12, 11, 0x2000, Proxy_140CE0A30, 2, 32, 0.0f, -121121.125f, 2047.0f),
        Property("m_nModelIndex", 0xde, 2, 13, 0x0, Proxy_14034F780),
        Property("m_Collision", &Base_14236ECA0, 0x328, 0x100),
        Property("m_nRenderFX", 0xdc, 1, 8, 0x1, Proxy_14034F770),
        Property("m_nRenderMode", 0xdd, 1, 8, 0x1, Proxy_14034F770),
        Property("m_fEffects", 0xc8, 4, 16, 0x1, nullptr),
        Property("m_clrRender", 0xe0, 4, 32, 0x1, Proxy_14034F790),
        Property("m_clIntensity", 0xe4, 1, 8, 0x1, Proxy_14034F770),
        Property("m_bRenderWithViewModels", 0xfc, 1, 1, 0x1, Proxy_14034F770),
        Property("m_iTeamNum", 0x594, 4, 7, 0x1, nullptr),
        Property("m_teamMemberIndex", 0x598, 4, 32, 0x0, nullptr),
        Property("m_squadID", 0x59c, 4, 32, 0x0, nullptr),
        Property("m_grade", 0x5a0, 4, 32, 0x0, nullptr),
        Property("m_ignorePredictedTriggerFlags", 0x5a4, 4, 2, 0x1, nullptr),
        Property("m_passThroughFlags", 0x5a8, 4, 2, 0x1, nullptr),
        Property("m_passThroughThickness", 0x5ac, 4, 32, 0x0, nullptr),
        Property("m_passThroughDirection", 0x5b0, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_CollisionGroup", 0x3a4, 4, 6, 0x1, nullptr),
        Property("m_contents", 0x3a8, 4, 32, 0x1, nullptr),
        Property("m_collideWithOwner", 0x3ac, 1, 1, 0x1, Proxy_14034F770),
        Property("m_hOwnerEntity", 0x3a0, 4, 24, 0x1, Proxy_140E05E90, 0, 96),
        Property("m_dissolveEffectEntityHandle", 0x5c0, 4, 24, 0x1, Proxy_140E05E90, 0, 96),
        Property("moveparent", 0x310, 4, 24, 0x1, Proxy_140E05E90, 0, 96),
        Property("m_parentAttachmentIndex", 0x2fc, 4, 8, 0x1, nullptr),
        Property("m_parentAttachmentModel", 0x304, 4, 13, 0x0, nullptr),
        Property("m_attachmentLerpStartTime", 0x2d8, 4, 32, 0x0, nullptr, 9, 128),
        Property("m_attachmentLerpEndTime", 0x2dc, 4, 32, 0x0, nullptr, 9, 128),
        SendVector_14034FA00("m_attachmentLerpStartOrigin", 0x5002e0, 12, 11, 2, 0.0f, -121121.125f, nullptr, 128),
        Property("m_attachmentLerpStartAngles", 0x3002ec, 12, 13, 0x40008, Proxy_14034F6E0, 2, 128, 0.0f, 359.9560546875f, 22.755556106567383f),
        Property("m_iName", 0x238, 0, 0, 0x0, Proxy_140E06000, 4, 128),
        Property("m_scriptNameIndex", 0x240, 4, 12, 0x1, nullptr),
        Property("m_instanceNameIndex", 0x244, 4, 12, 0x1, nullptr),
        Property("m_holdUsePrompt", 0x2c8, 0, 0, 0x0, Proxy_140E06000, 4, 128),
        Property("m_pressUsePrompt", 0x2d0, 0, 0, 0x0, Proxy_140E06000, 4, 128),
        Property("m_iSignifierName", 0x5c8, 0, 0, 0x0, Proxy_140E06000, 4, 128),
        Property("movetype", 0x308, 1, 5, 0x10001, Proxy_14034F770),
        Property("movecollide", 0x309, 1, 3, 0x1, Proxy_14034F770),
        Property("m_localAngles", 0x300560, 12, 13, 0x40208, Proxy_140CE0520, 2, 1, 0.0f, 359.9560546875f, 22.755556106567383f),
        Property("predictable_id", &Base_1423A4ED0, 0x0, Proxy_140CE0670),
        Property("m_fadeDist", 0x5c4, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_visibilityFlags", 0x4c4, 4, 6, 0x1, nullptr),
        Property("m_bossPlayer", 0x620, 4, 24, 0x1, Proxy_140E05E90, 0, 96),
        Property("m_usableType", 0x624, 4, 21, 0x1, nullptr),
        Property("m_usablePriority", 0x628, 4, 3, 0x1, nullptr),
        Property("m_usableDistanceOverride", 0x62c, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_usableFOV", 0x630, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        Property("m_usePromptSize", 0x634, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f),
        SendArray_140350190("m_spottedByTeams", 0xa40, 8, 4, Property("m_spottedByTeams", 0xa40, 8, 64, 0x1, nullptr, 7, 128), Proxy_14034F7D0, 128),
        Property("m_phaseShiftFlags", 0x4a0, 4, 3, 0x1, nullptr),
        Property("m_baseTakeDamage", 0x4a4, 1, 3, 0x1, Proxy_14034F770),
        Property("m_invulnerableToDamageCount", 0x4a8, 4, 32, 0x1, nullptr),
        Property("m_shieldHealth", 0xab8, 4, 32, 0x0, nullptr),
        Property("m_shieldHealthMax", 0xabc, 4, 32, 0x0, nullptr),
        Property("m_firstChildEntityLink", 0xac0, 4, 14, 0x1, nullptr),
        Property("m_firstParentEntityLink", 0xac4, 4, 14, 0x1, nullptr),
        Property("HighlightSettings", &Base_1423A5C20, 0x0, Proxy_140CE0690),
        Property("m_bIsSoundCodeControllerValueSet", 0xac8, 1, 1, 0x1, Proxy_14034F770),
        SendFloat_14034F860("m_flSoundCodeControllerValue", 0xacc, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128),
        Property("m_networkedFlags", 0xd8, 4, 25, 0x1, nullptr),
        Property("m_realmsBitMask", 0xae8, 8, 64, 0x1, nullptr, 7, 128)
    };
    ConstructTable_140350580(&SendTable_1423A3C20, props + 1, 63, "DT_BaseEntity");
    return 1;
}
} // namespace src_u11

// --- Merged from sw2_send_highlight_large.cpp ---
namespace src_u12 {
// Server send init dt highlight settings.

namespace Send_DT_HighlightSettings
{
struct Table;
using Proxy = void (*)();
extern "C" __declspec(noalias) void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" void Proxy_140E05E90();
extern "C" void Proxy_1401B3280();

struct Property
{
    int type, bits;
    Table* owner;
    float low, high;
    void* extra;
    Proxy length;
    int count, stride;
    u8 reserved[16];
    const char* name;
    int size;
    u32 pad;
    float mode;
    byte encoding;
    int flags;
    Proxy proxy;
    Proxy tableProxy;
    Table* table;
    int offset, unused, index;

    FORCEINLINE void Reset()
    {
        Clear_14119FFD0(this, 0, 128);
        count = 1;
        stride = -1;
        index = -1;
    }
    FORCEINLINE Property(const char* label, int at, int width, int nbits, int options, Proxy fn, int kind = 0, byte codec = 128, float lo = 0, float hi = 0, float scale = 0)
    {
        Reset();
        if (kind == 2)
        {
            type = kind;
            name = label;
            offset = at;
            if (codec <= 2)
                size = width;
            bits = nbits;
            if (codec > 2)
                size = width;
            flags = options;
            low = lo;
            high = hi;
            mode = scale;
            proxy = fn;
            encoding = codec;
            return;
        }
        if (kind == 1)
        {
            mode = scale;
            type = kind;
            name = label;
            offset = at;
            bits = nbits;
            size = width;
            flags = options;
            low = lo;
            high = hi;
            proxy = fn;
            encoding = codec;
            return;
        }
        if (kind == 4)
        {
            name = label;
            type = kind;
            offset = at;
            flags = options;
            proxy = fn;
            encoding = codec;
            return;
        }
        type = kind;
        if (kind == 9)
        {
            name = label;
            offset = at;
            bits = nbits;
            size = width;
            flags = options;
            encoding = codec;
            return;
        }

        size = width;
        name = label;
        offset = at;
        bits = nbits;
        flags = options;
        if (!fn)
        {
            proxy = nullptr;
            encoding = codec;
            return;
        }

        if (options) encoding = codec;
        if (fn == Proxy_14034F770 && options)
            proxy = Proxy_14034F7A0;
        else if (fn == Proxy_14034F780 && options)
            proxy = Proxy_14034F7B0;
        else
            proxy = fn;
        if (!options) encoding = codec;
    }
};
static_assert(sizeof(Property) == 136, "Send property layout");
struct Table
{
    Property* properties;
    int count;
    u8 pad[0x4b0 - 12];
    int state;
    const char* name;
    void* precalc;
    u64 storage[6];
    int index;
    int unused;
    byte flags;
    void* data;
};
extern "C" Property SendArray_140350190(const char*, int, int, int, Property, Proxy, byte);
extern "C" Table SendTable_1423A5C20;
}
using namespace Send_DT_HighlightSettings;

// @decomp va=0x140ce0e00 symbol=SendInit_DT_HighlightSettings status=cleaned name=SendInit_DT_HighlightSettings subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_HighlightSettings()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        SendArray_140350190("m_highlightParams", 0x120, 12, 16, Property("m_highlightParams", 0x120, 12, 0, 0x4, nullptr, 2, 128, 0.0f, -121121.125f, 0.0f), Proxy_14034F7D0, 128),
        SendArray_140350190("m_highlightFunctionBits", 0x1e0, 4, 8, Property("m_highlightFunctionBits", 0x1e0, 4, 32, 0x1, nullptr), Proxy_14034F7D0, 128),
        SendArray_140350190("m_highlightServerFadeBases", 0x200, 4, 2, Property("m_highlightServerFadeBases", 0x200, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f), Proxy_14034F7D0, 128),
        SendArray_140350190("m_highlightServerFadeStartTimes", 0x208, 4, 2, Property("m_highlightServerFadeStartTimes", 0x208, 4, 32, 0x0, nullptr, 9, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_highlightServerFadeEndTimes", 0x210, 4, 2, Property("m_highlightServerFadeEndTimes", 0x210, 4, 32, 0x0, nullptr, 9, 128), Proxy_14034F7D0, 128),
        { "m_highlightServerContextID", 0x218, 4, 32, 0x0, nullptr },
        { "m_highlightTeamBits", 0x21c, 4, 32, 0x1, nullptr }
    };
    auto& table = SendTable_1423A5C20;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 7;
    table.name = "DT_HighlightSettings";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    for (int i = 1; i < 8; ++i)
        props[i].owner = &table;
    return 1;
}
} // namespace src_u12

// --- Merged from sw2_send_overlay_large.cpp ---
namespace src_u13 {
// Server send init dt base animating overlay.

namespace Send_DT_BaseAnimatingOverlay
{
struct Table;
using Proxy = void (*)();
extern "C" __declspec(noalias) void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" void Proxy_140E05E90();
extern "C" void Proxy_1401B3280();
extern "C" Table Base_1423A44F0;
extern "C" Table Base_1423A5710;
extern "C" void Proxy_140CE0620();
extern "C" void Proxy_14034F7E0();
struct Property
{
    int type, bits;
    Table* owner;
    float low, high;
    void* extra;
    Proxy length;
    int count, stride;
    u8 reserved[16];
    const char* name;
    int size;
    u32 pad;
    float mode;
    byte encoding;
    int flags;
    Proxy proxy;
    Proxy tableProxy;
    Table* table;
    int offset, unused, index;

    FORCEINLINE void Reset()
    {
        Clear_14119FFD0(this, 0, 128);
        count = 1;
        stride = -1;
        index = -1;
    }
    FORCEINLINE Property(const char* label, int at, int width, int nbits, int options, Proxy fn, int kind = 0, byte codec = 128, float lo = 0, float hi = 0, float scale = 0)
    {
        Reset();
        if (kind == 2)
        {
            type = kind;
            name = label;
            offset = at;
            if (codec <= 2)
                size = width;
            bits = nbits;
            if (codec > 2)
                size = width;
            flags = options;
            low = lo;
            high = hi;
            mode = scale;
            proxy = fn;
            encoding = codec;
            return;
        }
        if (kind == 1)
        {
            mode = scale;
            type = kind;
            name = label;
            offset = at;
            bits = nbits;
            size = width;
            flags = options;
            low = lo;
            high = hi;
            proxy = fn;
            encoding = codec;
            return;
        }
        if (kind == 4)
        {
            name = label;
            type = kind;
            offset = at;
            flags = options;
            proxy = fn;
            encoding = codec;
            return;
        }
        type = kind;
        if (kind == 9)
        {
            name = label;
            offset = at;
            bits = nbits;
            size = width;
            flags = options;
            encoding = codec;
            return;
        }

        size = width;
        name = label;
        offset = at;
        bits = nbits;
        flags = options;
        if (!fn)
        {
            proxy = nullptr;
            encoding = codec;
            return;
        }

        if (options) encoding = codec;
        if (fn == Proxy_14034F770 && options)
            proxy = Proxy_14034F7A0;
        else if (fn == Proxy_14034F780 && options)
            proxy = Proxy_14034F7B0;
        else
            proxy = fn;
        if (!options) encoding = codec;
    }
    FORCEINLINE Property(const char* label, Table* base, int at, int options)
    {
        Reset();
        type = 10;
        name = label;
        offset = at;
        table = base;
        tableProxy = Proxy_14034F7D0;
        flags |= options;
        encoding = 128;
    }
    FORCEINLINE Property(const char* label, Table* base, int at, Proxy fn)
    {
        Reset();
        int options = flags;
        name = label;
        type = 10;
        offset = at;
        table = base;
        tableProxy = fn;
        encoding = 128;
        if (fn == Proxy_14034F7D0 || fn == Proxy_14034F7E0)
            options |= 0x100;
        if (fn == Proxy_14034F7D0)
            options |= 0x400;
        flags = options;
    }
};
static_assert(sizeof(Property) == 136, "Send property layout");
struct Table
{
    Property* properties;
    int count;
    u8 pad[0x4b0 - 12];
    int state;
    const char* name;
    void* precalc;
    u64 storage[6];
    int index;
    int unused;
    byte flags;
    void* data;
};
extern "C" Property SendArray_140350190(const char*, int, int, int, Property, Proxy, byte);
extern "C" Table SendTable_14239FCD0;
}
using namespace Send_DT_BaseAnimatingOverlay;

// @decomp va=0x140cccea0 symbol=SendInit_DT_BaseAnimatingOverlay status=cleaned name=SendInit_DT_BaseAnimatingOverlay subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_BaseAnimatingOverlay()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "DT_BaseAnimatingOverlay", &Base_1423A44F0, 0x0, 0x500 },
        { "overlay_vars", &Base_1423A5710, 0x0, Proxy_140CE0620 },
        SendArray_140350190("m_animOverlayIsActive", 0x13b5, 1, 9, Property("m_animOverlayIsActive", 0x13b5, 1, 1, 0x1, Proxy_14034F770), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlayModelIndex", 0x13c0, 4, 9, Property("m_animOverlayModelIndex", 0x13c0, 4, 13, 0x0, nullptr), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlaySequence", 0x13e4, 4, 9, Property("m_animOverlaySequence", 0x13e4, 4, 12, 0x1, nullptr, 0, 9), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlayStartTime", 0x142c, 4, 9, Property("m_animOverlayStartTime", 0x142c, 4, 32, 0x0, nullptr, 9, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlayStartCycle", 0x1450, 4, 9, Property("m_animOverlayStartCycle", 0x1450, 4, 10, 0x0, nullptr, 1, 10, 0.0f, 1.0f, 1023.0f), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlayPlaybackRate", 0x1474, 4, 9, Property("m_animOverlayPlaybackRate", 0x1474, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlayWeight", 0x1498, 4, 9, Property("m_animOverlayWeight", 0x1498, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlayOrder", 0x14bc, 4, 9, Property("m_animOverlayOrder", 0x14bc, 4, 32, 0x0, nullptr), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlayAnimTime", 0x14e0, 4, 9, Property("m_animOverlayAnimTime", 0x14e0, 4, 32, 0x0, nullptr, 9, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlayFadeInDuration", 0x1504, 4, 9, Property("m_animOverlayFadeInDuration", 0x1504, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f), Proxy_14034F7D0, 128),
        SendArray_140350190("m_animOverlayFadeOutDuration", 0x1528, 4, 9, Property("m_animOverlayFadeOutDuration", 0x1528, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f), Proxy_14034F7D0, 128)
    };
    auto& table = SendTable_14239FCD0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 13;
    table.name = "DT_BaseAnimatingOverlay";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    for (int i = 1; i < 14; ++i)
        props[i].owner = &table;
    return 1;
}
} // namespace src_u13

// --- Merged from sw2_send_predicted_large.cpp ---
namespace src_u14 {
// Server send init dt predicted anim event data.

namespace Send_DT_PredictedAnimEventData
{
struct Table;
using Proxy = void (*)();
extern "C" __declspec(noalias) void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" void Proxy_140E05E90();
extern "C" void Proxy_1401B3280();

struct Property
{
    int type, bits;
    Table* owner;
    float low, high;
    void* extra;
    Proxy length;
    int count, stride;
    u8 reserved[16];
    const char* name;
    int size;
    u32 pad;
    float mode;
    byte encoding;
    int flags;
    Proxy proxy;
    Proxy tableProxy;
    Table* table;
    int offset, unused, index;

    FORCEINLINE void Reset()
    {
        Clear_14119FFD0(this, 0, 128);
        count = 1;
        stride = -1;
        index = -1;
    }
    FORCEINLINE Property(const char* label, int at, int width, int nbits, int options, Proxy fn, int kind = 0, byte codec = 128, float lo = 0, float hi = 0, float scale = 0)
    {
        Reset();
        if (kind == 2)
        {
            type = kind;
            name = label;
            offset = at;
            if (codec <= 2)
                size = width;
            bits = nbits;
            if (codec > 2)
                size = width;
            flags = options;
            low = lo;
            high = hi;
            mode = scale;
            proxy = fn;
            encoding = codec;
            return;
        }
        if (kind == 1)
        {
            mode = scale;
            type = kind;
            name = label;
            offset = at;
            bits = nbits;
            size = width;
            flags = options;
            low = lo;
            high = hi;
            proxy = fn;
            encoding = codec;
            return;
        }
        if (kind == 4)
        {
            name = label;
            type = kind;
            offset = at;
            flags = options;
            proxy = fn;
            encoding = codec;
            return;
        }
        type = kind;
        if (kind == 9)
        {
            name = label;
            offset = at;
            bits = nbits;
            size = width;
            flags = options;
            encoding = codec;
            return;
        }

        size = width;
        name = label;
        offset = at;
        bits = nbits;
        flags = options;
        if (!fn)
        {
            proxy = nullptr;
            encoding = codec;
            return;
        }

        if (options) encoding = codec;
        if (fn == Proxy_14034F770 && options)
            proxy = Proxy_14034F7A0;
        else if (fn == Proxy_14034F780 && options)
            proxy = Proxy_14034F7B0;
        else
            proxy = fn;
        if (!options) encoding = codec;
    }
};
static_assert(sizeof(Property) == 136, "Send property layout");
struct Table
{
    Property* properties;
    int count;
    u8 pad[0x4b0 - 12];
    int state;
    const char* name;
    void* precalc;
    u64 storage[6];
    int index;
    int unused;
    byte flags;
    void* data;
};
extern "C" Property SendArray_140350190(const char*, int, int, int, Property, Proxy, byte);
extern "C" Table SendTable_1423A21B0;
}
using namespace Send_DT_PredictedAnimEventData;

// @decomp va=0x140cc0680 symbol=SendInit_DT_PredictedAnimEventData status=cleaned name=SendInit_DT_PredictedAnimEventData subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_PredictedAnimEventData()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        SendArray_140350190("m_predictedAnimEventTimes", 0x8, 4, 8, Property("m_predictedAnimEventTimes", 0x8, 4, 32, 0x80000, nullptr, 9, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_predictedAnimEventIndices", 0x28, 4, 8, Property("m_predictedAnimEventIndices", 0x28, 4, 32, 0x0, nullptr), Proxy_14034F7D0, 128),
        { "m_predictedAnimEventCount", 0x48, 4, 32, 0x0, nullptr },
        { "m_predictedAnimEventTarget", 0x4c, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        { "m_predictedAnimEventSequence", 0x50, 4, 13, 0x0, nullptr },
        { "m_predictedAnimEventModel", 0x54, 4, 32, 0x0, nullptr },
        { "m_predictedAnimEventsReadyToFireTime", 0x58, 4, 32, 0x80000, nullptr, 9, 128 }
    };
    auto& table = SendTable_1423A21B0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 7;
    table.name = "DT_PredictedAnimEventData";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    for (int i = 1; i < 8; ++i)
        props[i].owner = &table;
    return 1;
}
} // namespace src_u14

// --- Merged from sw2_shake_constants_large.cpp ---
namespace src_u15 {
// Server shake constants registration.

namespace ShakeConstants
{

struct SQRefCounted
{
    virtual void Dtor0() = 0;
    virtual void Release() = 0;
    u32 m_nRefCount; // +0x08
};

struct SQString : SQRefCounted
{
    u8    pad0c[0x14];
    void* m_pSharedState; // +0x28
};

struct SQObject
{
    u32   m_Type;   // +0x00
    s32   m_Pad04;  // +0x04
    union
    {
        s64           m_Raw64;
        s32           m_nInt;
        SQRefCounted* m_pRef;
    };              // +0x08
};

static_assert(sizeof(SQObject) == 0x10, "SQObject must be 0x10 bytes");

struct SQSharedState
{
    u8       pad00[0x4048];
    void*    m_pStringTable; // +0x4048
    u8       pad4050[0x98];
    SQObject m_Consts;       // +0x40e8
};

struct SQVM
{
    u8             pad00[0x60];
    SQSharedState* m_pSharedState; // +0x60
    u8             pad68[0x10];
    u32            m_nTop;         // +0x78
    u8             pad7c[0x0c];
    SQObject*      m_pStack;       // +0x88
};

extern "C" SQString* SQString_Create_140B34C60(void* pStringTable, const char* pszStr, s32 nLen);
extern "C" int SQ_NewSlot_141064250(SQVM* v, s32 idx);

FORCEINLINE void AssignObj(SQObject& dst, const SQObject& src)
{
    if (src.m_Type & 0x08000000)
        ++src.m_pRef->m_nRefCount;
    if (dst.m_Type & 0x08000000)
    {
        SQRefCounted* pOld = dst.m_pRef;
        dst = src;
        if (!--pOld->m_nRefCount)
            pOld->Release();
    }
    else
    {
        dst = src;
    }
}

FORCEINLINE void PushObj(SQVM* v, const SQObject& obj)
{
    u32 idx = v->m_nTop;
    v->m_nTop = idx + 1;
    AssignObj(v->m_pStack[idx], obj);
}

FORCEINLINE void PushStringInline(SQVM* v, const char* pszStr)
{
    SQSharedState* ss = v->m_pSharedState;
    SQString* str = SQString_Create_140B34C60(ss->m_pStringTable, pszStr, -1);
    SQObject obj;
    obj.m_Type = 0x08000010;
    obj.m_Pad04 = 0;
    obj.m_pRef = str;
    str->m_pSharedState = ss;
    ++obj.m_pRef->m_nRefCount;
    PushObj(v, obj);
    if (!--obj.m_pRef->m_nRefCount)
        obj.m_pRef->Release();
}

FORCEINLINE void PushIntInline(SQVM* v, s32 val)
{
    SQObject obj;
    obj.m_Type = 0x05000002;
    obj.m_Pad04 = 0;
    obj.m_Raw64 = 0;
    obj.m_nInt = val;
    PushObj(v, obj);
}

FORCEINLINE void RegEnumInline(SQVM* v, const char* name, s32 val)
{
    PushStringInline(v, name);
    PushIntInline(v, val);
    SQ_NewSlot_141064250(v, -3);
}

}
using namespace ShakeConstants;

// @decomp va=0x140d44420 symbol=RegisterShakeConstants status=cleaned name=RegisterShakeConstants subsys=server_and_world
extern "C" DECOMP_NOINLINE void RegisterShakeConstants(SQVM* vm)
{
    RegEnumInline(vm, "SF_SHAKE_EVERYONE", 1);
    RegEnumInline(vm, "SF_SHAKE_INAIR", 4);
    RegEnumInline(vm, "SF_SHAKE_PHYSICS", 8);
    RegEnumInline(vm, "SF_SHAKE_ROPES", 16);
    RegEnumInline(vm, "SF_SHAKE_RUMBLE_ONLY", 32);
    RegEnumInline(vm, "SF_SHAKE_NO_RUMBLE", 64);
    RegEnumInline(vm, "SF_SHAKE_NO_OWNER", 128);
}
} // namespace src_u15

// --- Merged from sw3_send_player_animviewentitydata_large.cpp ---
namespace src_u16 {
// Server send init dt player anim view entity data.

namespace Send_DT_Player_AnimViewEntityData
{
struct Table;
using Proxy = void (*)();
extern "C" __declspec(noalias) void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" void Proxy_140E05E90();
extern "C" void Proxy_1401B3280();

struct Property
{
    int type, bits;
    Table* owner;
    float low, high;
    void* extra;
    Proxy length;
    int count, stride;
    u8 reserved[16];
    const char* name;
    int size;
    u32 pad;
    float mode;
    byte encoding;
    int flags;
    Proxy proxy;
    Proxy tableProxy;
    Table* table;
    int offset, unused, index;

    FORCEINLINE void Reset()
    {
        Clear_14119FFD0(this, 0, 128);
        count = 1;
        stride = -1;
        index = -1;
    }
    FORCEINLINE Property(const char* label, int at, int width, int nbits, int options, Proxy fn, int kind = 0, byte codec = 128, float lo = 0, float hi = 0, float scale = 0)
    {
        Reset();
        if (kind == 2)
        {
            type = kind;
            name = label;
            offset = at;
            if (codec <= 2)
                size = width;
            bits = nbits;
            if (codec > 2)
                size = width;
            flags = options;
            low = lo;
            high = hi;
            mode = scale;
            proxy = fn;
            encoding = codec;
            return;
        }
        if (kind == 1)
        {
            mode = scale;
            type = kind;
            name = label;
            offset = at;
            bits = nbits;
            size = width;
            flags = options;
            low = lo;
            high = hi;
            proxy = fn;
            encoding = codec;
            return;
        }
        if (kind == 4)
        {
            name = label;
            type = kind;
            offset = at;
            flags = options;
            proxy = fn;
            encoding = codec;
            return;
        }
        type = kind;
        if (kind == 9)
        {
            name = label;
            offset = at;
            bits = nbits;
            size = width;
            flags = options;
            encoding = codec;
            return;
        }

        size = width;
        name = label;
        offset = at;
        bits = nbits;
        flags = options;
        if (!fn)
        {
            proxy = nullptr;
            encoding = codec;
            return;
        }

        if (options) encoding = codec;
        if (fn == Proxy_14034F770 && options)
            proxy = Proxy_14034F7A0;
        else if (fn == Proxy_14034F780 && options)
            proxy = Proxy_14034F7B0;
        else
            proxy = fn;
        if (!options) encoding = codec;
    }
};
static_assert(sizeof(Property) == 136, "Send property layout");
struct Table
{
    Property* properties;
    int count;
    u8 pad[0x4b0 - 12];
    int state;
    const char* name;
    void* precalc;
    u64 storage[6];
    int index;
    int unused;
    byte flags;
    void* data;
};
extern "C" Property SendArray_140350190(const char*, int, int, int, Property, Proxy, byte);
extern "C" Table SendTable_1427AB940;
}
using namespace Send_DT_Player_AnimViewEntityData;

// @decomp va=0x140dcaee0 symbol=SendInit_DT_Player_AnimViewEntityData status=cleaned name=SendInit_DT_Player_AnimViewEntityData subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_Player_AnimViewEntityData()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "animViewEntityHandle", 0x8, 4, 24, 0x10001, Proxy_140E05E90, 0, 96 },
        { "animViewEntityAngleLerpInDuration", 0xc, 4, 0, 0x10004, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "animViewEntityOriginLerpInDuration", 0x10, 4, 0, 0x10004, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "animViewEntityLerpOutDuration", 0x14, 4, 0, 0x10004, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "animViewEntityStabilizePlayerEyeAngles", 0x18, 1, 1, 0x10001, Proxy_14034F770 },
        { "animViewEntityThirdPersonCameraParity", 0x1c, 4, 4, 0x10001, nullptr },
        SendArray_140350190("animViewEntityThirdPersonCameraAttachment", 0x20, 4, 6, Property("animViewEntityThirdPersonCameraAttachment", 0x20, 4, 32, 0x10000, nullptr), Proxy_14034F7D0, 128),
        { "animViewEntityNumThirdPersonCameraAttachments", 0x38, 4, 32, 0x10000, nullptr },
        { "animViewEntityThirdPersonCameraVisibilityChecks", 0x3c, 1, 1, 0x10001, Proxy_14034F770 },
        { "animViewEntityDrawPlayer", 0x3d, 1, 1, 0x10001, Proxy_14034F770 },
        { "fovTarget", 0x40, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "fovSmoothTime", 0x44, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "animViewEntityParity", 0x48, 4, 4, 0x10001, nullptr }
    };
    auto& table = SendTable_1427AB940;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 13;
    table.name = "DT_Player_AnimViewEntityData";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    for (int i = 1; i < 14; ++i)
        props[i].owner = &table;
    return 1;
}
} // namespace src_u16

// --- Merged from sw3_send_playerresource_large.cpp ---
namespace src_u17 {
// Server send init dt player resource.

namespace Send_DT_PlayerResource
{
struct Table;
using Proxy = void (*)();
extern "C" __declspec(noalias) void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" void Proxy_140E05E90();
extern "C" void Proxy_1401B3280();

struct Property
{
    int type, bits;
    Table* owner;
    float low, high;
    void* extra;
    Proxy length;
    int count, stride;
    u8 reserved[16];
    const char* name;
    int size;
    u32 pad;
    float mode;
    byte encoding;
    int flags;
    Proxy proxy;
    Proxy tableProxy;
    Table* table;
    int offset, unused, index;

    FORCEINLINE void Reset()
    {
        Clear_14119FFD0(this, 0, 128);
        count = 1;
        stride = -1;
        index = -1;
    }
    FORCEINLINE Property(const char* label, int at, int width, int nbits, int options, Proxy fn, int kind = 0, byte codec = 128, float lo = 0, float hi = 0, float scale = 0)
    {
        Reset();
        if (kind == 2)
        {
            type = kind;
            name = label;
            offset = at;
            if (codec <= 2)
                size = width;
            bits = nbits;
            if (codec > 2)
                size = width;
            flags = options;
            low = lo;
            high = hi;
            mode = scale;
            proxy = fn;
            encoding = codec;
            return;
        }
        if (kind == 1)
        {
            mode = scale;
            type = kind;
            name = label;
            offset = at;
            bits = nbits;
            size = width;
            flags = options;
            low = lo;
            high = hi;
            proxy = fn;
            encoding = codec;
            return;
        }
        if (kind == 4)
        {
            name = label;
            type = kind;
            offset = at;
            flags = options;
            proxy = fn;
            encoding = codec;
            return;
        }
        type = kind;
        if (kind == 9)
        {
            name = label;
            offset = at;
            bits = nbits;
            size = width;
            flags = options;
            encoding = codec;
            return;
        }

        size = width;
        name = label;
        offset = at;
        bits = nbits;
        flags = options;
        if (!fn)
        {
            proxy = nullptr;
            encoding = codec;
            return;
        }

        if (options) encoding = codec;
        if (fn == Proxy_14034F770 && options)
            proxy = Proxy_14034F7A0;
        else if (fn == Proxy_14034F780 && options)
            proxy = Proxy_14034F7B0;
        else
            proxy = fn;
        if (!options) encoding = codec;
    }
};
static_assert(sizeof(Property) == 136, "Send property layout");
struct Table
{
    Property* properties;
    int count;
    u8 pad[0x4b0 - 12];
    int state;
    const char* name;
    void* precalc;
    u64 storage[6];
    int index;
    int unused;
    byte flags;
    void* data;
};
extern "C" Property SendArray_140350190(const char*, int, int, int, Property, Proxy, byte);
extern "C" Table SendTable_1427A13E0;
}
using namespace Send_DT_PlayerResource;

// @decomp va=0x140de8d70 symbol=SendInit_DT_PlayerResource status=cleaned name=SendInit_DT_PlayerResource subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_PlayerResource()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        SendArray_140350190("m_iPing", 0xb10, 4, 129, Property("m_iPing", 0xb10, 4, 10, 0x1, nullptr), Proxy_14034F7D0, 128),
        SendArray_140350190("m_bConnected", 0xd14, 4, 129, Property("m_bConnected", 0xd14, 4, 1, 0x1, nullptr), Proxy_14034F7D0, 128),
        SendArray_140350190("m_boolStats", 0xf18, 4, 129, Property("m_boolStats", 0xf18, 4, 1, 0x1, nullptr), Proxy_14034F7D0, 128)
    };
    auto& table = SendTable_1427A13E0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 3;
    table.name = "DT_PlayerResource";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    for (int i = 1; i < 4; ++i)
        props[i].owner = &table;
    return 1;
}
} // namespace src_u17

// --- Merged from sw3_send_postprocesscontroller_large.cpp ---
namespace src_u18 {
// Server send init dt post process controller.

namespace Send_DT_PostProcessController
{
struct Table;
using Proxy = void (*)();
extern "C" __declspec(noalias) void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" void Proxy_140E05E90();
extern "C" void Proxy_1401B3280();
extern "C" Table Base_1423A3C20;
struct Property
{
    int type, bits;
    Table* owner;
    float low, high;
    void* extra;
    Proxy length;
    int count, stride;
    u8 reserved[16];
    const char* name;
    int size;
    u32 pad;
    float mode;
    byte encoding;
    int flags;
    Proxy proxy;
    Proxy tableProxy;
    Table* table;
    int offset, unused, index;

    FORCEINLINE void Reset()
    {
        Clear_14119FFD0(this, 0, 128);
        count = 1;
        stride = -1;
        index = -1;
    }
    FORCEINLINE Property(const char* label, int at, int width, int nbits, int options, Proxy fn, int kind = 0, byte codec = 128, float lo = 0, float hi = 0, float scale = 0)
    {
        Reset();
        if (kind == 2)
        {
            type = kind;
            name = label;
            offset = at;
            if (codec <= 2)
                size = width;
            bits = nbits;
            if (codec > 2)
                size = width;
            flags = options;
            low = lo;
            high = hi;
            mode = scale;
            proxy = fn;
            encoding = codec;
            return;
        }
        if (kind == 1)
        {
            mode = scale;
            type = kind;
            name = label;
            offset = at;
            bits = nbits;
            size = width;
            flags = options;
            low = lo;
            high = hi;
            proxy = fn;
            encoding = codec;
            return;
        }
        if (kind == 4)
        {
            name = label;
            type = kind;
            offset = at;
            flags = options;
            proxy = fn;
            encoding = codec;
            return;
        }
        type = kind;
        if (kind == 9)
        {
            name = label;
            offset = at;
            bits = nbits;
            size = width;
            flags = options;
            encoding = codec;
            return;
        }

        size = width;
        name = label;
        offset = at;
        bits = nbits;
        flags = options;
        if (!fn)
        {
            proxy = nullptr;
            encoding = codec;
            return;
        }

        if (options) encoding = codec;
        if (fn == Proxy_14034F770 && options)
            proxy = Proxy_14034F7A0;
        else if (fn == Proxy_14034F780 && options)
            proxy = Proxy_14034F7B0;
        else
            proxy = fn;
        if (!options) encoding = codec;
    }
    FORCEINLINE Property(const char* label, Table* base, int at, int options)
    {
        Reset();
        type = 10;
        name = label;
        offset = at;
        table = base;
        tableProxy = Proxy_14034F7D0;
        flags |= options;
        encoding = 128;
    }
};
static_assert(sizeof(Property) == 136, "Send property layout");
struct Table
{
    Property* properties;
    int count;
    u8 pad[0x4b0 - 12];
    int state;
    const char* name;
    void* precalc;
    u64 storage[6];
    int index;
    int unused;
    byte flags;
    void* data;
};
extern "C" Property SendArray_140350190(const char*, int, int, int, Property, Proxy, byte);
extern "C" Table SendTable_1427A18F0;
}
using namespace Send_DT_PostProcessController;

// @decomp va=0x140def1f0 symbol=SendInit_DT_PostProcessController status=cleaned name=SendInit_DT_PostProcessController subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_PostProcessController()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "DT_PostProcessController", &Base_1423A3C20, 0x0, 0x500 },
        SendArray_140350190("m_flPostProcessParameters", 0xb10, 4, 6, Property("m_flPostProcessParameters", 0xb10, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f), Proxy_14034F7D0, 128),
        { "m_bMaster", 0xb28, 1, 1, 0x1, Proxy_14034F770 }
    };
    auto& table = SendTable_1427A18F0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 3;
    table.name = "DT_PostProcessController";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    for (int i = 1; i < 4; ++i)
        props[i].owner = &table;
    return 1;
}
} // namespace src_u18

// --- Merged from sw4_enum_aiconstants_large.cpp ---
namespace src_u19 {
// Server AI constants registration.

namespace AIConstantsEnums
{

struct SQRefCounted
{
    virtual void Dtor0() = 0;
    virtual void Release() = 0;
    u32 m_nRefCount; // +0x08
};

struct SQString : SQRefCounted
{
    u8    pad0c[0x14];
    void* m_pSharedState; // +0x28
};

struct SQObject
{
    u32   m_Type;   // +0x00
    s32   m_Pad04;  // +0x04
    union
    {
        s64           m_Raw64;
        s32           m_nInt;
        SQRefCounted* m_pRef;
    };              // +0x08
};

static_assert(sizeof(SQObject) == 0x10, "SQObject must be 0x10 bytes");

struct SQSharedState
{
    u8       pad00[0x4048];
    void*    m_pStringTable; // +0x4048
    u8       pad4050[0x98];
    SQObject m_Consts;       // +0x40e8
};

struct SQVM
{
    u8             pad00[0x60];
    SQSharedState* m_pSharedState; // +0x60
    u8             pad68[0x10];
    u32            m_nTop;         // +0x78
    u8             pad7c[0x0c];
    SQObject*      m_pStack;       // +0x88
};

extern "C" SQString* SQString_Create_140B34C60(void* pStringTable, const char* pszStr, s32 nLen);
extern "C" void SQ_PushString_141061A50(SQVM* v, const char* pszStr, s32 nLen);
extern "C" void SQ_PushInteger_141061C70(SQVM* v, s32 nVal);
extern "C" int SQ_NewSlot_141064250(SQVM* v, s32 idx);
extern "C" void SQ_PopConstTable_1410A2700(SQVM* v);

FORCEINLINE void AssignObj(SQObject& dst, const SQObject& src)
{
    if (src.m_Type & 0x08000000)
        ++src.m_pRef->m_nRefCount;
    if (dst.m_Type & 0x08000000)
    {
        SQRefCounted* pOld = dst.m_pRef;
        dst = src;
        if (!--pOld->m_nRefCount)
            pOld->Release();
    }
    else
    {
        dst = src;
    }
}

FORCEINLINE void PushObj(SQVM* v, const SQObject& obj)
{
    u32 idx = v->m_nTop;
    v->m_nTop = idx + 1;
    AssignObj(v->m_pStack[idx], obj);
}

FORCEINLINE void PushStringInline(SQVM* v, const char* pszStr)
{
    SQSharedState* ss = v->m_pSharedState;
    SQString* str = SQString_Create_140B34C60(ss->m_pStringTable, pszStr, -1);
    SQObject obj;
    obj.m_Type = 0x08000010;
    obj.m_Pad04 = 0;
    obj.m_pRef = str;
    str->m_pSharedState = ss;
    ++obj.m_pRef->m_nRefCount;
    PushObj(v, obj);
    if (!--obj.m_pRef->m_nRefCount)
        obj.m_pRef->Release();
}

FORCEINLINE void PushIntInline(SQVM* v, s32 val)
{
    SQObject obj;
    obj.m_Type = 0x05000002;
    obj.m_Pad04 = 0;
    obj.m_Raw64 = 0;
    obj.m_nInt = val;
    PushObj(v, obj);
}

FORCEINLINE void Pop(SQVM* v)
{
    u32 top = v->m_nTop - 1;
    v->m_nTop = top;
    SQObject& o = v->m_pStack[top];
    if (o.m_Type & 0x08000000u)
    {
        o.m_Type = 0x01000001u;
        o.m_Pad04 = 0;
        SQRefCounted* p = o.m_pRef;
        o.m_Raw64 = 0;
        if (--p->m_nRefCount == 0)
            p->Release();
    }
    else
    {
        o.m_Type = 0x01000001u;
        o.m_Pad04 = 0;
        o.m_Raw64 = 0;
    }
}

}
using namespace AIConstantsEnums;

// @decomp va=0x140e43bd0 symbol=RegisterAIConstants_140E43BD0 status=cleaned name=RegisterAIConstants subsys=server_and_world
extern "C" DECOMP_NOINLINE int RegisterAIConstants_140E43BD0(SQVM* v)
{
    PushObj(v, v->m_pSharedState->m_Consts);
    PushStringInline(v, "RSR_NONE");
    PushIntInline(v, 0);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "RSR_UNEXPECTED");
    PushIntInline(v, 1);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "RSR_SIDE_FLANK");
    PushIntInline(v, 2);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "RSR_REAR_FLANK");
    PushIntInline(v, 3);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "SOUND_COMBAT");
    PushIntInline(v, 1);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "SOUND_PLAYER");
    PushIntInline(v, 2);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "SOUND_BULLET_IMPACT");
    PushIntInline(v, 8);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "SOUND_PAINDEATH");
    PushIntInline(v, 16);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "SOUND_CONTEXT_GUNFIRE");
    PushIntInline(v, 2097152);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "SOUND_CONTEXT_EXPLOSION");
    PushIntInline(v, 33554432);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "SOUND_CONTEXT_SUBTLE");
    PushIntInline(v, 67108864);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "SOUND_CONTEXT_FOLLOW_OWNER");
    PushIntInline(v, -2147483648);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "SOUND_AI_THREATS");
    PushIntInline(v, 9);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "AIN_SCRIPT_DATA_NODE_BOOLEAN_COUNT");
    PushIntInline(v, 64);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "AIN_SCRIPT_DATA_INVALID_VERSION");
    PushIntInline(v, -1);
    SQ_NewSlot_141064250(v, -3);
    SQ_PushString_141061A50(v, "AIF_SIMPLE", -1);
    SQ_PushInteger_141061C70(v, 0);
    SQ_NewSlot_141064250(v, -3);
    SQ_PushString_141061A50(v, "AIF_FIRETEAM", -1);
    SQ_PushInteger_141061C70(v, 1);
    SQ_NewSlot_141064250(v, -3);
    SQ_PushString_141061A50(v, "AIF_TITAN_FOLLOW_PILOT", -1);
    SQ_PushInteger_141061C70(v, 2);
    SQ_NewSlot_141064250(v, -3);
    SQ_PushString_141061A50(v, "AIF_SUPPORT_DRONE", -1);
    SQ_PushInteger_141061C70(v, 3);
    SQ_NewSlot_141064250(v, -3);
    SQ_PushString_141061A50(v, "AIF_GUNSHIP", -1);
    SQ_PushInteger_141061C70(v, 4);
    SQ_NewSlot_141064250(v, -3);
    SQ_PushString_141061A50(v, "AIF_FORMATION_COUNT", -1);
    SQ_PushInteger_141061C70(v, 5);
    SQ_NewSlot_141064250(v, -3);
    Pop(v);
    return 0;
}
} // namespace src_u19

// --- Merged from sw4_enum_entitydissolve_large.cpp ---
namespace src_u20 {
// Server entity dissolve registration.

namespace EntityDissolveEnums
{

struct SQRefCounted
{
    virtual void Dtor0() = 0;
    virtual void Release() = 0;
    u32 m_nRefCount; // +0x08
};

struct SQString : SQRefCounted
{
    u8    pad0c[0x14];
    void* m_pSharedState; // +0x28
};

struct SQObject
{
    u32   m_Type;   // +0x00
    s32   m_Pad04;  // +0x04
    union
    {
        s64           m_Raw64;
        s32           m_nInt;
        SQRefCounted* m_pRef;
    };              // +0x08
};

static_assert(sizeof(SQObject) == 0x10, "SQObject must be 0x10 bytes");

struct SQSharedState
{
    u8       pad00[0x4048];
    void*    m_pStringTable; // +0x4048
    u8       pad4050[0x98];
    SQObject m_Consts;       // +0x40e8
};

struct SQVM
{
    u8             pad00[0x60];
    SQSharedState* m_pSharedState; // +0x60
    u8             pad68[0x10];
    u32            m_nTop;         // +0x78
    u8             pad7c[0x0c];
    SQObject*      m_pStack;       // +0x88
};

extern "C" SQString* SQString_Create_140B34C60(void* pStringTable, const char* pszStr, s32 nLen);
extern "C" void SQ_PushString_141061A50(SQVM* v, const char* pszStr, s32 nLen);
extern "C" void SQ_PushInteger_141061C70(SQVM* v, s32 nVal);
extern "C" int SQ_NewSlot_141064250(SQVM* v, s32 idx);
extern "C" void SQ_PopConstTable_1410A2700(SQVM* v);

FORCEINLINE void AssignObj(SQObject& dst, const SQObject& src)
{
    if (src.m_Type & 0x08000000)
        ++src.m_pRef->m_nRefCount;
    if (dst.m_Type & 0x08000000)
    {
        SQRefCounted* pOld = dst.m_pRef;
        dst = src;
        if (!--pOld->m_nRefCount)
            pOld->Release();
    }
    else
    {
        dst = src;
    }
}

FORCEINLINE void PushObj(SQVM* v, const SQObject& obj)
{
    u32 idx = v->m_nTop;
    v->m_nTop = idx + 1;
    AssignObj(v->m_pStack[idx], obj);
}

FORCEINLINE void PushStringInline(SQVM* v, const char* pszStr)
{
    SQSharedState* ss = v->m_pSharedState;
    SQString* str = SQString_Create_140B34C60(ss->m_pStringTable, pszStr, -1);
    SQObject obj;
    obj.m_Type = 0x08000010;
    obj.m_Pad04 = 0;
    obj.m_pRef = str;
    str->m_pSharedState = ss;
    ++obj.m_pRef->m_nRefCount;
    PushObj(v, obj);
    if (!--obj.m_pRef->m_nRefCount)
        obj.m_pRef->Release();
}

FORCEINLINE void PushIntInline(SQVM* v, s32 val)
{
    SQObject obj;
    obj.m_Type = 0x05000002;
    obj.m_Pad04 = 0;
    obj.m_Raw64 = 0;
    obj.m_nInt = val;
    PushObj(v, obj);
}

FORCEINLINE void Pop(SQVM* v)
{
    u32 top = v->m_nTop - 1;
    v->m_nTop = top;
    SQObject& o = v->m_pStack[top];
    if (o.m_Type & 0x08000000u)
    {
        o.m_Type = 0x01000001u;
        o.m_Pad04 = 0;
        SQRefCounted* p = o.m_pRef;
        o.m_Raw64 = 0;
        if (--p->m_nRefCount == 0)
            p->Release();
    }
    else
    {
        o.m_Type = 0x01000001u;
        o.m_Pad04 = 0;
        o.m_Raw64 = 0;
    }
}

}
using namespace EntityDissolveEnums;

// @decomp va=0x140e44a80 symbol=RegisterEntityDissolve_140E44A80 status=cleaned name=RegisterEntityDissolve subsys=server_and_world
extern "C" DECOMP_NOINLINE int RegisterEntityDissolve_140E44A80(SQVM* v)
{
    PushObj(v, v->m_pSharedState->m_Consts);
    PushStringInline(v, "ENTITY_DISSOLVE_NORMAL");
    PushIntInline(v, 0);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "ENTITY_DISSOLVE_CORE");
    PushIntInline(v, 1);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "ENTITY_DISSOLVE_PINKMIST");
    PushIntInline(v, 2);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "ENTITY_DISSOLVE_CHAR");
    PushIntInline(v, 3);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "ENTITY_DISSOLVE_PHASESHIFT");
    PushIntInline(v, 4);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "ENTITY_DISSOLVE_BIRD");
    PushIntInline(v, 5);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "ENTITY_DISSOLVE_NONE");
    PushIntInline(v, 6);
    SQ_NewSlot_141064250(v, -3);
    Pop(v);
    return 0;
}
} // namespace src_u20

// --- Merged from sw4_enum_flinchdirection_large.cpp ---
namespace src_u21 {
// Server flinch direction registration.

namespace FlinchDirectionEnums
{

struct SQRefCounted
{
    virtual void Dtor0() = 0;
    virtual void Release() = 0;
    u32 m_nRefCount; // +0x08
};

struct SQString : SQRefCounted
{
    u8    pad0c[0x14];
    void* m_pSharedState; // +0x28
};

struct SQObject
{
    u32   m_Type;   // +0x00
    s32   m_Pad04;  // +0x04
    union
    {
        s64           m_Raw64;
        s32           m_nInt;
        SQRefCounted* m_pRef;
    };              // +0x08
};

static_assert(sizeof(SQObject) == 0x10, "SQObject must be 0x10 bytes");

struct SQSharedState
{
    u8       pad00[0x4048];
    void*    m_pStringTable; // +0x4048
    u8       pad4050[0x98];
    SQObject m_Consts;       // +0x40e8
};

struct SQVM
{
    u8             pad00[0x60];
    SQSharedState* m_pSharedState; // +0x60
    u8             pad68[0x10];
    u32            m_nTop;         // +0x78
    u8             pad7c[0x0c];
    SQObject*      m_pStack;       // +0x88
};

extern "C" SQString* SQString_Create_140B34C60(void* pStringTable, const char* pszStr, s32 nLen);
extern "C" void SQ_PushString_141061A50(SQVM* v, const char* pszStr, s32 nLen);
extern "C" void SQ_PushInteger_141061C70(SQVM* v, s32 nVal);
extern "C" int SQ_NewSlot_141064250(SQVM* v, s32 idx);
extern "C" void SQ_PopConstTable_1410A2700(SQVM* v);

FORCEINLINE void AssignObj(SQObject& dst, const SQObject& src)
{
    if (src.m_Type & 0x08000000)
        ++src.m_pRef->m_nRefCount;
    if (dst.m_Type & 0x08000000)
    {
        SQRefCounted* pOld = dst.m_pRef;
        dst = src;
        if (!--pOld->m_nRefCount)
            pOld->Release();
    }
    else
    {
        dst = src;
    }
}

FORCEINLINE void PushObj(SQVM* v, const SQObject& obj)
{
    u32 idx = v->m_nTop;
    v->m_nTop = idx + 1;
    AssignObj(v->m_pStack[idx], obj);
}

FORCEINLINE void PushStringInline(SQVM* v, const char* pszStr)
{
    SQSharedState* ss = v->m_pSharedState;
    SQString* str = SQString_Create_140B34C60(ss->m_pStringTable, pszStr, -1);
    SQObject obj;
    obj.m_Type = 0x08000010;
    obj.m_Pad04 = 0;
    obj.m_pRef = str;
    str->m_pSharedState = ss;
    ++obj.m_pRef->m_nRefCount;
    PushObj(v, obj);
    if (!--obj.m_pRef->m_nRefCount)
        obj.m_pRef->Release();
}

FORCEINLINE void PushIntInline(SQVM* v, s32 val)
{
    SQObject obj;
    obj.m_Type = 0x05000002;
    obj.m_Pad04 = 0;
    obj.m_Raw64 = 0;
    obj.m_nInt = val;
    PushObj(v, obj);
}

FORCEINLINE void Pop(SQVM* v)
{
    u32 top = v->m_nTop - 1;
    v->m_nTop = top;
    SQObject& o = v->m_pStack[top];
    if (o.m_Type & 0x08000000u)
    {
        o.m_Type = 0x01000001u;
        o.m_Pad04 = 0;
        SQRefCounted* p = o.m_pRef;
        o.m_Raw64 = 0;
        if (--p->m_nRefCount == 0)
            p->Release();
    }
    else
    {
        o.m_Type = 0x01000001u;
        o.m_Pad04 = 0;
        o.m_Raw64 = 0;
    }
}

}
using namespace FlinchDirectionEnums;

// @decomp va=0x140e45150 symbol=RegisterFlinchDirection_140E45150 status=cleaned name=RegisterFlinchDirection subsys=server_and_world
extern "C" DECOMP_NOINLINE int RegisterFlinchDirection_140E45150(SQVM* v)
{
    PushObj(v, v->m_pSharedState->m_Consts);
    PushStringInline(v, "FLINCH_DIRECTION_NO_FLINCH");
    PushIntInline(v, 0);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "FLINCH_DIRECTION_BACKWARDS");
    PushIntInline(v, 1);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "FLINCH_DIRECTION_LEFT");
    PushIntInline(v, 2);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "FLINCH_DIRECTION_FORWARDS");
    PushIntInline(v, 3);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "FLINCH_DIRECTION_RIGHT");
    PushIntInline(v, 4);
    SQ_NewSlot_141064250(v, -3);
    Pop(v);
    return 0;
}
} // namespace src_u21

// --- Merged from sw4_send_driver_large.cpp ---
namespace src_u22 {
// Server send init dt vehicle driver exclusive.

namespace Send_DT_VehicleDriverExclusive
{
struct Table;
using Proxy = void (*)();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" void Proxy_140E05E90();
extern "C" void Proxy_1401B3280();
struct Property
{
    int type, bits;
    Table* owner;
    float low, high;
    void* extra;
    Proxy length;
    int count, stride;
    const char* exclude;
    u8 reserved[8];
    const char* name;
    int size;
    u32 pad;
    float mode;
    byte encoding;
    int flags;
    Proxy proxy;
    Proxy tableProxy;
    Table* table;
    int offset, unused, index;

    FORCEINLINE void Reset()
    {
        Clear_14119FFD0(this, 0, 128);
        count = 1;
        stride = -1;
        index = -1;
    }
    FORCEINLINE Property(const char* label, int at, int width, int nbits, int options, Proxy fn, int kind = 0, byte codec = 128, float lo = 0, float hi = 0, float scale = 0)
    {
        Reset();
        if (kind == 2)
        {
            type = kind;
            name = label;
            offset = at;
            if (codec <= 2)
                size = width;
            bits = nbits;
            if (codec > 2)
                size = width;
            flags = options;
            low = lo;
            high = hi;
            mode = scale;
            proxy = fn;
            encoding = codec;
            return;
        }
        if (kind == 1)
        {
            mode = scale;
            type = kind;
            name = label;
            offset = at;
            bits = nbits;
            size = width;
            flags = options;
            low = lo;
            high = hi;
            proxy = fn;
            encoding = codec;
            return;
        }
        if (kind == 4)
        {
            name = label;
            type = kind;
            offset = at;
            flags = options;
            proxy = fn;
            encoding = codec;
            return;
        }
        type = kind;
        if (kind == 9)
        {
            name = label;
            offset = at;
            bits = nbits;
            size = width;
            flags = options;
            encoding = codec;
            return;
        }

        size = width;
        name = label;
        offset = at;
        bits = nbits;
        flags = options;
        if (!fn)
        {
            proxy = nullptr;
            encoding = codec;
            return;
        }

        if (options) encoding = codec;
        if (fn == Proxy_14034F770 && options)
            proxy = Proxy_14034F7A0;
        else if (fn == Proxy_14034F780 && options)
            proxy = Proxy_14034F7B0;
        else
            proxy = fn;
        if (!options) encoding = codec;
    }
    FORCEINLINE Property(const char* label, const char* source)
    {
        Clear_14119FFD0(this, 0, 128);
        count = 1;
        stride = -1;
        encoding = 128;
        index = -1;
        exclude = source;
        name = label;
        flags |= 0x40;
    }
    FORCEINLINE Property(const char* label, Table* base, int at, int options)
    {
        Reset();
        type = 10;
        name = label;
        offset = at;
        table = base;
        tableProxy = Proxy_14034F7D0;
        flags |= options;
        encoding = 128;
    }
};
static_assert(sizeof(Property) == 136, "Send property layout");
struct Table
{
    Property* properties;
    int count;
    u8 pad[0x4b0 - 12];
    int state;
    const char* name;
    void* precalc;
    u64 storage[6];
    int index;
    int unused;
    byte flags;
    void* data;
};
extern "C" void Proxy_140CE0750();
extern "C" void Proxy_140CE07F0();
extern "C" Property SendVectorXY_14034FB50(float, int, int, int, int, float, float, Proxy, byte);
extern "C" Property SendArray_140350190(const char*, int, int, int, Property, Proxy, byte);
extern "C" Table SendTable_1427ADA00;
}
using namespace Send_DT_VehicleDriverExclusive;

// @decomp va=0x140e39b30 symbol=SendInit_DT_VehicleDriverExclusive status=cleaned name=SendInit_DT_VehicleDriverExclusive subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_VehicleDriverExclusive()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        SendVectorXY_14034FB50(0.0f, 0x500554, 12, -1, 0x10004, 0.0f, -121121.125f, Proxy_140CE0750, 61),
        { "m_localOrigin.z", 0x50055c, 4, 0, 0x10004, Proxy_140CE07F0, 1, 61 },
        SendArray_140350190("m_pushedFixedPointOffset", 0x1278, 4, 3, Property("m_pushedFixedPointOffset", 0x1278, 4, 15, 1, nullptr), Proxy_14034F7D0, 128)
    };
    auto& table = SendTable_1427ADA00;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 3;
    table.name = "DT_VehicleDriverExclusive";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 4; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
} // namespace src_u22

// --- Merged from sw4_send_non_driver_large.cpp ---
namespace src_u23 {
// Server send init dt vehicle non driver exclusive.

namespace Send_DT_VehicleNonDriverExclusive
{
struct Table;
using Proxy = void (*)();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" void Proxy_140E05E90();
extern "C" void Proxy_1401B3280();
struct Property
{
    int type, bits;
    Table* owner;
    float low, high;
    void* extra;
    Proxy length;
    int count, stride;
    const char* exclude;
    u8 reserved[8];
    const char* name;
    int size;
    u32 pad;
    float mode;
    byte encoding;
    int flags;
    Proxy proxy;
    Proxy tableProxy;
    Table* table;
    int offset, unused, index;

    FORCEINLINE void Reset()
    {
        Clear_14119FFD0(this, 0, 128);
        count = 1;
        stride = -1;
        index = -1;
    }
    FORCEINLINE Property(const char* label, int at, int width, int nbits, int options, Proxy fn, int kind = 0, byte codec = 128, float lo = 0, float hi = 0, float scale = 0)
    {
        Reset();
        if (kind == 2)
        {
            type = kind;
            name = label;
            offset = at;
            if (codec <= 2)
                size = width;
            bits = nbits;
            if (codec > 2)
                size = width;
            flags = options;
            low = lo;
            high = hi;
            mode = scale;
            proxy = fn;
            encoding = codec;
            return;
        }
        if (kind == 1)
        {
            mode = scale;
            type = kind;
            name = label;
            offset = at;
            bits = nbits;
            size = width;
            flags = options;
            low = lo;
            high = hi;
            proxy = fn;
            encoding = codec;
            return;
        }
        if (kind == 4)
        {
            name = label;
            type = kind;
            offset = at;
            flags = options;
            proxy = fn;
            encoding = codec;
            return;
        }
        type = kind;
        if (kind == 9)
        {
            name = label;
            offset = at;
            bits = nbits;
            size = width;
            flags = options;
            encoding = codec;
            return;
        }

        size = width;
        name = label;
        offset = at;
        bits = nbits;
        flags = options;
        if (!fn)
        {
            proxy = nullptr;
            encoding = codec;
            return;
        }

        if (options) encoding = codec;
        if (fn == Proxy_14034F770 && options)
            proxy = Proxy_14034F7A0;
        else if (fn == Proxy_14034F780 && options)
            proxy = Proxy_14034F7B0;
        else
            proxy = fn;
        if (!options) encoding = codec;
    }
    FORCEINLINE Property(const char* label, const char* source)
    {
        Clear_14119FFD0(this, 0, 128);
        count = 1;
        stride = -1;
        encoding = 128;
        index = -1;
        exclude = source;
        name = label;
        flags |= 0x40;
    }
    FORCEINLINE Property(const char* label, Table* base, int at, int options)
    {
        Reset();
        type = 10;
        name = label;
        offset = at;
        table = base;
        tableProxy = Proxy_14034F7D0;
        flags |= options;
        encoding = 128;
    }
};
static_assert(sizeof(Property) == 136, "Send property layout");
struct Table
{
    Property* properties;
    int count;
    u8 pad[0x4b0 - 12];
    int state;
    const char* name;
    void* precalc;
    u64 storage[6];
    int index;
    int unused;
    byte flags;
    void* data;
};
extern "C" void Proxy_140CE0BD0();
extern "C" void Proxy_140CE0D10();
extern "C" Property SendVectorXY_14034FB50(float, int, int, int, int, float, float, Proxy, byte);
extern "C" void Proxy_140CE0880();
extern "C" void Proxy_140CE0910();
extern "C" void Proxy_140CE09A0();
extern "C" Table SendTable_1427ADFB0;
}
using namespace Send_DT_VehicleNonDriverExclusive;

// @decomp va=0x140e39e70 symbol=SendInit_DT_VehicleNonDriverExclusive status=cleaned name=SendInit_DT_VehicleNonDriverExclusive subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_VehicleNonDriverExclusive()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        SendVectorXY_14034FB50(0.0f, 0x500554, 12, 11, 0x14000, 0.0f, -121121.125f, Proxy_140CE0BD0, 7),
        { "m_localOrigin.z", 0x50055c, 4, 11, 0x14000, Proxy_140CE0D10, 1, 8, 0.0f, 2048.0f, 0.99951171875f },
        { "m_cellX", 0x548, 4, 6, 1, Proxy_140CE0880, 0, 32 },
        { "m_cellY", 0x54c, 4, 6, 1, Proxy_140CE0910, 0, 32 },
        { "m_cellZ", 0x550, 4, 6, 1, Proxy_140CE09A0, 0, 32 }
    };
    auto& table = SendTable_1427ADFB0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 5;
    table.name = "DT_VehicleNonDriverExclusive";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 6; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
} // namespace src_u23
