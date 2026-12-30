// @decomp-ltcg
#include "game/shared/physics_body_link.h"
#include "tier1/utlvector.h"

static DECOMP_NOINLINE void WeaponListNode_UnlinkAndClear(u8* self)
{
    UnlinkPhysicsBody(self);
}

namespace
{
struct MotionController;
struct MotionBody;
struct ControlledObject
{
    struct Methods
    {
        void (*Destroy)(ControlledObject*, int);
        void* pad[12];
        void (*SetHandler)(ControlledObject*, void*);
    }* methods;
    MotionBody* body;
    byte pad[0x60];
    CUtlVector<MotionController*> controllers;
};
struct MotionController
{
    void** methods;
    void* handler;
    CUtlVector<ControlledObject*> objects;
};
static_assert(sizeof(MotionController) == 0x30, "MotionController");

extern "C" void* g_ControllerTable_14159C5F0[];
extern "C" void* g_PhysicsBaseTable_1414BE258[];
extern "C" void MemFree_14117FCF0(void*, size_t);

template<class T>
static FORCEINLINE void Detach(CUtlVector<T*>& list, T* target)
{
    int index = -1;
    for (int i = 0; i < list.Count(); ++i)
    {
        if (list[i] == target)
        {
            index = i;
            break;
        }
    }
    if (index != -1 && list.Count() > 0)
    {
        if (index != list.Count() - 1)
            list[index] = list[list.Count() - 1];
        --list.m_Size;
    }
}

static FORCEINLINE void Release(CUtlMemory<ControlledObject*>& memory)
{
    if (memory.m_nGrowSize >= 0)
    {
        ControlledObject** data = memory.m_pMemory;
        if (data)
        {
            MemAlloc_Get()->FreeImpl(data);
            memory.m_pMemory = nullptr;
        }
        memory.m_nAllocationCount = 0;
    }
}

struct Geometry
{
    struct Methods
    {
        void (*Destroy)(Geometry*, int);
    }* methods;
    byte pad08[8];
    int type;
    byte pad14[0x2eb0 - 0x14];
    void* owner;
    byte pad2eb8[0x10];
    void* space;
    byte pad2ed0[8];
    void* cache;
};
struct World
{
    byte pad[0x48];
    int lock;
};
struct MotionBody
{
    World* world;
    byte pad08[0x38];
    u32 flags;
    byte pad44[0xd0 - 0x44];
    Geometry** shapes;
    u32 count;
    byte paddc[0x370 - 0xdc];
};
static_assert(sizeof(MotionBody) == 0x370, "MotionBody");
extern "C" CUtlVector<ControlledObject*> g_BodyQueue_165DB6B28;
extern "C" void RemoveBody_140F6E540(MotionBody*);
extern "C" void RemoveShape_140F5BF80(Geometry*, int);

extern "C" void* g_ControllerTable_1414BDF48[];
extern "C" CUtlVector<ControlledObject*> g_BodyQueue_1657152A8;
extern "C" void RemoveBody_140AA5E90(MotionBody*);
extern "C" void RemoveShape_140A811D0(Geometry*, int);

static FORCEINLINE void Free(void* data)
{
    MemAlloc_Get()->FreeImpl(data);
}
}

