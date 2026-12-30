#include "vscript/script_diagnostics.h"
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>
#include "vscript/script_instance.h"
#include "vscript/script_numeric.h"

// --- Merged from ce4_team_chat.cpp ---
namespace src_u0 {
// ---------------------------------------------------------------------------
// Source Engine client entities: SendTeamChatMessage.
// ---------------------------------------------------------------------------

namespace
{
struct Engine;
struct EngineMethods
{
    void* reserved[0x860 / 8];
    bool (*CanSendChat)(Engine*, int);
    void (*SendChat)(Engine*, const char*, int, bool);
    void* reservedAfterChat[(0xa18 - 0x870) / 8];
    void (*FilterChat)(Engine*, const char*, int, int, char*, int, void*);
};

struct Engine
{
    EngineMethods* methods;
};

extern "C" Engine* g_Engine_14D415040;
extern "C" void ChatWarning_1408DDB70(const char*, ...);
}

// @decomp va=0x140772c40 symbol=SendTeamChatMessage_140772C40 status=cleaned name=SendTeamChatMessage subsys=client_entities
extern "C" DECOMP_NOINLINE void SendTeamChatMessage_140772C40(const char* message)
{
    if (!message || !*message)
    {
        ChatWarning_1408DDB70("SendTeamChatMessage: Empty or null string given.\n");
        return;
    }

    if (g_Engine_14D415040->methods->CanSendChat(g_Engine_14D415040, 1))
    {
        char filtered[256];
        filtered[0] = '\0';
        g_Engine_14D415040->methods->FilterChat(
            g_Engine_14D415040, message, 0, 0, filtered, sizeof(filtered), nullptr);
        g_Engine_14D415040->methods->SendChat(g_Engine_14D415040, filtered, 1, true);
    }
}
} // namespace src_u0

// --- Merged from ce4_texture_scroll_init_large.cpp ---
namespace src_u1 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CTextureScrollMaterialProxy::vfunc_0 (TextureScroll_Init).
// ---------------------------------------------------------------------------

namespace
{
struct Material
{
    struct Methods
    {
        void* slots[100];
        s16 (*FindVar)(Material*, const char*, const int*, int, int, int*);
    }* methods;
};
struct FloatInput
{
    byte data[24];
};
struct ScrollProxy
{
    void* methods;
    Material* material;
    s16 variable;
    int type;
    FloatInput rate, angle, scale;
};
extern "C" const char* GetString_140474AE0(void*, const char*, const char*);
extern "C" bool InitFloat_1406E74C0(FloatInput*, Material*, void*, const char*, bool, float);
}

// @decomp va=0x140747310 symbol=TextureScroll_Init_140747310 status=cleaned name=CTextureScrollMaterialProxy::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool TextureScroll_Init_140747310(ScrollProxy* proxy, Material* material, void* keys)
{
    const char* name = GetString_140474AE0(keys, "textureScrollVar", "");
    if (!name)
        return false;
    int types[] = { 2, 3, 6 };
    proxy->variable = material->methods->FindVar(material, name, types, 3, 0, &proxy->type);
    if (proxy->variable == -1)
        return false;
    InitFloat_1406E74C0(&proxy->rate, material, keys, "textureScrollRate", true, 1.0f);
    InitFloat_1406E74C0(&proxy->angle, material, keys, "textureScrollAngle", true, 0.0f);
    InitFloat_1406E74C0(&proxy->scale, material, keys, "textureScale", true, 1.0f);
    proxy->material = material;
    return true;
}
} // namespace src_u1

// --- Merged from ce4_texture_transform_init_large.cpp ---
namespace src_u2 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CTextureTransformProxy::vfunc_0 (TextureTransform_Init).
// ---------------------------------------------------------------------------

namespace
{
struct Material
{
    struct Methods
    {
        void* slots[99];
        u16 (*FindVar)(Material*, const char*, int, int);
    }* methods;
};
struct TextureTransformProxy
{
    byte base[32];
    u16 center, scale, rotate, translate;
};

extern "C" const char* GetString_140474AE0(void*, const char*, const char*);
extern "C" bool InitResult_1406E7860(TextureTransformProxy*, Material*, void*, int);

static FORCEINLINE void InitVar(Material* material, void* keys, const char* name, int type, u16& index)
{
    const char* var = GetString_140474AE0(keys, name, "");
    if (var && *var)
        index = material->methods->FindVar(material, var, type, 1);
}
}

// @decomp va=0x140723180 symbol=TextureTransform_Init_140723180 status=cleaned name=CTextureTransformProxy::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool TextureTransform_Init_140723180(TextureTransformProxy* proxy, Material* material, void* keys)
{
    proxy->center = proxy->scale = proxy->rotate = proxy->translate = 0xffff;
    InitVar(material, keys, "centerVar", 2, proxy->center);
    InitVar(material, keys, "scaleVar", 2, proxy->scale);
    InitVar(material, keys, "rotateVar", 1, proxy->rotate);
    InitVar(material, keys, "translateVar", 2, proxy->translate);
    return InitResult_1406E7860(proxy, material, keys, 6);
}
} // namespace src_u2

// --- Merged from ce4_video_media_path.cpp ---
namespace src_u3 {
// ---------------------------------------------------------------------------
// Source Engine client entities: BuildVideoMediaPath.
// ---------------------------------------------------------------------------

extern "C" char* CopyPath_1411BD6D0(char*, const char*, size_t);
extern "C" char* AppendPath_1411C1A80(char*, const char*, size_t);
extern "C" void* CopyPathBytes_14119E100(void*, const void*, size_t);

namespace
{
constexpr ptrdiff_t PathCapacity = 260;

static __forceinline void CopyPath(char* output, const char* source)
{
    if (output != source)
    {
        CopyPath_1411BD6D0(output, source, PathCapacity);
        output[PathCapacity - 1] = '\0';
    }
}

static __forceinline void AppendPath(char* output, const char* source, size_t length = 0)
{
    const size_t prefix = strlen(output);
    if (!length)
        length = strlen(source);
    if (prefix + length >= PathCapacity)
        length = PathCapacity - _mm_cvtsi128_si64(_mm_cvtsi64_si128(prefix)) - 1;
    if (length)
        AppendPath_1411C1A80(output, source, length)[PathCapacity - 1] = '\0';
}
}

// @decomp va=0x140752100 symbol=BuildVideoMediaPath_140752100 status=cleaned name=BuildVideoMediaPath subsys=client_entities
extern "C" DECOMP_NOINLINE void BuildVideoMediaPath_140752100(const char* path, char* output)
{
    CopyPath_1411BD6D0(output, "media/", PathCapacity);
    output[PathCapacity - 1] = '\0';

    char stem[PathCapacity];
    ptrdiff_t length = strlen(path) - 1;
    while (length > 0 && path[length] != '.' && path[length] != '/' && path[length] != '\\')
        --length;
    if (length > 0 && path[length] != '\\' && path[length] != '/' && length < PathCapacity)
    {
        const ptrdiff_t count = length < PathCapacity - 1 ? length : PathCapacity - 1;
        if (stem != path)
            CopyPathBytes_14119E100(stem, path, count);
        stem[count] = '\0';
    }
    else
    {
        CopyPath(stem, path);
    }

    AppendPath(output, stem);
    AppendPath(output, ".bik", 4);
}
} // namespace src_u3

// --- Merged from ce4_video_options_panel.cpp ---
namespace src_u4 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CreateVideoOptionsPanel.
// ---------------------------------------------------------------------------

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*GetHandle)(Panel*);
        void* reservedBeforeParent[0x170 / 8 - 1];
        Panel* (*GetParent)(Panel*);
        void* reservedBeforeVisibility[(0x248 - 0x178) / 8];
        void (*SetVisible)(Panel*, int);
        void* reservedBeforeLoad[(0x778 - 0x250) / 8];
        void (*LoadControlSettings)(Panel*, const char*, void*, void*, void*);
    }* methods;
};

struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
    }* methods;
};

struct Input
{
    struct Methods
    {
        void* reserved[0x108 / 8];
        void (*SetContext)(Input*, void*);
    }* methods;
};

struct PanelReference
{
    byte reserved[0x30];
    void* scriptValue;
};
}

