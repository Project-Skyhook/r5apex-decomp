#include "vscript/script_numeric.h"

namespace
{
using ScriptNumeric::Value;

struct Node
{
    Value key;
    Value val;
    byte pad[4];
    u16 next;
    byte tail[2];
};

struct TableRecord
{
    byte base[0x48];
    Node* nodes;
    byte reserved[12];
    int head;
    byte tail[8];
};

extern "C" void WriteContainer_14108E380(TableRecord*, char*, char**, int);
extern "C" void WriteObject_1410925B0(Value*, char*, char**, int);
}

// @decomp va=0x14108e650 symbol=WriteTable_14108E650 status=cleaned name=WriteTable subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void WriteTable_14108E650(TableRecord* selfInput, char* image, char** pOut, s32 flag)
{
    u64 selfBits = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(selfInput)));
    TableRecord* self = reinterpret_cast<TableRecord*>(selfBits);
    WriteContainer_14108E380(self, image, pOut, flag);
    s32 idx = self->head;
    if (idx != -1)
    {
        for (;;)
        {
            Node* node = &self->nodes[idx];
            if (node->val.type != 0x1000001)
            {
                auto* dst = reinterpret_cast<Value*>(*pOut);
                *pOut += 2 * sizeof(Value);
                dst[0] = self->nodes[idx].val;
                dst[1] = self->nodes[idx].key;
                WriteObject_1410925B0(&self->nodes[idx].val, reinterpret_cast<char*>(dst), pOut, flag);
                self = reinterpret_cast<TableRecord*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(self))));
                WriteObject_1410925B0(&self->nodes[idx].key, reinterpret_cast<char*>(dst + 1), pOut, flag);
            }
            u16 next = self->nodes[idx].next;
            if (static_cast<s32>(next) == idx)
                break;
            idx = next;
        }
    }
    reinterpret_cast<TableRecord*>(image)->nodes = nullptr;
}
