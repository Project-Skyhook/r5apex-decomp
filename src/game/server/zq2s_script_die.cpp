// @decomp-ltcg
#include "vscript/script_instance.h"

namespace
{
using namespace ScriptBinding;

struct DamageInfo { byte data[128]; };
struct Entity
{
    struct Methods
    {
        void* pad[0x210 / 8];
        void (*Killed)(Entity*, const DamageInfo&);
        void* gap[(0x368 - 0x218) / 8];
        bool (*IsProjectile)(Entity*);
        void* tail[(0x7b8 - 0x370) / 8];
        void (*Changed)(Entity*, void*);
    }* methods;
    byte pad[0x58 - 8];
    short index;
    byte gap[0x230 - 0x5a];
    int flags;
    byte pad2[0x48c - 0x234];
    int health;
    byte pad3[9];
    byte lifeState;
    byte pad4[0x638 - 0x49a];
    bool spawned;
};

extern "C" SQTypeTag entityType_1423A29D0;
extern "C" const char* GetName_140B61E30(Entity*);
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void InitDamage_140C37840(DamageInfo*);
extern "C" void FillDamage_140D067E0(Entity*, int, Entity*, Entity*, Value*, DamageInfo*);

static FORCEINLINE int Count(VM* vm)
{
    return vm->top - *reinterpret_cast<int*>(vm->pad + 0x54);
}

static FORCEINLINE Entity* GetEntity(VM* vm, int index, Value& copy)
{
    copy = vm->args[index];
    return static_cast<Entity*>(CastType(vm, &copy, &entityType_1423A29D0));
}
}

extern "C" __declspec(dllexport) void* KeepDieCast(VM* vm, const Value* value, const SQTypeTag* tag)
{
    return CastType(vm, value, tag);
}

// @decomp va=0x140d064a0 symbol=ScriptDie_140D064A0 status=cleaned name=ScriptDie subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptDie_140D064A0(Entity* self, VM* vm)
{
    if ((self->flags & 1) || self->lifeState)
    {
        Error_1408DDB70("Entity already dead. Tried to kill entity %s(%d)",
                       GetName_140B61E30(self), self->index != -1 ? self->index : 0);
        return -1;
    }
    if (!self->spawned)
    {
        Error_1408DDB70("Tried to kill entity %s(%d) which has not yet spawned",
                       GetName_140B61E30(self), self->index != -1 ? self->index : 0);
        return -1;
    }
    Value arg;
    Entity* attacker = Count(vm) >= 2 ? GetEntity(vm, 1, arg) : self;
    if (attacker && attacker->methods->IsProjectile(attacker))
    {
        Error_1408DDB70("Die: passing in projectile as attacker");
        return -1;
    }
    Entity* inflictor = Count(vm) >= 3 ? GetEntity(vm, 2, arg) : attacker;
    Value* extra;
    if (Count(vm) >= 4)
    {
        arg = vm->args[3];
        extra = &arg;
    }
    else
        extra = nullptr;
    int health = _mm_cvtsi128_si32(_mm_cvtsi32_si128(self->health));
    if (health)
    {
        self->methods->Changed(self, &self->health);
        self->health = 0;
    }
    DamageInfo info;
    InitDamage_140C37840(&info);
    FillDamage_140D067E0(self, health, attacker, inflictor, extra, &info);
    self->methods->Killed(self, info);
    return 0;
}
