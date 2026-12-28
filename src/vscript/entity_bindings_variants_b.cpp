// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace ScriptVariants
{
struct String
{
    u8 reserved[0x40];
    char text[1];
};
struct Object
{
    u32 type, reserved;
    union { s32 integer; float number; String* string; };
};
struct Shared
{
    u8 reserved[0x4428];
    void* context;
    u64 bucket;
    s32 error;
};
struct VM
{
    u8 reserved[0x58];
    Object* stack;
    Shared* shared;
};
template<size_t Offset>
struct FlagOwner
{
    u8 reserved[Offset];
    u8 flag;
};
extern "C" FlagOwner<0xa40>* Rules_168160A78;
extern "C" FlagOwner<0x3dc>* State_14D4DCFE8;
extern "C" FlagOwner<0x18>* State_141720698;
extern "C" const char InvalidVideoContext_14140D610[];
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" void UpdateVideoContext_140750600(s32);
extern "C" bool GetEntity_1410586E0(VM*, FlagOwner<0x24b0>**);
extern "C" bool CSquirrelVM_PopPendingError(void*, VM*);
extern "C" void SQ_PushBool_141061CD0(VM*, int);

static FORCEINLINE s32 Finish(VM* vm, s32 result)
{
    Shared* shared = vm->shared;
    if (shared->error == 0)
        return result;
    CSquirrelVM_PopPendingError(shared->context, vm);
    return -1;
}
}
using namespace ScriptVariants;

// @decomp va=0x1407ad880 symbol=SQ_ClientStateFlag3DC_1407AD880 status=cleaned name=sub_1407ad880 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_ClientStateFlag3DC_1407AD880(VM* vm)
{
    SQ_PushBool_141061CD0(vm, State_14D4DCFE8->flag);
    return Finish(vm, 1);
}

// @decomp va=0x1407b2690 symbol=SQ_UpdateVideoContext_1407B2690 status=cleaned name=sub_1407b2690 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_UpdateVideoContext_1407B2690(VM* vm)
{
    const Object& arg = vm->stack[1];
    u32 index = static_cast<u32>(arg.type == 0x5000002u ? arg.integer : static_cast<s32>(arg.number));
    if (index <= 2)
        UpdateVideoContext_140750600(static_cast<s32>(index));
    else
        ScriptError_1408DDB70(InvalidVideoContext_14140D610, 3);
    return Finish(vm, 0);
}

// @decomp va=0x140845130 symbol=SQ_ClientStateFlag18_140845130 status=cleaned name=sub_140845130 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_ClientStateFlag18_140845130(VM* vm)
{
    SQ_PushBool_141061CD0(vm, State_141720698->flag);
    return Finish(vm, 1);
}

// @decomp va=0x1408f9140 symbol=SQ_ClientRulesFlagA40_1408F9140 status=cleaned name=sub_1408f9140 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_ClientRulesFlagA40_1408F9140(VM* vm)
{
    SQ_PushBool_141061CD0(vm, Rules_168160A78->flag != 0);
    return Finish(vm, 1);
}

// @decomp va=0x140bca3b0 symbol=SQ_EntityFlag24B0_140BCA3B0 status=cleaned name=sub_140bca3b0 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_EntityFlag24B0_140BCA3B0(VM* vm)
{
    FlagOwner<0x24b0>* entity;
    if (!GetEntity_1410586E0(vm, &entity))
        return -1;
    SQ_PushBool_141061CD0(vm, entity->flag);
    return Finish(vm, 1);
}
