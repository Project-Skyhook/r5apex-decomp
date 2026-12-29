#include "vscript/script_numeric.h"

namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
using namespace ScriptNumeric;
struct Context { byte pad[0x34]; int singlePlayer; };
struct ConVar { byte pad[0x6c]; int value; };
struct Globals { byte pad[0x3c]; int mode; };
extern "C"
{
    extern ConVar* Disallowed_142320238;
    extern Globals* Globals_14171F448;
    extern Object* Engine_14D415040;
    extern const Value Null_142348B20;
    Context* Current_140C44B60();
    void Warn_1408DDB70(const char*, ...);
    bool Read_141061510(VM*, int, u32, Value**);
    void Bool_141061CD0(VM*, bool);
    void Integer_141061C70(VM*, int);
    void Float_141061DA0(VM*, float);
    void Text_141061A50(VM*, const char*, int);
}
}

// @decomp va=0x1408cdf20 symbol=GetPersistentVar_1408CDF20 status=cleaned name=GetPersistentVar subsys=client_entities
extern "C" DECOMP_NOINLINE int GetPersistentVar_1408CDF20(VM* vm, void* key, void*, int client)
{
    if (Disallowed_142320238->value && Globals_14171F448->mode == 3 && Current_140C44B60()->singlePlayer > 0)
    {
        Warn_1408DDB70("ScriptDisallowedToUsePersistenceOnSP is set ( call not allowed ).\n");
        return 0;
    }
    if (!Call<0xac8, bool>(Engine_14D415040, client))
    {
        Warn_1408DDB70("Persistent data not available.\n");
        return -1;
    }
    Value* slot = nullptr;
    const char* name = nullptr;
    if (Read_141061510(vm, 2, 0x8000010, &slot))
        name = slot->stringObject + 0x40;
    // Both UI and player GetPersistentVar bindings declare ".s" for variableName.
    // The VM must supply a string in slot 2. The reader reports a type error otherwise.
    if (!*name)
    {
        Warn_1408DDB70("Invalid persistent var name \"\".\n");
        return -1;
    }
    if (!Call<0xad0, bool>(Engine_14D415040, client, name, &key))
    {
        Warn_1408DDB70("Invalid persistent var name \"%s\".\n", name);
        return -1;
    }
    switch (Call<0xad8, int>(Engine_14D415040, client, key))
    {
    case 0:
        Bool_141061CD0(vm, Call<0xae0, bool>(Engine_14D415040, client, key));
        return 1;
    case 1:
        Integer_141061C70(vm, Call<0xae8, int>(Engine_14D415040, client, key));
        return 1;
    case 2:
        Float_141061DA0(vm, Call<0xaf0, float>(Engine_14D415040, client, key));
        return 1;
    case 3:
        Text_141061A50(vm, Call<0xaf8, const char*>(Engine_14D415040, client, key), -1);
        return 1;
    case 4:
    {
        const char* text = Call<0xb00, const char*>(Engine_14D415040, client, key);
        if (*text)
            Text_141061A50(vm, text, -1);
        else
        {
            u32 index = vm->top++;
            u64 ptr;
            _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &ptr);
            Value* output = reinterpret_cast<Value*>(ptr);
            if (Null_142348B20.type & 0x08000000)
                ++Null_142348B20.object->refs;
            ReplaceSlot(*output, Null_142348B20);
        }
        return 1;
    }
    case 5:
        Warn_1408DDB70("Specified var is a struct.");
    }
    return -1;
}
