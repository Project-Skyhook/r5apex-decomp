// Server network variables registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"

namespace NetworkVariables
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


struct Args
{
    int* data;
    s64 capacity;
    s64 grow;
    int count;
};
struct Entry
{
    const char* name;
    const char* native;
    const char* help;
    const char* returnType;
    const char* params;
    byte flags;
    byte optional;
    int paramCount;
    void* signature;
    int code;
    int type;
    Args args;
    void (*callback)();
    ~Entry();
};

extern "C" void Init_1401E9980(Args*, s64, s64);
extern "C" void Reserve_140317430(Args*, s64);
extern "C" void Grow_1401E9C50(Args*, s64);
extern "C" void Register_141058EA0(ScriptVM*, Entry*, void*, bool, bool);

struct DynamicEntry : Entry
{
    FORCEINLINE DynamicEntry()
    {
        Init_1401E9980(&args, 0, 0);
        args.count = 0;
        native = nullptr;
        help = nullptr;
        returnType = nullptr;
        params = nullptr;
        flags = 1;
        optional = false;
        type = 33;
        signature = nullptr;
        code = 0;
    }
};

FORCEINLINE void Add(Args& args, int type)
{
    int index = args.count;
    s64 growth = s64(index + 1) - args.capacity;
    if (growth > 0)
        Grow_1401E9C50(&args, growth);
    ++args.count;
    args.data[index] = type;
}

extern "C" void Callback_140C7C9B0();
extern "C" void Callback_140C7C9F0();
extern "C" void Callback_140C8A1A0();
extern "C" void Callback_140C8A100();
extern "C" void Callback_140C8A060();
extern "C" void Callback_140C89FA0();
extern "C" void Callback_140C89F30();
extern "C" void Callback_140C89E80();
extern "C" void Callback_140C89E20();
extern "C" void Callback_140C89D40();
extern "C" void Callback_140C89C60();
extern "C" void Callback_140C89BC0();
extern "C" void Callback_140C89B60();
}
using namespace NetworkVariables;

