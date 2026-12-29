#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct Var
{
    byte pad[8];
    int category, type;
    byte gap[16];
    Value callback;
    int slot;
    int flags;
};
struct Category
{
    byte pad[0x108];
    int vars[64];
    int count;
};
struct Ref { Value value; int count; };
extern "C"
{
    struct Image
    {
        byte pad[0x131a440];
        const char* names[8];
        byte gap[0x285a01a0 - 0x131a480];
        Var vars[];
    };
    extern Image __ImageBase;
    extern int Phase_1656057D8;
    extern Category Categories_1685AE020[];
    void Warn_1408DDB70(const char*, ...);
    void TypeName_14109AED0(VM*, Value*, Value*);
    void Error_1410833A0(VM*, const char*, ...);
    int Find_1408894E0(const char*, u64, int, int, void*);
    Ref* Retain_140B34650(void*, Value*, void**, void**, bool);
}
static FORCEINLINE bool ReadName(VM* vm, Value* slot)
{
    if (slot->type == 0x08000010)
        return true;
    Value type;
    type.tag = 0x01000001;
    type.object = nullptr;
    TypeName_14109AED0(vm, slot, &type);
    Error_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", type.stringObject + 0x40);
    if ((type.type & 0x08000000) && --type.object->refs == 0)
        type.object->Release();
    return false;
}

}

#define REGISTER_CHANGE(Expected, Index) \
{ \
    if (Phase_1656057D8 < 1) \
        goto notStarted; \
    if (Phase_1656057D8 > 1 && Phase_1656057D8 != 3) \
    { \
        Warn_1408DDB70("Can't register script network variables - Already called EndRegisteringFunctions()."); \
        return -1; \
    } \
    { \
        u64 hash; \
        u64 zero; \
        _addcarry_u64(0, 0, 0, &zero); \
        const char* name = reinterpret_cast<const char*>(zero); \
        Value* arg = vm->args + 1; \
        if (ReadName(vm, arg)) \
            name = arg->stringObject + 0x40; \
        arg = vm->args + 1; \
        if (ReadName(vm, arg)) \
            hash = *reinterpret_cast<const u64*>(arg->stringObject + 0x38); \
        Index i = Find_1408894E0(name, hash, -1, -1, reinterpret_cast<void*>(zero)); \
        if (i < 0) \
            return -1; \
        int type = __ImageBase.vars[i].type; \
        if (Expected == 1 ? (unsigned(type) - 1u) > 2 : type != Expected) \
        { \
            const char* error = "This is the wrong function for registering callbacks on variables of this type. (expected %d, found %d)"; \
            if (type == 5) \
                error = "Change callbacks may not be registered on variables of type SNVT_FLOAT_RANGE_OVER_TIME"; \
            Warn_1408DDB70(error, Expected, type); \
            return -1; \
        } \
        Value* callback = &__ImageBase.vars[i].callback; \
        if (callback->type) \
        { \
            Warn_1408DDB70("Only one callback may be registered per network variable."); \
            return -1; \
        } \
        auto& category = Categories_1685AE020[__ImageBase.vars[i].category]; \
        int count = category.count; \
        if (count >= 64) \
        { \
            auto names = __ImageBase.names; \
            Warn_1408DDB70("Too many networked variables with change callbacks in category \"%s\"! (Increase MAX_VARS_WITH_CALLBACKS_PER_CATEGORY)", names[__ImageBase.vars[i].category]); \
            return -1; \
        } \
        __ImageBase.vars[i].slot = count; \
        category.vars[count] = int(i); \
        ++category.count; \
        *callback = vm->args[2]; \
        if (callback->type & 0x08000000) \
        { \
            void* node; \
            void* previous; \
            ++Retain_140B34650(vm->shared->pad + 0x4050, callback, &node, &previous, true)->count; \
        } \
        return 0; \
    } \
notStarted: \
    { \
        Warn_1408DDB70("Can't register script network variables - Haven't called BeginRegisteringFunctions()."); \
        return -1; \
    } \
}


// @decomp va=0x1408ebc50 symbol=RegisterBoolChange_1408EBC50 status=cleaned name=RegisterNetworkedVariableChangeCallback_bool subsys=client_entities
extern "C" DECOMP_NOINLINE int RegisterBoolChange_1408EBC50(VM* vm)
REGISTER_CHANGE(0, int)

// @decomp va=0x1408ebf00 symbol=RegisterIntChange_1408EBF00 status=cleaned name=RegisterNetworkedVariableChangeCallback_int subsys=client_entities
extern "C" DECOMP_NOINLINE int RegisterIntChange_1408EBF00(VM* vm)
REGISTER_CHANGE(1, s64)

// @decomp va=0x1408ec1c0 symbol=RegisterFloatChange_1408EC1C0 status=cleaned name=RegisterNetworkedVariableChangeCallback_float subsys=client_entities
extern "C" DECOMP_NOINLINE int RegisterFloatChange_1408EC1C0(VM* vm)
REGISTER_CHANGE(4, int)

// @decomp va=0x1408ec480 symbol=RegisterTimeChange_1408EC480 status=cleaned name=RegisterNetworkedVariableChangeCallback_time subsys=client_entities
extern "C" DECOMP_NOINLINE int RegisterTimeChange_1408EC480(VM* vm)
REGISTER_CHANGE(6, int)

// @decomp va=0x1408ec740 symbol=RegisterEntChange_1408EC740 status=cleaned name=RegisterNetworkedVariableChangeCallback_ent subsys=client_entities
extern "C" DECOMP_NOINLINE int RegisterEntChange_1408EC740(VM* vm)
REGISTER_CHANGE(7, int)

#undef REGISTER_CHANGE
