// Source Engine filesystem/input layer: queries COM interfaces on ImeTextStore.
#include <string.h>
#include "tier0/platform.h"

namespace
{
struct Guid
{
    unsigned long long low;
    unsigned long long high;

    bool operator==(const Guid& other) const
    {
        return memcmp(this, &other, sizeof(Guid)) == 0;
    }
};

struct Unknown
{
    virtual void QueryInterface() = 0;
    virtual unsigned AddRef() = 0;
    virtual unsigned Release() = 0;
};

}

extern "C" {
extern const Guid IID_Unknown_1412ECC90;
extern const Guid IID_Composition_141357150;
extern const Guid IID_Element_141357100;
extern const Guid IID_ProfileActivation_141357160;
extern const Guid IID_Text_141357130;
extern const Guid IID_Compartment_141357140;
extern const Guid IID_ContextOwner_141356F68;
extern const Guid IID_CleanupContext_141357120;
}

// @decomp va=0x14039cc90 symbol=QueryImeInterface_14039CC90 status=cleaned name=ImeTextStore::QueryInterface subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int QueryImeInterface_14039CC90(Unknown* sink, const Guid& id, void** out)
{
    if (!out)
        return 0x80070057;

    *out = nullptr;
    if (id == IID_Unknown_1412ECC90)
        *out = reinterpret_cast<char*>(sink) - 8;
    if (id == IID_Composition_141357150)
        *out = reinterpret_cast<char*>(sink) - 8 ? reinterpret_cast<char*>(sink) - 8 + 24 : nullptr;
    if (id == IID_Element_141357100)
        *out = reinterpret_cast<char*>(sink) - 8 ? reinterpret_cast<char*>(sink) - 8 + 8 : nullptr;
    if (id == IID_ProfileActivation_141357160)
        *out = reinterpret_cast<char*>(sink) - 8 ? reinterpret_cast<char*>(sink) - 8 + 32 : nullptr;
    if (id == IID_Text_141357130)
        *out = reinterpret_cast<char*>(sink) - 8 ? reinterpret_cast<char*>(sink) - 8 + 40 : nullptr;
    if (id == IID_Compartment_141357140)
        *out = reinterpret_cast<char*>(sink) - 8 ? reinterpret_cast<char*>(sink) - 8 + 48 : nullptr;
    if (id == IID_ContextOwner_141356F68)
        *out = reinterpret_cast<char*>(sink) - 8 ? reinterpret_cast<char*>(sink) - 8 + 16 : nullptr;
    if (id == IID_CleanupContext_141357120)
        *out = reinterpret_cast<char*>(sink) - 8 ? reinterpret_cast<char*>(sink) - 8 + 56 : nullptr;

    if (*out)
    {
        sink->AddRef();
        return 0;
    }
    return 0x80004002;
}
