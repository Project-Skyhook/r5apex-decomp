// CTickCounterAtlasFramesProxy::Init and OnBind.
#include "tier0/platform.h"

namespace TickCounterAtlasFramesProxy
{
struct KeyValues;
struct IMaterial;

struct CFloatInput
{
    u8 m_pad00[0x18];
};

struct CTickCounterAtlasFramesProxy
{
    void* vtbl;                  // +0x00
    CFloatInput m_TickCount;     // +0x08
    CFloatInput m_RowLength;     // +0x20
    CFloatInput m_RowIndex;      // +0x38
    CFloatInput m_FrameSize;     // +0x50
    CFloatInput m_ResultStart;   // +0x68
    CFloatInput m_ResultCount;   // +0x80
};

extern "C" bool InitFloatInput_1406E74C0(CFloatInput* input, IMaterial* mat, KeyValues* kv, const char* name, bool required, float defaultVal);
extern "C" float GetInputFloat_1406E76A0(CFloatInput* input);
extern "C" void SetOutputFloat_1406E7720(CFloatInput* input, float value);

extern "C" s32 g_nWarnTickOverflow_1696DE4AC;
extern "C" s32 g_nWarnRowOverflow_1696E31E0;
} // namespace TickCounterAtlasFramesProxy

using namespace TickCounterAtlasFramesProxy;

// @decomp va=0x14073a3f0 symbol=TickCounterAtlasFramesProxy_Init_14073A3F0 status=cleaned name=CTickCounterAtlasFramesProxy::Init subsys=client_entities
extern "C" DECOMP_NOINLINE bool TickCounterAtlasFramesProxy_Init_14073A3F0(CTickCounterAtlasFramesProxy* self, IMaterial* mat, KeyValues* kv)
{
    if (!InitFloatInput_1406E74C0(&self->m_TickCount, mat, kv, "tickCount", true, 0.0f))
        return false;
    if (!InitFloatInput_1406E74C0(&self->m_RowLength, mat, kv, "rowLength", true, 0.0f))
        return false;
    if (!InitFloatInput_1406E74C0(&self->m_RowIndex, mat, kv, "rowIndex", true, 0.0f))
        return false;
    if (!InitFloatInput_1406E74C0(&self->m_FrameSize, mat, kv, "atlasFrameSize", true, 1.0f))
        return false;
    if (!InitFloatInput_1406E74C0(&self->m_ResultStart, mat, kv, "resultAtlasFrameStartVar", false, 0.0f))
        return false;
    if (!InitFloatInput_1406E74C0(&self->m_ResultCount, mat, kv, "resultAtlasFrameCountVar", false, 0.0f))
        return false;
    return true;
}

// @decomp va=0x14073a520 symbol=TickCounterAtlasFramesProxy_OnBind_14073A520 status=cleaned name=CTickCounterAtlasFramesProxy::OnBind subsys=client_entities
extern "C" DECOMP_NOINLINE void TickCounterAtlasFramesProxy_OnBind_14073A520(CTickCounterAtlasFramesProxy* self)
{
    s32 tickCount = static_cast<s32>(GetInputFloat_1406E76A0(&self->m_TickCount));
    s32 frameSize = static_cast<s32>(GetInputFloat_1406E76A0(&self->m_FrameSize));
    s32 rowLength = static_cast<s32>(GetInputFloat_1406E76A0(&self->m_RowLength));
    s32 rowIndex = static_cast<s32>(GetInputFloat_1406E76A0(&self->m_RowIndex));

    if (rowLength <= 0)
    {
        rowLength = frameSize;
        if (tickCount > frameSize && g_nWarnTickOverflow_1696DE4AC < 1)
            ++g_nWarnTickOverflow_1696DE4AC;
    }
    else if (rowLength > frameSize && g_nWarnRowOverflow_1696E31E0 < 1)
    {
        ++g_nWarnRowOverflow_1696E31E0;
    }

    s32 offset;
    if ((rowIndex + 1) * rowLength <= tickCount)
        offset = rowLength;
    else if (rowIndex * rowLength >= tickCount)
        offset = 0;
    else
        offset = tickCount % rowLength;

    s32 startFrame = frameSize - offset;
    SetOutputFloat_1406E7720(&self->m_ResultStart, static_cast<float>(startFrame));
    SetOutputFloat_1406E7720(&self->m_ResultCount, static_cast<float>(rowLength));
}
