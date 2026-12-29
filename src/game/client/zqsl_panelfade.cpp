// @decomp-ltcg
// @decomp-flags /fp:precise
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Object { void** methods; };
template<int Offset, class R, class... Args>
static FORCEINLINE R Call(Object* obj, Args... args)
{
    return reinterpret_cast<R (*)(Object*, Args...)>(obj->methods[Offset / 8])(obj, args...);
}
struct Panel
{
    byte pad[0x204];
    float alpha;
    byte gap[0x350 - 0x208];
    float delay;
    bool reset;
    byte gap2[0x370 - 0x355];
    int frames;
    int unused;
    bool blocked;
};
struct Timer
{
    byte pad[0x27c];
    float time;
    byte gap[0x308 - 0x280];
    int state;
};
struct Player { byte pad[0x310]; s64 handle; };
struct Item { byte pad[0x788]; int id; };
struct ConVar { byte pad[0x68]; float value; };
extern "C"
{
    extern int g_Delay_14D410874, g_Count_1655B4860, g_Item_14D4DCFBC;
    extern Object** g_Listeners_1655B4848;
    extern Player* g_Player_14D4DCFE8;
    extern Object *g_Lookup_14D40B3C0, *g_Query_14D40B358, *g_Engine_14D40B390, *g_Status_14D4DCFA0;
    extern byte g_Context_167F4FAF0[];
    extern bool g_Show_1427D7D78, g_Visible_1427D7D80;
    extern int g_Initial_1427D7D74;
    extern float g_Start_1696E9B90;
    extern ConVar* g_Duration_142333208;
    double Time_140466C00();
    Timer* GetTimer_1404847A0();
    bool Enabled_1404875A0(Timer*);
    void SetActive_140486BD0(Timer*, bool);
    void SetVisible_140487110(Timer*, bool);
    void Tick_140484EE0(Timer*);
    void Update_140939A50();
    void Refresh_14092B7D0(Panel*);
    void Preload_140341700(const char*, const char*, bool);
    int State_14092B210(Panel*);
}
}

// @decomp va=0x14092b9b0 symbol=UpdatePanel_14092B9B0 status=cleaned name=UpdatePanelFade subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdatePanel_14092B9B0(Panel* self)
{
    if (g_Delay_14D410874 > 0)
        --g_Delay_14D410874;
    float now = float(Time_140466C00());
    Timer* timer = GetTimer_1404847A0();
    timer->time = now;
    if (Enabled_1404875A0(timer) && timer->state)
    {
        SetActive_140486BD0(timer, true);
        SetVisible_140487110(timer, true);
        Tick_140484EE0(timer);
    }
    SetActive_140486BD0(timer, false);
    SetVisible_140487110(timer, false);
    int i = 0;
    if (i < g_Count_1655B4860)
    {
        u64 offset;
        _addcarry_u64(0, 0, 0, &offset);
        do
        {
            Call<0, void>(*reinterpret_cast<Object**>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(offset)) +
                reinterpret_cast<u64>(g_Listeners_1655B4848)));
            ++i;
            offset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(offset + sizeof(Object*)));
        } while (i < g_Count_1655B4860);
    }
    Update_140939A50();
    if (g_Item_14D4DCFBC)
    {
        s64 handle = g_Player_14D4DCFE8->handle;
        void* object;
        Item* item;
        if (handle == -1 || !(object = Call<0x98, void*>(g_Lookup_14D40B3C0, handle)) ||
            !(item = Call<0x270, Item*>(g_Query_14D40B358, object, g_Context_167F4FAF0)) ||
            item->id != g_Item_14D4DCFBC)
            g_Item_14D4DCFBC = 0;
    }
    if (self->frames)
    {
        --self->frames;
        if (!self->blocked && !self->frames)
        {
            Refresh_14092B7D0(self);
            if (Call<0x280, bool>(g_Engine_14D40B390))
                Preload_140341700("vpk/client_mp_common.bsp", nullptr, false);
        }
    }
    bool show = true;
    if (self->reset)
    {
        show = false;
        self->reset = false;
        g_Visible_1427D7D80 = false;
    }
    int target = show ? 255 : 1;
    if (g_Show_1427D7D78 != show)
    {
        if (!g_Visible_1427D7D80 && !show)
            self->alpha = 1.0f;
        g_Start_1696E9B90 = float(Time_140466C00());
        if (show)
        {
            g_Start_1696E9B90 += self->delay;
            self->delay = 0;
        }
        g_Show_1427D7D78 = show;
        g_Initial_1427D7D74 = int(self->alpha);
    }
    if (g_Start_1696E9B90 > 0)
    {
        float duration = g_Duration_142333208->value;
        float elapsed = float((Time_140466C00() - g_Start_1696E9B90) / duration);
        int alpha = int((1.0 - elapsed) * float(g_Initial_1427D7D74) + float(target) * elapsed);
        alpha = alpha < 255 ? alpha : 255;
        alpha = alpha > 1 ? alpha : 1;
        if (alpha == target)
            g_Start_1696E9B90 = 0;
        self->alpha = float(alpha);
    }
    if (State_14092B210(self) == 2)
        self->alpha = 255;
    g_Visible_1427D7D80 = g_Status_14D4DCFA0 && Call<0x18, bool>(g_Status_14D4DCFA0);
}
