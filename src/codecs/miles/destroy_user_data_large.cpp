// Source Engine vscript (codecs/miles): SQUserData destructor releasing script userdata.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct WeakRef
{
    u8 pad[0x28];
    u32 type;
    u32 offset;
    void* object;
};

struct UserData;
struct State
{
    u8 pad[0x4288];
    UserData* head;
};

struct UserData
{
    const void* vtable;
    int refs;
    WeakRef* weak;
    u8 pad[0x10];
    UserData* next;
    UserData* prev;
    State* state;
    RefCounted* delegate;
    u8 data[0x20];
};

extern "C" const void* UserDataVtable_1415B6288[];
extern "C" const void* RefCountedVtable_1414D5BC0[];
extern "C" void Free_14117FCF0(void*, size_t);

__forceinline void Unlink(UserData*& head, UserData* self)
{
    UserData* prev = self->prev;
    UserData* next = self->next;
    if (prev)
        prev->next = next;
    else
        head = next;
    if (self->next)
        self->next->prev = self->prev;
    self->next = nullptr;
    self->prev = nullptr;
}
}

// @decomp va=0x141061020 symbol=Miles_DestroyUserData_141061020 status=cleaned name=SQUserData::Destroy subsys=audio_and_miles
extern "C" __declspec(noinline) UserData* Miles_DestroyUserData_141061020(UserData* self, unsigned flags)
{
    self->vtable = UserDataVtable_1415B6288;
    if (self->refs >= 0)
    {
        Unlink(self->state->head, self);
    }
    if (self->delegate)
    {
        if (--self->delegate->refs == 0)
            self->delegate->Release();
        self->delegate = nullptr;
    }
    self->delegate = nullptr;
    self->vtable = RefCountedVtable_1414D5BC0;
    if (self->weak)
    {
        self->weak->type = 0x01000001;
        self->weak->offset = 0;
        self->weak->object = nullptr;
    }
    if (flags & 1)
        Free_14117FCF0(self, sizeof(UserData));
    return self;
}
