// Material system: loads default video resolution and settings from config KeyValues.
// @decomp-ltcg
#include "tier0/platform.h"

namespace VideoConfigTree
{
struct System
{
    virtual void Slot0();
    virtual void* Alloc(int);
    virtual void Free(void*);
    virtual int Symbol(const char*, bool);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual int GetSymbol(int*, const char*, bool);
};
extern "C" byte g_KeyValues_141F105C0[];

struct Key
{
    unsigned symbol : 24;
    unsigned nameLow : 8;
    void* string;
    void* wideString;
    void* value;
    byte reserved[8];
    union
    {
        int flags;
        struct { byte type, options; u16 nameHigh; };
    };
    Key* peer;
    static FORCEINLINE Key* Next(Key* key) { return key ? key->peer : nullptr; }
    Key* child;
    Key* chain;
    void* data;

    static void* operator new(size_t size) noexcept
    {
        return reinterpret_cast<System*>(g_KeyValues_141F105C0)->Alloc(int(size));
    }

    FORCEINLINE Key(const char* name)
    {
        symbol = 0;
        nameLow = 0;
        flags = 0;
        child = nullptr;
        peer = nullptr;
        chain = nullptr;
        string = nullptr;
        wideString = nullptr;
        value = nullptr;
        int id = -1;
        int exact = reinterpret_cast<System*>(g_KeyValues_141F105C0)->GetSymbol(&id, name, true);
        symbol = id;
        nameLow = exact;
        nameHigh = exact >> 8;
    }
};
}
using namespace VideoConfigTree;

static_assert(sizeof(Key) == 0x50, "KeyValues size");

static FORCEINLINE Key* NewKey(const char* name)
{
    return new Key(name);
}


extern "C" Key* FindKey_1404744E0(Key*, const char*, bool);

extern "C" {
void KeyValues_deleteThis(Key*);
void DestroyKeyValues_140473210(Key*);
float KeyValues_GetFloat_140474A20(Key*, const char*, float);
int ParseInteger_1411ADD80(void*);
int ParseWideInteger_1411ADD54(void*);
extern int g_ConfigMode_14171A9B4;
extern int g_ConfigState_1635A651C;
extern int g_DefaultWidth_14C1DB068;
extern int g_DefaultHeight_14C1DB06C;
struct MaterialSystem;
struct MaterialMethods
{
    void* slots[142];
    bool (*LoadConfig)(MaterialSystem*, Key*);
};
struct MaterialSystem { MaterialMethods* methods; };
extern MaterialSystem* g_MaterialSystem_14D40B378;
}

static FORCEINLINE int ReadInt(Key* value)
{
    switch (static_cast<signed char>(value->type))
    {
        case 1:
            return ParseInteger_1411ADD80(value->string);
        case 3:
            return static_cast<int>(*reinterpret_cast<float*>(&value->value));
        case 5:
            return ParseWideInteger_1411ADD54(value->wideString);
        case 7:
            return 0;
        default:
            return *reinterpret_cast<int*>(&value->value);
    }
}

// @decomp va=0x1403ba850 symbol=LoadVideoDefaults_1403BA850 status=cleaned name=LoadVideoDefaults subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void LoadVideoDefaults_1403BA850()
{
    Key* config = NewKey("config");
    if (!config) return;
    if (g_ConfigMode_14171A9B4 < 2 && !g_MaterialSystem_14D40B378->methods->LoadConfig(g_MaterialSystem_14D40B378, config))
    {
        KeyValues_deleteThis(config);
        return;
    }
    g_ConfigState_1635A651C = 0;
    Key* width = FindKey_1404744E0(config, "setting.defaultres", false);
    g_DefaultWidth_14C1DB068 = width ? ReadInt(width) : 1280;
    Key* height = FindKey_1404744E0(config, "setting.defaultresheight", false);
    g_DefaultHeight_14C1DB06C = height ? ReadInt(height) : 720;
    KeyValues_GetFloat_140474A20(config, "setting.aspectratio", 16.0f / 9.0f);
    DestroyKeyValues_140473210(config);
    reinterpret_cast<System*>(g_KeyValues_141F105C0)->Free(config);
}


