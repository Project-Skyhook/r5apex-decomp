#include <cassert>
#include <intrin.h>
// @decomp-flags /d2SSAOptimizerCFG-
#include "tier0/platform.h"
#include <string.h>

struct SQRefCounted
{
    void** vtbl;
    u32 _uiRef;
};

struct SQString : SQRefCounted
{
    u8 pad[0x28 - 16];
    void* _sharedstate; // 0x28
};

struct SQObject
{
    u32 _type;
    u32 _pad;
    union
    {
        int _nInt;
        SQRefCounted* _pRef;
        SQString* _pString;
        void* _pVal;
    };
};

struct SQTypeNode
{
    int kind;   // 0x00
    int pad04;
    union
    {
        struct
        {
            int arg0; // 0x08
            int arg1; // 0x0C
        };
        u64 raw8;
        void* ptr8;
    };
};

struct SQSharedState
{
    u8 pad0[0x4048];
    void* _strTable; // 0x4048 (16456)
    u8 pad4050[0x4130 - 0x4050];
    void* _structs;  // 0x4130 (16688)
    u8 pad4138[0x4140 - 0x4138];
    void* _enums;    // 0x4140 (16704)
    u8 pad4148[0x41A8 - 0x4148];
    void* _localStructs; // 0x41A8 (16808)
    void* _localEnums;   // 0x41B0 (16816)
    u8 pad41B8[0x4208 - 0x41B8];
    SQTypeNode* _enumTypes; // 0x4208 (16904)
};

struct SQVM
{
    u8 pad0[0x60];
    SQSharedState* _sharedstate; // 0x60 (96)
};

struct SQCompiler
{
    u8 pad0[4];
    int _token;         // 0x04
    void* _fs;          // 0x08
    u8 pad10[0x10];
    u8 _lex[0x14];      // 0x20
    int _prevtok;       // 0x34 (52)
    u8 pad38[0x10];
    const char* _sval;  // 0x48 (72)
    u8 pad50[0x390 - 0x50];
    SQVM* _vm;          // 0x390 (912)
};

struct SQFuncRefDesc
{
    u8 numParams;
    u8 numDefaults;
    u8 isVarArgs;
    u8 pad3;
    s16 returnTypeOff;
    s16 paramTypeOff[32];
};

extern "C" const char* sub_140B2D120(const SQTypeNode* node);
extern "C" SQString* sub_140B34C60(void* table, const char* s, int len);
extern "C" bool sub_140B373C0(void* table, const SQObject* key, SQObject* val);
extern "C" __declspec(noreturn) void sub_141068FB0(SQCompiler* self, const char* fmt, ...);
extern "C" const char* sub_141069040(SQCompiler* self, int tok, char* buf);
extern "C" const char* sub_141069130(SQCompiler* self, char* buf);
extern "C" SQTypeNode* sub_14106D6E0(SQCompiler* self, SQTypeNode* base, SQTypeNode** __restrict cursor, int* __restrict budget);
extern "C" void* sub_14106ECB0(SQCompiler* self, int a, int b, u8 c);
extern "C" int sub_14108B7B0(void* lex);
extern "C" void* sub_14119E100(void* dst, const void* src, size_t n);

namespace
{
static FORCEINLINE int Lex(SQCompiler* self)
{
    int t = sub_14108B7B0(&self->_lex);
    self->_token = t;
    return t;
}

static FORCEINLINE void Expect(SQCompiler* self, int tok)
{
    if (self->_token != tok)
    {
        char got[128];
        char exp[128];
        sub_141068FB0(self, "expected %s, found %s", sub_141069040(self, tok, exp), sub_141069130(self, got));
    }
    Lex(self);
}

static FORCEINLINE void ReleaseObj(SQObject& obj)
{
    if ((obj._type & 0x8000000) != 0)
    {
        SQRefCounted* rc = obj._pRef;
        if (--rc->_uiRef == 0)
            reinterpret_cast<void (*)(SQRefCounted*)>(rc->vtbl[1])(rc);
    }
}

static FORCEINLINE SQTypeNode* AllocNode(SQCompiler* self, SQTypeNode** __restrict cursor, int* __restrict budget)
{
    int rem = *budget;
    if (rem < 1)
        sub_141068FB0(self, "Type too complex to parse");
    SQTypeNode* n = *cursor;
    *cursor = n + 1;
    *budget = rem - 1;
    return n;
}

static FORCEINLINE int UnwrapAlias(SQTypeNode* n)
{
    if (n->kind == 8)
        return *reinterpret_cast<int*>(n->ptr8);
    return n->kind;
}
}

