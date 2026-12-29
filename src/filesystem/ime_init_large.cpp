// Source Engine filesystem/input layer: initializes the IME text store interface.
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

struct KeystrokeFeed : Unknown
{
    virtual int DisableSystemKeystrokeFeed() = 0;
};

struct Source : Unknown
{
    virtual int AdviseSink(const void*, void*, unsigned*) = 0;
    virtual void UnadviseSink(unsigned) = 0;
};

struct Manager : Unknown
{
    virtual int GetCompartment(const void*, Unknown**) = 0;
};

struct Document : Unknown
{
    virtual int CreateContext(unsigned, unsigned, void*, Unknown**, unsigned*) = 0;
    virtual int Push(Unknown*) = 0;
    virtual void Pop(unsigned) = 0;
};

struct ThreadManager : Unknown
{
    virtual void Activate() = 0;
    virtual void Deactivate() = 0;
    virtual int CreateDocumentMgr(Document**) = 0;
    virtual void EnumDocumentMgrs() = 0;
    virtual void GetFocus() = 0;
    virtual void SetFocus() = 0;
    virtual void AssociateFocus() = 0;
    virtual void IsThreadFocus() = 0;
    virtual void GetFunctionProvider() = 0;
    virtual void EnumFunctionProviders() = 0;
    virtual void GetGlobalCompartment() = 0;
    virtual int ActivateEx(unsigned*, unsigned) = 0;
};

struct Store
{
    char prefix[0x48];
    ThreadManager* thread;
    Document* document;
    Unknown* context;
    Manager* manager;
    char pad[0x1754];
    unsigned client;
    unsigned reserved;
    unsigned elementCookie;
    unsigned profileCookie;
    unsigned editCookie;
    unsigned conversionCookie;
    unsigned openCookie;
    unsigned ownerCookie;
    unsigned cleanupCookie;
    char pad2[6];
    bool eastAsian;
    char pad3;
    bool active;
};
}

extern "C" {
__declspec(dllimport) int CoInitializeEx_1412972F8(void*, unsigned);
__declspec(dllimport) int CoCreateInstance_1412972F0(const void*, void*, unsigned, const void*, void**);
void DeinitIme_14039D8A0(Store*);
void RefreshIme_14039DB50(Store*);
const char* GetLanguage_140465220();
extern const char* g_ImeLanguages_1413090D0[4];
extern const char ThreadClass_1412ECCE0[];
extern const char ThreadInterface_1413570B8[];
extern const char ProfileSink_141357160[];
extern const char TextEditSink_141357130[];
extern const char OwnerSink_1412ECCC0[];
extern const char CleanupSink_1412ECCB0[];
extern const char ElementSink_141357100[];
extern const char CompartmentManager_1412ECCD0[];
extern const char CompartmentSink_141357140[];
extern const char OpenGuid_1412ECD00[];
extern const char ConversionGuid_1412ECD10[];
extern const char SourceInterface_141357110[];
extern const char ElementManager_141357010[];
}

// @decomp va=0x14039d530 symbol=InitIme_14039D530 status=cleaned name=ImeTextStore::Init subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool InitIme_14039D530(Store* store)
{
    CoInitializeEx_1412972F8(nullptr, 2);
    if (CoCreateInstance_1412972F0(ThreadClass_1412ECCE0, nullptr, 23, ThreadInterface_1413570B8,
                                  reinterpret_cast<void**>(&store->thread)) < 0)
    {
        DeinitIme_14039D8A0(store);
        return false;
    }
    if (store->thread->ActivateEx(&store->client, 4) < 0)
    {
        DeinitIme_14039D8A0(store);
        return false;
    }
    if (store->thread->CreateDocumentMgr(&store->document) < 0)
    {
        DeinitIme_14039D8A0(store);
        return false;
    }

    unsigned cookie;
    store->document->CreateContext(store->client, 0, store->prefix + 0x18, &store->context, &cookie);
    store->document->Push(store->context);
    Source* source;
    if (store->thread->QueryInterface(SourceInterface_141357110, reinterpret_cast<void**>(&source)) >= 0)
    {
        source->AdviseSink(ProfileSink_141357160, store->prefix + 0x20, &store->profileCookie);
        source->Release();
    }
    if (store->context->QueryInterface(SourceInterface_141357110, reinterpret_cast<void**>(&source)) >= 0)
    {
        source->AdviseSink(TextEditSink_141357130, store->prefix + 0x28, &store->editCookie);
        source->AdviseSink(OwnerSink_1412ECCC0, store->prefix + 0x10, &store->ownerCookie);
        source->AdviseSink(CleanupSink_1412ECCB0, store->prefix + 0x38, &store->cleanupCookie);
        source->Release();
    }

    Unknown* elements;
    if (store->thread->QueryInterface(ElementManager_141357010, reinterpret_cast<void**>(&elements)) >= 0)
    {
        if (elements->QueryInterface(SourceInterface_141357110, reinterpret_cast<void**>(&source)) >= 0)
        {
            source->AdviseSink(ElementSink_141357100, store->prefix + 8, &store->elementCookie);
            source->Release();
            elements->Release();

            if (store->thread->QueryInterface(CompartmentManager_1412ECCD0, reinterpret_cast<void**>(&store->manager)) >= 0)
            {
                Unknown* conversion;
                if (store->manager->GetCompartment(ConversionGuid_1412ECD10, &conversion) >= 0)
                {
                    if (conversion->QueryInterface(SourceInterface_141357110, reinterpret_cast<void**>(&source)) >= 0)
                    {
                        source->AdviseSink(CompartmentSink_141357140, store->prefix + 0x30, &store->conversionCookie);
                        source->Release();
                    }
                    conversion->Release();
                }

                Unknown* open;
                if (store->manager->GetCompartment(OpenGuid_1412ECD00, &open) >= 0)
                {
                    if (open->QueryInterface(SourceInterface_141357110, reinterpret_cast<void**>(&source)) >= 0)
                    {
                        source->AdviseSink(CompartmentSink_141357140, store->prefix + 0x30, &store->openCookie);
                        source->Release();
                    }
                    open->Release();
                }
            }
            RefreshIme_14039DB50(store);
            const char* language = GetLanguage_140465220();
            for (unsigned char i = 0; i < 4; ++i)
            {
                if (!strcmp(language, g_ImeLanguages_1413090D0[i]))
                {
                    store->eastAsian = true;
                    break;
                }
            }
            return true;
        }
        elements->Release();
        return false;
    }
    DeinitIme_14039D8A0(store);
    return false;
}
