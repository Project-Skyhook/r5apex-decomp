// @decomp-flags /GA
// @decomp-remove-flags /GT
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <windows.h>

// --- Merged from ec2_game_state_large.cpp ---
namespace src_u0 {
// Source Engine engine: StartGameState and EndGameState helpers.

namespace
{
struct KeyValues
{
    unsigned symbol : 24;
    unsigned low : 8;
    char* text;
    wchar_t* wide;
    union { s64 value; int number; };
    size_t reserved;
    union
    {
        unsigned flags;
        struct
        {
            byte type, options;
            u16 high;
        };
    };
    KeyValues* peer;
    KeyValues* child;
    KeyValues* chain;
    size_t extra;
};
static_assert(sizeof(KeyValues) == 80, "KeyValues layout");
struct KeySystem
{
    struct Methods
    {
        void* reserved;
        KeyValues* (*Alloc)(KeySystem*, size_t);
        void (*Free)(KeySystem*, KeyValues*);
        void* slot3;
        const char* (*Name)(KeySystem*, int);
        void* slots[5];
        int (*GetSymbol)(KeySystem*, int*, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_Keys_141F105C0;
extern "C" void Destroy_140473210(KeyValues*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void SetString_140474FD0(KeyValues*, const char*);

static FORCEINLINE KeyValues* NewKey(const char* name)
{
    KeyValues* key = g_Keys_141F105C0.methods->Alloc(&g_Keys_141F105C0, sizeof(KeyValues));
    if (key)
    {
        key->symbol = 0;
        reinterpret_cast<byte*>(key)[3] = 0;
        key->flags = 0;
        key->child = nullptr;
        key->peer = nullptr;
        key->chain = nullptr;
        key->text = nullptr;
        key->wide = nullptr;
        key->value = 0;
        int symbol = -1;
        int code = g_Keys_141F105C0.methods->GetSymbol(&g_Keys_141F105C0, &symbol, name, true);
        key->symbol = symbol;
        reinterpret_cast<byte*>(key)[3] = byte(code);
        key->high = u16(code >> 8);
    }
    else
        key = nullptr;
    return key;
}


struct Buffer
{
    byte* data;
    ptrdiff_t capacity, grow, get, put;
    byte error, flags;
    int tabs;
    ptrdiff_t maxPut, offset;
    bool (*getOverflow)(Buffer*, ptrdiff_t);
    bool (*putOverflow)(Buffer*, ptrdiff_t);
    unsigned swapped : 2;
};
struct CommandLine
{
    struct Methods
    {
        void* slots[4];
        const char* (*CheckParm)(CommandLine*, const char*, const char**);
    }* methods;
};
struct BaseFileSystem
{
    struct Methods
    {
        void* slots[15];
        bool (*WriteFile)(BaseFileSystem*, const char*, const char*, Buffer*);
    }* methods;
};
struct FileSystem
{
    struct Methods
    {
        void* slots[22];
        void (*CreateDirHierarchy)(FileSystem*, const char*, const char*);
    }* methods;
    BaseFileSystem base;
};
struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" CommandLine g_CommandLine_141F07600;
extern "C" bool g_CommandLineReady_167208B0D;
extern "C" FileSystem* g_FS_14D40B390;
extern "C" void FillState_140233010(KeyValues*);
extern "C" bool GetOverflow_1401F9930(Buffer*, ptrdiff_t);
extern "C" bool PutOverflow_14047F000(Buffer*, ptrdiff_t);
extern "C" void Put_14047EC90(Buffer*, const char*, ptrdiff_t);
extern "C" void WriteName_140473A50(KeyValues*, void*, void*, Buffer*, const char*);
extern "C" void SaveKeys_140473D60(KeyValues*, void*, void*, Buffer*, int);
extern "C" bool LocalPath_140C93CA0(char*, size_t, const char*, const char*, const char*);
extern "C" ptrdiff_t Format_14047CBE0(char*, size_t, const char*, ...);

static FORCEINLINE bool CheckFNF()
{
    CommandLine* line = !g_CommandLineReady_167208B0D ? nullptr : &g_CommandLine_141F07600;
    return line->methods->CheckParm(line, "-fnf", nullptr) != nullptr;
}

static FORCEINLINE bool LocalPath(char* path)
{
    static bool fnf = CheckFNF();
    const char* directory = fnf ? "/Respawn/Apex_fnf" : "/Respawn/Apex";
    directory = reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(directory))));
    return LocalPath_140C93CA0(path, 512, directory, "/local", "");
}

static FORCEINLINE void SaveState(bool running)
{
    KeyValues* root = NewKey("GameState");
    FillState_140233010(root);
    if (auto* key = FindKey_1404744E0(root, "state.wasGameRunning", true))
    {
        key->number = running;
        key->type = 2;
    }
    if (auto* key = FindKey_1404744E0(root, "state.lastMapFullyConnectedTo", true))
        SetString_140474FD0(key, "no_map");

    alignas(16) Buffer buf;
    buf.data = nullptr;
    buf.capacity = 0;
    buf.grow = 0;
    buf.error = buf.flags = 0;
    buf.get = 0;
    buf.put = 0;
    buf.tabs = 0;
    buf.offset = 0;
    buf.maxPut = 0;
    buf.getOverflow = GetOverflow_1401F9930;
    buf.putOverflow = PutOverflow_14047F000;
    buf.swapped = 0;
    Put_14047EC90(&buf, "\"", 1);
    const char* name = root ? g_Keys_141F105C0.methods->Name(&g_Keys_141F105C0,
        (root->high << 8) | root->low) : "";
    WriteName_140473A50(root, nullptr, nullptr, &buf, name);
    Put_14047EC90(&buf, "\"\n", 2);
    Put_14047EC90(&buf, "{\n", 2);
    SaveKeys_140473D60(root, nullptr, nullptr, &buf, 1);
    Put_14047EC90(&buf, "}\n", 2);

    char directory[512];
    if (LocalPath(directory))
        g_FS_14D40B390->methods->CreateDirHierarchy(g_FS_14D40B390, directory, nullptr);
    char path[512];
    char file[260];
    if (LocalPath(path))
        Format_14047CBE0(file, sizeof(file), "%s/%s", path, "previousgamestate.txt");
    g_FS_14D40B390->base.methods->WriteFile(&g_FS_14D40B390->base, file, nullptr, &buf);

    if (buf.grow >= 0 && buf.data)
    {
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateAllocator_140462930();
        g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, buf.data);
    }
    if (root)
    {
        Destroy_140473210(root);
        g_Keys_141F105C0.methods->Free(&g_Keys_141F105C0, root);
    }
}
}

// @decomp va=0x140233d50 symbol=StartGameState_140233D50 status=cleaned name=StartGameState subsys=engine_core
extern "C" DECOMP_NOINLINE void StartGameState_140233D50()
{
    SaveState(true);
}

// @decomp va=0x140234190 symbol=EndGameState_140234190 status=cleaned name=EndGameState subsys=engine_core
extern "C" DECOMP_NOINLINE void EndGameState_140234190()
{
    SaveState(false);
}
} // namespace src_u0

