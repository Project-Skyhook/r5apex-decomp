#include "tier0/pointer_bits.h"
#include "vscript/script_instance.h"
using namespace ScriptNumeric;

namespace
{
struct Models
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual int Find(const char*) = 0;
};

struct ActivityState
{
    struct Methods
    {
        void (*Changed)(ActivityState*, int*);
    }* methods;
};

struct Weapon
{
    byte pad[0x1244];
    int activity;
    byte pad1248[0x10];
    ActivityState state;
    byte pad1260[0x50];
    int modelIndex;
    int sequenceIndex;
};
static_assert(offsetof(Weapon, sequenceIndex) == 0x12b4, "Activity sequence index");
}

extern "C" Models* g_Models_14D4EC360;
extern "C" int LookupSequence_140CC7E60(void*, const char*);

// @decomp va=0x141024770 symbol=ScriptSetWeaponActivityModel_141024770 status=cleaned name=ScriptSetWeaponActivityModel subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptSetWeaponActivityModel_141024770(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    auto self = static_cast<Weapon*>(receiver);
    const char* model = vm->args[1].stringObject + 0x40;
    const char* sequence = vm->args[2].stringObject + 0x40;
    if (self->activity == -1)
        SQ_ReportError_1408DDB70("Weapon is not in a custom activity");
    else
    {
        int modelIndex = g_Models_14D4EC360->Find(model);
        if (self->modelIndex != modelIndex)
        {
            self->state.methods->Changed(&self->state, &self->modelIndex);
            self->modelIndex = modelIndex;
        }
        int sequenceIndex = LookupSequence_140CC7E60(self, sequence);
        if (self->sequenceIndex != sequenceIndex)
        {
            self->state.methods->Changed(&self->state, &PointerOps::ThroughSimd(self)->sequenceIndex);
            self->sequenceIndex = sequenceIndex;
        }
    }
    return ScriptBinding::Finish(PointerOps::ThroughCarry(vm), 0);
}