extern "C" byte g_PanelType_1428825B0;
extern "C" byte g_ScriptMenuType_14288BCF0;
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Input* g_Input_14D40B3C0;
extern "C" void* g_Panels_14D423B18;
extern "C" Panel* GetPanel_1407861B0(void*);
extern "C" void ReportScriptError_1408DDB70(const char*);
extern "C" Panel* DynamicCast_14119FA5C(Panel*, int, const void*, const void*, int);
extern "C" Allocator* InitAllocator_140462930();
extern "C" Panel* ConstructVideoOptions_1409A9D30(void*, Panel*, const char*);
extern "C" void MakePopup_1404C3700(Panel*);
extern "C" PanelReference* FindPanelReference_14098E380(void*, Panel*);

static __forceinline Panel* AsScriptMenu(Panel* parent)
{
    return DynamicCast_14119FA5C(parent, 0, &g_PanelType_1428825B0, &g_ScriptMenuType_14288BCF0, 0);
}

// @decomp va=0x1407864a0 symbol=CreateVideoOptionsPanel_1407864A0 status=cleaned name=CreateVideoOptionsPanel subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateVideoOptionsPanel_1407864A0(void* value, const char* name, const char* resource)
{
    Panel* panel = GetPanel_1407861B0(value);
    if (!panel)
    {
        ReportScriptError_1408DDB70("Argument is not a panel");
        return nullptr;
    }

    Panel* parent = panel->methods->GetParent(panel);
    while (parent && !AsScriptMenu(parent))
        parent = parent->methods->GetParent(parent);

    Panel* menu = AsScriptMenu(parent);
    if (!menu)
    {
        ReportScriptError_1408DDB70("VideoOptionsPanel must be a descendent of a ScriptMenu panel");
        return nullptr;
    }

    Allocator* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = InitAllocator_140462930();
    void* memory = allocator->methods->Alloc(allocator, 0x7b0);
    Panel* options = memory ? ConstructVideoOptions_1409A9D30(memory, panel, name) : nullptr;
    if (!options)
        return nullptr;

    Input* input = g_Input_14D40B3C0;
    input->methods->SetContext(input, menu->methods->GetHandle(menu));
    options->methods->LoadControlSettings(options, resource, nullptr, nullptr, nullptr);
    options->methods->SetVisible(options, true);
    MakePopup_1404C3700(options);
    input = g_Input_14D40B3C0;
    input->methods->SetContext(input, nullptr);

    PanelReference* reference = FindPanelReference_14098E380(g_Panels_14D423B18, options);
    return reference ? reference->scriptValue : nullptr;
}

extern "C" Panel* ConstructKeyBinding_14099F3A0(void*, Panel*, const char*);

// @decomp va=0x140786340 symbol=CreateKeyBindingPanel_140786340 status=cleaned name=CreateKeyBindingPanel subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreateKeyBindingPanel_140786340(void* value, const char* name, const char* resource)
{
    Panel* panel = GetPanel_1407861B0(value);
    if (!panel)
    {
        DevWarning_8ddb70("Argument is not a panel");
        return nullptr;
    }

    Panel* menu = panel->methods->GetParent(panel);
    if (!menu)
    {
        DevWarning_8ddb70("Owner menu for KeyBindingPanel is NULL");
        return nullptr;
    }

    Allocator* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = InitAllocator_140462930();
    void* memory = allocator->methods->Alloc(allocator, 0xc08);
    Panel* options = memory ? ConstructKeyBinding_14099F3A0(memory, panel, name) : nullptr;
    if (!options)
        return nullptr;

    Input* input = g_Input_14D40B3C0;
    input->methods->SetContext(input, menu->methods->GetHandle(menu));
    options->methods->LoadControlSettings(options, resource, nullptr, nullptr, nullptr);
    options->methods->SetVisible(options, true);
    MakePopup_1404C3700(options);
    input = g_Input_14D40B3C0;
    input->methods->SetContext(input, nullptr);

    PanelReference* reference = FindPanelReference_14098E380(g_Panels_14D423B18, options);
    return reference ? reference->scriptValue : nullptr;
}
} // namespace src_u4

// --- Merged from ce4_view_beams_clear.cpp ---
namespace src_u5 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CViewRenderBeams::vfunc_2, CViewRenderBeams::vfunc_23, and 1 more.
// ---------------------------------------------------------------------------

namespace
{
struct Beam
{
    struct Methods
    {
        void* reserved;
        void (*Destroy)(Beam*, unsigned);
    }* methods;
    byte reserved[0x40];
    Beam* next;
};

struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
    }* methods;
};

static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

struct Trail
{
    Trail* next;
    byte reserved[0x20];

    static FORCEINLINE void* operator new[](size_t size)
    {
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateAllocator_140462930();
        return allocator->methods->Alloc(allocator, size);
    }
};

struct ViewRenderBeams
{
    struct Methods
    {
        void* reserved[2];
        void (*Clear)(ViewRenderBeams*);
    }* methods;
    Beam* active;
    Beam* free;
    int count;
    Trail* trails;
    Trail* usedTrails;
    Trail* freeTrails;
    int trailCapacity;
};

extern "C" ViewRenderBeams::Methods g_ViewRenderBeamsMethods_141428870;
struct CommandLine
{
    struct Methods
    {
        void* slots[8];
        int (*GetParmValue)(CommandLine*, const char*, int);
    }* methods;
};

extern "C" bool g_CommandLineReady_167208B0D;
extern "C" CommandLine g_CommandLine_141F07600;
extern "C" void SizedDelete_14117FCF0(void*, size_t);

static FORCEINLINE void DeleteBeams(Beam*& head)
{
    Beam* beam = head;
    while (beam)
    {
        Beam* next = beam->next;
        beam->methods->Destroy(beam, 1);
        head = next;
        beam = next;
    }
}

static FORCEINLINE void ReleaseBeams(ViewRenderBeams* beams)
{
    DeleteBeams(beams->active);
    DeleteBeams(beams->free);
    beams->count = 0;
    if (beams->trailCapacity)
    {
        beams->freeTrails = beams->trails;
        beams->usedTrails = nullptr;
        for (int i = 0; i < beams->trailCapacity; ++i)
            beams->trails[i].next = &beams->trails[i + 1];
        beams->trails[beams->trailCapacity - 1].next = nullptr;
    }
}
}

// @decomp va=0x140769fa0 symbol=ViewRenderBeams_Clear_140769FA0 status=cleaned name=CViewRenderBeams::vfunc_2 subsys=client_entities
extern "C" DECOMP_NOINLINE void ViewRenderBeams_Clear_140769FA0(ViewRenderBeams* beams)
{
    ReleaseBeams(beams);
}

// @decomp va=0x140769df0 symbol=ViewRenderBeams_Destroy_140769DF0 status=cleaned name=CViewRenderBeams::vfunc_23 subsys=client_entities
extern "C" DECOMP_NOINLINE ViewRenderBeams* ViewRenderBeams_Destroy_140769DF0(ViewRenderBeams* beams, unsigned flags)
{
    beams->methods = &g_ViewRenderBeamsMethods_141428870;
    ReleaseBeams(beams);
    if (flags & 1)
        SizedDelete_14117FCF0(beams, 0x40);
    return beams;
}

// @decomp va=0x140769ef0 symbol=ViewRenderBeams_Init_140769EF0 status=cleaned name=CViewRenderBeams::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void ViewRenderBeams_Init_140769EF0(ViewRenderBeams* beams)
{
    CommandLine* commandLine = &g_CommandLine_141F07600;
    if (!g_CommandLineReady_167208B0D)
        commandLine = nullptr;
    const int requested = commandLine->methods->GetParmValue(commandLine, "-particles", -1);
    int limit;
    if (requested >= 0)
        limit = requested > 512 ? requested : 512;
    else
        limit = 2048;
    beams->trailCapacity = limit;
    beams->trails = new Trail[limit];
    beams->methods->Clear(beams);
}
} // namespace src_u5

