#include "tier0/platform.h"
#include <string.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: C_ColorCorrection::vfunc_1, C_CombatWeaponClone::vfunc_1, and 1 more.
// ---------------------------------------------------------------------------

namespace
{
struct Entity
{
    void* vtable[6];
};

struct EntityList
{
    Entity** entries;
    byte pad[16];
    int count;

    FORCEINLINE int Find(Entity* item)
    {
        int index = 0;
        if (index >= count)
            return -1;
        Entity** iter = entries;
        for (; index < count; ++index, ++iter)
            if (*iter == item)
                return index;
        return -1;
    }

    FORCEINLINE void Remove(Entity* item, bool fromEnd = false)
    {
        int index = Find(item);
        if (index != -1 && count > 0)
        {
            if (index != count - 1)
                memcpy(&entries[index], fromEnd ? entries + count - 1 : &entries[count - 1], sizeof(Entity*));
            --count;
        }
    }
};

struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void DeleteSized_1401B3280(void*, size_t);
extern "C" void DestroyBase_140616890(Entity*);
extern "C" void DestroyAnimating_1405EB920(Entity*);
extern "C" void RemoveGib_1407D76A0(Entity*);
extern "C" void RemoveCorrection_1405AB110(void*, void*);
extern "C" byte g_Manager_141F11FD0[];
extern "C" EntityList g_Corrections_141F12200;
extern "C" EntityList g_Clones_16434DB88;
struct GibList
{
    int count;
    Entity* entries[1];
};
extern "C" GibList g_Gibs_16434DCE0;

FORCEINLINE void FreeEntity(Entity* entity, unsigned flags, size_t size)
{
    if (flags & 1)
    {
        if (!(flags & 4))
        {
            if (!g_Allocator_14D40B538)
                g_Allocator_14D40B538 = CreateAllocator_140462930();
            g_Allocator_14D40B538->Free(entity);
        }
        else
            DeleteSized_1401B3280(entity, size);
    }
}

extern "C" byte VTable_1413D4FE8[];
extern "C" byte VTable_1413DB410[];
extern "C" byte VTable_1413D6C68[];
extern "C" byte VTable_1413DB1B8[];
extern "C" byte VTable_1413DC738[];
extern "C" byte VTable_1413DFB70[];
extern "C" byte VTable_1413CB608[];
extern "C" byte VTable_1413CBFF0[];
extern "C" byte VTable_1413CB798[];
extern "C" byte VTable_1413D84C8[];
extern "C" byte VTable_1413CF218[];
extern "C" byte VTable_1413CDBE8[];
extern "C" byte VTable_1413E4A68[];
extern "C" byte VTable_1413D5FC0[];
extern "C" byte VTable_1413D7128[];
}

// @decomp va=0x14062c0b0 symbol=C_ColorCorrection_Destroy status=cleaned name=C_ColorCorrection::vfunc_1 subsys=client_entities
extern "C" Entity* C_ColorCorrection_Destroy(Entity* self, unsigned flags)
{
    self->vtable[0] = VTable_1413D4FE8;
    self->vtable[2] = VTable_1413DB410;
    self->vtable[3] = VTable_1413D6C68;
    self->vtable[4] = VTable_1413DB1B8;
    self->vtable[5] = VTable_1413DC738;
    void* handle = *reinterpret_cast<void**>(reinterpret_cast<byte*>(self) + 0xB48);
    RemoveCorrection_1405AB110(g_Manager_141F11FD0, handle);
    g_Corrections_141F12200.Remove(self, true);
    DestroyBase_140616890(self);
    FreeEntity(self, flags, 0xB80);
    return self;
}

// @decomp va=0x14062cb10 symbol=C_CombatWeaponClone_Destroy status=cleaned name=C_CombatWeaponClone::vfunc_1 subsys=client_entities
extern "C" Entity* C_CombatWeaponClone_Destroy(Entity* self, unsigned flags)
{
    self->vtable[0] = VTable_1413DFB70;
    self->vtable[2] = VTable_1413CB608;
    self->vtable[3] = VTable_1413CBFF0;
    self->vtable[4] = VTable_1413CB798;
    self->vtable[5] = VTable_1413D84C8;
    byte* owner = *reinterpret_cast<byte**>(reinterpret_cast<byte*>(self) + 0x1338);
    *reinterpret_cast<Entity**>(owner + 0x2A80) = nullptr;
    g_Clones_16434DB88.Remove(self);
    DestroyAnimating_1405EB920(self);
    FreeEntity(self, flags, 0x13C0);
    return self;
}

// @decomp va=0x14063bfe0 symbol=C_Gib_Destroy status=cleaned name=C_Gib::vfunc_1 subsys=client_entities
extern "C" Entity* C_Gib_Destroy(Entity* self, unsigned flags)
{
    self->vtable[0] = VTable_1413CF218;
    self->vtable[2] = VTable_1413CDBE8;
    self->vtable[3] = VTable_1413E4A68;
    self->vtable[4] = VTable_1413D5FC0;
    self->vtable[5] = VTable_1413D7128;
    RemoveGib_1407D76A0(self);
    if (reinterpret_cast<byte*>(self)[0x184])
    {
        for (int i = 0; i < g_Gibs_16434DCE0.count; ++i)
        {
            if (g_Gibs_16434DCE0.entries[i] == self)
            {
                g_Gibs_16434DCE0.entries[i] = nullptr;
                if (i == g_Gibs_16434DCE0.count - 1)
                    --g_Gibs_16434DCE0.count;
                break;
            }
        }
    }
    DestroyAnimating_1405EB920(self);
    FreeEntity(self, flags, 0x1300);
    return self;
}
