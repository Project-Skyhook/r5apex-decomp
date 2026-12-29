// Physics restore handler applies saved motion data to registered entities.
#include "tier1/utl_tree_ops.h"
#include <intrin.h>

namespace PhysicsRestore
{
using Tree = UtlTree::CUtlRBTree<u16, 24>;
using Node = UtlTree::RBNode<u16, 24>;
struct Vector { float x, y, z; };
struct Physics
{
    struct Methods
    {
        void* reserved[0x128 / 8];
        void (*SetTransform)(Physics*, const void*, bool);
        void* reserved130[2];
        void (*SetVelocity)(Physics*, const Vector*, const Vector*);
    }* methods;
};
struct Entity
{
    struct Methods
    {
        void* reserved[0x568 / 8];
        void (*EnablePhysics)(Entity*, bool);
    }* methods;
    byte pad[0x3b8 - 8];
    Physics* physics;
};
struct Slot
{
    Entity* entity;
    unsigned serial;
    byte pad[36];
};
struct SavedMotion
{
    unsigned version;
    unsigned handle;
    byte pad[8];
    void* physics;
    byte transform[0x30];
    Vector velocity;
    Vector angularVelocity;
};
struct Reader
{
    struct Methods
    {
        void* reserved[2];
        void (*Read)(Reader*, SavedMotion*, const void*);
        void* reserved18[2];
        void (*ReadPhysics)(Reader*);
        void* reserved30[2];
        void (*End)(Reader*);
    }* methods;
};
struct Handler
{
    byte pad[0x40];
    Tree entities;
    byte pad68[0x8];
    bool active;
    byte pad71[0x108 - 0x71];
    int remaining;
};
extern "C" Slot g_EntitySlots_14241F1A8[];
extern "C" byte g_MotionFields_141726B20[];
extern "C" Node* TreeLinks_140C8E7D0(Tree*, u16);
extern "C" void* Clear_14119FFD0(void*, int, size_t);
}

using namespace PhysicsRestore;

// @decomp va=0x140bd4880 symbol=RestoreSavedPhysics_140BD4880 status=cleaned name=CPhysSaveRestoreBlockHandler::vfunc_7 subsys=particles
extern "C" DECOMP_NOINLINE void RestoreSavedPhysics_140BD4880(Handler* self, Reader* reader, u64 = 0, u64 address = 0)
{
    if (!self->active)
        return;
    struct Frame
    {
        Entity* key;
        u64 reserved;
        SavedMotion motion;
    } frame;
    SavedMotion& motion = frame.motion;
    Clear_14119FFD0(&motion, 0, sizeof(motion));
    u64 empty = static_cast<u32>(self->remaining);
    if (static_cast<int>(empty))
    {
        int remaining = static_cast<int>(empty);
        empty = 0;
        do
        {
            self->remaining = --remaining;
            reader->methods->Read(reader, &motion, g_MotionFields_141726B20);
            reader->methods->ReadPhysics(reader);
            unsigned handle = motion.handle;
            if (handle != ~0u)
            {
                u64 scaled = static_cast<u16>(handle) * 6ULL;
                address = reinterpret_cast<u64>(g_EntitySlots_14241F1A8) + scaled * 8;
                const auto& slot = *reinterpret_cast<const Slot*>(address);
                unsigned serial = slot.serial;
                if (serial == handle >> 16 && slot.entity)
                {
                    auto& tree = self->entities;
                    _addcarry_u64(0, 0, reinterpret_cast<u64>(slot.entity), &address);
                    Entity* entity = reinterpret_cast<Entity*>(address);
                    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(serial)) != handle >> 16)
                        entity = reinterpret_cast<Entity*>(empty);
                    frame.key = entity;
                    u16 index = tree.m_Root;
                    while (index != 0xffff)
                    {
                        if (tree.m_LessFunc(&frame.key, tree.m_pElements[index].m_pad))
                            index = TreeLinks_140C8E7D0(&tree, index)->m_Left;
                        else if (tree.m_LessFunc(tree.m_pElements[index].m_pad, &frame.key))
                            index = TreeLinks_140C8E7D0(&tree, index)->m_Right;
                        else
                            break;
                    }
                    if (index != 0xffff)
                    {
                        entity->methods->EnablePhysics(entity, true);
                        if (motion.physics != reinterpret_cast<void*>(empty) && entity->physics)
                        {
                            Physics* physics = entity->physics;
                            physics->methods->SetTransform(physics, motion.transform, true);
                            physics->methods->SetVelocity(physics, &motion.velocity, &motion.angularVelocity);
                        }
                    }
                }
            }
            reader->methods->End(reader);
            remaining = self->remaining;
        } while (remaining);
    }
    self->remaining = static_cast<int>(empty) - 1;
}
