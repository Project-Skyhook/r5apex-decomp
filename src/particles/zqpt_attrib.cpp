// Particles: initializes the client particle attribute manager.
#include "tier0/platform.h"
#include <new>


namespace ServerParticleAttributes
{
struct Buffer
{
    void* data;
    u64 capacity;
    u64 growth;
    volatile int count;
    FORCEINLINE Buffer() : data(nullptr), capacity(0), growth(0), count(0) {}
};
struct List
{
    void* data;
    int size, capacity, growth, used;
    int count;
    FORCEINLINE List(int initial = 0)
        : data(nullptr), size(0), capacity(0), growth(initial), used(0), count(0) {}
};
struct Attribute
{
    int type;
    const char* name;
    FORCEINLINE void Set(int kind, const char* label)
    {
        type = kind;
        name = label;
    }
};
struct __declspec(align(16)) Manager
{
    Buffer operators[8];
    void* context;
    List definitions;
    byte symbols[120];
    const char* table;
    List references;
    Buffer collections[4];
    void* pad;
    void* owner;
    List active, pending;
    u32 flags;
    bool updating;
    int state;
    byte gap[96];
    int count;
};
static_assert(offsetof(Manager, count) == 0x304, "Particle manager layout");
extern "C" Manager Manager_165788C30;
extern "C" Manager* Current_14D4E6D68;
extern "C" const char Table_1422D5068[];
extern "C" Attribute Attributes_14D4E6D70[25];
extern "C" void* SymbolTable_Init_14047FFF0(void*, int, u16, bool);
extern "C" void* Clear_14119FFD0(void*, int, size_t);
}
using namespace ServerParticleAttributes;

// @decomp va=0x140b19ae0 symbol=InitParticleAttributes_140B19AE0 status=cleaned name=InitParticleAttributes subsys=particles
extern "C" DECOMP_NOINLINE Manager* InitParticleAttributes_140B19AE0(void*, int growSize)
{
    auto& manager = Manager_165788C30;
    new (manager.operators) Buffer[8];
    new (&manager.definitions) List(32);
    SymbolTable_Init_14047FFF0(manager.symbols, growSize, 32, true);
    new (&manager.references) List;
    new (manager.collections) Buffer[4];
    new (&manager.active) List;
    new (&manager.pending) List;
    Current_14D4E6D68 = &manager;
    manager.table = Table_1422D5068;
    manager.flags = 0x01010100;
    manager.context = nullptr;
    manager.state = 0;
    manager.owner = nullptr;
    manager.count = 0;
    manager.updating = false;

    auto& attributes = Attributes_14D4E6D70;
    Clear_14119FFD0(attributes, 0, sizeof(attributes));
    attributes[0].Set(1, "XYZ");
    attributes[1].Set(0, "LIFE_DURATION");
    attributes[2].Set(1, "PREV_XYZ");
    attributes[3].Set(0, "RADIUS");
    attributes[4].Set(0, "ROTATION");
    attributes[5].Set(0, "ROTATION_SPEED");
    attributes[6].Set(1, "TINT_RGB");
    attributes[7].Set(0, "ALPHA");
    attributes[8].Set(0, "CREATION_TIME");
    attributes[9].Set(0, "SEQUENCE_NUMBER");
    attributes[10].Set(0, "TRAIL_LENGTH");
    attributes[11].Set(2, "PARTICLE_ID");
    attributes[12].Set(0, "YAW");
    attributes[13].Set(0, "SEQUENCE_NUMBER1");
    attributes[14].Set(2, "HITBOX_INDEX");
    attributes[15].Set(1, "HITBOX_RELATIVE_XYZ");
    attributes[16].Set(0, "ALPHA2");
    attributes[17].Set(1, "SCRATCH_VEC");
    attributes[18].Set(1, "SCRATCH_FLOAT");
    attributes[19].Set(0, "NORMAL_SPIN");
    attributes[20].Set(0, "PITCH");
    attributes[21].Set(1, "NORMAL");
    attributes[22].Set(2, "DECAL_ID");
    attributes[23].Set(0, "COLOR_SCALE");
    attributes[24].Set(0, "RAMP_OFFSET");
    return &manager;
}
