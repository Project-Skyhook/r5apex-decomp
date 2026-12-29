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
struct Vec { float x, y, z; };
struct Fluid
{
    int index;
    char surface[512];
    byte pad[4];
    float plane[4];
    Vec velocity;
    float damping;
    byte gap[0x14];
    int contents;
};
static_assert(sizeof(Fluid) == 0x240, "");

struct Solid
{
    char name[512], parent[512], surface[512];
    Vec center;
    int index;
    byte reserved[8];
    Vec* overrideCenter;
    float mass, inertia, damping, rotDamping;
    byte pad[24];
    float volume, drag;
    bool collisionsEnabled;
};
static_assert(sizeof(Solid) == 0x658, "");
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

// @decomp va=0x1405935c0 symbol=ParseSolid_1405935C0 status=cleaned name=CVPhysicsParse::ParseSolid subsys=physics
extern "C" DECOMP_NOINLINE void ParseSolid_1405935C0(Parser* parser, Solid* solid, Handler* handler)
{
    char key[1024], value[1024];
    *key = 0;
    if (handler)
        handler->methods->Defaults(handler, solid);
    else
        memset(solid, 0, sizeof(*solid));
    solid->collisionsEnabled = false;
    while (parser->current)
    {
        parser->Read(key, value);
        if (*key == '}')
        {
            NextBlock_140593410(parser);
            return;
        }
        if (!CompareKey((const byte*)"index", (const byte*)key))
            solid->index = atoi(value);
        else if (!CompareKey((const byte*)"name", (const byte*)key))
        {
            strncpy(solid->name, value, 512);
            solid->name[511] = 0;
        }
        else if (!CompareKey((const byte*)"parent", (const byte*)key))
        {
            strncpy(solid->parent, value, 512);
            ((char*)Cursor((const byte*)solid->parent))[511] = 0;
        }
        else if (!CompareKey((const byte*)"surfaceprop", (const byte*)key))
        {
            strncpy(solid->surface, value, 512);
            ((char*)Cursor((const byte*)solid->surface))[511] = 0;
        }
        else if (!CompareKey((const byte*)"mass", (const byte*)key))
            solid->mass = float(atof(value));
        else if (!CompareKey((const byte*)"massCenterOverride", (const byte*)key))
        {
            Vec* __restrict center = (Vec*)Cursor((const byte*)&solid->center);
            float x, y, z;
            Scan_1401DBD60(value, "%f %f %f", &x, &y, &z);
            center->x = x;
            center->y = y;
            center->z = z;
            solid->overrideCenter = center;
        }
        else if (!Compare_140466D30(key, "inertia"))
            solid->inertia = float(atof(value));
        else if (!Compare_140466D30(key, "damping"))
            solid->damping = float(atof(value));
        else if (!Compare_140466D30(key, "rotdamping"))
            solid->rotDamping = float(atof(value));
        else if (!Compare_140466D30(key, "volume"))
            solid->volume = float(atof(value));
        else if (!Compare_140466D30(key, "drag"))
            solid->drag = float(atof(value));
        else if (!Compare_140466D30(key, "rollingdrag"))
            continue;
        else if (handler)
            handler->methods->ReadKey(handler, solid, key, value);
    }
}

// @decomp va=0x140594470 symbol=ParseFluid_140594470 status=cleaned name=CVPhysicsParse::ParseFluid subsys=physics
extern "C" DECOMP_NOINLINE void ParseFluid_140594470(Parser* parser, Fluid* fluid, Handler* handler)
{
    char key[1024], value[1024];
    *key = 0;
    fluid->index = -1;
    if (handler)
        handler->methods->Defaults(handler, fluid);
    else
    {
        memset(fluid, 0, sizeof(*fluid));
        strcpy(fluid->surface, "water");
    }
    while (parser->current)
    {
        parser->Read(key, value);
        if (*key == '}')
        {
            NextBlock_140593410(parser);
            return;
        }
        if (!CompareKey((const byte*)"index", (const byte*)key))
            fluid->index = atoi(value);
        else if (!CompareKey((const byte*)"damping", (const byte*)key))
            fluid->damping = float(atof(value));
        else if (!CompareKey((const byte*)"surfaceplane", (const byte*)key))
        {
            float x, y, z, w;
            Scan_1401DBD60(value, "%f %f %f %f", &x, &y, &z, &w);
            fluid->plane[0] = x;
            fluid->plane[1] = y;
            fluid->plane[2] = z;
            fluid->plane[3] = w;
        }
        else if (!CompareKey((const byte*)"currentvelocity", (const byte*)key))
        {
            Vec v;
            Scan_1401DBD60(value, "%f %f %f", &v.x, &v.y, &v.z);
            fluid->velocity.x = v.x;
            fluid->velocity.y = v.y;
            fluid->velocity.z = v.z;
        }
        else if (!CompareKey((const byte*)"contents", (const byte*)key))
            fluid->contents = atoi(value);
        else if (!CompareKey((const byte*)"surfaceprop", (const byte*)key))
        {
            strncpy(fluid->surface, value, 512);
            ((char*)Cursor((const byte*)fluid->surface))[511] = 0;
        }
        else if (handler)
            handler->methods->ReadKey(handler, fluid, key, value);
    }
}
