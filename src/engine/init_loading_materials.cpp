// Source Engine: Initializes loading screen and fallback materials via KeyValues.

#include "tier0/platform.h"

struct KeyValues
{
    u32 symbol : 24;
    u32 highSym : 8;
    int pad4;
    char* text;
    wchar_t* wide;
    union
    {
        int value;
        u64 value64;
    };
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
        void* slots[7];
        int (*GetSymbol)(KeySystem*, int*, const char*, bool);
    }* methods;
};

struct IMaterial
{
    struct Methods
    {
        void* slots[12];
        void (*IncrementReferenceCount)(IMaterial*);
        void* slots13[69];
        void (*Refresh)(IMaterial*);
    }* methods;
};

struct IMatRenderContext
{
    struct Methods
    {
        void* slot0;
        void (*Release)(IMatRenderContext*);
    }* methods;
};

struct IMaterialSystem
{
    struct Methods
    {
        u8 pad0[0x328];
        IMaterial* (*CreateMaterial)(IMaterialSystem*, const char*, const char*, KeyValues*);
        u8 pad330[0xc0];
        IMatRenderContext* (*GetRenderContext)(IMaterialSystem*);
    }* methods;
};

extern "C" KeySystem g_Keys_141F105C0;
extern "C" IMaterialSystem* g_MatSys_14D40B320;
extern "C" void* g_LoadingScreen_14B383388;
static IMaterial* g_WhiteMat_16709BBE0;
static IMaterial* g_BgMat_1666EDE80;
static IMaterial* g_LoadingMat_1666EDE30;
static IMaterial* g_TitleMat_16705B978;
static IMaterial* g_SpinnerMat_16705B860;
extern "C" unsigned g_InitTime_16705BA5C;
extern "C" byte g_Initialized_1666ED025;

extern "C" int V_snprintf_14047CBE0(char* dest, int maxLen, const char* fmt, ...);
extern "C" KeyValues* FindKey_1404744E0(KeyValues* kv, const char* name, bool create);
extern "C" void SetString_140474FD0(KeyValues* kv, const char* value);
extern "C" unsigned Time_140466C70();
extern "C" void LoadingFinish_14027EC50(void* screen);

static FORCEINLINE KeyValues* NewKey(const char* name, int* symbolPtr)
{
    KeyValues* key = g_Keys_141F105C0.methods->Alloc(&g_Keys_141F105C0, sizeof(KeyValues));
    if (key)
    {
        key->symbol = 0;
        key->highSym = 0;
        key->type = 0;
        key->options = 0;
        key->high = 0;
        key->child = nullptr;
        key->peer = nullptr;
        key->chain = nullptr;
        key->text = nullptr;
        key->wide = nullptr;
        key->value64 = 0;
        *symbolPtr = -1;
        int code = g_Keys_141F105C0.methods->GetSymbol(&g_Keys_141F105C0, symbolPtr, name, true);
        key->symbol = 0;
        *reinterpret_cast<u32*>(key) |= (*symbolPtr & 0xffffffu);
        key->highSym = byte(code);
        key->high = u16(code >> 8);
    }
    else
    {
        key = nullptr;
    }
    return key;
}

static FORCEINLINE void SetKVString(KeyValues* kv, const char* name, const char* value)
{
    KeyValues* key = FindKey_1404744E0(kv, name, true);
    if (key)
        SetString_140474FD0(key, value);
}

static FORCEINLINE void SetKVInt(KeyValues* kv, const char* name, int value)
{
    KeyValues* key = FindKey_1404744E0(kv, name, true);
    if (key)
    {
        key->value = value;
        key->type = 2;
    }
}

struct ScopedRenderContext
{
    IMatRenderContext* ptr;
    explicit ScopedRenderContext(IMatRenderContext* p) : ptr(p) {}
    ~ScopedRenderContext()
    {
        if (ptr)
            ptr->methods->Release(ptr);
    }
};

