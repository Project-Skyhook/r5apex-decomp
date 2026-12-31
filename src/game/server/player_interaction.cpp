// @decomp-ltcg
#include "tier0/pointer_bits.h"
#include "vscript/script_instance.h"
// @decomp-flags /fp:precise
#include "vscript/script_variant.h"

namespace
{
using ScriptCallback::Variant;
using ScriptCallback::ScriptCall_141055BF0;
using ScriptCallback::g_ServerVM_14D4EA680;
extern "C" void* GetScriptInstance_140B5EB70(void*);

static FORCEINLINE bool AsBoolean(const Variant& result)
{
    bool ok;
    switch (result.kind)
    {
    case 0: ok = false; break;
    case 1: ok = result.number != 0.0f; break;
    case 5: ok = result.integer != 0; break;
    case 6: ok = result.value; break;
    default: ok = false; break;
    }
    return ok;
}

extern "C" void* g_Notify_141725BF8;
}

// @decomp va=0x140b5f310 linkage=internal caller=ApplyRange_140BE7E40 symbol=NotifyEntity_140B5F310 status=cleaned subsys=server_and_world
static DECOMP_NOINLINE void NotifyEntity_140B5F310(void* self, void* other, void* data, int, int flags)
{
    void* callback = g_Notify_141725BF8;
    if (callback)
    {
        Variant result;
        result.flags = 0;
        result.kind = 35;
        result.object = nullptr;
        Variant args[3];
        void* second = other ? GetScriptInstance_140B5EB70(other) : nullptr;
        void* first = GetScriptInstance_140B5EB70(self);
        args[0].flags = 0;
        args[1].flags = 0;
        args[2].flags = 0;
        args[0].kind = 35;
        args[1].kind = 35;
        args[2].kind = 5;
        args[0].object = second;
        args[1].object = first;
        args[2].object = nullptr;
        args[2].integer = flags;
        ScriptCall_141055BF0(g_ServerVM_14D4EA680, callback, args, 3, &result, nullptr);
        if (!AsBoolean(result))
            return;
    }
    using Notify = void (*)(void*, void*, void*, int, int, float);
    auto methods = *reinterpret_cast<void***>(self);
    reinterpret_cast<Notify>(methods[128])(self, other, data, 3, flags, 0.0f);
}

namespace PlayerInteraction
{
using namespace ScriptBinding;

struct InteractEntity
{
    void** vtbl;
    u8 pad08[0x624 - 8];
    u32 flags624;
};

struct Player
{
    u8 pad00[0x5A90];
    void** networkState;
    u8 pad5A98[0x5DB0 - 0x5A98];
    u8 flag5DB0;
};

extern "C"
{
    extern const SQTypeTag g_typeTag_1423A29D0;
    bool CheckPlayer_140FD8300(Player* self, s32 mode);
}

// @decomp va=0x140be7e40 symbol=ApplyRange_140BE7E40 linkage=internal status=cleaned subsys=server_and_world
static DECOMP_NOINLINE void ApplyRange_140BE7E40(Player* self, InteractEntity* otherInput, int, int flags)
{
    auto* other = PointerOps::ThroughCarry(otherInput);
    if ((reinterpret_cast<bool (*)(InteractEntity*)>(other->vtbl[0x320 / 8])(other) ||
         reinterpret_cast<bool (*)(InteractEntity*)>(other->vtbl[0x310 / 8])(other)) &&
        (flags & 1) && CheckPlayer_140FD8300(self, 0))
        return;

    if (u8(other->flags624 >> 18) & 1)
    {
        if (self->flag5DB0 != 1)
        {
            reinterpret_cast<void (*)(void*, u8*)>(self->networkState[0])(&self->networkState, &self->flag5DB0);
            self->flag5DB0 = 1;
        }
    }

    auto* playerArg = PointerOps::ThroughSimd(self);
    auto* player = PointerOps::ThroughCarry(self);
    auto* receiver = PointerOps::ThroughCarry(other);
    NotifyEntity_140B5F310(receiver, playerArg, player, 0, flags);
}
}
using namespace PlayerInteraction;

// @decomp va=0x140e78880 symbol=Method_140E78880 status=cleaned name=ScriptForceUseEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE int Method_140E78880(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    const Value& idxArg = vm->args[2];
    int idx = idxArg.type == 0x05000002 ? idxArg.integer : static_cast<int>(idxArg.number);
    Value arg = vm->args[1];
    void* entity = CastType(arg.tagLane, &arg, PointerOps::ThroughSimd(&g_typeTag_1423A29D0));
    if (entity)
        ApplyRange_140BE7E40(static_cast<Player*>(receiver), static_cast<InteractEntity*>(entity), 0, idx);
    return Finish(vm, 0);
}

// @decomp va=0x140dd4ba0 size=14 symbol=ApplyPlayerValue_140DD4BA0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ApplyPlayerValue_140DD4BA0(Player* player, InteractEntity* entity, int value)
{
    if (entity)
        ApplyRange_140BE7E40(player, entity, value, value);
}
