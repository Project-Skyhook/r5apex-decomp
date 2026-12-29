// Source Engine filesystem/IME: ImeTextStore UI element begin and update sink callbacks.
#include "tier0/platform.h"

namespace
{
struct Unknown
{
    virtual int QueryInterface(const void*, void**) = 0;
    virtual unsigned AddRef() = 0;
    virtual unsigned Release() = 0;
};

struct ElementManager : Unknown
{
    virtual void BeginUIElement() = 0;
    virtual void UpdateUIElement() = 0;
    virtual void EndUIElement() = 0;
    virtual int GetUIElement(unsigned, Unknown**) = 0;
};

struct ElementSink
{
    char prefix[0x40];
    Unknown* threadManager;
};
}

extern "C" {
extern const char IID_ElementManager_141357010[];
extern const char IID_CandidateList_141357080[];
void BeginCandidates_14039DBB0(void*, Unknown*);
void UpdateCandidates_14039DC40(void*, Unknown*);
}

// @decomp va=0x14039ce10 symbol=BeginUIElement_14039CE10 status=cleaned name=ImeTextStore::BeginUIElement subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int BeginUIElement_14039CE10(ElementSink* sink, unsigned id, int* show)
{
    void* store = reinterpret_cast<char*>(sink) - 8;
    *show = 0;
    ElementManager* manager;
    Unknown* result = nullptr;
    if (sink->threadManager->QueryInterface(IID_ElementManager_141357010, reinterpret_cast<void**>(&manager)) >= 0)
    {
        manager->GetUIElement(id, &result);
        manager->Release();
    }
    Unknown* element = result;
    if (!element)
        return 0;

    Unknown* candidates;
    if (element->QueryInterface(IID_CandidateList_141357080, reinterpret_cast<void**>(&candidates)) >= 0)
    {
        BeginCandidates_14039DBB0(store, candidates);
        candidates->Release();
    }
    element->Release();
    return 0;
}

// @decomp va=0x14039cee0 symbol=UpdateUIElement_14039CEE0 status=cleaned name=ImeTextStore::UpdateUIElement subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int UpdateUIElement_14039CEE0(ElementSink* sink, unsigned id)
{
    void* store = reinterpret_cast<char*>(sink) - 8;
    ElementManager* manager;
    Unknown* result = nullptr;
    if (sink->threadManager->QueryInterface(IID_ElementManager_141357010, reinterpret_cast<void**>(&manager)) >= 0)
    {
        manager->GetUIElement(id, &result);
        manager->Release();
    }
    Unknown* element = result;
    if (!element)
        return 0x80070057;

    Unknown* candidates;
    if (element->QueryInterface(IID_CandidateList_141357080, reinterpret_cast<void**>(&candidates)) >= 0)
    {
        UpdateCandidates_14039DC40(store, candidates);
        candidates->Release();
    }
    element->Release();
    return 0;
}
