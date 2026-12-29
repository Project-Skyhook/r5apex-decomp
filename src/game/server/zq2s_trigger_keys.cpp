// @decomp-ltcg
#include "tier0/platform.h"

namespace TriggerKeys
{

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

extern int ToInt_1411ADD80(const char*);
extern double ToDouble_1411B2F0C(const char*);
extern byte strings_1657893A8[];
extern const char* Intern_14047BDA0(void*, const char*);
extern bool ParseFilter_140E240E0(void*, void*, const char*, const char*);
static DECOMP_NOINLINE bool TriggerFilterKeyValue_140E240E0(void* sub, void* pFlag, const char* key, const char* val, s32 unused5)
{
    (void)unused5;
    return ParseFilter_140E240E0(sub, pFlag, key, val);
}

extern "C" __declspec(dllexport) DECOMP_NOINLINE bool KeepTriggerFilter(void* s, void* f, const char* k, const char* v, s32 u5)
{
    return TriggerFilterKeyValue_140E240E0(s, f, k, v, u5);
}

extern bool BaseKeyValue_140B5B2E0(byte*, const char*, const char*);
}
using namespace TriggerKeys;

// @decomp va=0x140e27040 symbol=TriggerKeyValue_140E27040 status=cleaned name=TriggerKeyValue subsys=server_and_world
extern "C" DECOMP_NOINLINE bool TriggerKeyValue_140E27040(byte* self, const char* key, const char* value)
{
    if (!Compare_140466D30(key, "triggerFilterUseNew"))
    {
        self[0xca9] = ToInt_1411ADD80(value) != 0;
    }
    else
    {
        using Setup = void (*)(byte*, byte*);
        (*reinterpret_cast<Setup**>(self))[284](self, self + 0xcb0);
        if (TriggerFilterKeyValue_140E240E0(self + 0xcb0, self + 0xcaa, key, value, 0))
            return true;

        if (!Compare_140466D30(key, "lip"))
        {
            *reinterpret_cast<float*>(self + 0xb1c) = float(ToDouble_1411B2F0C(value));
        }
        else if (!Compare_140466D30(key, "wait"))
        {
            *reinterpret_cast<float*>(self + 0xb18) = float(ToDouble_1411B2F0C(value));
        }
        else if (!Compare_140466D30(key, "master"))
        {
            const char* master = value && *value ? Intern_14047BDA0(strings_1657893A8, value) : nullptr;
            *reinterpret_cast<const char**>(self + 0xb88) = master && *master ? master : nullptr;
        }
        else if (!Compare_140466D30(key, "distance"))
        {
            *reinterpret_cast<float*>(self + 0xb14) = float(ToDouble_1411B2F0C(value));
        }
        else
            return BaseKeyValue_140B5B2E0(self, key, value);
    }
    return true;
}