// --- Merged from ec3_chroma_large.cpp ---
namespace src_u1 {
// Source Engine engine: RegisterChromaScriptFunctions implementation.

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
} // namespace src_u1

// --- Merged from ec3_vcr_pause_large.cpp ---
namespace src_u2 {
// Source Engine engine: VCR_EnterPausedState implementation.

extern "C" bool g_SingleStep_14B37D97A;
extern "C" bool g_StepHeld_14B37DEA0;

// @decomp va=0x140298480 symbol=VCR_EnterPausedState status=cleaned name=VCR_EnterPausedState subsys=engine_core
extern "C" DECOMP_NOINLINE void VCR_EnterPausedState()
{
    g_SingleStep_14B37D97A = false;
    static HMODULE user32 = LoadLibraryA("user32.dll");
    if (!user32)
        return;
    using KeyState = SHORT (WINAPI*)(int);
    static KeyState keyState = reinterpret_cast<KeyState>(GetProcAddress(user32, "GetAsyncKeyState"));
    if (!keyState)
        return;

    while (!(keyState('R') & 0x8000))
    {
        if (keyState('Q') & 0x8000)
            TerminateProcess(GetCurrentProcess(), 1);
        if (keyState('S') & 0x8000)
        {
            if (!g_StepHeld_14B37DEA0)
            {
                g_SingleStep_14B37D97A = true;
                g_StepHeld_14B37DEA0 = true;
                return;
            }
        }
        else
        {
            g_StepHeld_14B37DEA0 = false;
        }
        Sleep(2);
    }
}
} // namespace src_u2