// @decomp va=0x14106c9a0 symbol=SQCompiler_ParseType_14106C9A0 status=cleaned name=SQCompiler::ParseType_r subsys=audio_and_miles
extern "C" DECOMP_NOINLINE SQTypeNode* SQCompiler_ParseType_14106C9A0(
    SQCompiler* selfInput, SQTypeNode** __restrict cursor, int* __restrict budget, bool required, bool isGlobal, bool allowAnon, u8 a7)
{
    unsigned __int64 selfBits;
    _addcarry_u64(0, reinterpret_cast<unsigned __int64>(selfInput), 0, &selfBits);
    SQCompiler* self = reinterpret_cast<SQCompiler*>(selfBits);
    SQTypeNode* node = AllocNode(self, cursor, budget);
    int tok = self->_token;

    switch (tok)
    {
    case '(':
        Lex(self);
        --(*cursor);
        ++(*budget);
        node = SQCompiler_ParseType_14106C9A0(self, cursor, budget, true, isGlobal, allowAnon, a7);
        Expect(self, ')');
        break;
    case '{':
        if (self->_prevtok != 358)
        {
            if (required)
            {
                char buf[128];
                sub_141068FB0(self, "Expected type, found %s", sub_141069130(self, buf));
            }
            return nullptr;
        }
        goto parse_struct;
    case 364:
        Lex(self);
        node->kind = 0;
        node->arg0 = 0;
        break;
    case 359:
        Lex(self);
        node->kind = 0;
        node->arg0 = 0x5000002;
        break;
    case 360:
        Lex(self);
        node->kind = 0;
        node->arg0 = 0x5000004;
        break;
    case 361:
        Lex(self);
        node->kind = 0;
        node->arg0 = 0x1000008;
        break;
    case 362:
        Lex(self);
        node->kind = 0;
        node->arg0 = 0x8000010;
        break;
    case 374:
        Lex(self);
        node->kind = 0;
        node->arg0 = 0x8000400;
        break;
    case 363:
        Lex(self);
        node->kind = 0;
        node->arg0 = 0x40000;
        break;
    case 365:
        Lex(self);
        node->kind = 0;
        node->arg0 = 0xA000020;
        if (self->_token == '<')
        {
            node->kind = 7;
            Lex(self);
            SQTypeNode* keyType = SQCompiler_ParseType_14106C9A0(self, cursor, budget, true, isGlobal, allowAnon, a7);
            node->arg0 = static_cast<int>(keyType - node);
            if (self->_token == ',')
            {
                if (node[node->arg0].kind == 3)
                    sub_141068FB0(self, "Tables indexed by structs always use references; remove redundant &");
                Lex(self);
                SQTypeNode* valType = SQCompiler_ParseType_14106C9A0(self, cursor, budget, true, isGlobal, allowAnon, a7);
                node->arg1 = static_cast<int>(valType - node);
            }
            else
            {
                node->arg1 = node->arg0;
                SQTypeNode* varKey = AllocNode(self, cursor, budget);
                varKey->kind = 0;
                varKey->arg0 = 0;
                node->arg0 = static_cast<int>(varKey - node);
            }
            if (node[node->arg1].kind == 3)
                sub_141068FB0(self, "Tables of structs always use references; remove redundant &");
            Expect(self, '>');
        }
        break;
    case 366:
        Lex(self);
        node->kind = 0;
        node->arg0 = 0x8000040;
        if (self->_token == '<')
        {
            node->kind = 6;
            Lex(self);
            SQTypeNode* elemType = SQCompiler_ParseType_14106C9A0(self, cursor, budget, true, isGlobal, allowAnon, a7);
            if (elemType->kind == 3)
                sub_141068FB0(self, "Dynamic arrays of structs always use references; remove redundant &");
            node->arg1 = static_cast<int>(elemType - node);
            Expect(self, '>');
        }
        break;
    case 367:
        Lex(self);
        node->kind = 0;
        node->arg0 = 0x1000001;
        break;
    case 368:
        Lex(self);
        node->kind = 0;
        node->arg0 = 0xA400000;
        break;
    case 258:
        {
            SQSharedState* ss = self->_vm->_sharedstate;
            SQString* str = sub_140B34C60(ss->_strTable, self->_sval, -1);
            _ReadWriteBarrier();
            SQObject key;
            *reinterpret_cast<u64*>(&key._type) = 0x8000010ULL;
            key._pString = str;
            SQObject val;
            *reinterpret_cast<u64*>(&val._type) = 0x1000001ULL;
            str->_sharedstate = ss;
            unsigned __int64 sb2;
            _addcarry_u64(0, reinterpret_cast<unsigned __int64>(str), 0, &sb2);
            ++reinterpret_cast<SQString*>(sb2)->_uiRef;
            val._pVal = nullptr;

            auto releaseStr = [](SQString* s) {
                if (--s->_uiRef == 0)
                    reinterpret_cast<void (*)(SQRefCounted*)>(s->vtbl[1])(s);
            };
            void* localStructs = self->_vm->_sharedstate->_localStructs;
            if ((localStructs && sub_140B373C0(localStructs, &key, &val)) ||
                sub_140B373C0(self->_vm->_sharedstate->_structs, &key, &val))
            {
                if (isGlobal)
                {
                    void* ls = self->_vm->_sharedstate->_localStructs;
                    if (ls && sub_140B373C0(ls, &key, &val))
                        sub_141068FB0(self, "Non-global structs may not be used in a global context");
                }
                Lex(self);
                node->ptr8 = val._pVal;
                node->kind = 2;
                ReleaseObj(val);
                releaseStr(str);
                break;
            }

            SQObject enumVal;
            *reinterpret_cast<u64*>(&enumVal._type) = 0x1000001ULL;
            enumVal._pVal = nullptr;
            void* localEnums = self->_vm->_sharedstate->_localEnums;
            if ((localEnums && sub_140B373C0(localEnums, &key, &enumVal)) ||
                sub_140B373C0(self->_vm->_sharedstate->_enums, &key, &enumVal))
            {
                Lex(self);
                int enumIdx = static_cast<int>(enumVal._nInt);
                node->kind = 8;
                node->ptr8 = self->_vm->_sharedstate->_enumTypes + enumIdx;
                if ((enumVal._type & 0x8000000) != 0)
                {
                    _ReadWriteBarrier();
                    SQRefCounted* rc = enumVal._pRef;
                    if (--rc->_uiRef == 0)
                        reinterpret_cast<void (*)(SQRefCounted*)>(rc->vtbl[1])(rc);
                }
                ReleaseObj(val);
                releaseStr(str);
                break;
            }

            if (required)
            {
                char buf[128];
                sub_141068FB0(self, "Expected type, found %s", sub_141069130(self, buf));
            }
            ReleaseObj(enumVal);
            ReleaseObj(val);
            releaseStr(str);
            return nullptr;
        }
    case 358:
        Lex(self);
        if (self->_token == 258)
            sub_141068FB0(self, "Structs used as the type of an individual variable may not be given a name");
    parse_struct:
        if (!allowAnon)
            sub_141068FB0(self, "Unnamed struct not allowed here");
        node->kind = 2;
        node->ptr8 = sub_14106ECB0(self, 0, 0, a7);
        break;
        default:
            if (required)
            {
                char buf[128];
                sub_141068FB0(self, "Expected type, found %s", sub_141069130(self, buf));
            }
            return nullptr;
    }

    for (;;)
    {
        switch (self->_token)
        {
        case '&':
        {
            SQTypeNode* inner = node;
            int innerKind = UnwrapAlias(node);
            if (innerKind != 1 && innerKind != 2)
                sub_141068FB0(self, "Cannot have reference to simple type \"%s\"", sub_140B2D120(node));
            Lex(self);
            node = AllocNode(self, cursor, budget);
            node->kind = 3;
            node->arg0 = static_cast<int>(inner - node);
            break;
        }
        case '[':
            node = sub_14106D6E0(self, node, cursor, budget);
            break;
        case 371:
        {
            Lex(self);
            SQTypeNode* retType = node;
            if (UnwrapAlias(node) == 3)
                sub_141068FB0(self, "Types of locals or function parameters are always treated as references; remove redundant &");
            int rem = *budget;
            if (rem < 1)
                sub_141068FB0(self, "Type too complex to parse");
            node = *cursor;
            assert(rem >= 2);
            SQFuncRefDesc desc;
            desc.returnTypeOff = static_cast<s16>(retType - node);
            desc.paramTypeOff[0] = 1;
            _WriteBarrier();
            node->kind = 5;
            node[1].kind = 0;
            node[1].arg0 = 0;
            *cursor = node + 2;
            *budget = rem - 2;
            desc.numDefaults = 0;
            desc.isVarArgs = 0;

            int numParams = 1;
            bool seenDefault = false;
            Expect(self, '(');
            if (self->_token == ')')
            {
                Lex(self);
            }
            else
            {
                int ptok = self->_token;
                if (ptok == 312)
                {
                parse_varargs:
                    desc.isVarArgs = 1;
                    ptok = Lex(self);
                }
                else
                {
                    for (;;)
                    {
                        if (numParams >= 32)
                            sub_141068FB0(self, "Too many parameters in functionref type");
                        SQTypeNode* paramType = SQCompiler_ParseType_14106C9A0(self, cursor, budget, true, isGlobal, allowAnon, a7);
                        if (UnwrapAlias(paramType) == 3)
                            sub_141068FB0(self, "Types of locals or function parameters are always treated as references; remove redundant &");
                        desc.paramTypeOff[numParams++] = static_cast<s16>(paramType - node);
                        ptok = self->_token;
                        if (ptok == 258)
                            ptok = Lex(self);
                        if (ptok == '=')
                        {
                            int litTok = Lex(self);
                            if (litTok != 259 && litTok != 260 && litTok != 261 && litTok != 278 && litTok != 315 && litTok != 375 && litTok != 316)
                            {
                                char buf[128];
                                sub_141068FB0(
                                    self,
                                    "Default value in functionref type must be a literal. The actual value is ignored. (Found %s)",
                                    sub_141069130(self, buf));
                            }
                            ptok = Lex(self);
                            ++desc.numDefaults;
                            seenDefault = true;
                        }
                        else if (seenDefault)
                        {
                            sub_141068FB0(self, "All parameters with default values must be at the end of the parameter list");
                        }
                        if (ptok != ',')
                            break;
                        if (Lex(self) == 312)
                            goto parse_varargs;
                    }
                }
                if (ptok != ')')
                {
                    char got[128];
                    char exp[128];
                    sub_141068FB0(self, "expected %s, found %s", sub_141069040(self, ')', exp), sub_141069130(self, got));
                }
                Lex(self);
            }
            desc.numParams = static_cast<u8>(numParams);
            size_t descSize = static_cast<size_t>(2 * numParams + 6);
            int rem2 = *budget;
            int slots = static_cast<int>((descSize + 15) >> 4);
            if (rem2 < slots)
                sub_141068FB0(self, "Type too complex");
            rem2 -= slots;
            void* dst = *cursor + rem2;
            node->ptr8 = dst;
            *budget = rem2;
            sub_14119E100(dst, &desc, descSize);
            break;
        }
        case 373:
        {
            SQTypeNode* orig = node;
            int kind = node->kind;
            if (kind == 8)
            {
                node = reinterpret_cast<SQTypeNode*>(node->ptr8);
                kind = node->kind;
            }
            if (kind == 0)
            {
                if (node->arg0 == 0x1000001)
                    sub_141068FB0(self, "Cannot use \"ornull\" on type \"void\", because it only stores null anyway");
                if (node->arg0 == 0)
                    sub_141068FB0(self, "Cannot use \"ornull\" on type \"var\", because it already allows null");
            }
            else
            {
                if (kind == 4)
                    sub_141068FB0(self, "Cannot use \"ornull\" on type \"%s\", because it already has \"ornull\"", sub_140B2D120(node));
                if (kind == 3)
                    sub_141068FB0(self, "\"ornull\" used on structs always creates a reference; remove redundant &");
            }
            Lex(self);
            node = AllocNode(self, cursor, budget);
            node->kind = 4;
            node->arg0 = static_cast<int>(orig - node);
            break;
        }
        default:
            return node;
        }
    }
}
