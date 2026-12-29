// Destroys VGUI RecordStorage by destroying records in reverse order and releasing auxiliary vectors.
#include "tier1/utl_buffer_purge.h"

namespace
{
struct List
{
    BufferCleanup::Buffer storage;
    int count;

    FORCEINLINE void Release()
    {
        BufferCleanup::Purge(storage);
        BufferCleanup::Purge(storage);
    }

    FORCEINLINE void Destroy()
    {
        count = 0;
        Release();
    }
};

struct SizedBuffer
{
    BufferCleanup::Buffer storage;
    s64 size;

    FORCEINLINE void Destroy()
    {
        size = 0;
        BufferCleanup::Purge(storage);
    }
};

struct Record
{
    void* methods;
    void* owner;
    SizedBuffer first, second;

    FORCEINLINE void Destroy()
    {
        second.Destroy();
        first.Destroy();
    }
};

struct RecordStorage
{
    Record header;
    byte gap[0x28];
    List entries;
    byte extra[0x10];
    List keys;
    byte padding[0x18];
    List indices;
    List records;
};
extern "C" void* Methods_141399878[];
}

// @decomp va=0x140524100 symbol=RecordStorage_Destroy_140524100 status=cleaned name=RecordStorage_Dtor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RecordStorage_Destroy_140524100(RecordStorage* self)
{
    auto& records = self->records;
    for (int i = records.count - 1; i >= 0; --i)
        static_cast<Record*>(records.storage.data)[i].Destroy();
    records.Destroy();
    self->indices.Destroy();
    self->keys.Destroy();
    self->entries.Destroy();
    self->header.Destroy();
    self->header.methods = Methods_141399878;
}
