// Server script train node setter.
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerTrainNode
{
struct Entity
{
    struct Methods
    {
        void* reserved[0x270 / 8];
        Entity* (*AsTrainNode)(Entity*);
    }* methods;
    u32 handle;
    u8 pad0c[0x58 - 12];
    u16 index;
};

struct Mover : Entity
{
    u8 pad60[0x1534 - 0x60];
    u32 node;
};

struct Globals
{
    u8 reserved[0x78];
    short* flags;
};

extern Globals* g_globals; // 0x14d4ec368
extern "C" const char* DebugName_140B61E30(Entity*);
extern "C" void ScriptError_1408DDB70(const char*, ...);

static FORCEINLINE void Changed(Mover* self)
{
    short index = short(self->index);
    if (index != -1)
        _InterlockedOr16(g_globals->flags + index + 32, 0x200);
}
}

using namespace ServerTrainNode;

// @decomp va=0x140c24b10 symbol=SetTrainNode_140C24B10 status=cleaned name=SetTrainNode subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetTrainNode_140C24B10(Mover* self, Entity* entity)
{
    if (!entity)
    {
        Changed(self);
        self->node = 0xffffffff;
        return;
    }
    Entity* node = entity->methods->AsTrainNode(entity);
    if (!node)
    {
        ScriptError_1408DDB70("Train node entity given (%s) is not a script_mover_train_node.\n", DebugName_140B61E30(entity));
        return;
    }
    Changed(self);
    self->node = node->handle;
}