// --- Merged from ce4_view_beams_origin.cpp ---
namespace src_u6 {
// ---------------------------------------------------------------------------
// Source Engine client entities: Beam_t::vfunc_24 (Beam_GetTransform), Beam_t::vfunc_19 (Beam_GetBounds).
// ---------------------------------------------------------------------------

namespace
{
struct Vector
{
    float x, y, z;
};

struct RenderableBeam
{
    byte reserved[0x10];
    Vector mins;
    Vector maxs;
};

union Matrix
{
    float rows[3][4];
    u64 pairs[6];
    u32 bits[12];
};

extern "C" Matrix g_BeamTransform_16A2CDB60;
extern "C" const Vector* Beam_GetOrigin_140769900(RenderableBeam*);
}

// @decomp va=0x140769970 symbol=Beam_GetTransform_140769970 status=cleaned name=Beam_t::vfunc_24 subsys=client_entities
extern "C" DECOMP_NOINLINE const Matrix* Beam_GetTransform_140769970(RenderableBeam* beam)
{
    Matrix& transform = g_BeamTransform_16A2CDB60;
    volatile Matrix& initialization = transform;
    initialization.pairs[0] = 0;
    initialization.pairs[2] = 0;
    initialization.pairs[5] = 0;
    initialization.bits[0] = 0x3f800000;
    initialization.bits[5] = 0x3f800000;
    initialization.bits[10] = 0x3f800000;
    initialization.pairs[1] = 0;
    initialization.pairs[3] = 0;
    initialization.pairs[4] = 0;
    const Vector* origin = Beam_GetOrigin_140769900(beam);
    transform.rows[0][3] = origin->x;
    transform.rows[1][3] = origin->y;
    transform.rows[2][3] = origin->z;
    return &transform;
}

// @decomp va=0x140769a00 symbol=Beam_GetBounds_140769A00 status=cleaned name=Beam_t::vfunc_19 subsys=client_entities
extern "C" DECOMP_NOINLINE void Beam_GetBounds_140769A00(const RenderableBeam* beam, Vector& mins, Vector& maxs)
{
    mins.x = beam->mins.x;
    mins.y = beam->mins.y;
    mins.z = beam->mins.z;
    maxs.x = beam->maxs.x;
    maxs.y = beam->maxs.y;
    maxs.z = beam->maxs.z;
}
} // namespace src_u6

// --- Merged from ce4_view_shake_command.cpp ---
namespace src_u7 {
// ---------------------------------------------------------------------------
// Source Engine client entities: ViewEffects_ShakeCommand.
// ---------------------------------------------------------------------------

namespace
{
struct Command
{
    byte reserved0[4];
    int argc;
    byte reserved1[0x408];
    const char* argv[64];
};

struct ShakeCommand
{
    int operation;
    float amplitude;
    float frequency;
    float duration;
    float x, y, z;
};

struct ViewEffects;
extern "C" ViewEffects g_ViewEffects_1422E3280;
extern "C" const char g_EmptyString_141324120[];
extern "C" double ParseFloat_1411B2F0C(const char*);
extern "C" void ViewEffects_ExecuteShakeCommand_140770390(ViewEffects*, const ShakeCommand*);
}

// @decomp va=0x14076f9f0 symbol=ViewEffects_ShakeCommand_14076F9F0 status=cleaned name=ViewEffects_ShakeCommand subsys=client_entities
extern "C" DECOMP_NOINLINE void ViewEffects_ShakeCommand_14076F9F0(const Command* command)
{
    const float x = float(ParseFloat_1411B2F0C(command->argc <= 1 ? g_EmptyString_141324120 : command->argv[1]));
    const char* yText = g_EmptyString_141324120;
    if (command->argc > 2)
        yText = command->argv[2];
    const float y = float(ParseFloat_1411B2F0C(yText));
    const char* zText = g_EmptyString_141324120;
    if (command->argc > 3)
        zText = command->argv[3];
    const float z = float(ParseFloat_1411B2F0C(zText));
    const char* frequencyText = g_EmptyString_141324120;
    if (command->argc > 4)
        frequencyText = command->argv[4];
    const float frequency = float(ParseFloat_1411B2F0C(frequencyText));
    const char* amplitudeText = g_EmptyString_141324120;
    if (command->argc > 5)
        amplitudeText = command->argv[5];
    const float amplitude = float(ParseFloat_1411B2F0C(amplitudeText));
    const char* durationText = g_EmptyString_141324120;
    if (command->argc > 6)
        durationText = command->argv[6];
    ShakeCommand shake;
    shake.amplitude = amplitude;
    shake.frequency = frequency;
    shake.operation = 0;
    shake.duration = float(ParseFloat_1411B2F0C(durationText));
    shake.x = x;
    shake.y = y;
    shake.z = z;
    ViewEffects_ExecuteShakeCommand_140770390(&g_ViewEffects_1422E3280, &shake);
}
} // namespace src_u7

// --- Merged from ce5_add_axis_callback_large.cpp ---
namespace src_u8 {
// ---------------------------------------------------------------------------
// Source Engine client entities: AddAxisCallback.
// ---------------------------------------------------------------------------

namespace ClientAxisCallback
{
using namespace ScriptBinding;
struct CallbackList { byte data[0xc0]; };
struct Input
{
    byte reserved[0x8b8];
    CallbackList axes[6];
};
struct Client { byte reserved[0x38]; u32 index; };
extern "C" Input* g_Inputs_14D4152A0[];
extern "C" Client* GetClient_140C44B60();
extern "C" void ReportError_1408DDB70(const char*, ...);
extern "C" int AddCallback_1407840A0(VM*, CallbackList*, Value*, bool, bool, const char*, int);

// @decomp va=0x1407a6500 symbol=AddAxisCallback_1407A6500 status=cleaned name=AddAxisCallback subsys=client_entities
extern "C" DECOMP_NOINLINE int AddAxisCallback_1407A6500(VM* vm)
{
    Value* args = vm->args;
    // The binding requires a numeric axis ID.
    int axis;
    if (args[1].type & 0x04000000)
        axis = args[1].type == 0x05000004 ? int(args[1].number) : args[1].integer;
    int result;
    if (unsigned(axis) <= 5)
    {
        Value callback = args[2];
        Input* input = g_Inputs_14D4152A0[GetClient_140C44B60()->index];
        result = AddCallback_1407840A0(vm, &input->axes[axis], &callback, true, false,
                                      "Too many axis callbacks for axis ID %d", axis);
    }
    else
    {
        ReportError_1408DDB70("Invalid axis ID %d", axis);
        result = -1;
    }
    if (vm->shared->hasError)
    {
        SQ_HandleError_141055B50(vm->shared->errorHandler, vm);
        return -1;
    }
    return result;
}
}
} // namespace src_u8

// --- Merged from ce5_axis_callback_large.cpp ---
namespace src_u9 {
// ---------------------------------------------------------------------------
// Source Engine client entities: RemoveAxisCallback.
// ---------------------------------------------------------------------------

namespace ClientAxis
{
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" unsigned long g_MainThread_1641E443C;
extern "C" int g_Top_14D4EE8B8[2];
extern "C" void* g_Stack_14D4EE8B8[2][512];
extern "C" void* g_MainVM_14D4D9700;
extern "C" void* g_WorkerVM_14D4EA680;
extern "C" void ScriptError_1408DDB70(const char*, ...);

static FORCEINLINE void* GetVM()
{
    unsigned index = GetCurrentThreadId() != g_MainThread_1641E443C;
    int top = g_Top_14D4EE8B8[index];
    if (top)
    {
        void* vm = g_Stack_14D4EE8B8[index][top];
        if (vm)
            return vm;
    }
    return index == 0 ? g_MainVM_14D4D9700 : g_WorkerVM_14D4EA680;
}

using namespace ScriptNumeric;

struct CallbackList
{
    byte data[0xc0];
};

struct InputState
{
    bool enabled;
    byte reserved[0x8b7];
    CallbackList axis[6];
};

extern "C" InputState* g_InputState_14D4152A0[];
extern "C" int RemoveCallback_1407842F0(VM*, CallbackList*, Value*);

static FORCEINLINE InputState* GetInputState()
{
    unsigned index = *reinterpret_cast<unsigned*>(static_cast<byte*>(GetVM()) + 0x38);
    return g_InputState_14D4152A0[index];
}

static FORCEINLINE int Finish(VM* vm, int result)
{
    if (vm->shared->hasError)
    {
        SQ_HandleError_141055B50(vm->shared->errorHandler, vm);
        return -1;
    }
    return result;
}

// @decomp va=0x1407a65d0 symbol=RemoveAxisCallback_1407A65D0 status=cleaned name=RemoveAxisCallback subsys=client_entities
extern "C" DECOMP_NOINLINE int RemoveAxisCallback_1407A65D0(VM* vm)
{
    InputState* input = GetInputState();
    const Value& arg = vm->args[1];
    // The binding requires a numeric axis ID.
    int axis;
    if (arg.type & 0x4000000)
        axis = arg.type == 0x5000004 ? int(arg.number) : arg.integer;
    int result = 0;
    if (unsigned(axis) <= 5)
    {
        Value callback = vm->args[2];
        if (callback.type != 0x8000100)
        {
            ScriptError_1408DDB70("Second argument should be a function");
            result = -1;
        }
        else if (RemoveCallback_1407842F0(vm, &input->axis[axis], &callback) < 0)
        {
            ScriptError_1408DDB70("Specified callback was not registered for axis ID %d", axis);
            result = -1;
        }
    }
    else
    {
        ScriptError_1408DDB70("Invalid axis ID %d", axis);
        result = -1;
    }
    return Finish(vm, result);
}
}
} // namespace src_u9

