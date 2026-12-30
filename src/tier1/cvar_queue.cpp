#include "tier0/platform.h"

namespace
{
struct ConVarSet
{
    virtual void Reserved() = 0;
    virtual void SetInt(int value) = 0;
    virtual void SetFloat(float value) = 0;
    virtual void SetString(const char* value) = 0;
};

struct ConVar
{
    struct Methods
    {
        void* slots[5];
        int (*GetFlags)(ConVar*);
    }* methods;
    byte pad[0x40 - 8];

    FORCEINLINE ConVarSet* Setter() { return reinterpret_cast<ConVarSet*>(this + 1); }
};

struct QueuedSet
{
    ConVar* var;
    int type;
    int intValue;
    float floatValue;
    const char* text;
    byte storage[16];
    size_t length;
};

struct CvarSystem
{
    byte pad[0x130];
    QueuedSet* queue;
    byte reserved[16];
    int count;
    int pad2;
    bool allowMaterialThreadSets;
};

extern "C" void ClearNestedStorage_14059A7B0(void*);
}

// @decomp va=0x140598a10 symbol=CCvar_ProcessQueuedConVarSets status=cleaned name=CCvar::ProcessQueuedConVarSets subsys=physics
extern "C" DECOMP_NOINLINE int CCvar_ProcessQueuedConVarSets(CvarSystem* self)
{
    const s64 count = self->count;
    int flags = 0;
    self->allowMaterialThreadSets = true;
    for (s64 i = 0; i < count; ++i)
    {
        QueuedSet& item = self->queue[i];
        switch (item.type)
        {
        case 0:
        {
            const char* value = "";
            if (item.length)
                value = item.text;
            item.var->Setter()->SetString(value);
            break;
        }
        case 1:
            item.var->Setter()->SetInt(item.intValue);
            break;
        case 2:
            item.var->Setter()->SetFloat(item.floatValue);
            break;
        }
        flags |= item.var->methods->GetFlags(item.var) & 0xb00000;
    }
    ClearNestedStorage_14059A7B0(&self->queue);
    self->allowMaterialThreadSets = false;
    return flags;
}