// @decomp va=0x140c19bb0 symbol=RegisterNetworkVariables_140C19BB0 status=cleaned name=RegisterNetworkVariables subsys=server_and_world
extern "C" DECOMP_NOINLINE void RegisterNetworkVariables_140C19BB0(ScriptVM* script)
{
    SQVM* v = script->vm;
    PushObj(v, v->m_pSharedState->m_Consts);
    PushStringInline(v, "SNDC_GLOBAL");
    PushIntInline(v, 0);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "SNDC_PLAYER_GLOBAL");
    PushIntInline(v, 1);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "SNDC_PLAYER_EXCLUSIVE");
    PushIntInline(v, 2);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "SNDC_TITAN_SOUL");
    PushIntInline(v, 3);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "SNDC_DEATH_BOX");
    PushIntInline(v, 4);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "SNVT_BOOL");
    PushIntInline(v, 0);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "SNVT_INT");
    PushIntInline(v, 1);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "SNVT_UNSIGNED_INT");
    PushIntInline(v, 2);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "SNVT_BIG_INT");
    PushIntInline(v, 3);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "SNVT_FLOAT_RANGE");
    PushIntInline(v, 4);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "SNVT_FLOAT_RANGE_OVER_TIME");
    PushIntInline(v, 5);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "SNVT_TIME");
    PushIntInline(v, 6);
    SQ_NewSlot_141064250(v, -3);
    PushStringInline(v, "SNVT_ENTITY");
    PushIntInline(v, 7);
    SQ_NewSlot_141064250(v, -3);
    Pop(v);
    {
        static Entry e = { nullptr, nullptr, nullptr, nullptr, nullptr, 1, 0, 0, nullptr, 0, 33, { nullptr, 0, 0, 0 }, nullptr };
        e.flags = 0;
        e.help = "Registers a named networked variable.";
        e.returnType = "void";
        e.paramCount = 0;
        e.params = "string name, int SNDC_category, int SNVT_type, var defaultValue = 0, float rangemin = 0, float rangemax = 0";
        e.name = "RegisterNetworkedVariable";
        e.native = "Script_RegisterNetworkedVariable";
        e.callback = Callback_140C7C9B0;
        Register_141058EA0(script, &e, nullptr, true, false);
    }
    {
        static Entry e = { nullptr, nullptr, nullptr, nullptr, nullptr, 1, 0, 0, nullptr, 0, 33, { nullptr, 0, 0, 0 }, nullptr };
        e.flags = 0;
        e.help = "Gets the internal index used to reference a scripted network variable. For use with FX_PATTACH_SCRIPT_NETWORK_VAR.";
        e.returnType = "int";
        e.paramCount = 0;
        e.params = "string name";
        e.name = "GetNetworkedVariableIndex";
        e.native = "Script_GetNetworkedVariableIndex";
        e.callback = Callback_140C7C9F0;
        Register_141058EA0(script, &e, nullptr, true, false);
    }
    {
        static Entry e = { nullptr, nullptr, nullptr, nullptr, nullptr, 1, 0, 0, nullptr, 0, 33, { nullptr, 0, 0, 0 }, nullptr };
        e.args.count = 0;
        e.help = "Sets a global bool network variable (see RegisterNetworkedVariable)";
        e.name = "SetGlobalNetBool";
        e.native = "Script_SetGlobalNetBool";
        e.signature = nullptr;
        e.code = 0;
        e.optional = false;
        e.returnType = nullptr;
        e.params = nullptr;
        e.paramCount = 0;
        e.type = 0;
        e.args.grow = 1;
        Reserve_140317430(&e.args, 2);
        Add(e.args, 34);
        Add(e.args, 6);
        e.callback = Callback_140C8A1A0;
        Register_141058EA0(script, &e, nullptr, false, false);
    }
    {
        static DynamicEntry e;
        e.args.count = 0;
        e.help = "Sets a global int network variable (see RegisterNetworkedVariable)";
        e.name = "SetGlobalNetInt";
        e.native = "Script_SetGlobalNetInt";
        e.signature = nullptr;
        e.code = 0;
        e.optional = false;
        e.returnType = nullptr;
        e.params = nullptr;
        e.paramCount = 0;
        e.type = 0;
        e.args.grow = 1;
        Reserve_140317430(&e.args, 2);
        Add(e.args, 34);
        Add(e.args, 5);
        e.callback = Callback_140C8A100;
        Register_141058EA0(script, &e, nullptr, false, false);
    }
    {
        static DynamicEntry e;
        e.args.count = 0;
        e.help = "Sets a global float network variable (see RegisterNetworkedVariable)";
        e.name = "SetGlobalNetFloat";
        e.native = "Script_SetGlobalNetFloat";
        e.signature = nullptr;
        e.code = 0;
        e.optional = false;
        e.returnType = nullptr;
        e.params = nullptr;
        e.paramCount = 0;
        e.type = 0;
        e.args.grow = 1;
        Reserve_140317430(&e.args, 2);
        Add(e.args, 34);
        Add(e.args, 1);
        e.callback = Callback_140C8A060;
        Register_141058EA0(script, &e, nullptr, false, false);
    }
    {
        static DynamicEntry e;
        e.args.count = 0;
        e.help = "Sets a global float network variable gradually over time from its current value to the specified new value (see RegisterNetworkedVariable)";
        e.name = "SetGlobalNetFloatOverTime";
        e.native = "Script_SetGlobalNetFloatOverTime";
        e.signature = nullptr;
        e.code = 0;
        e.optional = false;
        e.returnType = nullptr;
        e.params = nullptr;
        e.paramCount = 0;
        e.type = 0;
        e.args.grow = 1;
        Reserve_140317430(&e.args, 3);
        Add(e.args, 34);
        Add(e.args, 1);
        Add(e.args, 1);
        e.callback = Callback_140C89FA0;
        Register_141058EA0(script, &e, nullptr, false, false);
    }
    {
        static DynamicEntry e;
        e.args.count = 0;
        e.help = "Sets a global time (float) network variable (see RegisterNetworkedVariable)";
        e.name = "SetGlobalNetTime";
        e.native = "Script_SetGlobalNetTime";
        e.signature = nullptr;
        e.code = 0;
        e.optional = false;
        e.returnType = nullptr;
        e.params = nullptr;
        e.paramCount = 0;
        e.type = 0;
        e.args.grow = 1;
        Reserve_140317430(&e.args, 2);
        Add(e.args, 34);
        Add(e.args, 1);
        e.callback = Callback_140C89F30;
        Register_141058EA0(script, &e, nullptr, false, false);
    }
    {
        static DynamicEntry e;
        e.args.count = 0;
        e.help = "Sets a global entity network variable (see RegisterNetworkedVariable)";
        e.name = "SetGlobalNetEnt";
        e.native = "Script_SetGlobalNetEnt";
        e.signature = nullptr;
        e.code = 0;
        e.optional = false;
        e.returnType = nullptr;
        e.params = nullptr;
        e.paramCount = 0;
        e.type = 0;
        e.args.grow = 1;
        Reserve_140317430(&e.args, 2);
        Add(e.args, 34);
        Add(e.args, 13);
        e.callback = Callback_140C89E80;
        Register_141058EA0(script, &e, nullptr, false, false);
    }
    {
        static DynamicEntry e;
        e.args.count = 0;
        e.help = "Gets a global bool network variable (see RegisterNetworkedVariable)";
        e.name = "GetGlobalNetBool";
        e.native = "Script_GetGlobalNetBool";
        e.signature = nullptr;
        e.code = 0;
        e.optional = false;
        e.returnType = nullptr;
        e.params = nullptr;
        e.paramCount = 0;
        e.type = 6;
        e.args.grow = 1;
        Reserve_140317430(&e.args, 1);
        Add(e.args, 34);
        e.callback = Callback_140C89E20;
        Register_141058EA0(script, &e, nullptr, false, false);
    }
    {
        static DynamicEntry e;
        e.args.count = 0;
        e.help = "Gets an global int network variable (see RegisterNetworkedVariable)";
        e.name = "GetGlobalNetInt";
        e.native = "Script_GetGlobalNetInt";
        e.signature = nullptr;
        e.code = 0;
        e.optional = false;
        e.returnType = nullptr;
        e.params = nullptr;
        e.paramCount = 0;
        e.type = 5;
        e.args.grow = 1;
        Reserve_140317430(&e.args, 1);
        Add(e.args, 34);
        e.callback = Callback_140C89D40;
        Register_141058EA0(script, &e, nullptr, false, false);
    }
    {
        static DynamicEntry e;
        e.args.count = 0;
        e.help = "Gets a global float network variable (see RegisterNetworkedVariable)";
        e.name = "GetGlobalNetFloat";
        e.native = "Script_GetGlobalNetFloat";
        e.signature = nullptr;
        e.code = 0;
        e.optional = false;
        e.returnType = nullptr;
        e.params = nullptr;
        e.paramCount = 0;
        e.type = 1;
        e.args.grow = 1;
        Reserve_140317430(&e.args, 1);
        Add(e.args, 34);
        e.callback = Callback_140C89C60;
        Register_141058EA0(script, &e, nullptr, false, false);
    }
    {
        static DynamicEntry e;
        e.args.count = 0;
        e.help = "Gets a global time (float) network variable (see RegisterNetworkedVariable)";
        e.name = "GetGlobalNetTime";
        e.native = "Script_GetGlobalNetTime";
        e.signature = nullptr;
        e.code = 0;
        e.optional = false;
        e.returnType = nullptr;
        e.params = nullptr;
        e.paramCount = 0;
        e.type = 1;
        e.args.grow = 1;
        Reserve_140317430(&e.args, 1);
        Add(e.args, 34);
        e.callback = Callback_140C89BC0;
        Register_141058EA0(script, &e, nullptr, false, false);
    }
    {
        static DynamicEntry e;
        e.args.count = 0;
        e.help = "Gets a global entity network variable (see RegisterNetworkedVariable)";
        e.name = "GetGlobalNetEnt";
        e.native = "Script_GetGlobalNetEnt";
        e.signature = nullptr;
        e.code = 0;
        e.optional = false;
        e.returnType = nullptr;
        e.params = nullptr;
        e.paramCount = 0;
        e.type = 13;
        e.args.grow = 1;
        Reserve_140317430(&e.args, 1);
        Add(e.args, 34);
        e.callback = Callback_140C89B60;
        Register_141058EA0(script, &e, nullptr, false, false);
    }
}
