#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: RefreshCombatAttachments.
// ---------------------------------------------------------------------------

namespace
{
struct Renderable
{
    struct Methods
    {
        void* reserved[0x58 / 8];
        void* (*GetModel)(Renderable*);
        void* reserved60[(0xd0 - 0x60) / 8];
        int (*LookupAttachment)(Renderable*, const char*);
    }* methods;
};

struct CombatEntity
{
    struct Methods
    {
        void* reserved[0x4b8 / 8];
        bool (*UsesDirectAttachments)(CombatEntity*);
        void* reserved4C0[(0x598 - 0x4c0) / 8];
        bool (*HasScriptAttachments)(CombatEntity*);
    }* methods;
    byte reserved08[8];
    Renderable renderable;
    byte reserved18[0xe78 - 0x18];
    int propGun;
    int propGunAlt;
    byte reserved0E80[0x10e0 - 0xe80];
    void* studioHeader;
    byte reserved10E8[0x173c - 0x10e8];
    int muzzleFlash;
    int muzzleFlash2;
    int rifleHolster;
    int sidearmHolster;
    int antiTitanHolster;
    byte reserved1750[0x1a34 - 0x1750];
    int scriptIndex;
};

struct AttachmentScript
{
    byte reserved[0x95c];
    bool useDefaultHolsters;
    byte tail[0x1ac8 - 0x95d];
};

extern "C" void OnModelChanged_1405FC7D0(CombatEntity*);
extern "C" void InitStudioHeader_1407CA870(CombatEntity*);
extern "C" AttachmentScript* g_AttachmentScripts_16570C5C0;

FORCEINLINE int Lookup(Renderable& renderable, const char* name)
{
    return renderable.methods->LookupAttachment(&renderable, name);
}
}

// @decomp va=0x1406026a0 symbol=RefreshCombatAttachments_1406026A0 status=cleaned name=RefreshCombatAttachments subsys=client_entities
extern "C" DECOMP_NOINLINE void RefreshCombatAttachments_1406026A0(CombatEntity* entity)
{
    OnModelChanged_1405FC7D0(entity);
    if (!entity->studioHeader && entity->renderable.methods->GetModel(&entity->renderable))
        InitStudioHeader_1407CA870(entity);

    if (entity->studioHeader)
    {
        bool direct = entity->methods->UsesDirectAttachments(entity);
        bool script = entity->methods->HasScriptAttachments(entity);
        if (direct || (script &&
            g_AttachmentScripts_16570C5C0[(entity->methods->HasScriptAttachments(entity) ? entity : nullptr)->scriptIndex].useDefaultHolsters != direct))
        {
            entity->rifleHolster = Lookup(entity->renderable, "RIFLE_HOLSTER");
            entity->sidearmHolster = Lookup(entity->renderable, "SIDEARM_HOLSTER");
            entity->antiTitanHolster = Lookup(entity->renderable, "ANTI_TITAN_HOLSTER");
        }

        if (direct || script)
        {
            int muzzleFlash = Lookup(entity->renderable, "muzzle_flash");
            if (muzzleFlash == 0)
                muzzleFlash = -1;
            entity->muzzleFlash = muzzleFlash;
            if (muzzleFlash != -1)
            {
                int muzzleFlash2 = Lookup(entity->renderable, "muzzle_flash2");
                if (muzzleFlash2 == 0)
                    muzzleFlash2 = -1;
                entity->muzzleFlash2 = muzzleFlash2;
            }
        }

        entity->propGun = Lookup(entity->renderable, "PROPGUN");
        entity->propGunAlt = Lookup(entity->renderable, "PROPGUN_ALT");
    }
    else
    {
        entity->propGun = -1;
        entity->propGunAlt = -1;
    }
}
