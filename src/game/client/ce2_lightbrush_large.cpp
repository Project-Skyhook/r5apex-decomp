#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: C_FuncBrushLightweight::vfunc_7 (BrushChanged).
// ---------------------------------------------------------------------------

namespace LightweightBrush
{
struct Entity
{
    struct Functions
    {
        void *pad[4];
        void *(*GetHandle)(Entity*);
        void *pad2[111];
        void (*SetNextThink)(Entity*, float);
        void *pad3[106];
        void (*Refresh)(Entity*);
    } *vt;
    byte pad[0x750 - 8];
    int flags;
    byte pad2[0xa00 - 0x754];
    volatile int brushIndex;
};

struct BrushManager
{
    struct Functions
    {
        void *pad;
        void (*Register)(BrushManager*, int, void*);
        void *pad2[46];
        void (*SetHandle)(BrushManager*, int, void*);
    } *vt;
};

static FORCEINLINE Entity *Owner(byte *networkable)
{
    return reinterpret_cast<Entity*>(networkable - 0x18);
}

extern "C"
{
    void BaseChanged_14061DF10(byte*, int);
    const char *GetModelName_1407DBD40(Entity*);
    int Scan_1401DBD60(const char*, const char*, ...);
    extern BrushManager *g_Registry_14D412788;
    extern BrushManager *g_Models_14D415040;
    void Register_1406DABE0(int, void*);
    void Register_1406DB200(int, void*);
    void Register_1405E2510(int, Entity*);
    void Register_1406CA000(int, Entity*);
    void Register_140643E10(int, Entity*);
    void Invalidate_1407D7A20(Entity*);
    extern float *g_Globals_14171F448;
}

// @decomp va=0x14063bba0 symbol=BrushChanged_14063BBA0 status=cleaned name=C_FuncBrushLightweight::vfunc_7 subsys=client_entities
extern "C" void BrushChanged_14063BBA0(byte *networkable, int type)
{
    BaseChanged_14061DF10(networkable, type);
    if (type == 1)
    {

        int index = 0;
        const char *name = GetModelName_1407DBD40(Owner(networkable));
        Scan_1401DBD60(name, "*%d", &index);
        void *handle = Owner(networkable)->vt->GetHandle(Owner(networkable));
        g_Registry_14D412788->vt->Register(g_Registry_14D412788, index, handle);
        g_Models_14D415040->vt->SetHandle(g_Models_14D415040, index, handle);
        Register_1406DABE0(index, handle);
        Register_1406DB200(index, handle);
        Register_1405E2510(index, Owner(networkable));
        Register_1406CA000(index, Owner(networkable));
        Register_140643E10(index, Owner(networkable));
        Owner(networkable)->brushIndex = index;
        Owner(networkable)->flags |= 1;
        Invalidate_1407D7A20(Owner(networkable));
        Owner(networkable)->vt->SetNextThink(Owner(networkable), g_Globals_14171F448[4]);
        Owner(networkable)->vt->Refresh(Owner(networkable));
    }
}
}