template<void (*RemoveBody)(MotionBody*), void (*RemoveShape)(Geometry*, int)>
static FORCEINLINE void DestroyBody(ControlledObject* obj)
{
    MotionBody* body = obj->body;
    if (!(body->flags & 4))
    {
        ++body->world->lock;
        WeaponListNode_UnlinkAndClear(reinterpret_cast<u8*>(body));
        --body->world->lock;
    }
    obj->methods->SetHandler(obj, nullptr);
    for (int j = 0; j < obj->controllers.Count(); ++j)
        Detach(obj->controllers[j]->objects, obj);

    body = obj->body;
    for (u32 j = 0; j < body->count; ++j)
    {
        Geometry* shape = body->shapes[j];
        if (shape->type == 4)
        {
            shape->owner = nullptr;
            shape->space = nullptr;
            shape->cache = nullptr;
        }
    }
    RemoveBody(body);
    if (body->shapes)
    {
        for (u32 j = 0; j < body->count; ++j)
        {
            Geometry* shape = body->shapes[j];
            RemoveShape(shape, 0);
            shape->methods->Destroy(shape, 0);
        }
        Free(body->shapes[0]);
        Free(body->shapes);
        body->shapes = nullptr;
        body->count = 0;
    }
    MemFree_14117FCF0(body, sizeof(MotionBody));
    obj->methods->Destroy(obj, 1);
}

static FORCEINLINE MotionController* DeleteController(MotionController* self, u32 flags, void** table)
{
    self->methods = table;
    for (int i = 0; i < self->objects.Count(); ++i)
        Detach(self->objects[i]->controllers, self);
    self->objects.RemoveAll();
    Release(self->objects.m_Memory);
    Release(self->objects.m_Memory);
    self->methods = g_PhysicsBaseTable_1414BE258;
    if (flags & 1)
        MemFree_14117FCF0(self, sizeof(MotionController));
    return self;
}

// @decomp va=0x140f629a0 symbol=BodyFallback_140F629A0 status=cleaned name=Server_DestroyBody subsys=particles
extern "C" DECOMP_NOINLINE void BodyFallback_140F629A0(ControlledObject* obj)
{
    DestroyBody<RemoveBody_140F6E540, RemoveShape_140F5BF80>(obj);
}

// @decomp va=0x140f62c00 symbol=Server_FlushBodyQueue_140F62C00 status=cleaned name=Server_FlushBodyQueue subsys=particles
extern "C" DECOMP_NOINLINE void Server_FlushBodyQueue_140F62C00()
{
    for (int i = 0; i < g_BodyQueue_165DB6B28.Count(); ++i)
    {
        ControlledObject* obj = g_BodyQueue_165DB6B28[i];
        DestroyBody<RemoveBody_140F6E540, RemoveShape_140F5BF80>(obj);
    }
    g_BodyQueue_165DB6B28.RemoveAll();
    Release(g_BodyQueue_165DB6B28.m_Memory);
}

// @decomp va=0x140f63b30 symbol=MotionController_Delete_140F63B30 status=cleaned name=MotionController::ScalarDeletingDestructor subsys=particles
extern "C" DECOMP_NOINLINE MotionController* MotionController_Delete_140F63B30(MotionController* self, u32 flags)
{
    return DeleteController(self, flags, g_ControllerTable_14159C5F0);
}

// @decomp va=0x140a87da0 symbol=BodyFallback_140A87DA0 status=cleaned name=Client_DestroyBody subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void BodyFallback_140A87DA0(ControlledObject* obj)
{
    DestroyBody<RemoveBody_140AA5E90, RemoveShape_140A811D0>(obj);
}

// @decomp va=0x140a88000 symbol=Client_FlushBodyQueue_140A88000 status=cleaned name=Client_FlushBodyQueue subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Client_FlushBodyQueue_140A88000()
{
    for (int i = 0; i < g_BodyQueue_1657152A8.Count(); ++i)
    {
        ControlledObject* obj = g_BodyQueue_1657152A8[i];
        DestroyBody<RemoveBody_140AA5E90, RemoveShape_140A811D0>(obj);
    }
    g_BodyQueue_1657152A8.RemoveAll();
    Release(g_BodyQueue_1657152A8.m_Memory);
}

// @decomp va=0x140a896a0 symbol=MotionController_Delete_140A896A0 status=cleaned name=MotionController::ScalarDeletingDestructor subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE MotionController* MotionController_Delete_140A896A0(MotionController* self, u32 flags)
{
    return DeleteController(self, flags, g_ControllerTable_1414BDF48);
}