// @decomp va=0x14027f0f0 symbol=InitLoadingMaterials_14027F0F0 status=cleaned name=sub_14027f0f0 subsys=engine_core
extern "C" DECOMP_NOINLINE void InitLoadingMaterials_14027F0F0(void* self)
{
    void* screen = g_LoadingScreen_14B383388;
    ScopedRenderContext ctx(g_MatSys_14D40B320->methods->GetRenderContext(g_MatSys_14D40B320));

    char bgName[0x104];
    char bgPath[0x104];
    V_snprintf_14047CBE0(bgName, sizeof(bgName), "console/R1_product_1_widescreen");
    V_snprintf_14047CBE0(bgPath, sizeof(bgPath), "materials/%s.vtf", bgName);

    KeyValues* kv = NewKey("Basic", reinterpret_cast<int*>(&self));
    SetKVString(kv, "$basetexture", "white");
    SetKVInt(kv, "$ignorez", 1);
    SetKVInt(kv, "$nofog", 1);
    SetKVInt(kv, "$no_fullbright", 1);
    SetKVInt(kv, "$nocull", 1);
    SetKVInt(kv, "$dofEnable", 0);
    SetKVInt(kv, "$translucent", 1);
    SetKVInt(kv, "$vertexalpha", 1);
    g_WhiteMat_16709BBE0 = g_MatSys_14D40B320->methods->CreateMaterial(g_MatSys_14D40B320, "__white", nullptr, kv);
    g_WhiteMat_16709BBE0->methods->IncrementReferenceCount(g_WhiteMat_16709BBE0);
    g_WhiteMat_16709BBE0->methods->Refresh(g_WhiteMat_16709BBE0);

    kv = NewKey("Basic", reinterpret_cast<int*>(&self));
    SetKVString(kv, "$basetexture", bgPath + 10);
    SetKVInt(kv, "$ignorez", 1);
    SetKVInt(kv, "$nofog", 1);
    SetKVInt(kv, "$no_fullbright", 1);
    SetKVInt(kv, "$nocull", 1);
    SetKVInt(kv, "$dofEnable", 0);
    g_BgMat_1666EDE80 = g_MatSys_14D40B320->methods->CreateMaterial(g_MatSys_14D40B320, "__background", nullptr, kv);
    g_BgMat_1666EDE80->methods->IncrementReferenceCount(g_BgMat_1666EDE80);
    g_BgMat_1666EDE80->methods->Refresh(g_BgMat_1666EDE80);

    kv = NewKey("Basic", reinterpret_cast<int*>(&self));
    SetKVString(kv, "$basetexture", "console/startup_loading.vtf");
    SetKVInt(kv, "$translucent", 1);
    SetKVInt(kv, "$ignorez", 1);
    SetKVInt(kv, "$nofog", 1);
    SetKVInt(kv, "$no_fullbright", 1);
    SetKVInt(kv, "$nocull", 1);
    SetKVInt(kv, "$dofEnable", 0);
    g_LoadingMat_1666EDE30 = g_MatSys_14D40B320->methods->CreateMaterial(g_MatSys_14D40B320, "__loading", nullptr, kv);
    g_LoadingMat_1666EDE30->methods->IncrementReferenceCount(g_LoadingMat_1666EDE30);
    g_LoadingMat_1666EDE30->methods->Refresh(g_LoadingMat_1666EDE30);

    kv = NewKey("Basic", reinterpret_cast<int*>(&self));
    SetKVString(kv, "$basetexture", "UI/logo_gamelogo.vtf");
    SetKVInt(kv, "$translucent", 1);
    SetKVInt(kv, "$ignorez", 1);
    SetKVInt(kv, "$nofog", 1);
    SetKVInt(kv, "$no_fullbright", 1);
    SetKVInt(kv, "$nocull", 1);
    SetKVInt(kv, "$dofEnable", 0);
    SetKVInt(kv, "$vertexalpha", 1);
    g_TitleMat_16705B978 = g_MatSys_14D40B320->methods->CreateMaterial(g_MatSys_14D40B320, "__title", nullptr, kv);
    g_TitleMat_16705B978->methods->IncrementReferenceCount(g_TitleMat_16705B978);
    g_TitleMat_16705B978->methods->Refresh(g_TitleMat_16705B978);

    kv = NewKey("Basic", reinterpret_cast<int*>(&self));
    SetKVString(kv, "$basetexture", "vgui/spinner.vtf");
    SetKVInt(kv, "$translucent", 1);
    SetKVInt(kv, "$ignorez", 1);
    SetKVInt(kv, "$nofog", 1);
    SetKVInt(kv, "$no_fullbright", 1);
    SetKVInt(kv, "$nocull", 1);
    SetKVInt(kv, "$dofEnable", 0);
    SetKVInt(kv, "$vertexalpha", 1);
    g_SpinnerMat_16705B860 = g_MatSys_14D40B320->methods->CreateMaterial(g_MatSys_14D40B320, "__spinner", nullptr, kv);
    g_SpinnerMat_16705B860->methods->IncrementReferenceCount(g_SpinnerMat_16705B860);
    g_SpinnerMat_16705B860->methods->Refresh(g_SpinnerMat_16705B860);

    g_InitTime_16705BA5C = Time_140466C70();
    g_Initialized_1666ED025 = 1;
    LoadingFinish_14027EC50(screen);
}
