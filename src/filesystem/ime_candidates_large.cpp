// Source Engine filesystem/input layer: refreshes IME candidate list state.
#include "tier0/platform.h"

namespace
{
struct CandidateList
{
    virtual int QueryInterface(const void*, void**) = 0;
    virtual unsigned AddRef() = 0;
    virtual unsigned Release() = 0;
    virtual void GetDescription() = 0;
    virtual void GetGUID() = 0;
    virtual void Show() = 0;
    virtual void IsShown() = 0;
    virtual void GetUpdatedFlags() = 0;
    virtual void GetDocumentMgr() = 0;
    virtual int GetCount(unsigned*) = 0;
    virtual int GetSelection(unsigned*) = 0;
    virtual int GetString(unsigned, wchar_t**) = 0;
    virtual int GetPageIndex(unsigned*, unsigned, unsigned*) = 0;
    virtual void SetPageIndex() = 0;
    virtual int GetCurrentPage(unsigned*) = 0;
};

struct Candidate
{
    unsigned offset;
    unsigned length;
};

struct Page
{
    unsigned count;
    unsigned first;
    unsigned size;
    unsigned pages;
    unsigned selected;
    unsigned used;
    Candidate entries[20];
    wchar_t text[1024];

    void Clear()
    {
        count = 0;
        first = 0;
        selected = 0;
        used = 0;
        size = 0;
        pages = 0;
    }
};

struct Store
{
    char prefix[0x2c8];
    Page pages[2];
    char pad[0x304];
    unsigned commands[32];
    char pad2[0x2d];
    unsigned char active;
    char pad3[2];
    unsigned char count;

    Page& Current() { return pages[active]; }
};
}

extern "C" {
void BeginCandidates_14039DBB0(Store*, CandidateList*);
void GetCandidatePage_14039DE50(Store*, CandidateList*);
__declspec(dllimport) unsigned SysStringLen_1412969F8(const wchar_t*);
__declspec(dllimport) void SysFreeString_1412969F0(wchar_t*);
int CopyWide_1411C0BC8(wchar_t*, unsigned long long, const wchar_t*, unsigned long long);
}

// @decomp va=0x14039dc40 symbol=UpdateCandidates_14039DC40 status=cleaned name=UpdateCandidates subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void UpdateCandidates_14039DC40(Store* store, CandidateList* list)
{
    unsigned initial;
    if (list->GetCount(&initial) < 0)
    {
        store->Current().Clear();
        return;
    }

    BeginCandidates_14039DBB0(store, list);
    store->Current().Clear();
    GetCandidatePage_14039DE50(store, list);
    unsigned count;
    if (list->GetCount(&count) < 0)
    {
        store->Current().Clear();
        return;
    }

    for (unsigned i = store->Current().first; i < store->Current().first + store->Current().size && i < count; ++i)
    {
        wchar_t* string;
        if (list->GetString(i, &string) >= 0 && string)
        {
            const wchar_t* text = string;
            Page& page = store->Current();
            unsigned length = SysStringLen_1412969F8(text);
            if (length + page.used > 1024 || page.count >= 20)
            {
                SysFreeString_1412969F0(string);
                break;
            }
            page.entries[page.count].length = length;
            page.entries[page.count].offset = page.used;
            ++page.count;
            if (length)
            {
                CopyWide_1411C0BC8(page.text + page.used, 1024 - page.used, text, length);
                page.used += length;
            }
            SysFreeString_1412969F0(string);
        }
    }
    if (store->count < 32)
        store->commands[store->count++] = 210;
}
