#include "tier0/platform.h"
#include <string.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: SpawnClientBrush.
// ---------------------------------------------------------------------------

namespace ClientBrush
{
struct Data { const char *text,*current,*next; };
struct Renderable
{
    struct Table
    {
        void *pad[11];
        void *(*GetModel)(Renderable*);
    } *vt;
};
struct Brush
{
    struct Table
    {
        void *pad[93];
        bool (*Init)(Brush*,const char*,int);
    } *vt;
    void *handle;
    Renderable render;
    byte pad[0xa00-24];
    void *collision;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void *Alloc(u64) = 0;
};
struct Models
{
    struct Table
    {
        void *pad[2];
        int (*Find)(Models*,const char*);
        void *pad2[26];
        void *(*GetCollision)(Models*,void*);
    } *vt;
};
extern "C"
{
    extern int g_Creating_14D4138EC;
    extern Allocator *g_Allocator_14D40B538;
    extern Models *g_Models_14D413E20;
    extern s64 g_Count_16434DB80;
    extern Brush *g_Brushes_16434D9F0[];
    Allocator *GetAllocator_140462930();
    Brush *Construct_1406381B0(void*);
    void Parse_1407D57A0(Brush*,Data*);
    const char *Token_14083B530(const char*,char*);
    void Copy_1411BD6D0(char*,const char*,size_t);
    void SetModel_1407DBE00(Brush*,int);
    void *GetSolid_1402EC0C0(void*,int);
}

static FORCEINLINE void ParseModel(Brush *self, const char *text)
{
    char token[2048], model[2048];
    while (text)
    {
        token[0] = 0;
        text = Token_14083B530(text,token);
        if (token[0] == '}')
            break;
        if (!strcmp(token,"model"))
        {
            token[0] = 0;
            if (text)
                Token_14083B530(text,token);
            Copy_1411BD6D0(model,token,2048);
            model[2047] = 0;
            int index = 0;
            if (*model)
            {
                int found = g_Models_14D413E20->vt->Find(g_Models_14D413E20,model);
                index = found < 0 ? 0 : found;
            }
            SetModel_1407DBE00(self,index);
            break;
        }
        token[0] = 0;
        if (text)
            text = Token_14083B530(text,token);
    }
}

// @decomp va=0x140637f00 symbol=SpawnClientBrush_140637F00 status=cleaned name=SpawnClientBrush subsys=client_entities
extern "C" const char *SpawnClientBrush_140637F00(Data *data)
{
    ++g_Creating_14D4138EC;
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
    void *memory = g_Allocator_14D40B538->Alloc(0xa40);
    memset(memory,0,0xa40);
    Brush *self = memory ? Construct_1406381B0(memory) : nullptr;
    --g_Creating_14D4138EC;
    if (self)
    {
        self->vt->Init(self,nullptr,0);
        Parse_1407D57A0(self,data);
        ParseModel(self,data->text);
        if (auto model = self->render.vt->GetModel(&self->render))
        {
            auto collision = g_Models_14D413E20->vt->GetCollision(g_Models_14D413E20,model);
            self->collision = GetSolid_1402EC0C0(collision,0);
            s64 index = g_Count_16434DB80++;
            g_Brushes_16434D9F0[index] = self;
        }
    }
    return data->next;
}
}
