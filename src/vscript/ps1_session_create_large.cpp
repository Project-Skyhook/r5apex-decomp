// Source Engine vscript: CreateSession implementation.
#include <new>
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
        void* unused[3];
        void (*Free)(Allocator*, void*);
    }* methods;
};

static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}

static FORCEINLINE void* Allocate(size_t size)
{
    Memory();
    return g_Allocator_14D40B538->methods->Alloc(g_Allocator_14D40B538, size);
}


struct List
{
    void* head;
    size_t count;
};
struct String
{
    char text[16];
    size_t size, capacity;
    FORCEINLINE String() : size(0), capacity(15) { text[0] = 0; }
};
struct Object
{
    u32 type;
    u32 flags;
    void* ref;
};
struct Session
{
    byte buffers[0xa10];
    void* vm;
    Object root;
    int status;
    s64 connection;
    List commands, events, files, sources;
    byte flags[5];
    byte reserved[19];
    void* first;
    void* last;
    void* end;
    Object handler;
    byte extra[8];
    String name, file;
    List pending;
    byte input[0x400];
    int inputSize;
    byte output[0x400];
    int outputSize;
};
extern "C" __declspec(dllimport) int __stdcall WSAStartup(unsigned short, void*);
extern "C" void* MakeNode_140B2A430();
extern "C" void* MakeNode_140B2A380();
extern "C" void* MakeNode_140B2A2E0();
extern "C" void* MakeNode_140B2A2A0();
extern "C" bool Init_140B24A10(Session*, void*, int);
extern "C" void Destroy_140B24710(Session*);
extern "C" void Delete_14117FCF0(void*, size_t);

static FORCEINLINE Session* Create(void* vm)
{
    auto session = static_cast<Session*>(Allocate(sizeof(Session)));
    if (session)
    {
        session->commands.head = nullptr;
        session->commands.count = 0;
        session->commands.head = MakeNode_140B2A430();
        session->events.head = nullptr;
        session->events.count = 0;
        session->events.head = MakeNode_140B2A430();
        session->files.head = nullptr;
        session->files.count = 0;
        session->files.head = MakeNode_140B2A380();
        session->sources.head = nullptr;
        session->sources.count = 0;
        session->sources.head = MakeNode_140B2A2E0();
        session->first = nullptr;
        session->last = nullptr;
        session->end = nullptr;
        new (&session->name) String;
        new (&session->file) String;
        session->pending.head = nullptr;
        session->pending.count = 0;
        session->pending.head = MakeNode_140B2A2A0();
        session->flags[0] = session->flags[1] = 0;
        session->flags[3] = session->flags[4] = 0;
        session->flags[2] = 0;
        session->vm = vm;
        session->status = 0;
        session->connection = -1;
        session->inputSize = 0;
        session->outputSize = 0;
        session->root.ref = nullptr;
        session->root.type = 0x1000001;
        session->handler.ref = nullptr;
        session->handler.type = 0x1000001;
    }
    else
        session = nullptr;
    return session;
}
}

// @decomp va=0x14108da00 symbol=CreateSession_14108DA00 status=cleaned name=CreateSession subsys=squirrel_vm
extern "C" DECOMP_NOINLINE Session* CreateSession_14108DA00(void* vm, int, void* address, int flags)
{
    alignas(8) byte socketData[408];
    if (WSAStartup(0x202, socketData))
        return nullptr;
    Session* session = Create(vm);
    session->flags[3] = 1;
    if (Init_140B24A10(session, address, flags))
        return session;
    Destroy_140B24710(session);
    Delete_14117FCF0(session, sizeof(Session));
    return nullptr;
}
