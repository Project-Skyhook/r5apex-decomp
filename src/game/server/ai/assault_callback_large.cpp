// Server AI assault behavior script callback setter.
namespace AIAssault
{
struct NPC;
struct Object { unsigned type; unsigned flags; void* data; };
struct Behavior { char pad[0x98]; Object* callback; };
struct Shared { char pad[0x4050]; char objects[1]; };
struct VM { char pad[0x60]; Shared* shared; };
struct Script { void* vtable; VM* vm; };
extern Script* script_14D4EA680;
extern __declspec(noalias) bool GetBehavior_140D10580(NPC*, Behavior**);
extern const char* GetDebugName_140B61E30(NPC*);
extern void Error_1408DDB70(const char*, ...);
extern void RemoveRef_140B34440(void*, Object*);
extern void Free_14117FCF0(void*, int);
extern Object* Lookup_141055900(Script*, const char*, const char*, int);
}
using namespace AIAssault;

// @decomp va=0x140ebdf10 symbol=AI_SetAssaultCallback_140EBDF10 status=cleaned name=AI_SetAssaultCallback subsys=ai_and_nav
extern "C" __declspec(noinline) void AI_SetAssaultCallback_140EBDF10(NPC* self, const char* name)
{
    Behavior* output;
    if (!GetBehavior_140D10580(self, &output))
    {
        Error_1408DDB70("AI %s does not support assault behavior\n", GetDebugName_140B61E30(self));
        return;
    }
    Behavior* behavior = output;
    Object* old = behavior->callback;
    if (old)
    {
        if (old->type & 0x8000000)
            RemoveRef_140B34440(script_14D4EA680->vm->shared->objects, old);
        Free_14117FCF0(old, sizeof(Object));
        behavior->callback = nullptr;
    }
    if (*name)
    {
        Object* callback = Lookup_141055900(script_14D4EA680, name, "void functionref( entity )", 0);
        behavior->callback = callback;
        if (!callback)
            Error_1408DDB70("Could not find callback '%s'", name);
    }
    else
        behavior->callback = nullptr;
}
