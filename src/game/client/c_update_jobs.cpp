// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Job { u8 data[64]; };
struct Unused {};
struct JobConfig { u8 pad[0x6c]; s32 enabled; };

struct JobState
{
    u8  m_pad00[0x10050];
    u8  m_b10050;
    u8  m_b10051;
    u8  m_pad10052[0x02];
    s32 m_n10054;
    u8  m_pad10058[0x04];
    s32 m_n1005C;
};

struct UpdateOwner
{
    u8         m_pad00[0x1D4];
    u8         m_b1D4;
    u8         m_pad1D5[0x210 - 0x1D5];
    JobState* m_pSub210;
};

extern "C"
{
extern JobConfig* g_JobConfig_141F1DB18;
extern u8 g_Queue_14D40B3FD;
extern Job g_Jobs_167EE3E00[];
void OnUpdate_140745FD0();
s32 UpdateA_14029DFF0(void*, bool);
s32 UpdateB_14029E590(void*, bool);
s32 UpdateC_14029EB20(void*, bool);
u32 Allocate_14045CDF0();

u32 SubmitJob(u8, u32, void (*)(), JobState*, int, s32*, u32, Job*, bool);
static DECOMP_NOINLINE u32 Submit_14045AB90(u8 queue, u32 parent, void (*data)(), JobState* state, Unused,
    int count, s32* handles, u32 index, Job* job, bool flag)
{
    return SubmitJob(queue, parent, data, state, count, handles, index, job, flag);
}

__declspec(dllexport) u32 Client_SubmitJob(u8 queue, u32 parent, void (*data)(), JobState* state,
    int count, s32* handles, u32 index, Job* job, bool flag)
{
    return Submit_14045AB90(queue, parent, data, state, {}, count, handles, index, job, flag);
}
}
}

// @decomp va=0x1405cc0c0 symbol=ScheduleUpdate_1405CC0C0 status=cleaned name=ScheduleUpdate subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ScheduleUpdate_1405CC0C0(UpdateOwner* self, u8 flags)
{
    JobState* sub = self->m_pSub210;
    s32 res = 0x3000;
    if (sub->m_n10054 == 0x3000)
    {
        bool b = !((flags & 0x20) && g_JobConfig_141F1DB18->enabled);
        if (sub->m_b10050)
            res = UpdateA_14029DFF0(sub, b);
        else if (sub->m_b10051)
            res = UpdateB_14029E590(sub, b);
        else
            res = UpdateC_14029EB20(sub, b);
    }
    s32 pair[2] = { sub->m_n10054, res };
    if (!(self->m_b1D4 & 0x0C))
    {
        u8 param = g_Queue_14D40B3FD;
        u32 slot = Allocate_14045CDF0();
        sub->m_n1005C = Submit_14045AB90(
            param, 0, OnUpdate_140745FD0, sub, {}, 2, pair, slot, &g_Jobs_167EE3E00[slot], false);
    }
    else
        sub->m_n1005C = 0x3000;
    return res;
}
