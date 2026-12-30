// @decomp-flags /GA
// @decomp-remove-flags /GT
#include "tier1/utlvector.h"
#include "mathlib/vector.h"

namespace ClientPropInitialization
{
struct Prop;
struct PropList : CUtlVector<Prop*>
{
    // Fixed growth rounds the last occupied index up to the next block.
    static FORCEINLINE s64 CalcNewAllocCount(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            const s64 base = nNewSize - 1;
            nAllocationCount = base - base % nGrowSize + nGrowSize;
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

    FORCEINLINE void EnsureCapacity(s64 nAllocationRequested)
    {
        s64 nNew = CalcNewAllocCount(m_Memory.m_nAllocationCount, m_Memory.m_nGrowSize, nAllocationRequested, sizeof(Prop*));
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
        }
        m_Memory.m_nAllocationCount = nNew;
        if (m_Memory.m_pMemory)
        {
            m_Memory.m_pMemory = static_cast<Prop**>(MemAlloc_Get()->ReallocImpl(m_Memory.m_pMemory, (u64)m_Memory.m_nAllocationCount * sizeof(Prop*)));
        }
        else
        {
            u64 nBytes = (u64)m_Memory.m_nAllocationCount * sizeof(Prop*);
            m_Memory.m_pMemory = static_cast<Prop**>(MemAlloc_Get()->AllocImpl(nBytes));
        }
    }

    FORCEINLINE void GrowVector(s32 num = 1)
    {
        s64 nAllocationRequested = (s64)(m_Size + num);
        s64 delta = nAllocationRequested - m_Memory.m_nAllocationCount;
        if (delta > 0 && m_Memory.m_nGrowSize >= 0)
            EnsureCapacity(m_Memory.m_nAllocationCount + delta);
        m_Size += num;
    }
};

struct Header { byte pad[0x16c]; float distance; };
struct ModelInfo
{
    struct Table
    {
        void *pad[2];
        int (*GetIndex)(ModelInfo*, const char*);
        void *pad2[2];
        void *(*GetModel)(ModelInfo*, int);
        void *pad3[25];
        Header *(*GetStudioModel)(ModelInfo*, void*);
    } *vt;
};
struct Renderable
{
    struct Table
    {
        void *pad[11];
        void *(*GetModel)(Renderable*);
    } *vt;
};
struct Networkable
{
    struct Table
    {
        void *pad[5];
        void (*PostDataUpdate)(Networkable*, int);
        void *pad2[3];
        void (*Update)(Networkable*, int, float, float);
    } *vt;
};
struct ModelState { byte pad[0x60]; int index; };
struct Collision { byte pad[0x2c]; byte solid; };
struct Prop
{
    struct Table
    {
        void *pad[92];
        void (*Spawn)(Prop*);
        bool (*Init)(Prop*, const char*, int);
        void *pad2[7];
        void (*UpdateVisibility)(Prop*);
    } *vt;
    void *handle;
    Renderable render;
    Networkable network;
    byte pad[0xe0 - 32];
    ModelState *state;
    byte pad2[0x3ec - 0xe8];
    unsigned effects;
    byte pad3[0x452 - 0x3f0];
    byte hidden, dormant;
    byte pad4[4];
    Collision collision;
    byte pad5[0x742 - 0x485];
    u16 renderIndex;
    byte pad6[0x804 - 0x744];
    float distance;
    byte pad7[0xe5c - 0x808];
    int model, previousModel;
    byte pad8[0xff0 - 0xe64];
    bool active;
};
struct RenderList
{
    byte pad[0xa2c44];
    struct Slot { float distance; byte pad[12]; } entries[65536];
};
extern "C"
{
    extern ModelInfo *g_ModelInfo_14D413E20;
    extern PropList g_Props_16434DC70;
    extern RenderList g_RenderList_16434FF20;
    void SetTransform_14061F1A0(Prop*, const Vector&, const Vector&);
    void SetOrigin_14061E9A0(Prop*, const Vector&);
    void SetAngles_14061ECA0(Prop*, const Vector&);
    void SetModel_1407DBE00(Prop*, int);
    void Dirty_1407F12F0(Collision*);
    void Warning_1408DDB70(const char*, ...);
}

static FORCEINLINE void SetSolid(Collision* c, int type)
{
    if (c->solid != type)
    {
        Dirty_1407F12F0(c);
        c->solid = byte(type);
    }
}

// @decomp va=0x140692fe0 symbol=InitClientProp_140692FE0 status=cleaned name=InitClientProp subsys=client_entities
extern "C" DECOMP_NOINLINE bool InitClientProp_140692FE0(Prop *self, const Vector &origin, const Vector &angles, const char *name)
{
    if (!self->vt->Init(self, nullptr, 0))
        return false;
    int model = g_ModelInfo_14D413E20->vt->GetIndex(g_ModelInfo_14D413E20, name);
    if (model < 0 || !*name)
    {
        Warning_1408DDB70("Failed to find model index for model \"%s\". Make sure it is precached.\n", name);
        return false;
    }

    int index = g_Props_16434DC70.m_Size;
    g_Props_16434DC70.GrowVector();
    Vector rotation;
    rotation.x = angles.x;
    float y = angles.y;
    float z = angles.z;
    g_Props_16434DC70[index] = self;
    rotation.z = z;
    rotation.y = y;
    SetTransform_14061F1A0(self, origin, rotation);
    SetOrigin_14061E9A0(self, origin);
    SetAngles_14061ECA0(self, rotation);
    SetModel_1407DBE00(self, model);
    ModelInfo *manager = g_ModelInfo_14D413E20;
    self->state->index = model;
    self->previousModel = self->model;

    SetSolid(&self->collision, manager->vt->GetModel(manager, model) ? 6 : 2);
    Header *header = g_ModelInfo_14D413E20->vt->GetStudioModel(g_ModelInfo_14D413E20, self->render.vt->GetModel(&self->render));
    float distance = header->distance;
    if (distance > 0.0f)
    {
        self->distance = distance;
        g_RenderList_16434FF20.entries[self->renderIndex].distance = distance;
    }
    else
    {
        self->distance = -1.0f;
        g_RenderList_16434FF20.entries[self->renderIndex].distance = -1.0f;
    }
    self->effects &= ~32u;
    self->vt->UpdateVisibility(self);
    self->hidden = false;
    self->dormant = false;
    self->active = true;
    self->vt->UpdateVisibility(self);
    self->vt->Spawn(self);
    self->network.vt->PostDataUpdate(&self->network, 1);
    self->network.vt->Update(&self->network, 1, 0, 0);
    return true;
}
}
