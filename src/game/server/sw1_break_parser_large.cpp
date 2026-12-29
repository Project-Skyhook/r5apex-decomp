// Server break parser parse key value.
#include "tier0/platform.h"

namespace
{
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

struct BreakModel
{
    float offset[3];
    char modelName[512];
    char placementName[512];
    float fadeTime;
    float fadeDist;
    float health;
    float burstScale;
    int collisionGroup;
    bool isRagdoll;
    bool placementIsBone;
    bool isMotionDisabled;
    int mpBreakMode;
};

struct BreakParser
{
    void* methods;
    float defaultBurstScale;
    int defaultCollisionGroup;
    bool wroteCollisionGroup;
};

extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);
extern "C" void ParseFloats_140C428D0(float*, int, const char*);
extern "C" double ParseDouble_1411B2F0C(const char*);
extern "C" int ParseInt_1411ADD80(const char*);

static FORCEINLINE void CopyName(char (&dest)[512], const char* value)
{
    CopyText_1411BD6D0(dest, value, sizeof(dest));
    dest[sizeof(dest) - 1] = 0;
}
}

// @decomp va=0x140c0df20 symbol=BreakParser_ParseKeyValue_140C0DF20 status=cleaned name=BreakParser_ParseKeyValue subsys=server_and_world
extern "C" DECOMP_NOINLINE void BreakParser_ParseKeyValue_140C0DF20(
    BreakParser* parser, BreakModel* model, const char* key, const char* value)
{
    if (!Compare_140466D30(key, "model"))
        CopyName(model->modelName, value);
    else if (!Compare_140466D30(key, "ragdoll"))
    {
        CopyName(model->modelName, value);
        model->isRagdoll = true;
    }
    else if (!Compare_140466D30(key, "motiondisabled"))
        model->isMotionDisabled = true;
    else if (!Compare_140466D30(key, "offset"))
        ParseFloats_140C428D0(model->offset, 3, value);
    else if (!Compare_140466D30(key, "health"))
        model->health = float(ParseDouble_1411B2F0C(value));
    else if (!Compare_140466D30(key, "fadetime"))
    {
        model->fadeTime = float(ParseDouble_1411B2F0C(value));
        if (!parser->wroteCollisionGroup)
            model->collisionGroup = 1;
    }
    else if (!Compare_140466D30(key, "fadedist"))
        model->fadeDist = float(ParseDouble_1411B2F0C(value));
    else if (!Compare_140466D30(key, "debris"))
    {
        model->collisionGroup = ParseInt_1411ADD80(value) > 0 ? 1 : 4;
        parser->wroteCollisionGroup = true;
    }
    else if (!Compare_140466D30(key, "burst"))
        model->burstScale = float(ParseDouble_1411B2F0C(value));
    else if (!Compare_140466D30(key, "placementbone"))
    {
        CopyName(model->placementName, value);
        model->placementIsBone = true;
    }
    else if (!Compare_140466D30(key, "placementattachment"))
    {
        CopyName(model->placementName, value);
        model->placementIsBone = false;
    }
    else if (!Compare_140466D30(key, "multiplayer_break"))
    {
        if (!Compare_140466D30(value, "server"))
            model->mpBreakMode = 1;
        else if (!Compare_140466D30(value, "client"))
            model->mpBreakMode = 2;
    }
}