// --- Merged from ce5_collision_group_large.cpp ---
namespace src_u10 {
// ---------------------------------------------------------------------------
// Source Engine client entities: C_ParticleSystemQuery::vfunc_20 (GetCollisionGroup).
// ---------------------------------------------------------------------------

namespace CollisionGroups
{
static FORCEINLINE int Compare(const char* left, const char* right)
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
}
using namespace CollisionGroups;

struct CollisionGroup
{
    const char* name;
    int id;
};
extern "C" const CollisionGroup g_CollisionGroups_141722900[4];

// @decomp va=0x14083f7f0 symbol=GetCollisionGroup_14083F7F0 status=cleaned name=C_ParticleSystemQuery::vfunc_20 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetCollisionGroup_14083F7F0(void*, const char* name)
{
    for (unsigned i = 0; i < 4; ++i)
    {
        if (!Compare(g_CollisionGroups_141722900[i].name, name))
            return g_CollisionGroups_141722900[i].id;
    }
    return 0;
}
} // namespace src_u10

// --- Merged from ce5_damage_flag_large.cpp ---
namespace src_u11 {
// ---------------------------------------------------------------------------
// Source Engine client entities: GetDamageFlag.
// ---------------------------------------------------------------------------

namespace ClientDamageFlag
{
using namespace ScriptBinding;

struct DamageInfo
{
    byte padding[0x34];
    u16 symbol;
    byte reserved[0x3e];
    int flags;
};

struct Entry
{
    byte data[16];
    const byte* dataBytes;
};

extern "C" const SQTypeTag g_DamageInfoType_142317F20;
extern "C" const char g_InvalidDamageInfo_14143F260[];
extern "C" u16 g_InvalidSymbol_14286B4D8;
extern "C" Entry* g_Entries_142327DE8;

// @decomp va=0x14082b190 symbol=GetDamageFlag_14082B190 status=cleaned name=GetDamageFlag subsys=client_entities
extern "C" DECOMP_NOINLINE byte GetDamageFlag_14082B190(Value* arg)
{
    void* instance;
    if (arg && (instance = CastType(arg, arg, &g_DamageInfoType_142317F20)))
    {
        DamageInfo* info = static_cast<DamageInfo**>(instance)[1];
        const byte* data;
        if (info && info->symbol != g_InvalidSymbol_14286B4D8 && (data = g_Entries_142327DE8[info->symbol].dataBytes))
            return data[0x26d];
    }
    else
    {
        SQ_ReportError_1408DDB70(g_InvalidDamageInfo_14143F260);
    }
    return 0;
}
}
} // namespace src_u11

// --- Merged from ce5_damage_info_large.cpp ---
namespace src_u12 {
// ---------------------------------------------------------------------------
// Source Engine client entities: GetDamageSymbol, HasDamageFlags.
// ---------------------------------------------------------------------------

namespace ClientDamage
{
using namespace ScriptBinding;

struct DamageInfo
{
    byte padding[0x34];
    u16 symbol;
    byte reserved[0x3e];
    int flags;
};

struct Entry
{
    byte data[16];
    const char* text;
};

extern "C" const SQTypeTag g_DamageInfoType_142317F20;
extern "C" const char g_InvalidDamageInfo_14143F260[];
extern "C" u16 g_InvalidSymbol_14286B4D8;
extern "C" Entry* g_Entries_142327DE8;
extern "C" void SQ_PushString_141061A50(VM*, const char*, int);

// @decomp va=0x140843840 symbol=GetDamageSymbol_140843840 status=cleaned name=GetDamageSymbol subsys=client_entities
extern "C" DECOMP_NOINLINE int GetDamageSymbol_140843840(VM* vm)
{
    Value arg = vm->args[1];
    void* instance;
    const char* name;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_DamageInfoType_142317F20)))
    {
        DamageInfo* info = static_cast<DamageInfo**>(instance)[1];
        const char* text;
        if (info && info->symbol != g_InvalidSymbol_14286B4D8 && (text = g_Entries_142327DE8[info->symbol].text))
            name = text + 6;
        else
            name = nullptr;
    }
    else
    {
        SQ_ReportError_1408DDB70(g_InvalidDamageInfo_14143F260);
        name = nullptr;
    }
    SQ_PushString_141061A50(vm, name, -1);
    return Finish(vm, 1);
}

// @decomp va=0x140843900 symbol=HasDamageFlags_140843900 status=cleaned name=HasDamageFlags subsys=client_entities
extern "C" DECOMP_NOINLINE int HasDamageFlags_140843900(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    int mask = args[2].type == 0x05000002 ? args[2].integer : int(args[2].number);
    void* instance;
    int result;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_DamageInfoType_142317F20)))
    {
        DamageInfo* info = static_cast<DamageInfo**>(instance)[1];
        result = (info->flags & mask) == mask;
    }
    else
    {
        SQ_ReportError_1408DDB70(g_InvalidDamageInfo_14143F260);
        result = 0;
    }
    SQ_PushBool_141061CD0(vm, result);
    return Finish(vm, 1);
}
}
} // namespace src_u12

// --- Merged from ce5_entity_bindings_large.cpp ---
namespace src_u13 {
// ---------------------------------------------------------------------------
// Source Engine client entities: SetEntityOption, SetEntityFlag, FindNamedEntity, and 1 more.
// ---------------------------------------------------------------------------

namespace ClientEntityBindings
{
using namespace ScriptBinding;
extern "C" const SQTypeTag g_EntityType_141F30CF0;
extern "C" const char g_ClientEntityOnly_141411520[];
extern "C" const char g_NotParticleSystem_141437580[];
extern "C" void* FindEntity_1407719C0(void*, const char*);
extern "C" void PushEntity_1405A90B0(VM*, void*);
extern "C" const byte g_EntityClass_142888A58;
extern "C" const byte g_ParticleSystemClass_142888D08;
extern "C" byte* DynamicCast_14119FA5C(void*, int, const void*, const void*, int);
extern "C" void UpdateParticles_1406437E0(byte*);

// @decomp va=0x1407b1c10 symbol=SetEntityOption_1407B1C10 status=cleaned name=SetEntityOption subsys=client_entities
extern "C" DECOMP_NOINLINE int SetEntityOption_1407B1C10(VM* vm)
{
    Value arg = vm->args[1];
    int enabled = vm->args[2].integer;
    void* entity = CastType(vm, &arg, &g_EntityType_141F30CF0);
    if (!entity)
        SQ_ReportError_1408DDB70("Is not an entity.\n");
    else
    {
        using Method = void (*)(void*, bool);
        (*static_cast<Method**>(entity))[0x610 / 8](entity, enabled != 0);
    }
    return Finish(vm, 0);
}

// @decomp va=0x1407b1c90 symbol=SetEntityFlag_1407B1C90 status=cleaned name=SetEntityFlag subsys=client_entities
extern "C" DECOMP_NOINLINE int SetEntityFlag_1407B1C90(VM* vm)
{
    Value arg = vm->args[1];
    int enabled = vm->args[2].integer;
    byte* entity = static_cast<byte*>(CastType(vm, &arg, &g_EntityType_141F30CF0));
    if (!entity)
        SQ_ReportError_1408DDB70("Bad entity parameter");
    else if (!entity[0x520])
        SQ_ReportError_1408DDB70(g_ClientEntityOnly_141411520);
    else
    {
        int& flags = *reinterpret_cast<int*>(entity + 0x394);
        if (enabled)
            flags |= 8;
        else
            flags &= ~8;
    }
    return Finish(vm, 0);
}

// @decomp va=0x1407b1e40 symbol=FindNamedEntity_1407B1E40 status=cleaned name=FindNamedEntity subsys=client_entities
extern "C" DECOMP_NOINLINE int FindNamedEntity_1407B1E40(VM* vm)
{
    Value arg = vm->args[1];
    const char* name = vm->args[2].stringObject;
    void* entity = CastType(vm, &arg, &g_EntityType_141F30CF0);
    PushEntity_1405A90B0(vm, FindEntity_1407719C0(entity, name + 0x40));
    return Finish(vm, 1);
}

// @decomp va=0x1408491d0 symbol=UpdateParticleSystem_1408491D0 status=cleaned name=UpdateParticleSystem subsys=client_entities
extern "C" DECOMP_NOINLINE int UpdateParticleSystem_1408491D0(VM* vm)
{
    Value arg = vm->args[1];
    void* entity = CastType(vm, &arg, &g_EntityType_141F30CF0);
    byte* particles = DynamicCast_14119FA5C(entity, 0, &g_EntityClass_142888A58, &g_ParticleSystemClass_142888D08, 0);
    if (!particles)
        SQ_ReportError_1408DDB70(g_NotParticleSystem_141437580);
    else
    {
        *reinterpret_cast<int*>(particles + 0xa04) = 1;
        UpdateParticles_1406437E0(particles);
    }
    return Finish(vm, 0);
}
}
} // namespace src_u13

