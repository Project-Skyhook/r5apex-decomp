#include "tier0/pointer_bits.h"
#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>

namespace
{
template<class T> struct List
{
    T** data;
    size_t capacity;
    size_t grow;
    int count;

    int Find(T* value) const
    {
        for (int i = 0; i < count; ++i)
            if (data[i] == value)
                return i;
        return -1;
    }

    void Remove(int i)
    {
        ptrdiff_t move = count - i - 1;
        if (move > 0)
            memmove(&data[i], &data[i + 1], move * sizeof(T*));
        --count;
    }

};
struct Controller;
struct Object
{
    byte reserved[0x70];
    List<Controller> controllers;
};
struct Controller
{
    byte reserved[0x10];
    List<Object> objects;
};
}

// @decomp va=0x140a898b0 symbol=MotionController_DetachObject_140A898B0 status=cleaned name=C_PhysicsMotionController::DetachObject subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void MotionController_DetachObject_140A898B0(Controller* self, Object* object)
{
    self = PointerOps::ThroughCarry(self);

    int index = self->objects.Find(object);
    if (index >= 0 && index < self->objects.count)
    {
        self->objects.Remove(index);
        int count = object->controllers.count;
        if (count <= 0)
            return;
        Controller** data = object->controllers.data;
        Controller** at = data;
        for (int i = 0; i < count; ++i, ++at)
        {
            if (*at == self)
            {
                if (i != -1 && object->controllers.count > 0)
                {
                    if (i != object->controllers.count - 1)
                        data[i] = data[count - 1];
                    --object->controllers.count;
                }
                return;
            }
        }
    }
}
