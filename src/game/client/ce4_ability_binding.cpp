#include "tier0/platform.h"
#include <string.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: SetAbilityBinding.
// ---------------------------------------------------------------------------

namespace
{
struct AbilityBindings;

struct AbilityBindingMethods
{
    void* reserved[0x1a0 / 8];
    void (*SetBinding)(AbilityBindings*, int, int, const char*, const char*, int);
    void* reservedAfterSet[2];
    int (*Count)(AbilityBindings*);
    int (*MaxLength)(AbilityBindings*);
};

struct AbilityBindings
{
    AbilityBindingMethods* methods;
};

extern "C" AbilityBindings g_AbilityBindings_1422D0710;
extern "C" void BindingWarning_1408DDB70(const char*, ...);
}

// @decomp va=0x140774780 symbol=SetAbilityBinding_140774780 status=cleaned name=SetAbilityBinding subsys=client_entities
extern "C" DECOMP_NOINLINE void SetAbilityBinding_140774780(
    int player, int index, const char* binding, const char* alternate, int flags)
{
    auto* bindings = &g_AbilityBindings_1422D0710;
    if (index < 0 || index >= bindings->methods->Count(bindings))
    {
        BindingWarning_1408DDB70("Invalid ability binding index %d", index);
        return;
    }

    const int maxLength = bindings->methods->MaxLength(bindings);
    if (static_cast<ptrdiff_t>(strlen(binding)) > maxLength)
    {
        BindingWarning_1408DDB70("Ability binding exceeds max binding length of %d: \"%s\"", maxLength, binding);
        return;
    }
    if (static_cast<ptrdiff_t>(strlen(alternate)) > maxLength)
    {
        BindingWarning_1408DDB70("Ability binding exceeds max binding length of %d: \"%s\"", maxLength, alternate);
        return;
    }
    bindings->methods->SetBinding(bindings, player, index, binding, alternate, flags);
}
