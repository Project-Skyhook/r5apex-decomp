// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include "vscript/script_numeric.h"

// --- Merged from zqui_hud_damage.cpp ---
namespace src_m0 {
// VGUI: constructs a vgui::CHudDamageIndicator control and registers its default handlers.


namespace
{
using ClassNameFn = const char* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    ClassNameFn className;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    ClassNameFn className;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    ClassNameFn className;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

struct AnimatedProperty
{
    const char* key;
    const char* field;
    const char* type;
    const char* initial;
    bool proportional;
    void (*accessor)();
};
extern "C" void AddProperty_1404A8040(Animations*, AnimatedProperty*);
static FORCEINLINE void AddProperty(bool& installed, const char* panel, const char* key,
                                    const char* field, const char* type, const char* initial,
                                    void (*accessor)())
{
    if (installed)
        return;
    installed = true;
    auto map = FindAnimations_140489AF0(GetAnimations_140489E10(), panel);
    AnimatedProperty property;
    property.key = key;
    property.field = field;
    property.type = type;
    property.initial = initial;
    property.proportional = false;
    property.accessor = accessor;
    AddProperty_1404A8040(map, &property);
}
struct Vector
{
    void* data;
    s64 capacity, grow;
    int size;
    FORCEINLINE void Init()
    {
        data = nullptr;
        capacity = 0;
        grow = 0;
        size = 0;
    }
};
struct Parent
{
    struct Methods
    {
        void* (*Handle)(Parent*);
    }* methods;
};
struct Hud
{
    struct Table
    {
        void* slots[9];
        Parent* (*GetParent)(Hud*);
    }* methods;
};
struct CHudDamageIndicator;
struct Methods
{
    void* slots[48];
    void (*SetParent)(CHudDamageIndicator*, void*);
};
struct CHudDamageIndicator
{
    Methods* methods;
    byte pad[0x2c8];
    Vector damage, grenades;
    int count;
};
extern "C" Hud* g_Hud_167F508D8;
extern "C" CHudDamageIndicator* g_Damage_1693C2A48;
extern "C" void Panel_Init_1404C1920(CHudDamageIndicator*, void*, const char*);
extern "C" Methods g_Methods_141492810;
extern "C" const char* ClassName_140974DA0();
static bool g_MessagesRegistered_1696E9C80;
static bool g_AnimationsRegistered_1696E9C60;
static bool g_VariablesRegistered_1696E9C96;
static bool g_FadeOutPercentage_1696E9C91;
extern "C" void FadeOutPercentage_140974DB0();
static bool g_Noise_1696E9C61;
extern "C" void Noise_140974DC0();
static bool g_DamageIndicator_1696E9C71;
extern "C" void DamageIndicator_140974DD0();
static bool g_GrenadeIndicator_1696E9BC8;
extern "C" void GrenadeIndicator_140974DE0();
static bool g_GrenadeIcon_1696E9BC2;
extern "C" void GrenadeIcon_140974DF0();
static bool g_LifeTime_1696E9C9F;
extern "C" void LifeTime_1404E35A0();
static bool g_DamageIndicatorSize_1696E9CA3;
extern "C" void DamageIndicatorSize_140974E00();
static bool g_GrenadeIndicatorSize_1696E9C95;
extern "C" void GrenadeIndicatorSize_140974E10();
static bool g_GrenadeIconSize_1696E9C81;
extern "C" void GrenadeIconSize_140974E20();
static bool g_GrenadeRadiusScale_1696E9C9A;
extern "C" void GrenadeRadiusScale_140974E30();
static bool g_DamageRadiusScale_1696E9C92;
extern "C" void DamageRadiusScale_140974E40();
}

// @decomp va=0x140974ea0 symbol=CHudDamageIndicator_Init_140974EA0 status=cleaned name=CHudDamageIndicator::CHudDamageIndicator subsys=hud_and_rui
extern "C" DECOMP_NOINLINE CHudDamageIndicator* CHudDamageIndicator_Init_140974EA0(CHudDamageIndicator* self)
{
    Panel_Init_1404C1920(self, nullptr, nullptr);
    self->methods = &g_Methods_141492810;
    if (!g_MessagesRegistered_1696E9C80)
    {
        g_MessagesRegistered_1696E9C80 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CHudDamageIndicator");
        entry->className = ClassName_140974DA0;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::Panel");
    }

    if (!g_AnimationsRegistered_1696E9C60)
    {
        g_AnimationsRegistered_1696E9C60 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CHudDamageIndicator");
        entry->className = ClassName_140974DA0;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::Panel");
    }

    if (!g_VariablesRegistered_1696E9C96)
    {
        g_VariablesRegistered_1696E9C96 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CHudDamageIndicator");
        entry->className = ClassName_140974DA0;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::Panel");
    }

    AddProperty(g_FadeOutPercentage_1696E9C91, "CHudDamageIndicator", "FadeOutPercentage", "m_flFadeOutPercentage", "float", "0.7", FadeOutPercentage_140974DB0);
    AddProperty(g_Noise_1696E9C61, "CHudDamageIndicator", "Noise", "m_flNoise", "float", "0.1", Noise_140974DC0);
    AddProperty(g_DamageIndicator_1696E9C71, "CHudDamageIndicator", "DamageIndicator", "m_nDamageIndicatorTextureId", "textureid", "vgui/damageindicator_3d", DamageIndicator_140974DD0);
    AddProperty(g_GrenadeIndicator_1696E9BC8, "CHudDamageIndicator", "GrenadeIndicator", "m_nGrenadeIndicatorTextureId", "textureid", "vgui/damageindicator_3d", GrenadeIndicator_140974DE0);
    AddProperty(g_GrenadeIcon_1696E9BC2, "CHudDamageIndicator", "GrenadeIcon", "m_nGrenadeIconTextureId", "textureid", "vgui/HUD/grenade_indicator", GrenadeIcon_140974DF0);
    AddProperty(g_LifeTime_1696E9C9F, "CHudDamageIndicator", "LifeTime", "m_flLifeTime", "float", "2.0", LifeTime_1404E35A0);
    AddProperty(g_DamageIndicatorSize_1696E9CA3, "CHudDamageIndicator", "DamageIndicatorSize", "m_flDamageIndicatorSize", "float", "72", DamageIndicatorSize_140974E00);
    AddProperty(g_GrenadeIndicatorSize_1696E9C95, "CHudDamageIndicator", "GrenadeIndicatorSize", "m_flGrenadeIndicatorSize", "float", "48", GrenadeIndicatorSize_140974E10);
    AddProperty(g_GrenadeIconSize_1696E9C81, "CHudDamageIndicator", "GrenadeIconSize", "m_flGrenadeIconSize", "float", "48", GrenadeIconSize_140974E20);
    AddProperty(g_GrenadeRadiusScale_1696E9C9A, "CHudDamageIndicator", "GrenadeRadiusScale", "m_flGrenadeRadiusScale", "float", "1.0", GrenadeRadiusScale_140974E30);
    AddProperty(g_DamageRadiusScale_1696E9C92, "CHudDamageIndicator", "DamageRadiusScale", "m_flDamageRadiusScale", "float", "1.0", DamageRadiusScale_140974E40);
    auto hud = g_Hud_167F508D8;
    self->damage.Init();
    self->grenades.Init();
    auto parent = hud->methods->GetParent(hud);
    auto table = self->methods;
    if (parent)
        table->SetParent(self, parent->methods->Handle(parent));
    else
        table->SetParent(self, nullptr);
    self->count = 0;
    g_Damage_1693C2A48 = self;
    return self;
}
} // namespace src_m0

