#include <intrin.h>
#include "tier0/platform.h"

#include <string.h>
namespace
{
struct SharedState;
struct RefCounted
{
    virtual void Destroy() = 0;
    virtual void Release() = 0;
    u32 refs;
    byte reserved[0x1c];
    SharedState* owner;
};

struct Object
{
    u32 type;
    u32 flags;
    union
    {
        RefCounted* ref;
        int integer;
        u64 raw;
    };
};

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr()
    {
        type = 0x1000001;
        flags = 0;
        ref = nullptr;
    }
    FORCEINLINE ObjectPtr(const ObjectPtr& other)
    {
        static_cast<Object&>(*this) = other;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(type)) & 0x08000000u)
            ++ref->refs;
    }

    FORCEINLINE ObjectPtr& operator=(const ObjectPtr& obj)
    {
        if (obj.type & 0x08000000u)
            ++obj.ref->refs;
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            static_cast<Object&>(*this) = obj;
            if (--old->refs == 0)
                old->Release();
        }
        else
            static_cast<Object&>(*this) = obj;
        return *this;
    }

    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};

struct VM
{
    byte pad[0x54];
    u32 bottom;
    ObjectPtr* base;
    SharedState* shared;
    byte pad68[0x10];
    u32 top;
    byte pad7C[12];
    ObjectPtr* stack;

    byte pad90[0x50];
    ObjectPtr root;
    ObjectPtr lastError;

    FORCEINLINE void Push(const ObjectPtr& obj)
    {
        u32 i = top++;
        stack[i] = obj;
    }

    FORCEINLINE void Pop()
    {
        u32 i = top - 1;
        top = i;
        ObjectPtr& slot = stack[i];
        u32 tag = slot.type;
        slot.type = 0x1000001;
        slot.flags = 0;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(tag & 0x08000000)))
        {
            RefCounted* old = slot.ref;
            slot.ref = nullptr;
            if (--old->refs == 0)
                old->Release();
        }
        else
            slot.ref = nullptr;
    }
};
struct Server
{
    byte pad[0xa0c];
    int depth;
    byte padA10[0xf14 - 0xa10];
    char buffer[1024];
    unsigned used;
};
extern "C" char g_Text_16A303CF0[];
extern "C" int Format_1401DBD00(char*, const char*, ...);
extern "C" void SQVM_Throw_14109AED0(VM*, ObjectPtr*, ObjectPtr*);
extern "C" void SQVM_RaiseFmt_1410833A0(VM*, const char*, ...);
extern "C" const char g_CRLF_141334918[3];
extern "C" bool SQDbgServer_BlockingSend(Server*, const char*, int);
extern "C" void StartElement_140B29370(Server*, const char*);
extern "C" void SetAttribute_140B294A0(Server*, const char*, const char*);
extern "C" void SQDbgServer_EndElem_140B296E0(Server*, const char*);

static FORCEINLINE bool Flush(Server* self)
{
    if (self->used)
    {
        if (!SQDbgServer_BlockingSend(self, self->buffer, self->used))
            return false;
        self->used = 0;
    }
    return true;
}

template<size_t N>
static FORCEINLINE void Write(Server* self, const char (&text)[N])
{
    const unsigned length = N - 1;
    unsigned current = self->used;
    if (current + length > sizeof(self->buffer))
    {
        unsigned used = current;
        if (used)
        {
            if (!SQDbgServer_BlockingSend(self, self->buffer, used))
                return;
            self->used = 0;
            used = 0;
        }
        current = used;
        if (current + length > sizeof(self->buffer))
        {
            SQDbgServer_BlockingSend(self, text, length);
            return;
        }
    }
    memcpy(self->buffer + current, text, length);
    self->used += length;
}
}

// @decomp va=0x140b25520 symbol=ReportWatchError_140B25520 status=cleaned name=ReportWatchError subsys=particles
extern "C" DECOMP_NOINLINE void ReportWatchError_140B25520(Server* self, VM* vm, const int* id, const char* type)
{
    vm->Push(vm->lastError);
    ObjectPtr& value = vm->stack[vm->top - 1];
    if (value.type != 0x8000010)
    {
        ObjectPtr tmp;
        SQVM_Throw_14109AED0(vm, &value, &tmp);
        SQVM_RaiseFmt_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", reinterpret_cast<char*>(tmp.ref) + 0x40);
    }
    else
    {
        RefCounted* text = value.ref;
        self->depth = -1;
        Write(self, "<?xml version='1.0' encoding='utf-8'?>");
        StartElement_140B29370(self, "watcherror");
        Format_1401DBD00(g_Text_16A303CF0, "%d", *id);
        SetAttribute_140B294A0(self, "id", g_Text_16A303CF0);
        SetAttribute_140B294A0(self, "type", type);
        SetAttribute_140B294A0(self, "error", reinterpret_cast<char*>(text) + 0x40);
        SQDbgServer_EndElem_140B296E0(self, "watcherror");
        Write(self, g_CRLF_141334918);
        Flush(self);
    }
    vm->Pop();
}
