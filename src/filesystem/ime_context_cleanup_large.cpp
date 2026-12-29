// Source Engine filesystem: ImeTextStore::OnCleanupContext implementation.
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

struct Range;
struct Ranges;
struct Property;

struct Unknown
{
    virtual void QueryInterface() = 0;
    virtual unsigned AddRef() = 0;
    virtual unsigned Release() = 0;
};

struct Range : Unknown {};

struct Ranges : Unknown
{
    virtual void Clone() = 0;
    virtual int Next(unsigned, Range**, unsigned*) = 0;
};

struct Property : Unknown
{
    virtual void GetType() = 0;
    virtual int EnumRanges(unsigned, Ranges**, Range*) = 0;
    virtual int GetValue(unsigned, Range*, Variant*) = 0;
    virtual void GetContext() = 0;
    virtual void FindRange() = 0;
    virtual void SetValueStore() = 0;
    virtual void SetValue() = 0;
    virtual void Clear(unsigned, Range*) = 0;
};

struct Context
{
    void** methods;
};
}

extern "C" __declspec(dllimport) void VariantInit_141296A08(Variant*);
extern "C" const char PropertyGuid_1412ECCF0[];

// @decomp va=0x14039d440 symbol=OnCleanupContext_14039D440 status=cleaned name=ImeTextStore::OnCleanupContext subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int OnCleanupContext_14039D440(void*, unsigned cookie, Context* context)
{
    Property* property;
    Ranges* ranges;
    Range* range;
    using GetProperty = int (*)(Context*, const void*, Property**);
    if (reinterpret_cast<GetProperty>(context->methods[12])(context, PropertyGuid_1412ECCF0, &property) >= 0 &&
        property->EnumRanges(cookie, &ranges, nullptr) >= 0)
    {
        while (ranges->Next(1, &range, nullptr) == 0)
        {
            Variant value;
            VariantInit_141296A08(&value);
            property->GetValue(cookie, range, &value);
            if (value.type == 3 && value.value)
                property->Clear(cookie, range);
        }
        property->Release();
        ranges->Release();
        range->Release();
    }
    return 0;
}