// --- Merged from zqui_hud_delete.cpp ---
namespace src_m1 {
struct HudMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

static HudMemAlloc* g_pMemAlloc;
extern "C" HudMemAlloc* CreateGlobalMemAlloc();

static FORCEINLINE HudMemAlloc* GetHudMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

struct HudUtlMemory
{
    void** m_pMemory;        // +0x00
    s64 m_nCap;              // +0x08
    s64 m_nGrow;             // +0x10

    FORCEINLINE void Purge()
    {
        if (m_nGrow >= 0)
        {
            if (m_pMemory)
            {
                GetHudMemAlloc()->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nCap = 0;
        }
    }
};

struct HudUtlVector
{
    HudUtlMemory m_Memory;     // +0x00
    s32 m_Size;              // +0x18
    s32 _pad1c;              // +0x1c
};

// Calls scalar deleting destructor (vtable +0x128) on every non-null element and frees the backing array.
// @decomp va=0x140950270 symbol=UtlVec_PurgeAndDelete_140950270 status=cleaned name=CUtlVector::PurgeAndDeleteElements subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void UtlVec_PurgeAndDelete_140950270(HudUtlVector* pVec)
{
    for (s32 i = 0; i < pVec->m_Size; ++i)
    {
        void* pElem = pVec->m_Memory.m_pMemory[i];
        if (pElem)
        {
            typedef void(__fastcall* ScalarDelFn)(void*, s32);
            void** vtbl = *reinterpret_cast<void***>(pElem);
            reinterpret_cast<ScalarDelFn>(vtbl[0x128 / 8])(pElem, 1);
        }
    }
    pVec->m_Size = 0;
    pVec->m_Memory.Purge();
}
} // namespace src_m1

// --- Merged from zqui_hud_emit.cpp ---
namespace src_m2 {
using namespace ScriptNumeric;

namespace
{
extern "C" void TypeName_14109AED0(VM*, Value*, Value*);
extern "C" int Error_1410833A0(VM*, const char*, ...);
static FORCEINLINE void StringArgument(VM* vm, Value* arg, const char** text, Value& type)
{
    if (arg->type != 0x08000010)
    {
        type.tag = 0x1000001;
        type.object = reinterpret_cast<RefCounted*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(0)));
        TypeName_14109AED0(vm, arg, &type);
        Error_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", type.stringObject + 64);
        if ((type.type & 0x8000000) && --type.object->refs == 0)
            type.object->Release();
    }
    else
        *text = arg->stringObject + 64;
}

struct Entity { byte pad[0x38]; int id; };
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" Entity* Resolve_141056980(VM*, Value*, const void*);
extern "C" const byte entityType_141F30CF0[];
extern "C" const char* Name_1407DC230(Entity*);
extern "C" volatile int mode_1655B9644;
extern "C" int index_1655B9660;
extern "C" void SoundName_14095B480(const char*);
extern "C" u64 Dispatch_140956660(int);
extern "C" void PushSound_1409A7890(const char*, int, VM*, const char*, u64);
static FORCEINLINE int Emit(VM* vm)
{
    const char* function = "EmitSoundOnEntity";
    int count = int(vm->top) - *reinterpret_cast<int*>(vm->pad + 0x54);
    if (count != 2 && count - 1 != 2)
    {
        Warning_1408DDB70("%s: Wrong number of arguments (wanted %d, got %d.)\n", function, 2, count - 1);
        return -1;
    }
    Value arg;
    auto raw = _mm_loadu_ps(reinterpret_cast<const float*>(vm->args + 1));
    _mm_storeu_ps(reinterpret_cast<float*>(&arg), raw);
    Entity* entity = _mm_cvtsi128_si32(_mm_castps_si128(raw)) == 0x1000001 ? nullptr : Resolve_141056980(vm, &arg, entityType_141F30CF0);
    if (!entity)
    {
        Warning_1408DDB70("%s - null entity", function);
        return -1;
    }
    // The VM signals a type error before assigning the string on invalid input.
    const char* sound;
    StringArgument(vm, &vm->args[2], &sound, arg);
    if (!*sound)
    {
        Warning_1408DDB70("%s: Sound name was empty string! Associated entity debugName is '%s'\n", function, Name_1407DC230(entity));
        return -1;
    }
    mode_1655B9644 = 3;
    index_1655B9660 = entity->id;
    SoundName_14095B480(sound);
    PushSound_1409A7890(function, 1, vm, sound, Dispatch_140956660(1));
    return 1;
}
}

// @decomp va=0x1409b5120 symbol=Hud_Emit_1409B5120 status=cleaned name=Script::EmitSoundOnEntity subsys=hud_and_rui
extern "C" int Hud_Emit_1409B5120(VM* vm)
{
    int result = Emit(vm);
    if (vm->shared->hasError)
    {
        SQ_HandleError_141055B50(vm->shared->errorHandler, vm);
        return -1;
    }
    return result;
}
} // namespace src_m2
