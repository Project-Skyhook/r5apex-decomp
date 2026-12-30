// @decomp-flags /fp:precise
#include <intrin.h>
#include "vscript/script_instance.h"
#include "vscript/native_calls.h"

namespace
{
template<typename T>
static FORCEINLINE T* StateReadBase(T* object)
{
    const auto address = _mm_cvtsi64_si128(reinterpret_cast<s64>(object));
    return reinterpret_cast<T*>(_mm_cvtsi128_si64(address));
}

struct StateValue
{
    int value;
    FORCEINLINE void Set(int v)
    {
        if (value != v)
        {
            // Notify the owning component before changing the networked value.
            u8* outer = reinterpret_cast<u8*>(reinterpret_cast<uintptr_t>(this) - 0x24);
            using Notify = void (*)(u8*, StateValue*);
            (*reinterpret_cast<Notify**>(outer))[0](outer, this);
            value = v;
        }
    }
};
struct PlayerState
{
    byte unused[0x5ab4];
    StateValue field;
    byte pad[0x5f08 - 0x5ab8];
    u8* data;
};
extern "C" u32 g_ValueOffset_1423868A8;
}

// @decomp va=0x140e71810 size=146 status=cleaned symbol=SQ_UpdatePlayerState_140E71810 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_UpdatePlayerState_140E71810(ScriptNumeric::VM* vm)
{
    using namespace ScriptBinding;
    void* receiver;
    if (SQ_GetReceiver_1410586E0(vm, &receiver))
    {
        auto* player = static_cast<PlayerState*>(receiver);

        auto* data = StateReadBase(player)->data;
        const auto offset = u32(_mm_cvtsi128_si32(_mm_cvtsi32_si128(g_ValueOffset_1423868A8)));
        float raw = *reinterpret_cast<float*>(data + offset);
        float amount = 0.0f > raw ? 0.0f : raw;
        StateValue* field = &player->field;
        field->Set(int(amount));
        SharedState* state = vm->shared;
        if (!state->hasError)
            return 0;
        ScriptNative::PopPendingError(state->errorHandler, vm);
    }
    return -1;
}