// --- Merged from ce5_entity_list_large.cpp ---
namespace src_u14 {
// ---------------------------------------------------------------------------
// Source Engine client entities: DestroyEntityList.
// ---------------------------------------------------------------------------

namespace ClientEntityList
{
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);
struct Node
{
    byte data[0x18];
    Node* next;
};
struct EntityList
{
    void* methods;
    Node entries[65536];
    Node* head;
    byte reserved[0x18];
    byte section[40];
    void* byIndex[65536];
    void* pending;
};
extern "C" byte g_Methods_141448620[];
extern "C" void RemoveEntity_140801D60(EntityList*, int);

// @decomp va=0x140801ce0 symbol=DestroyEntityList_140801CE0 status=cleaned name=DestroyEntityList subsys=client_entities
extern "C" DECOMP_NOINLINE void DestroyEntityList_140801CE0(EntityList* self)
{
    self->methods = g_Methods_141448620;
    Node* current = self->head;
    while (current)
    {
        Node* next = current->next;
        RemoveEntity_140801D60(self, int(current - self->entries));
        current = next;
    }
    self->pending = nullptr;
    DeleteCriticalSection(self->section);
}
}
} // namespace src_u14

// --- Merged from ce5_entity_list_remove_large.cpp ---
namespace src_u15 {
// ---------------------------------------------------------------------------
// Source Engine client entities: EntList_RemoveSlotClient.
// ---------------------------------------------------------------------------

struct HandleSlotClient
{
    void* m_pEnt;           // +0x00
    u32 m_nSerial;          // +0x08
    u32 _pad0c;
    HandleSlotClient* m_pNext; // +0x10
    HandleSlotClient* m_pPrev; // +0x18
}; // 0x20

struct EntListVtblClient
{
    u8 _pad00[0x08];
    void (*OnAdd)(void* pSelf, void* pEnt, u32* pHandle);
    void (*OnRemove)(void* pSelf, void* pEnt, u32* pHandle);
};

struct EntListClient
{
    EntListVtblClient* vftable;    // +0x00
    HandleSlotClient m_Slots[0x10000]; // +0x08
    HandleSlotClient* m_pHead1;    // +0x200008
    HandleSlotClient* m_pTail1;    // +0x200010
    HandleSlotClient* m_pHead2;    // +0x200018
    HandleSlotClient* m_pTail2;    // +0x200020
};

struct HandleEntVtblClient
{
    void (*SetHandle)(void* pSelf, const u32* pHandle);
};


// @decomp va=0x140801d60 symbol=EntList_RemoveSlotClient status=cleaned name=EntList_RemoveSlotClient subsys=client_entities
extern "C" DECOMP_NOINLINE void EntList_RemoveSlotClient(EntListClient* pList, s32 nSlot)
{
    HandleSlotClient* pInfo = &pList->m_Slots[nSlot];
    void* pEnt = pInfo->m_pEnt;
    if (!pEnt)
        return;

    u32 h = 0xFFFFFFFFu;
    (*(HandleEntVtblClient**)pEnt)->SetHandle(pEnt, &h);
    h = (pInfo->m_nSerial << 16) | (u32)nSlot;
    pList->vftable->OnRemove(pList, pInfo->m_pEnt, &h);
    pInfo->m_pEnt = nullptr;
    pInfo->m_nSerial = (pInfo->m_nSerial - 0x7b) & 0x3fffu;

    if (pInfo->m_pNext != pInfo)
    {
        if (pInfo->m_pNext)
            pInfo->m_pNext->m_pPrev = pInfo->m_pPrev;
        else
            pList->m_pHead1 = pInfo->m_pPrev;
        if (pInfo->m_pPrev)
            pInfo->m_pPrev->m_pNext = pInfo->m_pNext;
        else
            pList->m_pTail1 = pInfo->m_pNext;
        pInfo->m_pPrev = pInfo;
        pInfo->m_pNext = pInfo;
    }

    if (nSlot < 0x6000)
        return;

    if (pInfo->m_pNext != pInfo)
    {
        if (pInfo->m_pNext)
            pInfo->m_pNext->m_pPrev = pInfo->m_pPrev;
        else
            pList->m_pHead2 = pInfo->m_pPrev;
        if (pInfo->m_pPrev)
            pInfo->m_pPrev->m_pNext = pInfo->m_pNext;
        else
            pList->m_pTail2 = pInfo->m_pNext;
        pInfo->m_pPrev = pInfo;
        pInfo->m_pNext = pInfo;
    }

    pInfo->m_pPrev = nullptr;
    pInfo->m_pNext = pList->m_pTail2;
    pList->m_pTail2 = pInfo;
    if (!pInfo->m_pNext)
        pList->m_pHead2 = pInfo;
    else
        pInfo->m_pNext->m_pPrev = pInfo;
}
} // namespace src_u15

// --- Merged from ce5_entity_lookup_large.cpp ---
namespace src_u16 {
// ---------------------------------------------------------------------------
// Source Engine client entities: GetActiveWeapon, ResolveEntity, CheckCollision.
// ---------------------------------------------------------------------------

namespace ClientEntityLookup
{
struct Entry { byte* entity; u32 serial; byte reserved[20]; };
extern "C" Entry g_Entities_141F33F58[];
extern "C" void** g_EntityList_1421B3FA8;
extern "C" void CollisionChanged_1407F12F0(byte*);

static FORCEINLINE byte* Resolve(u32 handle)
{
    if (handle != ~0u)
    {
        Entry& entry = g_Entities_141F33F58[u16(handle)];
        if (entry.serial == handle >> 16)
            return entry.entity;
    }
    return nullptr;
}

// @decomp va=0x1407d0870 symbol=GetActiveWeapon_1407D0870 status=cleaned name=GetActiveWeapon subsys=client_entities
extern "C" DECOMP_NOINLINE byte* GetActiveWeapon_1407D0870(byte* player)
{
    struct Inventory { byte data[0x44]; u32 handles[3]; };
    using Query = Inventory* (*)(byte*);
    Inventory* weapons = (*reinterpret_cast<Query**>(player))[0x850 / 8](player);
    for (u32 handle : weapons->handles)
        if (byte* weapon = Resolve(handle))
            return weapon;
    return nullptr;
}

// @decomp va=0x1408019a0 symbol=ResolveEntity_1408019A0 status=cleaned name=ResolveEntity subsys=client_entities
extern "C" DECOMP_NOINLINE void* ResolveEntity_1408019A0(byte* object)
{
    using Lookup = void* (*)(void*, int*);
    using GetEntity = void* (*)(void*);
    int handle = *reinterpret_cast<int*>(object + 0x50);
    void* entry = reinterpret_cast<Lookup>(g_EntityList_1421B3FA8[3])(&g_EntityList_1421B3FA8, &handle);
    if (entry)
        return (*static_cast<GetEntity**>(entry))[6](entry);
    return nullptr;
}

// @decomp va=0x140801be0 symbol=CheckCollision_140801BE0 status=cleaned name=CheckCollision subsys=client_entities
extern "C" DECOMP_NOINLINE bool CheckCollision_140801BE0(byte* entity, byte* other, int group, int mask)
{
    using Query = bool (*)(byte*);
    if ((other && ((*reinterpret_cast<Query**>(other))[0x620 / 8](other)
        || Resolve(*reinterpret_cast<u32*>(entity + 0x43c)) == other))
        || ((mask & 0xeb0000) && !(*reinterpret_cast<int*>(entity + 0x4dc) & mask)))
        return false;
    if (*reinterpret_cast<int*>(entity + 0x4d8) == 1 && !(mask & 0x4000000))
        return false;
    if (other && !(*reinterpret_cast<volatile u64*>(other + 0x9e8) & *reinterpret_cast<u64*>(entity + 0x9e8)))
        return false;
    return true;
}
}
} // namespace src_u16

