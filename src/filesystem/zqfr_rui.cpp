// RUI: script binding that creates an RUI instance from an asset name.
#include "tier0/platform.h"

namespace
{
struct Ref
{
    virtual void Reserved() = 0;
    virtual void Release() = 0;
    u32 refs;
};
struct Value
{
    u32 type, padding;
    union { Ref* ref; int integer; float number; };

    FORCEINLINE int Int() const
    {
        return type == 0x05000002 ? integer : static_cast<int>(number);
    }

    FORCEINLINE const char* Text() const
    {
        return reinterpret_cast<const char*>(ref) + 0x40;
    }
};
struct VM
{
    u8 pad[0x58];
    Value* args;
};

extern "C" void SQVM_Throw_14109AED0(VM*, Value*, Value*);
extern "C" void SQVM_RaiseError(VM*, const char*, ...);
extern "C" int* GetRuiTarget_140720DC0(VM*, int);
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" void* FindRuiAsset_140720EA0(const char*);
extern "C" int CreateRui_140720FC0(void*, u8, short, int, int);
extern "C" void sq_pushuserpointer(VM*, void*);

static FORCEINLINE const char* AssetArgument(VM* vm)
{
    const char* result = "";
    Value* arg = &vm->args[1];
    if (u32(arg->type) != 0x08000400)
    {
        Value tmp;
        tmp.type = 0x01000001;
        tmp.padding = 0;
        tmp.ref = nullptr;
        SQVM_Throw_14109AED0(vm, arg, &tmp);
        SQVM_RaiseError(vm, "wrong argument type, expected '%s' got '%.50s'", "asset", tmp.Text());
        if ((tmp.type & 0x08000000) && --tmp.ref->refs == 0)
            tmp.ref->Release();
    }
    else
        result = arg->Text();
    return result;
}
}

// @decomp va=0x140721340 symbol=ScriptCreateRui status=cleaned name=ScriptCreateRui subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int ScriptCreateRui(VM* vm)
{
    const char* name = AssetArgument(vm);
    int* target = GetRuiTarget_140720DC0(vm, 2);
    if (!target)
        return -1;
    int group = vm->args[3].Int();
    if (unsigned(group) >= 8)
    {
        ScriptError_1408DDB70("Draw group \"%i\" must be one of RUI_DRAW_WORLD, RUI_DRAW_VIEW_MODEL, RUI_DRAW_COCKPIT, RUI_DRAW_HUD, RUI_DRAW_POSTEFFECTS", group);
        return -1;
    }
    int sortKey = vm->args[4].Int();
    if (unsigned(sortKey) + 32768u > 65535u)
    {
        ScriptError_1408DDB70("Sort key \"%i\" isn't in the range [%i, %i]", sortKey, -32768, 32767);
        return -1;
    }
    void* asset = FindRuiAsset_140720EA0(name);
    if (!asset)
        return -1;
    int result = CreateRui_140720FC0(asset, u8(group), short(sortKey), *target, 0);
    if (result == -1)
        return -1;
    sq_pushuserpointer(vm, reinterpret_cast<void*>(unsigned(result)));
    return 1;
}
