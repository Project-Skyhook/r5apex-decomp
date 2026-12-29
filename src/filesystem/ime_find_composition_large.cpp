// Source Engine filesystem/input layer: locates the active IME composition range.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Unknown
{
    virtual int QueryInterface(const void*, void**) = 0;
    virtual unsigned AddRef() = 0;
    virtual unsigned Release() = 0;
};

struct Range : Unknown
{
    virtual int GetText(unsigned, unsigned, wchar_t*, unsigned, unsigned*) = 0;
    virtual int SetText(unsigned, unsigned, const wchar_t*, int) = 0;
    virtual void GetFormattedText() = 0;
    virtual void GetEmbedded() = 0;
    virtual void InsertEmbedded() = 0;
    virtual int ShiftStart(unsigned, int, int*, const void*) = 0;
    virtual int ShiftEnd(unsigned, int, int*, const void*) = 0;
    virtual int ShiftStartToRange(unsigned, Range*, int) = 0;
    virtual int ShiftEndToRange(unsigned, Range*, int) = 0;
    virtual void ShiftStartRegion() = 0;
    virtual void ShiftEndRegion() = 0;
    virtual void IsEmpty() = 0;
    virtual int Collapse(unsigned, int) = 0;
    virtual void IsEqualStart() = 0;
    virtual void IsEqualEnd() = 0;
    virtual int CompareStart(unsigned, Range*, int, int*) = 0;
    virtual int CompareEnd(unsigned, Range*, int, int*) = 0;
    virtual void AdjustForInsert() = 0;
    virtual void GetGravity() = 0;
    virtual void SetGravity() = 0;
    virtual int Clone(Range**) = 0;
};

struct Guid
{
    unsigned long long low;
    unsigned long long high;
};

struct Values;

struct Variant
{
    unsigned short type;
    unsigned short reserved[3];
    Values* values;
    void* extra;
};

struct PropertyValue
{
    Guid id;
    Variant value;
};

struct Values : Unknown
{
    virtual void Clone() = 0;
    virtual int Next(unsigned, PropertyValue*, unsigned*) = 0;
};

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
};

struct Context
{
    void** methods;
};
}

extern "C" {
extern const Guid Composing_1412ECCF0;
__declspec(dllimport) void VariantInit_141296A08(Variant*);
__declspec(dllimport) int VariantClear_141296A00(Variant*);
}

// @decomp va=0x14039bdd0 symbol=FindCompositionRange_14039BDD0 status=cleaned name=FindCompositionRange subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int FindCompositionRange_14039BDD0(Context* context, unsigned cookie, Range* range, Range** out)
{
    Range* start;
    Range* end;
    int result = range->Clone(&start);
    if (result < 0)
        return result;
    result = start->Collapse(cookie, 1);
    if (result < 0)
        return result;
    result = range->Clone(&end);
    if (result < 0)
        return result;
    result = end->Collapse(cookie, 0);
    if (result < 0)
        return result;

    const Guid* props[] = { &Composing_1412ECCF0 };
    using TrackProperties = int (*)(Context*, const Guid**, unsigned, const Guid**, unsigned, Property**);
    Property* property;
    result = reinterpret_cast<TrackProperties>(context->methods[14])(context, props, 1, nullptr, 0, &property);
    if (result < 0)
        return result;

    Ranges* ranges;
    result = property->EnumRanges(cookie, &ranges, range);
    if (result < 0)
        return result;

    Range* current;
    while (ranges->Next(1, &current, nullptr) == 0)
    {
        Variant value;
        VariantInit_141296A08(&value);
        bool found = false;
        if (property->GetValue(cookie, current, &value) == 0 && value.type == 13)
        {
            Values* values = value.values;
            PropertyValue item;
            while (values->Next(1, &item, nullptr) == 0)
            {
                for (int i = 0; i < 1; ++i)
                {
                    if (memcmp(&item.id, props[i], sizeof(Guid)) == 0)
                    {
                        found = true;
                        break;
                    }
                }
                VariantClear_141296A00(&item.value);
                if (found)
                    break;
            }
        }
        VariantClear_141296A00(&value);
        if (found)
        {
            int compare;
            result = start->CompareStart(cookie, current, 0, &compare);
            if (result < 0)
                return result;
            if (compare > 0)
                start->ShiftStartToRange(cookie, current, 0);
            result = end->CompareEnd(cookie, current, 1, &compare);
            if (result < 0)
                return result;
            if (compare < 0)
                end->ShiftEndToRange(cookie, current, 1);
        }
    }
    ranges->Release();
    property->Release();

    wchar_t text[64];
    unsigned length;
    start->GetText(cookie, 0, text, 63, &length);
    end->GetText(cookie, 0, text, 63, &length);
    result = range->Clone(out);
    if (result < 0)
        return result;

    (*out)->ShiftStartToRange(cookie, start, 0);
    (*out)->ShiftEndToRange(cookie, end, 1);
    start->Release();
    end->Release();
    return 0;
}
