// Source Engine filesystem/input layer: tears down the IME text store interface.
#include "tier0/platform.h"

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
    virtual void AdviseSink() = 0;
    virtual void UnadviseSink(unsigned) = 0;
};

struct Manager : Unknown
{
    virtual int GetCompartment(const void*, Unknown**) = 0;
};

struct Document : Unknown
{
    virtual void CreateContext() = 0;
    virtual void Push() = 0;
    virtual void Pop(unsigned) = 0;
};

struct Store
{
    char prefix[0x48];
    Unknown* thread;
    Document* document;
    Unknown* context;
    Manager* manager;
    char pad[0x175c];
    unsigned elementCookie;
    unsigned profileCookie;
    unsigned editCookie;
    unsigned conversionCookie;
    unsigned openCookie;
    unsigned ownerCookie;
    unsigned cleanupCookie;
    char reserved[8];
    bool active;
};
}

extern "C" {
extern const char KeystrokeFeedInterface_1413570C8[];
extern const char OpenGuid_1412ECD00[];
extern const char ConversionGuid_1412ECD10[];
extern const char SourceInterface_141357110[];
extern const char ElementManager_141357010[];
}

// @decomp va=0x14039d8a0 symbol=DeinitIme_14039D8A0 status=cleaned name=ImeTextStore::Deinit subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void DeinitIme_14039D8A0(Store* store)
{
    Source* source;
    if (store->active && store->thread)
    {
        store->active = false;
        KeystrokeFeed* thread;
        if (store->thread->QueryInterface(KeystrokeFeedInterface_1413570C8, reinterpret_cast<void**>(&thread)) >= 0 && thread)
        {
            thread->DisableSystemKeystrokeFeed();
            thread->Release();
        }
    }

    if (store->manager)
    {
        Unknown* compartment;
        store->manager->GetCompartment(OpenGuid_1412ECD00, &compartment);
        if (compartment)
        {
            compartment->QueryInterface(SourceInterface_141357110, reinterpret_cast<void**>(&source));
            if (source)
            {
                source->UnadviseSink(store->openCookie);
                source->Release();
            }
            compartment->Release();
        }
        store->manager->GetCompartment(ConversionGuid_1412ECD10, &compartment);
        if (compartment)
        {
            compartment->QueryInterface(SourceInterface_141357110, reinterpret_cast<void**>(&source));
            if (source)
            {
                source->UnadviseSink(store->conversionCookie);
                source->Release();
            }
            compartment->Release();
        }
        store->manager->Release();
        store->manager = nullptr;
    }
    if (store->context)
    {
        store->context->QueryInterface(SourceInterface_141357110, reinterpret_cast<void**>(&source));
        if (source)
        {
            source->UnadviseSink(store->cleanupCookie);
            source->UnadviseSink(store->ownerCookie);
            source->UnadviseSink(store->editCookie);
            store->context->Release();
            store->context = nullptr;
        }
    }
    if (store->thread)
    {
        Unknown* elements;
        store->thread->QueryInterface(ElementManager_141357010, reinterpret_cast<void**>(&elements));
        if (elements)
        {
            elements->QueryInterface(SourceInterface_141357110, reinterpret_cast<void**>(&source));
            if (source)
            {
                source->UnadviseSink(store->elementCookie);
                source->Release();
            }
            elements->Release();
        }
        store->thread->QueryInterface(SourceInterface_141357110, reinterpret_cast<void**>(&source));
        if (source)
            source->UnadviseSink(store->profileCookie);
    }
    if (store->document)
    {
        store->document->Pop(1);
        store->document->Release();
        store->document = nullptr;
    }
    if (store->thread)
    {
        store->thread->Release();
        store->thread = nullptr;
    }
}
