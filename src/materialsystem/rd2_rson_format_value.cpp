// Source Engine materialsystem: RSON_FormatValue implementation.
#include "tier0/platform.h"

namespace
{
struct RsonNode;
struct RsonValue
{
    int type;
    u32 count;
    union
    {
        void* pointer;
        const char* string;
        s64 signedValue;
        u64 unsignedValue;
        double realValue;
        RsonNode* node;
        RsonValue* values;
        RsonNode** nodes;
        const char** strings;
        s64* integers;
        u64* words;
        double* reals;
    } data;
};

extern "C" char* TLS_FormatAppend_140437D00(const char*, ...);
extern "C" void RSON_FormatObject_140444F50(RsonNode*, int);
}

// @decomp va=0x140444fe0 symbol=RSON_FormatValue_140444FE0 status=cleaned name=RSON_FormatValue subsys=rendering
extern "C" DECOMP_NOINLINE void RSON_FormatValue_140444FE0(RsonValue* value, int depth)
{
    switch (value->type)
    {
    case 1:
        TLS_FormatAppend_140437D00("null");
        break;
    case 2:
        TLS_FormatAppend_140437D00("\"%s\"", value->data.string);
        break;
    case 8:
        if (depth > 0)
            TLS_FormatAppend_140437D00("{...}");
        else
            RSON_FormatObject_140444F50(value->data.node, depth);
        break;
    case 16:
        TLS_FormatAppend_140437D00(value->data.unsignedValue ? "true" : "false");
        break;
    case 32:
    case 64:
        TLS_FormatAppend_140437D00("%li", value->data.signedValue);
        break;
    case 128:
        TLS_FormatAppend_140437D00("%lu", value->data.unsignedValue);
        break;
    case 256:
        TLS_FormatAppend_140437D00("%g", value->data.realValue);
        break;
    case 0x1001:
    case 0x1002:
    case 0x1004:
    case 0x1008:
    case 0x1010:
    case 0x1020:
    case 0x1040:
    case 0x1080:
    case 0x1100:
        if (depth > 0)
        {
            TLS_FormatAppend_140437D00("[...]");
            break;
        }
        TLS_FormatAppend_140437D00("[");
        for (u32 i = 0; i < value->count && i < 3; ++i)
        {
            if (i)
                TLS_FormatAppend_140437D00(", ");
            switch (value->type)
            {
            case 0x1001:
                TLS_FormatAppend_140437D00("null");
                break;
            case 0x1002:
                TLS_FormatAppend_140437D00("\"%s\"", value->data.strings[i]);
                break;
            case 0x1004:
                RSON_FormatValue_140444FE0(value->data.values + i, depth + 1);
                break;
            case 0x1008:
            {
                RsonValue element;
                element.type = 8;
                element.data.node = value->data.nodes[i];
                RSON_FormatValue_140444FE0(&element, depth + 1);
                break;
            }
            case 0x1010:
                TLS_FormatAppend_140437D00(value->data.words[i] ? "true" : "false");
                break;
            case 0x1020:
            case 0x1040:
                TLS_FormatAppend_140437D00("%li", value->data.integers[i]);
                break;
            case 0x1080:
                TLS_FormatAppend_140437D00("%lu", value->data.words[i]);
                break;
            case 0x1100:
                TLS_FormatAppend_140437D00("%g", value->data.reals[i]);
                break;
            }
        }
        if (value->count > 3)
            TLS_FormatAppend_140437D00(", ...");
        TLS_FormatAppend_140437D00("]");
        break;
    }
}

