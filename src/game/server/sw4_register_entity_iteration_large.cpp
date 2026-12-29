// Server entity iteration registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"

namespace EntityIterationScript
{
struct Arguments
{
    int* memory;
    s64 capacity;
    s64 growth;
    int count;
    ~Arguments();
};

struct Entry
{
    const char* name;
    const char* native;
    const char* help;
    const char* returnType;
    const char* params;
    byte flags = 1;
    byte optional;
    int paramCount;
    void* signature;
    int code;
    int type = 33;
    Arguments args;
    void (*callback)();
};

extern "C" void* g_ServerVM_14D4EA680;
extern "C" void Reserve_140317430(Arguments*, s64);
extern "C" void Grow_1401E9C50(Arguments*, s64);
extern "C" void Register_141058EA0(void*, Entry*, void*, bool, bool);

static FORCEINLINE void Append(Arguments& args, int value)
{
    int index = args.count;
    s64 extra = s64(index + 1) - args.capacity;
    if (extra > 0)
        Grow_1401E9C50(&args, extra);
    args.count++;
    args.memory[index] = value;
}
}

extern "C" void Constant_1410572A0(void*, const char*, int);
extern "C" void Callback_140E64F40();
extern "C" void Callback_140E64E90();
extern "C" void Callback_140E64E30();
extern "C" void Callback_140E64DD0();
extern "C" void Callback_140E64C70();
extern "C" void Callback_140E5DC30();
extern "C" void Callback_140E5DCA0();
extern "C" void Callback_140E64BF0();
extern "C" void Callback_140E64B60();
extern "C" void Callback_140E64AD0();
extern "C" void Callback_140E649E0();
extern "C" void Callback_140E648E0();
extern "C" void Callback_140E64860();
extern "C" void Callback_140E647C0();
extern "C" void Callback_140E64740();
extern "C" void Callback_140E646A0();

// @decomp va=0x140e40530 symbol=RegisterEntityIteration_140E40530 status=cleaned name=RegisterEntityIteration subsys=server_and_world
extern "C" DECOMP_NOINLINE void RegisterEntityIteration_140E40530()
{
    using namespace EntityIterationScript;
    void* vm = g_ServerVM_14D4EA680;
    {
        static Entry entry;
        entry.type = 13;
        entry.args.count = 0;
        entry.help = "Begin an iteration over the list of entities";
        entry.name = "Entities_First";
        entry.native = "Entities_First";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.callback = Callback_140E64F40;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Continue an iteration over the list of entities, providing reference to a previously found entity";
        entry.name = "Entities_Next";
        entry.native = "Entities_Next";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 13;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 13);
        entry.callback = Callback_140E64E90;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Creates an entity by classname but does not spawn it.  Call DispatchSpawn( ent ) to spawn the entity into the level.";
        entry.name = "Entities_CreateByClassname";
        entry.native = "Entities_CreateByClassname";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 13;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 34);
        entry.callback = Callback_140E64E30;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "";
        entry.name = "Entities_CreateProjectileByClassname";
        entry.native = "Entities_CreateProjectileByClassname";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 13;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 34);
        Append(entry.args, 34);
        entry.callback = Callback_140E64DD0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Create an entity based on the named template.  If no template found, returns null.";
        entry.name = "Entities_CreateByTemplate";
        entry.native = "Entities_CreateByTemplate";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 13;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 34);
        entry.callback = Callback_140E64C70;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "Create zero or more entities from templates that match the given string, and return them as an array. Wildcards allowed.";
        entry.returnType = "array< entity >";
        entry.params = "string pointTemplate";
        entry.flags = 0;
        entry.name = "Entities_CreateByTemplateMultiple";
        entry.native = "Entities_CreateByTemplateMultiple";
        entry.paramCount = 0;
        entry.callback = Callback_140E5DC30;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.help = "Create zero or more entities from point-templates that match the given string, and return them as an array. Wildcards allowed.";
        entry.returnType = "array< entity >";
        entry.params = "string pointTemplate, vector origin, vector angles";
        entry.flags = 0;
        entry.name = "Entities_CreateByPointTemplates";
        entry.native = "Entities_CreateByPointTemplates";
        entry.paramCount = 0;
        entry.callback = Callback_140E5DCA0;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Find entities by class name. Pass 'null' to start an iteration, or reference to a previously found entity to continue a search";
        entry.name = "Entities_FindByClassname";
        entry.native = "Entities_FindByClassname";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 13;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 13);
        Append(entry.args, 34);
        entry.callback = Callback_140E64BF0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Find entities by name. Pass 'null' to start an iteration, or reference to a previously found entity to continue a search";
        entry.name = "Entities_FindByName";
        entry.native = "Entities_FindByName";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 13;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 13);
        Append(entry.args, 34);
        entry.callback = Callback_140E64B60;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Find entities within a radius. Pass 'null' to start an iteration, or reference to a previously found entity to continue a search";
        entry.name = "Entities_FindInSphere";
        entry.native = "Entities_FindInSphere";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 13;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 3);
        Append(entry.args, 13);
        Append(entry.args, 3);
        Append(entry.args, 1);
        entry.callback = Callback_140E64AD0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Find entities by targetname. Pass 'null' to start an iteration, or reference to a previously found entity to continue a search";
        entry.name = "Entities_FindByTarget";
        entry.native = "Entities_FindByTarget";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 13;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 13);
        Append(entry.args, 34);
        entry.callback = Callback_140E649E0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Find entities by model name. Pass 'null' to start an iteration, or reference to a previously found entity to continue a search";
        entry.name = "Entities_FindByModel";
        entry.native = "Entities_FindByModel";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 13;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 13);
        Append(entry.args, 34);
        entry.callback = Callback_140E648E0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Find entities by name nearest to a point.";
        entry.name = "Entities_FindByNameNearest";
        entry.native = "Entities_FindByNameNearest";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 13;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 3);
        Append(entry.args, 34);
        Append(entry.args, 3);
        Append(entry.args, 1);
        entry.callback = Callback_140E64860;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Find entities by name within a radius. Pass 'null' to start an iteration, or reference to a previously found entity to continue a search";
        entry.name = "Entities_FindByNameWithin";
        entry.native = "Entities_FindByNameWithin";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 13;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 4);
        Append(entry.args, 13);
        Append(entry.args, 34);
        Append(entry.args, 3);
        Append(entry.args, 1);
        entry.callback = Callback_140E647C0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Find entities by class name nearest to a point.";
        entry.name = "Entities_FindByClassnameNearest";
        entry.native = "Entities_FindByClassnameNearest";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 13;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 3);
        Append(entry.args, 34);
        Append(entry.args, 3);
        Append(entry.args, 1);
        entry.callback = Callback_140E64740;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Find entities by class name within a radius. Pass 'null' to start an iteration, or reference to a previously found entity to continue a search";
        entry.name = "Entities_FindByClassnameWithin";
        entry.native = "Entities_FindByClassnameWithin";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 13;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 4);
        Append(entry.args, 13);
        Append(entry.args, 34);
        Append(entry.args, 3);
        Append(entry.args, 1);
        entry.callback = Callback_140E646A0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
