// Material system: tears down material system contexts and owned objects.
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};

static Allocator* allocator;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" const void* g_MaterialTable_14135A338[];
extern "C" const void* g_BaseTable_141324A78[];

struct Memory
{
    void* data;
    s64 capacity;
    s64 growSize;

    FORCEINLINE void Purge()
    {
        if (growSize >= 0)
        {
            if (data)
            {
                if (!allocator)
                    allocator = CreateGlobalMemAlloc();
                allocator->Free(data);
                data = nullptr;
            }
            capacity = 0;
        }
    }
};

struct Vector
{
    Memory storage;
    int count;

    FORCEINLINE void Purge()
    {
        count = 0;
        storage.Purge();
    }

    FORCEINLINE void Destroy()
    {
        Purge();
        storage.Purge();
    }
};


extern "C" const void* g_MaterialTable_14135B630[];
extern "C" void DestroyContext_1403BB460(void*);
extern "C" void DestroyObject_1403B9D70(void*);
extern "C" void MaterialTables_Destroy_1403BB310(void*);
extern "C" void DestroyObject_1403CABD0(void*);

struct MaterialSystem
{
    const void** methods;
    const void** secondary;
    u8 objects[6][0xa0];
    u8 tables[0xc8];
    u8 state[0x1d0];
    u8 context[0x2b8];
    Vector callbacks[3];
    u8 padding[0x18];
    Vector extra;
};
}

// @decomp va=0x1403bb520 symbol=MaterialSystem_Destroy_1403BB520 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MaterialSystem_Destroy_1403BB520(MaterialSystem* self)
{
    self->methods = g_MaterialTable_14135A338;
    self->secondary = g_MaterialTable_14135B630;
    self->extra.Destroy();
    self->callbacks[2].Destroy();
    self->callbacks[1].Destroy();
    self->callbacks[0].Destroy();
    DestroyContext_1403BB460(self->context);
    DestroyObject_1403B9D70(self->state);
    MaterialTables_Destroy_1403BB310(self->tables);
    DestroyObject_1403CABD0(self->objects[5]);
    DestroyObject_1403CABD0(self->objects[4]);
    DestroyObject_1403CABD0(self->objects[3]);
    DestroyObject_1403CABD0(self->objects[2]);
    DestroyObject_1403CABD0(self->objects[1]);
    DestroyObject_1403CABD0(self->objects[0]);
    self->secondary = g_BaseTable_141324A78;
    self->methods = g_BaseTable_141324A78;
}
