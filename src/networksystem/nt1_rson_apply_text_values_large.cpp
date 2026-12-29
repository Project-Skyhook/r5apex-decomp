// Source Engine networksystem: RSON_TxtNextValue implementation.
#include "tier0/platform.h"

namespace
{
struct RsonValue
{
    const char* key;
    int kind;
    int reserved;
    union
    {
        const char* text;
        u64 unsignedInteger;
        s64 signedInteger;
        double number;
    };
    const RsonValue* next;
};

struct CvarValue
{
    struct Methods
    {
        void* reserved[3];
        void (*SetString)(CvarValue*, const char*);
    }* methods;
};

struct Cvar
{
    byte reserved[0x40];
    CvarValue value;
};

struct CommandRegistry
{
    struct Methods
    {
        void* reserved[16];
        Cvar* (*Find)(CommandRegistry*, const char*);
    }* methods;
};

extern "C" CommandRegistry* g_Cvar_14D40B348;
extern "C" const char* FormatTemporary_140437C30(const char*, ...);
}

// @decomp va=0x140327dc0 symbol=RSON_TxtNextValue status=cleaned name=RSON_TxtNextValue subsys=network
extern "C" DECOMP_NOINLINE void RSON_TxtNextValue(const RsonValue* value)
{
    for (; value; value = value->next)
    {
        const char* key = value->key;
        const char* text;
        switch (value->kind)
        {
        case 1: text = FormatTemporary_140437C30("(null)"); break;
        case 2: text = FormatTemporary_140437C30("%s", value->text); break;
        case 8: text = FormatTemporary_140437C30("(object)"); break;
        case 16: text = FormatTemporary_140437C30(value->unsignedInteger ? "true" : "false"); break;
        case 32:
        case 128: text = FormatTemporary_140437C30("%llu", value->unsignedInteger); break;
        case 64: text = FormatTemporary_140437C30("%lli", value->signedInteger); break;
        case 256: text = FormatTemporary_140437C30("%lf", value->number); break;
        case 0x1001: text = FormatTemporary_140437C30("(null array)"); break;
        case 0x1004: text = FormatTemporary_140437C30("(value array)"); break;
        case 0x1002: text = FormatTemporary_140437C30("(string array)"); break;
        case 0x1008: text = FormatTemporary_140437C30("(object array)"); break;
        case 0x1010: text = FormatTemporary_140437C30("(bool array)"); break;
        case 0x1080: text = FormatTemporary_140437C30("(u64 array)"); break;
        case 0x1020: text = FormatTemporary_140437C30("(int array)"); break;
        case 0x1040: text = FormatTemporary_140437C30("(i64 array)"); break;
        case 0x1100: text = FormatTemporary_140437C30("(float array)"); break;
        default: text = FormatTemporary_140437C30("(!!!ERROR!!!)"); break;
        }
        if (text)
        {
            auto* var = g_Cvar_14D40B348->methods->Find(g_Cvar_14D40B348, key);
            if (var)
                var->value.methods->SetString(&var->value, text);
        }
    }
}