// --- Merged from ce5_event_registry_large.cpp ---
namespace src_u17 {
// ---------------------------------------------------------------------------
// Source Engine client entities: RegisterSharedEvent, IndexEvents.
// ---------------------------------------------------------------------------

namespace ClientAnimationEvents
{
struct Event
{
    int id;
    int type;
    u16 symbol;
    u16 isPrivate;
};
struct EventList
{
    Event* entries;
    byte storage[16];
    int count;
};
struct StudioEvent
{
    float cycle;
    u16 id;
    u16 reserved;
    int type;
    char options[256];
    int nameOffset;
};
struct Sequence
{
    byte padding[12];
    int flags;
    byte reserved[8];
    int count;
    int eventOffset;
};
extern "C" int g_HighestEvent_14D4D966C;
extern "C" EventList g_Events_1647BEEC0;
extern "C" void* g_EventNames_1647D8B50;
extern "C" int FindName_140C95E10(void**, const char*);
extern "C" int AppendVectorSlot_140842EA0(EventList*);
extern "C" u16 InsertName_1401B4CB0(void*, const char*, int*);

static FORCEINLINE Event* FindByName(const char* name)
{
    int index = FindName_140C95E10(&g_EventNames_1647D8B50, name);
    return index < 0 ? nullptr : &g_Events_1647BEEC0.entries[index];
}

static FORCEINLINE Event* FindById(int id)
{
    for (int i = 0; i < g_Events_1647BEEC0.count; ++i)
        if (g_Events_1647BEEC0.entries[i].id == id)
            return &g_Events_1647BEEC0.entries[i];
    return nullptr;
}

static FORCEINLINE Event* AddEvent(const char* name, int id, int type, bool isPrivate)
{
    int index = AppendVectorSlot_140842EA0(&g_Events_1647BEEC0);
    Event* __restrict event = &g_Events_1647BEEC0.entries[index];
    int symbolIndex = index;
    event->id = id;
    event->symbol = InsertName_1401B4CB0(g_EventNames_1647D8B50, name, &symbolIndex);
    int highest = g_HighestEvent_14D4D966C;
    event->isPrivate = isPrivate;
    event->type = type;
    g_HighestEvent_14D4D966C = id > highest ? id : highest;
    return event;
}

// @decomp va=0x140803c20 symbol=RegisterSharedEvent_140803C20 status=cleaned name=RegisterSharedEvent subsys=client_entities
extern "C" DECOMP_NOINLINE bool RegisterSharedEvent_140803C20(const char* name, int id, int type)
{
    if (FindByName(name) || FindById(id))
        return false;
    AddEvent(name, id, type, false);
    return true;
}

static FORCEINLINE int RegisterPrivateEvent(const char* name)
{
    if (Event* event = FindByName(name))
        return event->isPrivate ? event->id : -1;
    return AddEvent(name, g_HighestEvent_14D4D966C + 1, 0x10, true)->id;
}

// @decomp va=0x1407bf310 symbol=IndexEvents_1407BF310 status=cleaned name=IndexEvents subsys=client_entities
extern "C" DECOMP_NOINLINE void IndexEvents_1407BF310(Sequence* desc)
{
    if (!desc->count)
        return;
    desc->flags |= 0x10000;
    for (int i = 0; i < desc->count; ++i)
    {
        StudioEvent* event = reinterpret_cast<StudioEvent*>(reinterpret_cast<byte*>(desc) + desc->eventOffset) + i;
        if (!event || !(event->type & 0x400))
            continue;
        const char* name = reinterpret_cast<const char*>(event) + event->nameOffset;
        Event* found = FindByName(name);
        int id = found ? found->id : -1;
        if (id != -1)
        {
            event->id = u16(id);
            Event* info = FindById(id);
            event->type |= info ? info->type : -1;
        }
        else
            event->id = u16(RegisterPrivateEvent(name));
    }
}
}
} // namespace src_u17

// --- Merged from ce5_game_system_large.cpp ---
namespace src_u18 {
// ---------------------------------------------------------------------------
// Source Engine client entities: AddGameSystem.
// ---------------------------------------------------------------------------

namespace ClientGameSystemSpawn
{
struct GameSystem;
struct SystemVector
{
    GameSystem** entries;
    s64 capacity, growSize;
    int count;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void* Realloc(void*, size_t) = 0;
};
extern "C" SystemVector g_Systems_142319240;
extern "C" SystemVector g_FrameSystems_1422E4E38;
extern "C" byte g_SystemType_1428895E0[];
extern "C" byte g_FrameType_142889530[];
extern "C" void* RuntimeCast_14119FA5C(GameSystem*, int, void*, void*, int);
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_Allocator_14D40B538;
}

static FORCEINLINE s64 CalcCapacity(s64 current, s64 grow, s64 needed)
{
    if (grow)
    {
        s64 previous = needed - 1;
        return previous - previous % grow + grow;
    }
    if (!current)
        current = 4;
    while (current < needed)
        current *= 2;
    return current;
}

static FORCEINLINE void Grow(SystemVector& list, s64 extra)
{
    s64 grow = list.growSize;
    if (grow < 0)
        return;
    s64 needed = extra + list.capacity;
    s64 capacity = CalcCapacity(list.capacity, grow, needed);
    if (capacity < needed)
    {
        if (!capacity && needed < 0)
            --capacity;
        else
            while (capacity < needed)
                capacity = (capacity + needed) / 2;
    }
    list.capacity = capacity;
    if (list.entries)
        list.entries = static_cast<GameSystem**>(Memory()->Realloc(list.entries, list.capacity * sizeof(GameSystem*)));
    else
    {
        size_t bytes = list.capacity * sizeof(GameSystem*);
        list.entries = static_cast<GameSystem**>(Memory()->Alloc(bytes));
    }
}

static FORCEINLINE void Append(SystemVector& list, GameSystem* system)
{
    int index = list.count;
    u64 difference;
    _subborrow_u64(0, u64(s64(index + 1)), u64(list.capacity), &difference);
    s64 extra = s64(difference);
    if (extra > 0)
        Grow(list, extra);
    ++list.count;
    list.entries[index] = system;
}

// @decomp va=0x14083b150 symbol=AddGameSystem_14083B150 status=cleaned name=AddGameSystem subsys=client_entities
extern "C" DECOMP_NOINLINE void AddGameSystem_14083B150(GameSystem* system)
{
    Append(g_Systems_142319240, system);
    if (RuntimeCast_14119FA5C(system, 0, g_SystemType_1428895E0, g_FrameType_142889530, 0))
        Append(g_FrameSystems_1422E4E38, system);
}
}
} // namespace src_u18

// --- Merged from ce5_list_alloc_large.cpp ---
namespace src_u19 {
// ---------------------------------------------------------------------------
// Source Engine global CUtlLinkedList<T, unsigned short>::AllocInternal
// ---------------------------------------------------------------------------

struct EngineList_IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;               // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;                   // +0x28
};

extern EngineList_IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" EngineList_IMemAlloc* CreateGlobalMemAlloc_140462930(void);

struct EngineList_Iterator
{
    u16 index;

    EngineList_Iterator(u16 i) : index(i) {}
};

template<typename Elem>
struct EngineLinkedList
{
    Elem* m_pMemory;        // +0x00
    s64 m_nAllocationCount; // +0x08
    volatile s64 m_nGrowSize; // +0x10
    u16 m_Head;             // +0x18
    u16 m_Tail;             // +0x1a
    u16 m_FirstFree;        // +0x1c
    u16 m_ElementCount;     // +0x1e
    u16 m_TotalElements;    // +0x20
    EngineList_Iterator m_LastAlloc; // +0x22
    u8 pad_24[4];
    Elem* m_pElements;      // +0x28

    FORCEINLINE bool valid(const EngineList_Iterator& i) const
    {
        return i.index < u16(m_nAllocationCount);
    }

    FORCEINLINE EngineList_Iterator next(const EngineList_Iterator& i) const
    {
        u16 idx = i.index;
        ++idx;
        return valid(idx) ? EngineList_Iterator(idx) : EngineList_Iterator(0xffff);
    }

