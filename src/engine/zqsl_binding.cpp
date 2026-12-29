#include "tier0/platform.h"

namespace
{
struct Abilities
{
    struct Methods
    {
        void* reserved[25];
        int (*Find)(Abilities*, int, int, const char*, int);
    }* methods;
};
extern "C" Abilities* g_Abilities_14B37C3C0;
extern "C" bool IsBinding_140241810(int, const char*, int);
extern "C" ptrdiff_t Format_14047CBE0(char*, ptrdiff_t, const char*, ...);

static FORCEINLINE int FoldLower(int character) {
    return static_cast<unsigned int>(character - 'A') <= ('Z' - 'A') ? character + ('a' - 'A') : character;
}

static FORCEINLINE int CompareName(const unsigned char* rhs, const unsigned char* lhs) {
    for (;;) {
        int left = lhs[0], right = rhs[0];
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
        left = lhs[1];
        right = rhs[1];
        lhs += 2;
        rhs += 2;
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
    }
}
}

// @decomp va=0x140241900 symbol=FindBinding_140241900 status=cleaned name=FindBinding subsys=engine_core
extern "C" DECOMP_NOINLINE bool FindBinding_140241900(const char* command, int* button, int* slot,
    int context, int occurrence, int device)
{
    if (!command)
        return false;
    if (*command == '+')
        ++command;
    int found = 0;
    for (int i = 0; i < 309; ++i)
    {
        for (int j = 0; j < 2; ++j)
        {
            if (IsBinding_140241810(i, command, j))
            {
                bool controller = unsigned(i - 115) <= 193;
                if (device < 0 || (device == 0 && !controller) || (device > 0 && controller))
                {
                    if (found == occurrence)
                    {
                        *button = i;
                        *slot = j;
                        return true;
                    }
                    ++found;
                }
            }
        }
    }
    if (g_Abilities_14B37C3C0)
    {
        int ability = -1;
        for (;;)
        {
            ability = g_Abilities_14B37C3C0->methods->Find(g_Abilities_14B37C3C0, ability + 1, context, command, 0);
            if (ability < 0)
                ability = g_Abilities_14B37C3C0->methods->Find(g_Abilities_14B37C3C0, ability + 1, context, command, 1);
            if (ability < 0)
                break;
            char name[32];
            Format_14047CBE0(name, sizeof(name), "ability %i", ability);
            if (FindBinding_140241900(name, button, slot, context, occurrence, device))
                return true;
        }
    }
    if (!CompareName((const byte*)command, (const byte*)"duck"))
        if (FindBinding_140241900("toggle_duck", button, slot, context, occurrence, device))
            return true;
    if (!CompareName((const byte*)command, (const byte*)"zoom"))
        if (FindBinding_140241900("toggle_zoom", button, slot, context, occurrence, device))
            return true;
    if (!CompareName((const byte*)command, (const byte*)"use") ||
        !CompareName((const byte*)command, (const byte*)"reload"))
        if (FindBinding_140241900("useAndReload", button, slot, context, occurrence, device))
            return true;
    if (!CompareName((const byte*)command, (const byte*)"weaponPickup") ||
        !CompareName((const byte*)command, (const byte*)"weaponCycle"))
        if (FindBinding_140241900("weaponPickupAndCycle", button, slot, context, occurrence, device))
            return true;
    return false;
}
