// Lazily create an entity's script instance, assigning a unique script ID first.
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

namespace EntityScript
{
struct Entity
{
    struct Methods
    {
        byte pad[0x30];
        void* (*Descriptor)(Entity*);
    }* v;
    byte pad[0x58 - 8];
    short index;
    byte gap[0x78 - 0x5a];
    const char* classname;
    byte gap2[0x238 - 0x80];
    const char* name;
    byte gap3[0x610 - 0x240];
    void* instance;
    const char* id;
};
struct VM { byte pad[0x28]; u64 next; };
struct Engine
{
    struct Methods
    {
        byte pad[0x200];
        int (*Tick)(Engine*);
    }* v;
};
struct Random
{
    struct Methods
    {
        byte pad[0x18];
        int (*Range)(Random*, int, int);
    }* v;
};
struct Setting { byte pad[0x6c]; int enabled; };
extern "C" Setting* unique_14234A888;
extern "C" VM* vm_14D4EA680;
extern "C" Engine* engine_14D4EC388;
extern "C" Random random_14241D000;
extern "C" byte pool_1657893A8[];
extern "C" void Format_14047CBE0(char*, int, const char*, ...);
extern "C" void Error_140464C60(const char*, ...);
extern "C" const char* Intern_14047BDA0(byte*, const char*);
extern "C" void* Create_141056680(VM*, void*, Entity*, int);
extern "C" const char* Name_140B61E30(Entity*);
extern "C" void Warning_1408DDC70(const char*, ...);

// Keep the shared empty string and null result in separate registers in MSVC.
template<class T> static FORCEINLINE T* Ptr(T* p)
{
    u64 address;
    _addcarry_u64(0, 0, (u64)p, &address);
    return (T*)address;
}
static FORCEINLINE const char* MakeId(Entity* self, const char* empty)
{
    char key[1024];
    if (unique_14234A888->enabled)
    {
        const char* text = self->name ? self->name : self->classname ? self->classname : empty;
        VM* vm = vm_14D4EA680;
        if (s64(strlen(text)) + 41 <= 1024)
        {
            u64 serial = vm->next++;
            Format_14047CBE0(key, sizeof(key), "%x%x%llx_%s", random_14241D000.v->Range(&random_14241D000, 0, 4095),
                             engine_14D4EC388->v->Tick(engine_14D4EC388), serial, text);
        }
        else
        {
            Error_140464C60("GenerateUniqueKey: buffer too small");
            return (const char*)_mm_cvtsi128_si64(_mm_cvtsi64_si128(0));
        }
    }
    else
        Format_14047CBE0(key, sizeof(key), "_%d_entityScriptId", self->index != -1 ? self->index : 0);
    const char* result;
    if (*key && (result = Intern_14047BDA0(pool_1657893A8, key)) && *result)
    {
        return result;
    }
    return nullptr;
}
}
using namespace EntityScript;

// @decomp va=0x140b5eb70 symbol=GetScriptInstance_140B5EB70 status=matched name=CBaseEntity__GetScriptInstance subsys=server_and_world
extern "C" DECOMP_NOINLINE void* GetScriptInstance_140B5EB70(Entity* self)
{
    const char* empty = Ptr("");
    if (!self->instance)
    {
        if (!self->id)
            self->id = MakeId(self, empty);
        self->instance = Create_141056680(vm_14D4EA680, self->v->Descriptor(self), self, 0xa400000);
    }
    if (!self->instance)
    {
        const char* classname = self->classname ? self->classname : empty;
        Warning_1408DDC70("Failed to CreateScriptInstance for %s:%s.  Check log for script errors in the class's constructor.\n", Name_140B61E30(self), classname);
    }
    return self->instance;
}
