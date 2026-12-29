#include "vscript/script_numeric.h"
using namespace ScriptNumeric;

namespace {
extern "C" void Apply_140986330(void*, int, int, int, int, float, float, int);

static FORCEINLINE void Read(const Value& arg, int& value)
{
    if (arg.type & 0x4000000)
        value = arg.type == 0x5000004 ? int(arg.number) : arg.integer;
}

static FORCEINLINE void Read(const Value& arg, float& value)
{
    if (arg.type & 0x4000000)
        value = arg.type == 0x5000002 ? float(arg.integer) : arg.number;
}

static FORCEINLINE void Pop(VM* vm)
{
    auto& value = vm->stack[--vm->top];
    auto type = value.type;
    value.tag = 0x1000001;
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(type & 0x8000000)))
    {
        auto old = value.object;
        value.object = nullptr;
        if (!--old->refs)
            old->Release();
    }
    else
        value.object = nullptr;
}
}

// @decomp va=0x140985E20 symbol=Hud_Apply_140985E20 status=cleaned name=HudWidget::ScriptApplySingle subsys=hud_and_rui
extern "C" int Hud_Apply_140985E20(void* self, VM* vm)
{
    // The binding takes four integers, one float and an optional mode.
    int a, b, c, d;
    float x;
    int mode = 0;
    Read(vm->args[1], a);
    Read(vm->args[2], b);
    Read(vm->args[3], c);
    Read(vm->args[4], d);
    Read(vm->args[5], x);
    if (int(vm->top) - *reinterpret_cast<int*>(vm->pad + 0x54) >= 7)
    {
        Read(vm->args[6], mode);
        Pop(vm);
    }
    Apply_140986330(self, a, b, c, d, x, 0.0f, mode);
    return 0;
}
