// @decomp-remove-flags /GT
// @decomp-flags /GA
// Source Engine engine: RegisterChromaScriptFunctions implementation.
#include "tier0/platform.h"

namespace ChromaScript
{
struct Arguments
{
    int* memory;
    s64 capacity;
    s64 growth;
    int count;
    ~Arguments();
};

struct Entry
{
    const char* name;
    const char* native;
    const char* help;
    const char* returnType;
    const char* params;
    byte flags = 1;
    byte optional;
    int paramCount;
    void* signature;
    int code;
    int type = 0x21;
    Arguments args;
    void (*callback)();
};

extern "C" void InitArguments_1401E9980(Arguments*, int, int);

struct RuntimeEntry : Entry
{
    RuntimeEntry()
    {
        InitArguments_1401E9980(&args, 0, 0);
        args.count = 0;
        native = nullptr;
        help = nullptr;
        returnType = nullptr;
        params = nullptr;
        flags = 1;
        optional = 0;
        type = 0x21;
        signature = nullptr;
        code = 0;
    }
};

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
extern "C" void Pop_1410A2750(SQVM* v, int count);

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

FORCEINLINE void RegEnumMixed(SQVM* v, const char* name, s32 val)
{
    PushStringInline(v, name);
    SQ_PushInteger_141061C70(v, val);
    SQ_NewSlot_141064250(v, -3);
}

FORCEINLINE void RegEnumOutline(SQVM* v, const char* name, s32 val)
{
    SQ_PushString_141061A50(v, name, -1);
    SQ_PushInteger_141061C70(v, val);
    SQ_NewSlot_141064250(v, -3);
}


struct Script
{
    void* methods;
    SQVM* vm;
};

extern "C" void Register_141058EA0(Script*, Entry*, void*, bool, bool);
extern "C" void Callback_1402BA0E0();
extern "C" void Callback_1402BA120();
extern "C" void Callback_1402BA160();
extern "C" void Callback_1402BA1A0();
extern "C" void Callback_1402BA1E0();
}

