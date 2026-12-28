// @decomp-flags /d2ssa-sdsu-trees-
#include "tier0/platform.h"
#include <cstdarg>

namespace
{
using DiagnosticFn = void (*)(void*, const char*, va_list);

struct SourcePosition
{
    u8 pad[0x10];
    int line;
    int column;
};

struct DiagnosticState
{
    u8 pad[0x18];
    int line;
    int column;
};

struct Compiler
{
    u8 pad[0x4540];
    DiagnosticState* state;
    u8 reserved[8];
    DiagnosticFn report;
    void* context;
};

struct Lexer
{
    u8 pad[0x88];
    DiagnosticFn report;
    void* context;
};
}

// @decomp va=0x141084f60 symbol=SQCompiler_Report_141084F60 status=matched name=sub_141084f60 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQCompiler_Report_141084F60(Compiler* self, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    self->report(self->context, format, args);
    va_end(args);
}

// @decomp va=0x14108b3c0 symbol=SQLexer_Report_14108B3C0 status=matched name=sub_14108b3c0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQLexer_Report_14108B3C0(Lexer* self, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    self->report(self->context, format, args);
    va_end(args);
}

// @decomp va=0x141084f90 symbol=SQCompiler_ReportAt_141084F90 status=matched name=sub_141084f90 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQCompiler_ReportAt_141084F90(Compiler* self, const SourcePosition* position, const char* format, ...)
{
    self->state->line = position->line;
    self->state->column = position->column;
    va_list args;
    va_start(args, format);
    self->report(self->context, format, args);
    va_end(args);
}
