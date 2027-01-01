#include "vscript/script_type_names.h"
#include <intrin.h>
#include "tier0/platform.h"
#include <cstring>

namespace
{
struct ScriptObject
{
    s32 type;
    union
    {
        u32 flags;
        float vectorX;
    };
    union
    {
        const void* pointer;
        u64 address;
        int integer;
        float number;
        struct { float vectorY; float vectorZ; };
    };
};
struct Context
{
    byte reserved[0x4428];
    void* nameLookup;
};
struct Describable
{
    struct Methods
    {
        void* reserved[4];
        int (*Describe)(const Describable*, char*, int, int, int);
    }* methods;
};
struct NamedInstance
{
    byte reserved[0x50];
    const void* name;
};

extern "C" int Format_14047CBE0(char*, ptrdiff_t, const char*, ...);
static DECOMP_NOINLINE const char* SQ_IdType2NameS1_140B2BD50(s32 type)
{
    return ScriptNative::TypeName(type);
}
extern "C" const char* ResolveEntityName_141058AC0(void*, const void*);
}

// @decomp va=0x140b2bee0 symbol=DescribeSQObject status=cleaned name=DescribeSQObject subsys=vscript
extern "C" DECOMP_NOINLINE int DescribeSQObject(Context* context, const ScriptObject* object,
    char* out, int capacity, int maxDepth, int depth)
{
    const int currentDepth = _mm_cvtsi128_si32(_mm_cvtsi32_si128(depth));
    const int depthLimit = maxDepth;
    if (currentDepth >= depthLimit)
        return Format_14047CBE0(out, capacity, "...");

    const int type = object->type;
    switch (type)
    {
    case 0:
        return Format_14047CBE0(out, capacity, "unknown");
    case 0x800:
        return Format_14047CBE0(out, capacity, "/*userpointer*/ 0x%llx", object->address);
    case 0x40000:
        return Format_14047CBE0(out, capacity, "<%g, %g, %g>",
            static_cast<double>(object->vectorX), static_cast<double>(object->vectorY), static_cast<double>(object->vectorZ));
    case 0x1000001:
        return Format_14047CBE0(out, capacity, "null");
    case 0x1000008:
        return Format_14047CBE0(out, capacity, object->integer ? "true" : "false");
    case 0x4000000:
        return Format_14047CBE0(out, capacity, "unknown float or int");
    case 0x5000002:
        return Format_14047CBE0(out, capacity, "%i", object->integer);
    case 0x5000004:
        return Format_14047CBE0(out, capacity, "%g", static_cast<double>(object->number));
    case 0x8000010:
    {
        const char* text = static_cast<const char*>(object->pointer) + 0x40;
        if (strlen(text) > 32)
            return Format_14047CBE0(out, capacity, "\"%.29s...\"", text);
        return Format_14047CBE0(out, capacity, "\"%s\"", text);
    }
    case 0x8000400:
    {
        const char* text = static_cast<const char*>(object->pointer) + 0x40;
        if (strlen(text) > 32)
            return Format_14047CBE0(out, capacity, "$\"%.29s...\"", text);
        return Format_14047CBE0(out, capacity, "$\"%s\"", text);
    }
    case 0xA400000:
        if (object->flags == 0)
        {
            const auto* instance = static_cast<const NamedInstance*>(object->pointer);
            const char* name = ResolveEntityName_141058AC0(context->nameLookup, instance->name);
            return Format_14047CBE0(out, capacity, "/*entity*/ (%s)", name);
        }
        // Use the instance formatter for tagged entities.
    case 0x8000040:
    case 0x8000100:
    case 0x8000200:
    case 0x8001000:
    case 0x8002000:
    case 0x8004000:
    case 0x8010000:
    case 0x8080000:
    case 0x8100000:
    case 0x8200000:
    case 0xA000020:
    case 0xA000080:
    case 0xA008000:
    {
        const auto* descr = static_cast<const Describable*>(object->pointer);
        return descr->methods->Describe(descr, out, capacity, depthLimit, currentDepth);
    }
    default:
        break;
    }
    return Format_14047CBE0(out, capacity, "/*%s*/", SQ_IdType2NameS1_140B2BD50(type));
}