// @decomp va=0x1402b75d0 symbol=RegisterChromaScriptFunctions status=cleaned name=RegisterChromaScriptFunctions subsys=engine_core
extern "C" DECOMP_NOINLINE void RegisterChromaScriptFunctions(ChromaScript::Script* script)
{
    using namespace ChromaScript;
    SQVM* v = script->vm;
    PushObj(v, v->m_pSharedState->m_Consts);
    RegEnumInline(v, "CHROMATRANS_BLEND", 0);
    RegEnumInline(v, "CHROMATRANS_SMOKE", 1);
    RegEnumInline(v, "CHROMATRANS_FLAGS", 2);
    RegEnumInline(v, "CHROMATRANS_VERTICAL", 3);
    RegEnumInline(v, "CHROMATRANS_VERTICAL_WAVE", 4);
    RegEnumInline(v, "CHROMATRANS_HORIZONTAL", 5);
    RegEnumInline(v, "CHROMATRANS_OUTWARD", 6);
    RegEnumInline(v, "CHROMATRANS_CONELEFT", 7);
    RegEnumInline(v, "CHROMATRANS_CONEMIDDLE", 8);
    RegEnumInline(v, "CHROMATRANS_CONERIGHT", 9);
    RegEnumInline(v, "CHROMALOOP_SMOOTHNOISE", 0);
    RegEnumInline(v, "CHROMALOOP_SOFTRIPPLES", 1);
    RegEnumInline(v, "CHROMALOOP_SMOKE", 4);
    RegEnumInline(v, "CHROMALOOP_HORIZONTALGRADIENT", 2);
    RegEnumMixed(v, "CHROMALOOP_VERTICALGRADIENT", 3);
    RegEnumOutline(v, "CHROMALOOP_CONEWAVELEFT", 5);
    RegEnumOutline(v, "CHROMALOOP_CONEWAVEMIDDLE", 6);
    RegEnumOutline(v, "CHROMALOOP_CONEWAVERIGHT", 7);
    RegEnumOutline(v, "CHROMALOOP_LOGO", 8);
    RegEnumOutline(v, "CHROMALOOP_PROGRESSBAR", 9);
    RegEnumOutline(v, "CHROMALOOP_HEARTRATE", 10);
    RegEnumOutline(v, "CHROMALOOP_SPEED", 11);
    RegEnumOutline(v, "CHROMALOOP_FADE", 12);
    RegEnumOutline(v, "CHROMAWAVE_FLASH", 0);
    RegEnumOutline(v, "CHROMAWAVE_VERTICALONE", 1);
    RegEnumOutline(v, "CHROMAWAVE_VERTICALTWO", 2);
    RegEnumOutline(v, "CHROMAWAVE_VERTICALTHREE", 3);
    RegEnumOutline(v, "CHROMAWAVE_SPLASH", 4);
    RegEnumOutline(v, "CHROMAWAVE_HEXAGONS", 5);
    RegEnumOutline(v, "CHROMAWAVE_SPARKLE", 6);
    RegEnumOutline(v, "CHROMAWAVE_SEMICIRCLE", 7);
    Pop_1410A2750(v, 1);

    {
        static RuntimeEntry entry;
        entry.help = "Sets the base layer animation for chroma hardware. gradient maps values 0-1 to colors.";
        entry.returnType = "void";
        entry.params = "int CHROMALOOP_anim, int CHROMATRANS_transition, table< float, vector > gradient, float transitionTime, float animRate = 1.0";
        entry.flags = 0;
        entry.name = "Chroma_SetBaseLayer";
        entry.native = "Script_Chroma_SetBaseLayer";
        entry.paramCount = 0;
        entry.callback = Callback_1402BA0E0;
        Register_141058EA0(script, &entry, nullptr, true, false);
    }

    {
        static RuntimeEntry entry;
        entry.help = "Adds a temporary animated overlay on chroma hardware. gradient maps values 0-1 to colors.";
        entry.returnType = "void";
        entry.params = "int CHROMALOOP_anim, int CHROMAWAVE_alpha, table< float, vector > gradient, float duration, float animRate = 1.0";
        entry.flags = 0;
        entry.name = "Chroma_AddOverlay";
        entry.native = "Script_Chroma_AddOverlay";
        entry.paramCount = 0;
        entry.callback = Callback_1402BA120;
        Register_141058EA0(script, &entry, nullptr, true, false);
    }

    {
        static RuntimeEntry entry;
        entry.help = "Adds an animated overlay on chroma hardware. Returns a handle to be passed into Chroma_RemovePersistentOverlay. gradient maps values 0-1 to colors.";
        entry.returnType = "int";
        entry.params = "int CHROMALOOP_anim, int CHROMALOOP_alpha, int CHROMATRANS_transition, table< float, vector > gradient, float transitionTime, float animRate = 1.0, float alphaRate = 1.0";
        entry.flags = 0;
        entry.name = "Chroma_AddPersistentOverlay";
        entry.native = "Script_Chroma_AddPersistentOverlay";
        entry.paramCount = 0;
        entry.callback = Callback_1402BA160;
        Register_141058EA0(script, &entry, nullptr, true, false);
    }

    {
        static RuntimeEntry entry;
        entry.help = "Removes an animated overlay previously added with Chroma_AddPersistentOverlay.";
        entry.returnType = "void";
        entry.params = "int handle, int CHROMATRANS_transition, float transitionTime";
        entry.flags = 0;
        entry.name = "Chroma_RemovePersistentOverlay";
        entry.native = "Script_Chroma_RemovePersistentOverlay";
        entry.paramCount = 0;
        entry.callback = Callback_1402BA1A0;
        Register_141058EA0(script, &entry, nullptr, true, false);
    }

    {
        static RuntimeEntry entry;
        entry.help = "Sets the overall opacity of a persistent chroma overlay.";
        entry.returnType = "void";
        entry.params = "int handle, float alpha";
        entry.flags = 0;
        entry.name = "Chroma_SetPersistentOverlayAlpha";
        entry.native = "Script_Chroma_SetPersistentOverlayAlpha";
        entry.paramCount = 0;
        entry.callback = Callback_1402BA1E0;
        Register_141058EA0(script, &entry, nullptr, true, false);
    }
}
