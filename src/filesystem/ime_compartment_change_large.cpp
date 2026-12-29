// Source Engine filesystem/input layer: handles IME compartment change notifications.
#include <string.h>
#include "tier0/platform.h"

namespace
{
struct Variant
{
    unsigned short type;
    unsigned short reserved[3];
    int value;
    char rest[12];
};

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

struct Compartment : Unknown
{
    virtual void SetValue() = 0;
    virtual int GetValue(Variant*) = 0;
};

struct Manager : Unknown
{
    virtual int GetCompartment(const Guid&, Compartment**) = 0;
};

struct Sink
{
    char prefix[0x30];
    Manager* manager;
    char pad[0x1778];
    int mode;
    char pad2[0x10];
    bool open;
};
}

extern "C" {
__declspec(dllimport) void VariantInit_141296A08(Variant*);
__declspec(dllimport) int VariantClear_141296A00(Variant*);
extern const Guid Conversion_1412ECD10;
extern const Guid Open_1412ECD00;
void RequestImeEdit_14039CAC0(void*);
}

// @decomp va=0x14039d2e0 symbol=OnImeCompartmentChange_14039D2E0 status=cleaned name=ImeTextStore::OnChange subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int OnImeCompartmentChange_14039D2E0(Sink* sink, const Guid& id)
{
    bool empty = false;
    Compartment* compartment;
    int status = sink->manager->GetCompartment(id, &compartment);
    if (status < 0)
        return status;

    if (id == Conversion_1412ECD10)
    {
        Variant value;
        VariantInit_141296A08(&value);
        int result = compartment->GetValue(&value);
        if (result < 0)
        {
            compartment->Release();
            return result;
        }
        if (!value.type)
        {
            sink->mode = 0;
            empty = true;
        }
        else if (value.type == 3)
            sink->mode = value.value;
        VariantClear_141296A00(&value);
    }
    else if (id == Open_1412ECD00)
    {
        Variant value;
        VariantInit_141296A08(&value);
        int result = compartment->GetValue(&value);
        if (result < 0)
        {
            compartment->Release();
            return result;
        }
        if (!value.type)
        {
            sink->mode = 0;
            empty = true;
        }
        else if (value.type == 3)
            sink->open = value.value != 0;
        VariantClear_141296A00(&value);
    }
    if (!empty)
        RequestImeEdit_14039CAC0(reinterpret_cast<char*>(sink) - 0x30);
    compartment->Release();
    return 0;
}
