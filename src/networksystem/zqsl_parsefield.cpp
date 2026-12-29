// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Directory;
struct Structure;
struct Record { const char* name; size_t index; };
union Option { char text[8]; size_t value; };
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" int ToInt_1411ADD80(const char*);
extern "C" Record* FindNetRecord_14035D810(const char*, Directory*);
extern "C" Record* FindNetRecord_14035DA00(const char*, Directory*);
extern "C" bool AddPersistenceField_14035DF80(Directory*, Structure*, int, size_t, const char*, const char*);
extern "C" void Error_140464C60(const char*, ...);
extern "C" void ParseFields_14035DD40(const char*, char*, size_t, char*, size_t, char*, size_t, char*);

// The declaration parser uses fixed buffer sizes.
static DECOMP_NOINLINE void ParsePersistenceTypeDeclaration_14035DD40(
    const char* line, char* type, size_t typeSize, char* option, size_t optionSize,
    char* name, size_t nameSize, char* extent, size_t extentSize)
{
    ParseFields_14035DD40(line, type, 64, option, 8, name, 64, extent);
}

static FORCEINLINE const unsigned char* Cursor(const unsigned char* p)
{
    return reinterpret_cast<const unsigned char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)p)));
}

static FORCEINLINE int FoldLower(int character) {
    return static_cast<unsigned int>(character - 'A') <= ('Z' - 'A') ? character + ('a' - 'A') : character;
}

static FORCEINLINE int CompareType(const unsigned char* rhs, const unsigned char* lhs) {
    for (;;) {
        int left = lhs[0], right = rhs[0];
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
        left = lhs[1];
        right = rhs[1];
        lhs = Cursor(lhs + 2);
        rhs = Cursor(rhs + 2);
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
    }
}
}

// @decomp va=0x14035e300 symbol=ParsePersistenceField_14035E300 status=cleaned name=ParsePersistenceField subsys=network
extern "C" DECOMP_NOINLINE bool ParsePersistenceField_14035E300(const char* line, Directory* dir, Structure* owner)
{
    char type[64], name[64], extent[64];
    Option option;
    ParsePersistenceTypeDeclaration_14035DD40(line, type, 64, option.text, 8, name, 64, extent, 64);
    if (!type[0] || !name[0])
    {
        Error_140464C60("Couldn't parse var type and/or name from line: %s\n", line);
        return false;
    }
    int kind;
    size_t subtype;
    if (!CompareType((const byte*)"bool", (const byte*)type))
    {
        subtype = option.value;
        kind = 0;
    }
    else if (!CompareType((const byte*)"int", (const byte*)type))
    {
        subtype = option.value;
        kind = 1;
    }
    else if (!CompareType((const byte*)"float", (const byte*)type))
    {
        subtype = option.value;
        kind = 2;
    }
    else if (!Compare_140466D30(type, "string"))
    {
        int size = ToInt_1411ADD80(option.text);
        if (size <= 0)
        {
            if (*option.text)
                Error_140464C60("Cannot define a string with size argument of \"%s\".", option.text);
            else
                Error_140464C60("String defs require a size argument (ex: \"string{32}\".\n");
            goto invalid;
        }
        kind = 3;
        subtype = size;
    }
    else if (Record* record = FindNetRecord_14035D810(type, dir))
    {
        kind = 4;
        subtype = record->index;
    }
    else if (Record* other = FindNetRecord_14035DA00(type, dir))
    {
        kind = 5;
        subtype = other->index;
    }
    else
    {
invalid:
        Error_140464C60("Unrecognized type '%s' or invalid argument for var '%s', line:\n  %s\n", type, name, line);
        return false;
    }
    return AddPersistenceField_14035DF80(dir, owner, kind, subtype, name, extent) != false;
}
