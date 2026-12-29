// Animation prop deletion event.
#include "tier0/platform.h"
#include <string.h>
namespace
{
struct PropEvent
{
    int type;
    char name[265];
    char pad[0x210 - 269];
    int index;
    char pad2[0x31c - 0x214];
};
struct Entity
{
    byte pad[0x58];
    short number;
    byte pad2[0x68 - 0x5a];
    const char* model;
    byte pad3[0xfe0 - 0x70];
    int sequence;
    byte pad4[0x1048 - 0xfe4];
    PropEvent* events[16];
    int count;
};
struct Allocator
{
    struct Methods
    {
        void* slot0;
        void* (*Alloc)(Allocator*, size_t);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" const char* GetSequence_140B4CCF0(Entity*, int);
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" void Format_140269CA0(char*,const char*,...);
extern "C" char* Copy_1411BD6D0(char*,const char*,size_t);
extern "C" PropEvent* Init_1407CB980(void*);
static FORCEINLINE void CopyIdentifier(char* output, const char* name)
{
    size_t i = 0;
    while ((output[i] = name[i]) != 0)
    {
        if (++i == 265)
        {
            output[i - 1] = 0;
            char* last = output + 263;
            u32 continuation = 0;
            while ((static_cast<u8>(last[-static_cast<size_t>(continuation)]) & 0xc0) == 0x80)
                ++continuation;
            char* lead = last - continuation;
            const u32 required = (0xe5000000u >> ((static_cast<byte>(*lead) >> 3) & 0x1e)) & 3;
            if (continuation != required)
                *lead = 0;
            break;
        }
    }
}
}

// @decomp va=0x140b506b0 symbol=QueuePropDeletion_140B506B0 status=cleaned name=QueuePropDeletion subsys=particles
extern "C" DECOMP_NOINLINE void QueuePropDeletion_140B506B0(Entity* self,const char* options,bool append)
{
    if (!options || !strcmp(options,""))
    {
        const char* model = self->model;
        ScriptError_1408DDB70("No Parameter specified for event AE_SV_CREATE_PROP. Trying to destroy prop on model '%s' with sequence '%s'\n",
            model, GetSequence_140B4CCF0(self,self->sequence));
        return;
    }
    char identifier[64], token[256];
    char* out = token;
    if (*options)
    {
        while (*options != ' ' && *options)
            *out++ = *options++;
        *out = 0;
        if (*token)
        {
            Copy_1411BD6D0(identifier,token,sizeof(identifier));
            identifier[63] = 0;
        }
    }
    else
        *out = 0;
    if (!strcmp(identifier,""))
    {
        const char* model = self->model;
        ScriptError_1408DDB70("No string identifier specified for anim prop deletion. Trying to destroy prop on model '%s' with sequence '%s'\n",
            model, GetSequence_140B4CCF0(self,self->sequence));
        return;
    }
    if (append)
        Format_140269CA0(identifier,"%s_%d",identifier,self->number != -1 ? self->number : 0);
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    auto* mem = g_Allocator_14D40B538->methods->Alloc(g_Allocator_14D40B538,sizeof(PropEvent));
    auto* event = mem ? Init_1407CB980(mem) : nullptr;
    event->index = -1;
    event->type = 1;
    CopyIdentifier(event->name,identifier);
    self->events[self->count] = event;
    ++self->count;
}
