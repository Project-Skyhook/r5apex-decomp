#include <string.h>
#include <intrin.h>

#include "tier0/platform.h"
namespace
{
struct Collision
{
    byte pad[0x28];
    unsigned flags;
    byte gap[0x38 - 0x2c];
    byte disabled;
    byte gap2[5];
    u16 handle;
};
struct Data { const char *text,*current,*next; };
struct TweakLight
{
    struct Table
    {
        void *pad[93];
        bool (*Init)(TweakLight*,const char*,int);
    } *vt;
    void *handle;
    void *render, *release, *network, *think;
    byte pad[0x458 - 0x30];
    Collision collision;
    byte gap[0xa00 - 0x498];
    int index;
};
extern "C"
{
    extern int g_Creating_14D4138EC;
    extern byte g_CollisionList_14C01BAA0[];
    extern TweakLight::Table g_Light_1413FD898;
    extern void *g_Render_1413F6328[], *g_Release_1413F4FA8[], *g_Network_1413FEBA0[], *g_Think_1413FB440[];
    TweakLight* Allocate_14061E330(size_t);
    void Base_1406161B0(TweakLight*);
    void Parse_1407D57A0(TweakLight*,Data*);
    int Atoi_1411ADD80(const char*);
    void Spawn_1406DB370(TweakLight*, Data*);
    const char *Token_14083B530(const char*,char*);
    void Copy_1411BD6D0(char*,const char*,size_t);
    void SolidChanged_1407F12F0(Collision*);
    void Disable_1407F15D0(Collision*, int);
    void Unlink_1402EE9D0(void*, u16);
}
static FORCEINLINE void SetFlags(Collision& c, unsigned flags)
{
    if (flags != c.flags)
    {
        unsigned changed = c.flags ^ flags;
        c.flags = flags;
        if (changed & 0x80)
            SolidChanged_1407F12F0(&c);
    }
}

static FORCEINLINE bool GetKey(const char* text, const char* key, char* value)
{
    char token[2048];
    while (text)
    {
        token[0] = 0;
        text = Token_14083B530(text,token);
        if (token[0] == '}')
            break;
        if (!strcmp(token,key))
        {
            token[0] = 0;
            if (text)
                Token_14083B530(text,token);
            Copy_1411BD6D0(value,token,2048);
            value[2047] = 0;
            return true;
        }
        token[0] = 0;
        if (text)
            text = Token_14083B530(text,token);
    }
    return false;
}
}

// @decomp va=0x1406dbf00 symbol=SpawnTweakLight_1406DBF00 status=matched name=SpawnTweakLight subsys=client_entities
extern "C" DECOMP_NOINLINE const char* SpawnTweakLight_1406DBF00(Data* data)
{
    char value[2048];
    bool found = GetKey(data->text, "script_tweakable", value);
    if (Atoi_1411ADD80(value) && found)
    {
        ++g_Creating_14D4138EC;
        auto* self = Allocate_14061E330(0xa80);
        if (self)
        {
            Base_1406161B0(self);
            self->vt = &g_Light_1413FD898;
            self->render = g_Render_1413F6328;
            self->release = g_Release_1413F4FA8;
            self->network = g_Network_1413FEBA0;
            self->think = g_Think_1413FB440;
            self->index = -1;
        }
        else
            self = nullptr;
        --g_Creating_14D4138EC;
        if (self)
        {
            Parse_1407D57A0(self, data);
            if (self->vt->Init(self,nullptr,0))
            {
                Collision& c = self->collision;
                SetFlags(c, c.flags | 0x1000);
                SetFlags(c, c.flags | 0x4000);
                if (!c.disabled++ && c.handle)
                    Disable_1407F15D0(&c, 0);
                if (c.handle)
                {
                    Unlink_1402EE9D0(g_CollisionList_14C01BAA0, c.handle);
                    c.handle = 0;
                }
                if (GetKey(data->text, "tweak_light_index", value))
                    self->index = Atoi_1411ADD80(value);
                Spawn_1406DB370(self, data);
            }
        }
    }
    else
        return data->next;
    return reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(data->next))));
}
