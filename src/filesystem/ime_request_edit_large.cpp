// Source Engine filesystem: ImeTextStore::RequestImeEdit implementation.
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    virtual void Unused() = 0;
    virtual void* Allocate(unsigned long long) = 0;
};

struct EditSession;
struct SessionMethods
{
    void* query;
    void* addRef;
    unsigned (*release)(EditSession*);
};

struct EditSession
{
    SessionMethods* methods;
    void* owner;
    long long operation;
};

struct Context
{
    virtual void QueryInterface() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual int RequestEditSession(unsigned, EditSession*, unsigned, int*) = 0;
};

struct TextStore
{
    char prefix[0x58];
    Context* context;
    char pad[0x16dc];
    unsigned commands[32];
    unsigned client;
    char reserved[0x2c];
    unsigned char count;
    unsigned char depth;
};
}

extern "C" {
extern Allocator* g_Allocator_14D40B538;
Allocator* GetAllocator_140462930();
extern SessionMethods SessionMethods_1413570E0;
}

namespace
{
__forceinline EditSession* CreateSession(TextStore* owner, long long op)
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
    EditSession* session = static_cast<EditSession*>(g_Allocator_14D40B538->Allocate(sizeof(EditSession)));
    if (session)
    {
        session->methods = &SessionMethods_1413570E0;
        session->owner = owner;
        session->operation = op;
        return session;
    }
    return nullptr;
}
}

// @decomp va=0x14039cac0 symbol=RequestImeEdit_14039CAC0 status=cleaned name=ImeTextStore::RequestImeEdit subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void RequestImeEdit_14039CAC0(TextStore* store)
{
    if (store->depth > 0)
    {
        EditSession* session = CreateSession(store, 3);
        int result;
        if (store->context->RequestEditSession(store->client, session, 14, &result) < 0)
            session->methods->release(session);
    }
}