    FORCEINLINE EngineList_Iterator first() const
    {
        return !valid(0) ? EngineList_Iterator(0xffff) : EngineList_Iterator(0);
    }
};

struct EngineList_Elem16
{
    u64 m_Data;      // +0x00
    u16 m_Previous;  // +0x08
    u16 m_Next;      // +0x0a
    u32 m_pad0c;     // +0x0c
}; // sizeof = 0x10
static_assert(sizeof(EngineList_Elem16) == 0x10, "EngineList_Elem16 must be 16 bytes");

template<typename Elem, s64 MinGrow>
static __forceinline void EngineList_Grow(EngineLinkedList<Elem>* self)
{
    s64 nGrowSize = self->m_nGrowSize;

    if (nGrowSize < 0)
        return;
    s64 nNewAlloc = 0;
    s64 nNewSize = self->m_nAllocationCount + 1;
    if (nGrowSize)
    {
        s64 current = nNewSize - 1;
        nNewAlloc = current - current % nGrowSize + nGrowSize;
    }
    else
    {
        nNewAlloc = self->m_nAllocationCount;
        if (!nNewAlloc)
            nNewAlloc = MinGrow;
        while (nNewAlloc < nNewSize)
            nNewAlloc *= 2;
    }
    if ((u16)nNewAlloc < nNewSize)
    {
        if ((u16)nNewAlloc == 0 && nNewSize <= 0xFFFF)
        {
            --nNewAlloc;
        }
        else
        {
            if ((u16)nNewSize != nNewSize)
                return;
            while ((u16)nNewAlloc < nNewSize)
                nNewAlloc = (nNewAlloc + nNewSize) / 2;
        }
    }
    self->m_nAllocationCount = nNewAlloc;
    if (self->m_pMemory)
    {
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
        self->m_pMemory = (Elem*)g_pMemAlloc_14D40B538->Realloc(self->m_pMemory, (size_t)self->m_nAllocationCount * sizeof(Elem));
    }
    else
    {
        size_t bytes = nNewAlloc * sizeof(Elem);
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
        self->m_pMemory = (Elem*)g_pMemAlloc_14D40B538->Alloc(bytes);
    }
}

template<typename Elem, s64 MinGrow>
static __forceinline u16 EngineList_AllocInternal(EngineLinkedList<Elem>* self, int& overflow, int& invalid)
{
    u16 elem;
    u16 first = self->m_FirstFree;
    if (first == 0xFFFF)
    {
        EngineList_Iterator candidate = self->valid(self->m_LastAlloc) ? self->next(self->m_LastAlloc) : self->first();
        if (!self->valid(candidate))
        {
            EngineList_Grow<Elem, MinGrow>(self);

            self->m_pElements = self->m_pMemory;
            candidate = self->valid(self->m_LastAlloc) ? self->next(self->m_LastAlloc) : self->first();
            if (!self->valid(candidate))
            {
                if (overflow < 10)
                    ++overflow;
                return 0xFFFF;
            }
        }

        if (candidate.index == 0xFFFF)
        {
            if (invalid < 10)
                ++invalid;
            return 0xFFFF;
        }
        ++self->m_TotalElements;
        self->m_LastAlloc = candidate;
        elem = candidate.index;
    }
    else
    {
        elem = first;
        self->m_FirstFree = self->m_pMemory[elem].m_Next;
    }

    self->m_pMemory[elem].m_Next = elem;
    self->m_pMemory[elem].m_Previous = elem;
    return elem;
}

extern EngineLinkedList<EngineList_Elem16> g_list_1422E8F60;
extern int g_overflow_1696E50B4;
extern int g_invalid_1696E6750;

// @decomp va=0x14084ace0 symbol=UtlLinkedList16_AllocGlobal_1422E8F60 status=cleaned name=UtlLinkedList16_AllocGlobal subsys=client_entities
extern "C" DECOMP_NOINLINE u16 UtlLinkedList16_AllocGlobal_1422E8F60()
{
    return EngineList_AllocInternal<EngineList_Elem16, 2>(&g_list_1422E8F60, g_overflow_1696E50B4, g_invalid_1696E6750);
}
} // namespace src_u19

// --- Merged from ce5_list_storage_large.cpp ---
namespace src_u20 {
// ---------------------------------------------------------------------------
// Source Engine global CUtlLinkedList<T, unsigned short>::AllocInternal
// ---------------------------------------------------------------------------

struct LinkedAlloc_IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;               // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;                   // +0x28
};

extern LinkedAlloc_IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" LinkedAlloc_IMemAlloc* CreateGlobalMemAlloc_140462930(void);

struct LinkedAlloc_Iterator
{
    u16 index;

    LinkedAlloc_Iterator(u16 i) : index(i) {}
};

template<typename Elem>
struct LinkedAlloc_List
{
    Elem* m_pMemory;        // +0x00
    s64 m_nAllocationCount; // +0x08
    typename Elem::GrowthType m_nGrowSize;        // +0x10
    u16 m_Head;             // +0x18
    u16 m_Tail;             // +0x1a
    u16 m_FirstFree;        // +0x1c
    u16 m_ElementCount;     // +0x1e
    u16 m_TotalElements;    // +0x20
    LinkedAlloc_Iterator m_LastAlloc;     // +0x22
    u8 pad_24[4];
    Elem* m_pElements;      // +0x28

    FORCEINLINE bool valid(const LinkedAlloc_Iterator& i) const
    {
        return i.index < u16(m_nAllocationCount);
    }

    FORCEINLINE LinkedAlloc_Iterator next(const LinkedAlloc_Iterator& i) const
    {
        u16 idx = i.index;
        ++idx;
        return valid(idx) ? LinkedAlloc_Iterator(idx) : LinkedAlloc_Iterator(0xffff);
    }

    FORCEINLINE LinkedAlloc_Iterator first() const
    {
        return !valid(0) ? LinkedAlloc_Iterator(0xffff) : LinkedAlloc_Iterator(0);
    }
};

struct LinkedAlloc_Elem16
{
    using GrowthType = s64;
    static constexpr bool cacheFirst = false;
    u64 m_Data;      // +0x00
    u16 m_Previous;  // +0x08
    u16 m_Next;      // +0x0a
    u32 m_pad0c;     // +0x0c
}; // sizeof = 0x10
static_assert(sizeof(LinkedAlloc_Elem16) == 0x10, "LinkedAlloc_Elem16 must be 16 bytes");

template<typename Elem, s64 MinGrow>
static __forceinline void LinkedAlloc_Grow(LinkedAlloc_List<Elem>* self)
{
    s64 nGrowSize = self->m_nGrowSize;

    if (nGrowSize < 0)
        return;
    s64 nNewAlloc = 0;
    s64 nNewSize = self->m_nAllocationCount + 1;
    if (nGrowSize)
    {
        s64 current = nNewSize - 1;
        nNewAlloc = current - current % nGrowSize + nGrowSize;
    }
    else
    {
        nNewAlloc = self->m_nAllocationCount;
        if (!nNewAlloc)
            nNewAlloc = MinGrow;
        while (nNewAlloc < nNewSize)
            nNewAlloc *= 2;
    }
    if ((u16)nNewAlloc < nNewSize)
    {
        if ((u16)nNewAlloc == 0 && nNewSize <= 0xFFFF)
        {
            --nNewAlloc;
        }
        else
        {
            if ((u16)nNewSize != nNewSize)
                return;
            while ((u16)nNewAlloc < nNewSize)
                nNewAlloc = (nNewAlloc + nNewSize) / 2;
        }
    }
    self->m_nAllocationCount = nNewAlloc;
    if (self->m_pMemory)
    {
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
        self->m_pMemory = (Elem*)g_pMemAlloc_14D40B538->Realloc(self->m_pMemory, (size_t)self->m_nAllocationCount * sizeof(Elem));
    }
    else
    {
        size_t bytes = nNewAlloc * sizeof(Elem);
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
        self->m_pMemory = (Elem*)g_pMemAlloc_14D40B538->Alloc(bytes);
    }
}

