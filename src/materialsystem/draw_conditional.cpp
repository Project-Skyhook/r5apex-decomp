// @decomp-flags /fp:precise
#include "materialsystem/mapped_buffer.h"

using namespace RenderDevice;

namespace
{
struct Owner { void* reserved; void* buffer; };
struct Params { u8 flags; byte pad[71]; float value; };
struct Settings { Params* params; byte pad[16]; u32 flags,count; };
struct Command { u32 tag,decl,combo,pad; void* buffer; byte pad2[96]; const u16* textures; };
extern "C" void ShaderAPI_BindVertexDecl(u32);
extern "C" bool Shader_SelectPS_1404189A0(int, int, u8*);
extern "C" void Shader_BindTextures_1404132D0(const u16*,size_t);
extern "C" void* g_CurrentPsShader_163F151D0;
extern "C" u32 g_Flags_14D3FC740;
extern "C" float g_Parameter_14D4034DC, g_LastParameter_14D4036EC, g_LastValue_14D4038A8;
}

// @decomp va=0x14041de00 symbol=DrawConditional_14041DE00 status=cleaned name=DrawConditional subsys=rendering
extern "C" DECOMP_NOINLINE u32 DrawConditional_14041DE00(Owner* __restrict owner, void*, Settings* settings, Command* cmd)
{
    Params* params = settings->params;
    const u16* textures = cmd->textures;
    u32 multiple = settings->count > 1;
    u32 flags = g_Flags_14D3FC740;
    u32 declaration = cmd->decl + 4 * (multiple + 2 * ((flags >> 2) & 1));
    ShaderAPI_BindVertexDecl(6 * ((flags & 1) + 2 * declaration));
    u32 combo = cmd->combo & 3;
    if (combo | (settings->flags & 1))
    {
        if (Shader_SelectPS_1404189A0(0, 0, nullptr))
            g_DeviceContext_14D3F7F10->methods->PsShader(g_DeviceContext_14D3F7F10, g_CurrentPsShader_163F151D0, nullptr, 0);
        if (combo)
        {
            if (g_LastValue_14D4038A8 != params->value || g_LastParameter_14D4036EC != g_Parameter_14D4034DC)
            {
                void* buffer = owner->buffer;
                g_LastValue_14D4038A8 = params->value;
                auto* context = g_DeviceContext_14D3F7F10;
                auto* methods = context->methods;
                g_LastParameter_14D4036EC = g_Parameter_14D4034DC;
                {
                    MapData map;
                    methods->Map(context, buffer, 0, 4, 0, &map);
                    float value = params->value;
                    float parameter = g_Parameter_14D4034DC;
                    volatile float* data = static_cast<float*>(map.data);
                    data[0] = value;
                    data[2] = parameter;
                    data[1] = 0;
                    data[3] = 0;
                }
                auto* unmapContext = g_DeviceContext_14D3F7F10;
                auto* unmapBuffer = *static_cast<void* volatile*>(&owner->buffer);
                unmapContext->methods->Unmap(unmapContext, unmapBuffer, 0);
            }
            if (params->flags & 16)
                g_DeviceContext_14D3F7F10->methods->VsConstants(g_DeviceContext_14D3F7F10, 0, 1, &cmd->buffer);
            g_DeviceContext_14D3F7F10->methods->PsConstants(g_DeviceContext_14D3F7F10, 1, 1, &owner->buffer);
            Shader_BindTextures_1404132D0(textures, 1);
        }
    }
    else if (g_CurrentPsShader_163F151D0)
    {
        g_CurrentPsShader_163F151D0 = nullptr;
        g_DeviceContext_14D3F7F10->methods->PsShader(g_DeviceContext_14D3F7F10, nullptr, nullptr, 0);
    }
    return cmd->combo | (multiple << 27);
}
