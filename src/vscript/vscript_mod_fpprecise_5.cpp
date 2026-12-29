// @decomp-flags /O2 /fp:precise
#include "tier0/platform.h"

extern "C" void sub_140B1D230(void* dest, int val);
extern "C" void sub_140B1D280(void* dest, float val);
extern "C" void sub_140B2B8D0(void* dest, int val);
extern "C" void sub_14109AED0(void* vm, void* src, void* dest);
extern "C" int sub_1411ADD80(const char* str);
extern "C" double sub_1411B2F0C(const char* str);

struct SQObject
{
    u32 type;
    u32 pad;
    union
    {
        int nInteger;
        float fFloat;
        const char* pString;
    };
};

// Squirrel object type tags
// OT_BOOL    = 0x01000008
// OT_INTEGER = 0x05000002
// OT_FLOAT   = 0x05000004
// OT_STRING  = 0x08000010

// @decomp va=0x14109d050 symbol=SQVM_CastObject status=cleaned name=SQVM_CastObject subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool SQVM_CastObject(void* vm, SQObject* dest, const SQObject* src, int targetType)
{
    switch (targetType)
    {
    case 0x01000008u: // OT_BOOL
        if (src->type & 0x0B)
        {
            sub_140B2B8D0(dest, src->nInteger != 0);
            return true;
        }
        if (src->type == 0x05000004u && src->fFloat == 0.0f)
        {
            sub_140B2B8D0(dest, 0);
            return true;
        }
        sub_140B2B8D0(dest, 1);
        return true;

    case 0x05000002u: // OT_INTEGER
        switch (src->type)
        {
        case 0x01000008u:
            dest->type = 0x05000002u;
            return true;
        case 0x05000004u:
            sub_140B1D230(dest, static_cast<int>(src->fFloat));
            return true;
        case 0x08000010u:
            sub_140B1D230(dest, sub_1411ADD80(src->pString + 64));
            return true;
        default:
            return false;
        }

    case 0x05000004u: // OT_FLOAT
        switch (src->type)
        {
        case 0x01000008u:
            sub_140B1D280(dest, src->nInteger ? 1.0f : 0.0f);
            return true;
        case 0x05000002u:
            sub_140B1D280(dest, static_cast<float>(src->nInteger));
            return true;
        case 0x08000010u:
            sub_140B1D280(dest, static_cast<float>(sub_1411B2F0C(src->pString + 64)));
            return true;
        default:
            return false;
        }

    case 0x08000010u: // OT_STRING
        sub_14109AED0(vm, const_cast<SQObject*>(src), dest);
        return true;

    default:
        return true;
    }
}
