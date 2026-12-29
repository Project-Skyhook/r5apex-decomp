#include "tier0/platform.h"
#include <string.h>
#include <stdlib.h>
#include <intrin.h>

namespace
{
extern "C" const char* ParseToken_140328120(const char*, char*, int);

struct Parser
{
    void** methods;
    const char* current;
    char block[1024];

    FORCEINLINE void Read(char* key, char* value)
    {
        char token[1024];
        const char* next = ParseToken_140328120(current, token, sizeof(token));
        if (ptrdiff_t(strlen(token)) < 1024)
        {
            strncpy(key, token, 1024);
            key[1023] = 0;
            _strlwr(key);
        }
        if (strcmp(key, "}") == 0)
            *value = 0;
        else
        {
            next = ParseToken_140328120(next, token, sizeof(token));
            if (ptrdiff_t(strlen(token)) < 1024)
            {
                strncpy(value, token, 1024);
                value[1023] = 0;
                _strlwr(value);
            }
        }
        current = next;
    }
};

extern "C" void NextBlock_140593410(Parser*);
extern "C" int Scan_1401DBD60(const char*, const char*, ...);
struct Handler
{
    struct Methods
    {
        void (*ReadKey)(Handler*, void*, const char*, const char*);
        void (*Defaults)(Handler*, void*);
    }* methods;
};
struct Axis
{
    float minimum, maximum, velocity, friction;
};
struct Constraint
{
    byte header[0x78];
    int parent, child;
    Axis x, y, z;
    byte pad[2];
    bool active;
};
static_assert(sizeof(Constraint) == 0xb4, "");
extern "C" int Compare_140466D30(const char*, const char*);

static FORCEINLINE const unsigned char* Cursor(const unsigned char* p)
{
    return reinterpret_cast<const unsigned char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)p)));
}

static FORCEINLINE int FoldLower(int character) {
    return static_cast<unsigned int>(character - 'A') <= ('Z' - 'A') ? character + ('a' - 'A') : character;
}

static FORCEINLINE int CompareKey(const unsigned char* rhs, const unsigned char* lhs) {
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

// @decomp va=0x140593d30 symbol=ParseConstraint_140593D30 status=cleaned name=CVPhysicsParse::ParseRagdollConstraint subsys=physics
extern "C" DECOMP_NOINLINE void ParseConstraint_140593D30(Parser* parser, Constraint* constraint, Handler* handler)
{
    struct TokenBuffer { byte reserved[16]; char key[1024]; } buffer;
    char value[1024];
    char (&key)[1024] = buffer.key;
    *key = 0;
    if (handler)
        handler->methods->Defaults(handler, constraint);
    else
    {
        memset(constraint, 0, sizeof(*constraint));
        constraint->parent = constraint->child = -1;
    }
    constraint->active = true;
    while (parser->current)
    {
        parser->Read(key, value);
        if (*key == '}')
        {
            NextBlock_140593410(parser);
            return;
        }
        if (!CompareKey((const byte*)"parent", (const byte*)key))
            constraint->parent = atoi(value);
        else if (!CompareKey((const byte*)"child", (const byte*)key))
            constraint->child = atoi(value);
        else if (!CompareKey((const byte*)"xmin", (const byte*)key))
            constraint->x.minimum = float(atof(value));
        else if (!CompareKey((const byte*)"xmax", (const byte*)key))
            constraint->x.maximum = float(atof(value));
        else if (!CompareKey((const byte*)"xfriction", (const byte*)key))
        {
            constraint->x.velocity = 0;
            constraint->x.friction = float(atof(value));
        }
        else if (!CompareKey((const byte*)"ymin", (const byte*)key))
            constraint->y.minimum = float(atof(value));
        else if (!Compare_140466D30(key, "ymax"))
            constraint->y.maximum = float(atof(value));
        else if (!Compare_140466D30(key, "yfriction"))
        {
            constraint->y.velocity = 0;
            constraint->y.friction = float(atof(value));
        }
        else if (!Compare_140466D30(key, "zmin"))
            constraint->z.minimum = float(atof(value));
        else if (!Compare_140466D30(key, "zmax"))
            constraint->z.maximum = float(atof(value));
        else if (!Compare_140466D30(key, "zfriction"))
        {
            constraint->z.velocity = 0;
            constraint->z.friction = float(atof(value));
        }
        else if (handler)
            handler->methods->ReadKey(handler, constraint, key, value);
    }
}
