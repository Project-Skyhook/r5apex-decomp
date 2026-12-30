// @decomp-flags /fp:precise
// URLLabel factory registration (vgui).
#include "tier0/platform.h"

namespace UrlLabelW5J
{
struct Allocator
{
    struct Methods
    {
        void* slot0;
        void* (*Allocate)(Allocator*, size_t);
    }* methods;
};

struct RegistryEntry { u8 pad00[0x20]; void* base; void* factory; };
struct MessageEntry  { u8 pad00[0x28]; void* base; void* factory; };
struct VariableEntry { u8 pad00[0x28]; void* base; u8 pad30[0x40]; void* factory; };

extern "C"
{
    extern Allocator* g_Allocator_14D40B538;
    extern u8 g_CURLLabelMethods_1413939E8;

    Allocator* CreateAllocator_140462930();
    void Label_Init_1404AAA00(void*, void*, void*, const char*);
    void* GetMessages_1404D4770();
    MessageEntry* FindMessages_1404D4190(void*, const char*);
    void* GetAnimations_140489E10();
    RegistryEntry* FindAnimations_140489AF0(void*, const char*);
    void* GetVariables_1404D4800();
    VariableEntry* FindVariables_1404D4540(void*, const char*);
}

static bool g_MsgReg_1696CCC64;
static bool g_AnimReg_1696CCC48;
static bool g_VarReg_1696CCC6C;

extern "C" const char* Panel_GetName_14050b780(void*);

struct CURLLabel
{
    void* methods;
    u8    pad08[0x318];
    u64   q320;
    u32   d328;
    u8    b32c;
    u8    pad32d[3];

    static CURLLabel* Factory();

    FORCEINLINE CURLLabel* Init()
    {
        Label_Init_1404AAA00(this, nullptr, nullptr, "URLLabel");
        this->methods = &g_CURLLabelMethods_1413939E8;

        if (!g_MsgReg_1696CCC64)
        {
            g_MsgReg_1696CCC64 = true;
            auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "URLLabel");
            entry->factory = reinterpret_cast<void*>(&Panel_GetName_14050b780);
            entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Label");
        }

        if (!g_AnimReg_1696CCC48)
        {
            g_AnimReg_1696CCC48 = true;
            auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "URLLabel");
            entry->factory = reinterpret_cast<void*>(&Panel_GetName_14050b780);
            entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Label");
        }

        if (!g_VarReg_1696CCC6C)
        {
            g_VarReg_1696CCC6C = true;
            auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "URLLabel");
            entry->factory = reinterpret_cast<void*>(&Panel_GetName_14050b780);
            entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Label");
        }

        q320 = 0;
        b32c = 0;
        d328 = 0;
        return this;
    }
};

// @decomp va=0x14050b790 size=358 symbol=?Factory@CURLLabel@UrlLabelW5J@@SAPEAU12@XZ status=cleaned name=sub_14050b790 subsys=vgui_and_input
DECOMP_NOINLINE CURLLabel* CURLLabel::Factory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    CURLLabel* self = static_cast<CURLLabel*>(g_Allocator_14D40B538->methods->Allocate(g_Allocator_14D40B538, 0x330));
    return self ? self->Init() : nullptr;
}
} // namespace UrlLabelW5J
