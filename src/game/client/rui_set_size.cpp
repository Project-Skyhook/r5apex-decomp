// @decomp-flags /fp:precise
#include "vscript/script_instance.h"
#include "mathlib/vector.h"

using namespace ScriptBinding;

namespace
{
struct Instance { void* table; Vector2D size, inverse; };
struct Panel { byte pad[8]; Instance* instance; void* reserved; bool deferred; byte gap[15]; };
struct Block { byte pad[12]; int used; };
struct Queue { byte pad[24]; Block* block; };
struct Command { u64 reserved; Instance* instance; float width, height; };
extern "C" Panel g_Panels_1646E4680[];
extern "C" unsigned GetPanelHandle_140720A20(VM*, int);
extern "C" Queue g_DrawQueue_164713320;
extern "C" byte* Allocate_140437FB0(Queue*, int);
extern "C" byte* Rui_ReadPairRecip(byte*);
}

// @decomp va=0x1407a4780 symbol=RuiSetSize_1407A4780 status=cleaned name=RuiSetSize subsys=client_entities
extern "C" DECOMP_NOINLINE int RuiSetSize_1407A4780(VM* vm)
{
    unsigned handle = GetPanelHandle_140720A20(vm, 0);
    Panel* panel = handle == ~0u ? nullptr : &g_Panels_1646E4680[handle & 0xfff];
    int result;
    if (!panel)
        result = -1;
    else
    {
        Value* args = vm->args;
        float width = args[2].type == 0x5000004 ? args[2].number : float(args[2].integer);
        float height = args[3].type == 0x5000004 ? args[3].number : float(args[3].integer);
        Instance* instance = panel->instance;
        if (!panel->deferred)
        {
            __m128 pair = _mm_unpacklo_ps(_mm_set_ss(width), _mm_set_ss(height));
            __m128 size = _mm_movelh_ps(pair, pair);
            _mm_storel_epi64(reinterpret_cast<__m128i*>(&instance->size), _mm_castps_si128(size));
            _ReadWriteBarrier();
            __m128 inverse = _mm_div_ps(_mm_set1_ps(1.0f), size);
            _mm_storel_epi64(reinterpret_cast<__m128i*>(&instance->inverse), _mm_castps_si128(inverse));
        }
        else
        {
            byte* command = Allocate_140437FB0(&g_DrawQueue_164713320, sizeof(Command));
            *reinterpret_cast<decltype(&Rui_ReadPairRecip)*>(command) = Rui_ReadPairRecip;
            auto* payload = command + 8;
            unsigned offset = -reinterpret_cast<u64>(payload) & 7;
            auto* value = reinterpret_cast<Command*>(payload + offset);
            value->width = width;
            value->height = height;
            _ReadWriteBarrier();
            value->instance = instance;
            g_DrawQueue_164713320.block->used += offset + sizeof(Command) + 8;
        }
        result = 0;
    }
    return Finish(vm, result);
}
