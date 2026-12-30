// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ClientGlobals
{
    byte pad[0x28];
    float curtime;
};

struct Weapon
{
    void** vtbl;
    uint8_t pad_0008[0x90];
    uint32_t m_flags98;        // 0x98
    uint8_t pad_009c[0x1264];
    uint32_t m_hOwner1300;     // 0x1300
    float m_f1304;             // 0x1304
    uint8_t pad_1308[0x8];
    float m_f1310;             // 0x1310
    uint8_t pad_1314[0x20];
    int32_t m_i1334;           // 0x1334
    uint8_t pad_1338[0x320];
    float m_f1658;             // 0x1658
    uint8_t pad_165c[0x1c4];
    void* m_pEvent1820;        // 0x1820
    uint8_t pad_1828[0x74];
    float m_f189c;             // 0x189c
    uint8_t pad_18a0[0x4];
    int32_t m_i18a4;           // 0x18a4
    uint8_t pad_18a8[0x149];
    uint8_t m_b19f1;           // 0x19f1
    uint8_t pad_19f2[0x66];
    uint16_t m_u16_1a58;       // 0x1a58
    uint8_t pad_1a5a[0xfe];
    int32_t m_i1b58;           // 0x1b58
    uint8_t pad_1b5c[0x4c];
    float m_f1ba8;             // 0x1ba8
    uint8_t pad_1bac[0x8e0];
    uint8_t m_b248c;           // 0x248c
    uint8_t pad_248d[0x353];
    int32_t m_i27e0;           // 0x27e0
    uint8_t pad_27e4[0x1dc];
    int32_t m_i29c0;           // 0x29c0
    uint8_t pad_29c4[0x88];
    int32_t m_i2a4c;           // 0x2a4c
};

struct Context
{
    struct Methods
    {
        void (*Select)(Context*, int);
    }* methods;
};
struct Argument
{
    void* value;
    int reserved;
    int type;
};
extern "C" ClientGlobals* gpGlobals_Client_14171F448;
extern "C" int g_Slot_14171FB20;
extern "C" int g_Context_1417241EC;
extern "C" Context* g_Manager_14D415020;
extern "C" void* g_VM_14D4D9700;
extern "C" int HashThreeWords_140C40FC0(int, int, int);
extern "C" void* T13_7D9330(Weapon*);
extern "C" void ScriptCall_141055BF0(void*, void*, Argument*, int, void*, void*);
}

extern "C" void AmmoRegen_140A59C40(Weapon*);
extern "C" void Sub_140A5A210(Weapon*);

// @decomp va=0x140a5a520 size=344 symbol=CompleteWeaponTransition_140A5A520 status=cleaned subsys=weapons_and_combat
extern "C" void CompleteWeaponTransition_140A5A520(Weapon* self)
{
    if (self->m_f1658 == -2.0f)
    {
        float cur = gpGlobals_Client_14171F448->curtime;
        if ((self->m_i18a4 > 0 || (self->m_i27e0 == 0 && !self->m_b19f1)) && self->m_i2a4c > 0)
            cur = self->m_f1310;
        self->m_f1304 = cur - self->m_f189c;
        if (self->m_f1658 != -1.0f)
        {
            int32_t maxVal = self->m_i1b58 > 0 ? self->m_i1b58 : 0;
            if (self->m_i1334 == maxVal && self->m_pEvent1820)
            {
                if (g_Slot_14171FB20 != -1)
                {
                    Context* manager = g_Manager_14D415020;
                    manager->methods->Select(manager, HashThreeWords_140C40FC0(g_Slot_14171FB20, g_Context_1417241EC, 0));
                }
                Argument arg;
                void* handle = T13_7D9330(self);
                arg.type = 0x230000;
                arg.value = handle;
                ScriptCall_141055BF0(g_VM_14D4D9700, self->m_pEvent1820, &arg, 1, nullptr, nullptr);
            }
        }
        self->m_f1658 = -1.0f;
    }
    if (self->m_f1ba8 == 0.0f)
        AmmoRegen_140A59C40(self);
    else
        Sub_140A5A210(self);
}