template<typename Elem, s64 MinGrow>
static __forceinline u16 LinkedAlloc_AllocInternal(LinkedAlloc_List<Elem>* self, int& overflow, int& invalid)
{
    u16 elem;
    u16 first = self->m_FirstFree;
    if (first == 0xFFFF)
    {
        LinkedAlloc_Iterator candidate = self->valid(self->m_LastAlloc) ? self->next(self->m_LastAlloc) : self->first();
        if (!self->valid(candidate))
        {
            LinkedAlloc_Grow<Elem, MinGrow>(self);

            self->m_pElements = self->m_pMemory;
            candidate = self->valid(self->m_LastAlloc) ? self->next(self->m_LastAlloc) : self->first();
            if (!self->valid(candidate))
            {
                if (overflow < 10)
                    ++overflow;
                return 0xFFFF;
            }
        }

        if (candidate.index == 0xFFFF)
        {
            if (invalid < 10)
                ++invalid;
            return 0xFFFF;
        }
        ++self->m_TotalElements;
        self->m_LastAlloc = candidate;
        elem = candidate.index;
    }
    else
    {
        elem = Elem::cacheFirst ? first : self->m_FirstFree;
        self->m_FirstFree = self->m_pMemory[elem].m_Next;
    }

    self->m_pMemory[elem].m_Next = elem;
    self->m_pMemory[elem].m_Previous = elem;
    return elem;
}

extern LinkedAlloc_List<LinkedAlloc_Elem16> g_list_142315370;
extern int g_overflow_1696E3228;
extern int g_invalid_1696E63C0;

// @decomp va=0x14084b140 symbol=UtlLinkedList16_AllocGlobal_142315370 status=cleaned name=UtlLinkedList16_AllocGlobal subsys=client_entities
extern "C" DECOMP_NOINLINE u16 UtlLinkedList16_AllocGlobal_142315370()
{
    return LinkedAlloc_AllocInternal<LinkedAlloc_Elem16, 2>(&g_list_142315370, g_overflow_1696E3228, g_invalid_1696E63C0);
}
} // namespace src_u20

// --- Merged from ce5_list_unlink_large.cpp ---
namespace src_u21 {
// ---------------------------------------------------------------------------
// Source Engine client entities: ClientList_Unlink.
// ---------------------------------------------------------------------------

namespace {
struct Node {
    void* object;
    u16 prev, next;
};
struct ClientList {
    Node* nodes;
    u16 capacity;
    u8 reserved[14];
    u16 head, tail, freeHead, count, allocated, last;
};
}
extern "C" ClientList g_ClientList_142315370;

// @decomp va=0x14084b7a0 symbol=ClientList_Unlink_84b7a0 status=cleaned name=ClientList_Unlink subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientList_Unlink_84b7a0(void*, u16 index)
{
    auto& list = g_ClientList_142315370;
    if (index >= list.capacity || index > list.last)
        return;
    if (list.nodes[index].prev == index)
        return;
    Node& node = list.nodes[index];
    if (node.prev != 0xffff)
        list.nodes[node.prev].next = node.next;
    else
        list.head = node.next;
    if (node.next != 0xffff)
        list.nodes[node.next].prev = node.prev;
    else
        list.tail = node.prev;
    node.prev = node.next = index;
    --list.count;
}
} // namespace src_u21

// --- Merged from ce5_material_context_large.cpp ---
namespace src_u22 {
// ---------------------------------------------------------------------------
// Source Engine client entities: SetContextEnabled.
// ---------------------------------------------------------------------------

namespace ClientMaterialContext
{
using namespace ScriptBinding;
struct Context;
struct MaterialSystem;
struct ContextMethods
{
    void* addRef;
    void (*release)(Context*);
    void* reserved[(0x508-16)/8];
    void (*setEnabled)(Context*, int, bool);
};
struct MaterialMethods
{
    void* reserved[0x3f0/8];
    Context* (*getContext)(MaterialSystem*);
};
struct MaterialSystem { MaterialMethods* methods; };
struct Context { ContextMethods* methods; };
struct AutoContext
{
    Context* context;
    ~AutoContext() { context->methods->release(context); }
};
extern "C" MaterialSystem* g_MaterialSystem_14D40B378;

// @decomp va=0x1407b1590 symbol=SetContextEnabled_1407B1590 status=cleaned name=SetContextEnabled subsys=client_entities
extern "C" DECOMP_NOINLINE int SetContextEnabled_1407B1590(VM* vm)
{
    int enabled = vm->args[2].integer;
    {
        AutoContext ctx = { g_MaterialSystem_14D40B378->methods->getContext(g_MaterialSystem_14D40B378) };
        ctx.context->methods->setEnabled(ctx.context, 0, enabled != 0);
    }
    return Finish(vm, 0);
}
}
} // namespace src_u22

// --- Merged from ce5_menu_large.cpp ---
namespace src_u23 {
// ---------------------------------------------------------------------------
// Source Engine client entities: ScriptUpdateMenu, ScriptSetMenuFlag, GetSelectedEntity, and 1 more.
// ---------------------------------------------------------------------------

namespace ClientScriptMenu
{
using namespace ScriptBinding;
struct Menu
{
    struct Methods
    {
        void* reserved[0x170 / 8];
        void* (*Type)(Menu*);
    }* methods;
    byte pad[0x3c9];
    bool flag;
    byte padding[0x16];
    void* child;
};

extern "C" Menu* GetMenu_1407861B0(Value*);
extern "C" void UpdateMenu_140786680(Menu*);
extern "C" void* g_MenuType_14D4DCFE8;

static FORCEINLINE bool IsMenu(Menu* menu)
{
    void* expected = g_MenuType_14D4DCFE8;
    return menu->methods->Type(menu) == expected;
}

// @decomp va=0x1407ada20 symbol=ScriptUpdateMenu_1407ADA20 status=cleaned name=ScriptUpdateMenu subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptUpdateMenu_1407ADA20(VM* vm)
{
    Value arg = vm->args[1];
    Menu* menu = GetMenu_1407861B0(arg.type == 0x1000001 ? nullptr : &arg);
    if (!menu)
        SQ_ReportError_1408DDB70("Not a menu");
    else if (!IsMenu(menu))
        SQ_ReportError_1408DDB70("Not a menu");
    else
        UpdateMenu_140786680(menu);
    return Finish(vm, 0);
}

// @decomp va=0x1407adc80 symbol=ScriptSetMenuFlag_1407ADC80 status=cleaned name=ScriptSetMenuFlag subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptSetMenuFlag_1407ADC80(VM* vm)
{
    int enabled = vm->args[2].integer;
    Value arg = vm->args[1];
    Menu* menu = GetMenu_1407861B0(arg.type == 0x1000001 ? nullptr : &arg);
    if (!menu)
        SQ_ReportError_1408DDB70("Not a menu");
    else if (!IsMenu(menu))
        SQ_ReportError_1408DDB70("Not a menu");
    else
        menu->flag = enabled != 0;
    return Finish(vm, 0);
}

extern "C" bool g_HasSelection_1422D08D5;
extern "C" int g_Selection_1422D08D0;
extern "C" void** g_EntityList_1421B3FA8;
extern "C" void PushEntity_1405A90B0(VM*, void*);

// @decomp va=0x1407af9f0 symbol=GetSelectedEntity_1407AF9F0 status=cleaned name=GetSelectedEntity subsys=client_entities
extern "C" DECOMP_NOINLINE int GetSelectedEntity_1407AF9F0(VM* vm)
{
    using Lookup = void* (*)(void*, int*);
    using Resolve = void* (*)(void*);
    void* entity;
    if (g_HasSelection_1422D08D5)
    {
        int handle = g_Selection_1422D08D0;
        void* entry = reinterpret_cast<Lookup>(g_EntityList_1421B3FA8[3])(&g_EntityList_1421B3FA8, &handle);
        if (entry)
            entity = (*static_cast<Resolve**>(entry))[6](entry);
        else
            entity = nullptr;
    }
    else
        entity = nullptr;
    PushEntity_1405A90B0(vm, entity);
    return Finish(vm, 1);
}

extern "C" u16 FindModel_140771020(const char*, const char*);
extern "C" void* g_Models_14D40B328;

// @decomp va=0x1407b2390 symbol=StreamModelIsResident_1407B2390 status=cleaned name=StreamModelIsResident subsys=client_entities
extern "C" DECOMP_NOINLINE int StreamModelIsResident_1407B2390(VM* vm)
{
    u16 model = FindModel_140771020("StreamModelIsResident", vm->args[1].stringObject + 0x40);
    using Query = bool (*)(void*, int);
    bool resident = model == 0xffff || (*static_cast<Query**>(g_Models_14D40B328))[16](g_Models_14D40B328, model);
    SQ_PushBool_141061CD0(vm, resident);
    return Finish(vm, 1);
}
}
} // namespace src_u23
