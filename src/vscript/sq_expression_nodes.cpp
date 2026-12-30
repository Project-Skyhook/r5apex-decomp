// Squirrel compiler expression nodes.
#include "vscript/script_numeric.h"

namespace SQExpression
{
using namespace ScriptNumeric;

struct ExprNode
{
    s32   m_type;   // +0x00
    u32   m_loc;    // +0x04
    s32   m_numOps; // +0x08
    u32   pad0C;
    void* m_pPrev;  // +0x10
    Value m_val;    // +0x18
    ExprNode* m_operands[1];
};

static_assert(sizeof(ExprNode) == 0x30, "Expression node size");

struct LexState
{
    u8  pad00[0x18];
    u32 m_line; // +0x18
    u32 m_col;  // +0x1C
};

struct SharedArena
{
    u8    pad00[0x4008];
    void* m_pLastNode; // +0x4008
    u8    pad4010[0x1F8];
    u8*   m_pTypes;    // +0x4208
    u8    pad4210[0x58];
    u8*   m_pCur;      // +0x4268
    u8*   m_pEnd;      // +0x4270
};

struct SQCompiler
{
    u8           pad00[0x4510];
    SharedArena* m_pShared; // +0x4510
    u8           pad4518[0x20];
    s32          m_nUsed;   // +0x4538
    u32          pad453C;
    LexState*    m_pLex;    // +0x4540
};

extern "C" void SQCompiler_Error_141084F60(SQCompiler* self, const char* msg);

} // namespace SQExpression

using namespace SQExpression;

// @decomp va=0x141087610 size=189 symbol=SQCompiler_AllocExprNode_141087610 status=cleaned name=SQFuncState::AllocExpNode subsys=squirrel_vm
extern "C" DECOMP_NOINLINE ExprNode* SQCompiler_AllocExprNode_141087610(SQCompiler* self, s32 type, s32 numOps)
{
    s32 size = (numOps * 8 + s32(sizeof(ExprNode)) + 7) & ~7;
    self->m_nUsed += size;
    ExprNode* node = reinterpret_cast<ExprNode*>(self->m_pShared->m_pCur);
    self->m_pShared->m_pCur += size;
    if (self->m_pShared->m_pCur > self->m_pShared->m_pEnd)
        SQCompiler_Error_141084F60(self, "Out of room for expression nodes");
    node->m_val.tag = 0x01000001u;
    std::memset(&node->m_val.object, 0, sizeof(node->m_val.object));
    node->m_type = type;
    node->m_loc = self->m_pLex->m_line | (self->m_pLex->m_col << 22);
    node->m_numOps = numOps;
    node->m_pPrev = self->m_pShared->m_pLastNode;
    return node;
}

// @decomp va=0x1410876d0 size=183 symbol=SQCompiler_MakeConstNode_1410876D0 status=cleaned name=SQCompiler::MakeConstNode subsys=squirrel_vm
extern "C" DECOMP_NOINLINE ExprNode* SQCompiler_MakeConstNode_1410876D0(SQCompiler* self, const Value* val, void* typeInfo)
{
    ExprNode* node = SQCompiler_AllocExprNode_141087610(self, 5, 0);
    Value& dest = node->m_val;
    if (val->type & 0x08000000u)
    {
        RefCounted* obj = val->object;
        ++obj->refs;
    }
    Value src = *val;
    ReplaceSlot(dest, src);
    if (typeInfo)
    {
        node->m_pPrev = typeInfo;
    }
    else
    {
        u32 bucket = (((val->type + 1) * 0x9E3779B9u) / 62617u) & 0x3FFFu;
        node->m_pPrev = self->m_pShared->m_pTypes + (static_cast<u64>(bucket) << 4);
    }
    return node;
}
