// Source Engine filesystem: ReadPreeditText implementation.
#include "tier0/platform.h"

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
    virtual void ShiftStartToRange() = 0;
    virtual void ShiftEndToRange() = 0;
    virtual void ShiftStartRegion() = 0;
    virtual void ShiftEndRegion() = 0;
    virtual void IsEmpty() = 0;
    virtual void Collapse() = 0;
    virtual void IsEqualStart() = 0;
    virtual void IsEqualEnd() = 0;
    virtual void CompareStart() = 0;
    virtual void CompareEnd() = 0;
    virtual void AdjustForInsert() = 0;
    virtual void GetGravity() = 0;
    virtual void SetGravity() = 0;
    virtual int Clone(Range**) = 0;
};

struct Context : Unknown
{
    virtual void RequestEditSession() = 0;
    virtual void InWriteSession() = 0;
    virtual void GetSelection() = 0;
    virtual void SetSelection() = 0;
    virtual int GetStart(unsigned, Range**) = 0;
};

struct Composition
{
    wchar_t text[64];
    unsigned length;
    char pad[16];
};

struct Store
{
    char prefix[0x58];
    Context* context;
    char reserved[0x18];
    Composition entries[2];
    char pad[0x164e];
    bool blocked;
    unsigned char pending;
    char pad2[3];
    unsigned char selected;
};
}

extern "C" int FindCompositionRange_14039BDD0(Context*, unsigned, Range*, Range**);
extern "C" void SetPreeditText_14039C640(Store*, const wchar_t*, unsigned);

// @decomp va=0x14039c1a0 symbol=ReadPreeditText_14039C1A0 status=cleaned name=ReadPreeditText subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int ReadPreeditText_14039C1A0(Store* store, unsigned cookie)
{
    Range* start;
    if (store->context->GetStart(cookie, &start) < 0)
        goto done;

    int shifted;
    if (start->ShiftEnd(cookie, 0x7fffffff, &shifted, nullptr) < 0)
        goto done;

    Range* range;
    int result;
    result = start->Clone(&range);
    start->Release();
    if (result < 0)
        goto done;

    Range* composition;
    result = FindCompositionRange_14039BDD0(store->context, cookie, range, &composition);
    if (result < 0)
    {
        range->Release();
        return result;
    }
    range->Release();

    wchar_t text[64];
    unsigned length;
    result = composition->GetText(cookie, 1, text, 63, &length);
    composition->Release();
    if (result < 0)
        return result;

    SetPreeditText_14039C640(store, text, length);
done:
    return 0;
}
