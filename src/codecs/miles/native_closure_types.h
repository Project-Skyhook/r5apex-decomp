#pragma once
#include "tier0/platform.h"
#include <intrin.h>

struct SQRefCounted
{
    void** _vft;
    u32 _refCount;
    u32 _pad0C;
    void Release()
    {
        _refCount += -1;
        if (!_refCount)
        {
            reinterpret_cast<void (*)(SQRefCounted*)>(_vft[1])(this);
        }
    }
};

struct SQString
{
    u8 _pad00[0x28];
    void* _shared;  // +0x28
    s32 _len;       // +0x30
    u8 _pad34[0x0C];
    char _val[1];   // +0x40
};

struct SQObject
{
    u32 _type;
    u32 _pad04;
    union
    {
        s32 _nInt;
        f32 _fFloat;
        SQRefCounted* _pRef;
        SQString* _pStr;
        u64 _u64;
    };
};

struct SQSharedState
{
    u8 _pad0000[0x4048];
    void* _strTable;    // +0x4048
    u8 _pad4050[0x178];
    void* _nativeTable;  // +0x41c8
    u8 _pad41d0[0x260];
    s32 _nContext;      // +0x4430
    u8 _pad4434[0x0C];
    char* _scratch;     // +0x4440
    s32 _scratchSize;   // +0x4448
};

struct SQVM
{
    u8 _pad00[0x58];
    SQObject* _stackBase;   // +0x58
    SQSharedState* _shared; // +0x60
    u8 _pad68[0x10];
    u32 _top;               // +0x78
    u32 _pad7C;
    u64 _f80;
    SQObject* _stack;       // +0x88
};
