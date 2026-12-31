#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Bindings
{
    size_t count;
    const char** labels;
};
extern "C" Bindings* g_Keyboard_14B37C520;
extern "C" Bindings* g_Gamepad_14B37C830;
extern "C" Bindings* g_Alternate_14B37C860;
extern "C" int g_LastDevice_1427D7BC8;
extern "C" const char* Find_14119E548(const char*, const char*);
extern "C" const char* Format_140437B60(const char*, ...);
struct StringAllocator;
extern "C" char* AllocStrDup_1401DBDC0(const char*, StringAllocator*);
extern "C" const char* Rui_DecorateKeyPrompt(const char*, void*, bool);
}

// @decomp va=0x14023f550 symbol=KeyLabel_14023F550 status=cleaned name=sub_14023f550 subsys=engine_core
extern "C" DECOMP_NOINLINE const char* KeyLabel_14023F550(unsigned key, int device, size_t capacity)
{
    if (key <= 107)
    {
        const char* label = g_Keyboard_14B37C520->labels[key];
        Find_14119E548(label, "%$");
        if (!Find_14119E548(label, "%@"))
        {
            const char* text = Format_140437B60("%s%s%s", "%<%%$rui/borders/key_border%", label, "%>%");
            const char* copy = AllocStrDup_1401DBDC0(text, reinterpret_cast<StringAllocator*>(capacity));
            if (copy)
                label = copy;
        }
        return label;
    }
    if (key <= 114)
    {
        const char* label = g_Keyboard_14B37C520->labels[key];
        return Rui_DecorateKeyPrompt(label, reinterpret_cast<void*>(capacity), false);
    }

    if (!device)
        device = g_LastDevice_1427D7BC8;
    else
        g_LastDevice_1427D7BC8 = device;
    Bindings* bindings = g_Alternate_14B37C860;
    if (device != 2)
    {
        _ReadWriteBarrier();
        bindings = g_Gamepad_14B37C830;
    }
    const char** labels = bindings->labels;
    key -= 115;
    if (key < 128)
    {
        const char* label = labels[key % 32];
        return Rui_DecorateKeyPrompt(label, reinterpret_cast<void*>(capacity), false);
    }
    key -= 128;
    key = static_cast<unsigned>(static_cast<int>(static_cast<unsigned>(key)));
    if (key < 16)
        key = 32 + key % 4;
    else
    {
        key -= 16;
        if (key < 48)
        {
            const int usedRows = static_cast<int>(key / 12);
            const int remainingRows = 3 - IndexOps::ThroughCarry(usedRows);
            key += remainingRows * 12;
        }
        else
            key = 48 + key % 2;
    }
    return Rui_DecorateKeyPrompt(labels[key], reinterpret_cast<void*>(capacity), false);
}
