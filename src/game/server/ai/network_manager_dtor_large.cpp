// Server CAI_NetworkManager destructor and editor session shutdown.
namespace AINetwork
{
using Word = unsigned __int64;
struct CopyData { Word id; unsigned size; const void* data; };
extern "C" __declspec(dllimport) void* FindWindowA(const char*, const char*);
extern "C" __declspec(dllimport) __int64 SendMessageA(void*, unsigned, Word, __int64);
extern "C" __declspec(dllimport) void DeleteCriticalSection(void*);

struct Allocator { void** methods; };
extern Allocator* allocator_14D40B538;
extern Allocator* GetAllocator_140462930();
extern void Free_14117FCF0(void*, int);
extern void Delete_1401B3280(void*, int);

struct Editor { char pad[0x18]; void* data; };
struct Network { virtual void Destroy(unsigned) = 0; };
struct Manager
{
    void* table;
    char pad[0xb10 - 8];
    Editor* editor;
    Network* network;
    char pad2[0x18];
    char lock[0x48];
};
extern void* managerTable_141595AE0[];
extern Manager* manager_14D4ECFC8;
extern void BaseDtor_140CE49C0(Manager*);

static __forceinline void FreeMemory(void* p)
{
    Allocator* mem = allocator_14D40B538;
    if (!mem)
    {
        mem = GetAllocator_140462930();
        allocator_14D40B538 = mem;
    }
    using FreeFn = void (*)(Allocator*, void*);
    reinterpret_cast<FreeFn>(mem->methods[5])(mem, p);
}

static __forceinline void DestroyEditor(Editor* editor)
{
    void* wnd = FindWindowA("Worldcraft_ShellMessageWnd", "Worldcraft_ShellMessageWnd");
    if (wnd)
    {
        CopyData msg;
        msg.data = "session_end";
        msg.size = sizeof("session_end");
        msg.id = 0;
        SendMessageA(wnd, 0x4a, 0, reinterpret_cast<__int64>(&msg));
    }
    FreeMemory(editor->data);
    Free_14117FCF0(editor, 0x30);
}
}
using namespace AINetwork;

// @decomp va=0x140f1d8e0 symbol=AI_DestroyNetworkManager_140F1D8E0 status=cleaned name=CAI_NetworkManager::DestroyNetworkManager subsys=ai_and_nav
extern "C" __declspec(noinline) Manager* AI_DestroyNetworkManager_140F1D8E0(Manager* self, unsigned flags)
{
    self->table = managerTable_141595AE0;
    if (self->editor)
        DestroyEditor(self->editor);
    if (self->network)
        self->network->Destroy(1);
    if (manager_14D4ECFC8 == self)
        manager_14D4ECFC8 = nullptr;
    DeleteCriticalSection(self->lock);
    BaseDtor_140CE49C0(self);
    if (flags & 1)
    {
        if (!(flags & 4))
            FreeMemory(self);
        else
            Delete_1401B3280(self, sizeof(Manager));
    }
    return self;
}
