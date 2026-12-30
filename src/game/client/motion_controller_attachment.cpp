#include "tier1/utlvector.h"

namespace
{
struct MotionController
{
    u8 reserved[0x10];
    CUtlVector<void*> objects;
};
struct PhysicsObject
{
    struct Methods
    {
        void* destructor;
        bool (*IsStatic)(PhysicsObject*);
    }* methods;
    u8 reserved[0x68];
    CUtlVector<void*> controllers;
};
extern "C" s32 AppendPhysicsPointer_140AA6BA0(CUtlVector<void*>*, void* const*);
extern "C" s32 WeaponVecPtr_AddToTail(CUtlVector<void*>*, void* const*);
}

// @decomp va=0x140a89800 size=164 symbol=C_PhysicsMotionController_AttachObject_140A89800 status=cleaned name=C_PhysicsMotionController::AttachObject subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_PhysicsMotionController_AttachObject_140A89800(MotionController* self, PhysicsObject* obj, bool checkDuplicate)
{
    if (!obj || obj->methods->IsStatic(obj))
        return;
    void* object = obj;
    if (checkDuplicate)
    {
        int count = self->objects.Count();
        int index = -1;
        for (int i = 0; i < self->objects.Count(); ++i)
        {
            if (self->objects[i] == obj)
            {
                index = i;
                break;
            }
        }
        if (index >= 0 && index < count)
            return;
    }
    AppendPhysicsPointer_140AA6BA0(&self->objects, &object);
    void* controller = self;
    WeaponVecPtr_AddToTail(&static_cast<PhysicsObject*>(object)->controllers, &controller);
}
