// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>
#include <string.h>
#include <stdlib.h>

namespace
{
struct Data { const char *text, *current, *next; };
struct Prop
{
    struct Methods
    {
        void* pad[8];
        const Vector* (*Origin)(Prop*);
        const Vector* (*Angles)(Prop*);
    }* methods;
    byte pad[16];
    struct ReleaseInterface
    {
        struct Methods
        {
            void* slots[2];
            void (*Release)(ReleaseInterface*);
        }* methods;
    } release;
    byte pad2[0xc4 - 0x20];
    float cycle;
    byte pad3[0x518 - 0xc8];
    const char* classname;
    byte pad4;
    char name[260];
    byte pad5[0x742 - 0x625];
    u16 index;
    byte pad6[0x804 - 0x744];
    float fade;
    byte pad7[0xa2e - 0x808];
    bool paused;
    byte pad8[0x1300 - 0xa2f];
    bool enabled;
    byte tail[0x1340 - 0x1301];
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
};
struct Node { u16 left, right, parent, color; const char* name; };
struct Pool
{
    void* compare;
    Node* nodes;
    u16 count;
    byte pad[6];
    s64 growth;
    u16 root, size, free, last;
};
struct Fade { float distance; byte pad[12]; };

extern "C"
{
    extern Allocator* g_Allocator_14D40B538;
    Allocator* CreateGlobalMemAlloc_140462930();
    extern int g_Creating_14D4138EC;
    Prop* ClientObj6928_Ctor_1406928A0(void*);
    void Parse_1407D57A0(Prop*, Data*);
    bool InitProp_140692FE0(Prop*, const Vector*, const Vector*, const char*);
    void BaseAnimating_PlayScriptedAnim(Prop*, const char*);
    void Invalidate_1407D7E40(Prop*, int);
    const char* Token_14083B530(const char*, char*);
    void Copy_1411BD6D0(char*, const char*, size_t);
    extern Fade g_Fades_1643F2B64[];
    extern Pool g_Pool_1647CCF48;
    u16 Find_140480FF0(Pool*, const char* const&);
    Node* TreeLinks_140481D30(Pool*, u16);
    const char* Intern_14047BDA0(Pool*, const char*);
}

static FORCEINLINE void SetClass(Prop* prop, const char* text)
{
    Pool& pool = g_Pool_1647CCF48;
    const char* key = text;
    u16 i = Find_140480FF0(&pool, key);
    if (i < pool.count && i <= pool.last && TreeLinks_140481D30(&pool, i)->left != i)
    {
        const char* current = pool.nodes[i].name;
        if (current)
        {
            prop->classname = current;
            return;
        }
    }
    const char* result = nullptr;
    if (*text)
        result = Intern_14047BDA0(&pool, text);
    prop->classname = result;
}

static FORCEINLINE bool GetKey(const char* text, const char* key, char* value, char* token)
{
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

// @decomp va=0x140693330 symbol=SpawnDynamicProp_140693330 status=cleaned name=SpawnDynamicProp subsys=client_entities
extern "C" DECOMP_NOINLINE const char* SpawnDynamicProp_140693330(Data* data)
{
    ++g_Creating_14D4138EC;
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
    void* memory = g_Allocator_14D40B538->Alloc(sizeof(Prop));
    memset(memory, 0, sizeof(Prop));
    Prop* prop = memory ? ClientObj6928_Ctor_1406928A0(memory) : nullptr;
    --g_Creating_14D4138EC;
    if (prop)
    {
        Parse_1407D57A0(prop, data);
        if (!prop->enabled)
            goto release;
        {
            char token[2048];
            // The model key is required by the map format.
            char value[2048];
            GetKey(data->text, "model", value, token);
            if (!value[0])
                goto release;
            {
                const Vector* source = prop->methods->Angles(prop);
                Vector angles;
                const volatile Vector* input = source;
                volatile Vector& output = angles;
                float x = _mm_cvtss_f32(_mm_load_ss(&source->x));
                float y = input->y;
                output.x = x;
                float z = input->z;
                auto methods = prop->methods;
                output.y = y;
                output.z = z;
                if (!InitProp_140692FE0(prop, methods->Origin(prop), &angles, value))
                    goto release;
            }
            GetKey(data->text, "targetname", value, token);
            char* name = prop->name;
            Copy_1411BD6D0(name, value, sizeof(prop->name));
            name[259] = 0;

            value[0] = 0;
            if (GetKey(data->text, "DefaultAnim", value, token) && value[0])
            {
                BaseAnimating_PlayScriptedAnim(prop, value);
                prop->paused = false;
                Invalidate_1407D7E40(prop, 8);
                value[0] = 0;
                if (GetKey(data->text, "DefaultCycle", value, token) && value[0])
                {
                    float cycle = float(atof(value));
                    cycle = _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(cycle), _mm_setzero_ps()), _mm_set_ss(1.f)));
                    if (prop->cycle != cycle)
                    {
                        prop->cycle = cycle;
                        Invalidate_1407D7E40(prop, 8);
                    }
                }
            }

            value[0] = 0;
            if (GetKey(data->text, "fadedist", value, token) && value[0])
            {
                float distance = float(atof(value));
                if (distance > 0.f)
                {
                    prop->fade = distance;
                    g_Fades_1643F2B64[prop->index].distance = distance;
                }
            }
            static char className[] = "prop_dynamic";
            SetClass(prop, className);
            goto done;
        }
release:
        prop->release.methods->Release(&prop->release);
    }
done:
    return data->next;
}
