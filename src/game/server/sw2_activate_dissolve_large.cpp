// Server CEntityDissolve helper: activate dissolve.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Vector { float x, y, z; };
struct Entity;
struct Methods
{
    void* prefix[0xf8 / 8];
    void (*SetParent)(Entity*, Entity*, int);
    void* gap[(0x2e8 - 0x100) / 8];
    bool (*IsPlayer)(Entity*);
    void* tail[(0x6f8 - 0x2f0) / 8];
    void (*Changed)(Entity*, void*);
};
struct Entity
{
    Methods* methods;
    unsigned handle;
    byte pad[0x38 - 0xc];
    void (*think)(Entity*);
    byte pad0[0x18];
    short index;
    byte reserved[0x68 - 0x5a];
    const char* model;
    void* extra;
    const char* className;
    byte gap[0xdc - 0x80];
    byte renderFx, mode;
    short modelIndex;
    byte color[4];
    byte pad1[0x230 - 0xe4];
    unsigned eflags, flags;
    const char* name;
    byte gap2[0x48c - 0x240];
    int health;
    byte pad2[9];
    byte dead;
    byte pad3[0x554 - 0x49a];
    Vector local;
    byte pad4[0x578 - 0x560];
    unsigned key;
    Entity* prev;
    Entity* next;
    byte pad5[0x5c0 - 0x590];
    unsigned effect;
    byte pad6[0xb10 - 0x5c4];
    float start;
    byte pad7[0xb38 - 0xb14];
    bool kill;
    int type;
    Vector origin;
    int magnitude;
    byte pad8[0xd00 - 0xb50];
    float dissolveTime;
};
struct Changes { byte pad[64]; volatile short flags[1]; };
struct Globals { byte pad[0x10]; float time; byte gap[0x64]; Changes* changes; };
extern "C" Globals* g_server_14D4EC368;
static FORCEINLINE void Changed(Entity* self)
{
    if (self->index != -1)
        _InterlockedOr16(&g_server_14D4EC368->changes->flags[self->index], 0x200);
}

template<class T>
static FORCEINLINE void Assign(Entity* self, T& field, T value)
{
    if (field != value)
    {
        Changed(self);
        field = value;
    }
}
struct ModelPrecache
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual int PrecacheModel(const char*) = 0;
    virtual u8 IsModelPrecached(const char*) = 0;
};

struct PrecacheSetting
{
    u8 reserved[0x6c];
    int m_nValue;
};

extern ModelPrecache* precache_14D4EC388;
extern u8 allowLatePrecache_14D4E6F1B;
extern PrecacheSetting* strictPrecache_14231B898;
extern void RaiseError_1408DDB70(const char*, ...);
extern u32 (*GetCurrentThreadId_141296978)();
extern u32 mainThreadId_1641E443C;
extern void RegisterModel_140CFD4C0(int);
static FORCEINLINE void DefaultModel()
{
    const char* pszModel = "sprites/blueglow1.vmt";
    if (!precache_14D4EC388->IsModelPrecached(pszModel))
    {
        if (!allowLatePrecache_14D4E6F1B && strictPrecache_14231B898->m_nValue != 0)
        {
            RaiseError_1408DDB70(
                "Attempted to use \"%s\" which has not been precached. Call %s( $\"%s\" ) during level load",
                pszModel,
                "PrecacheModel",
                pszModel);
        }
        if (GetCurrentThreadId_141296978() != mainThreadId_1641E443C)
            return;
    }
    s32 idx = precache_14D4EC388->PrecacheModel(pszModel);
    if (idx != -1)
        RegisterModel_140CFD4C0(idx);
}

struct ModelInfo
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual int Lookup(const char*) = 0;
};
extern "C" ModelInfo* g_models_14D4EC360;
extern "C" void BaseActivate_140CFA810(Entity*);
extern "C" int PrecacheModel_140CFDCC0(const char*);
extern "C" void Warning_1408DDC70(const char*, ...);
extern "C" void SetModel_140B61940(Entity*, int);
extern "C" void DissolveThink_140D36620(Entity*);
extern "C" void SetNextThink_140B5CEC0(Entity*, float, const char*);
}

// @decomp va=0x140d36160 symbol=ActivateDissolve_140D36160 status=cleaned name=CEntityDissolve::Activate subsys=server_and_world
extern "C" DECOMP_NOINLINE void ActivateDissolve_140D36160(Entity* self)
{
    BaseActivate_140CFA810(self);
    if (!self->model)
        DefaultModel();
    else
        PrecacheModel_140CFDCC0(self->model);
    const char* model = self->model ? self->model : "";
    int index = g_models_14D4EC360->Lookup(model);
    if (index < 0)
        Warning_1408DDC70("%i/%s - %s:  UTIL_SetModel:  modelname '%s' is not precached\n",
                          self->index != -1 ? self->index : 0, self->name ? self->name : "",
                          self->className ? self->className : "", model);
    else
        SetModel_140B61940(self, index);
    Assign(self, self->mode, byte(1));
    Assign(self, self->color[0], byte(255));
    Assign(self, self->color[1], byte(255));
    Assign(self, self->color[2], byte(255));
    Assign(self, self->color[3], byte(255));
    Assign(self, self->renderFx, byte(0));
    self->think = DissolveThink_140D36620;
    if (g_server_14D4EC368->time > self->start)
        DissolveThink_140D36620(self);
    else
        SetNextThink_140B5CEC0(self, g_server_14D4EC368->time + 0.01f, nullptr);
}
