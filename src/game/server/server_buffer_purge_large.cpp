// Server buffer purge and allocator cleanup helper.
namespace
{
struct Allocator
{
    void (**table)(Allocator*, void*);
};
struct Buffer
{
    void* memory;
    long long capacity;
    long long growSize;
    int size;
};
struct BufferList
{
    Buffer* buffers;
    long long capacity;
    long long growSize;
    int size;
};
}
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

// @decomp va=0x140e5dce0 symbol=PurgeBuffers_140E5DCE0 status=cleaned name=PurgeBuffers subsys=server_and_world
extern "C" void PurgeBuffers_140E5DCE0(BufferList* list)
{
    int count = list->size;
    for (int i = 0; i < count; ++i)
    {
        Buffer& buffer = list->buffers[i];
        buffer.size = 0;
        if (buffer.growSize >= 0)
        {
            if (buffer.memory)
            {
                Allocator* allocator = g_Allocator_14D40B538;
                void* memory = buffer.memory;
                if (!allocator)
                {
                    allocator = GetAllocator_140462930();
                    memory = buffer.memory;
                    g_Allocator_14D40B538 = allocator;
                }
                allocator->table[5](allocator, memory);
                buffer.memory = nullptr;
            }
            buffer.capacity = 0;
        }
    }
}
