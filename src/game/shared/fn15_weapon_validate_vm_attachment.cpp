#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"

struct EntInfoRaw
{
    void* m_pEntity;
    u32 m_serial;
    u32 pad0C;
    u8 pad10[0x10];
};

struct Matrix3x4Raw
{
    float m[3][4];
};

extern "C" u8* sub_1405A7500(void* pEnt);
extern "C" int sub_1405F8440(void* pAnim, const char* name);
extern "C" const char* sub_140620990(void* pEnt);
extern "C" u8* sub_140678300(void* pViewEnt, void* self);
extern "C" const char* sub_1407DC230(void* pEnt);
extern "C" bool sub_1407E81D0(void* pAnim, int attachment, Matrix3x4Raw* outMat);
extern "C" void sub_1408DDB70(const char* fmt, ...);

extern "C" u8 g_Global_141F33F58[];
extern "C" u8* g_Global_14D415040;

static inline u8* ResolveClientEntity(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    u64 off = (u64)(u16)h << 5;
    return (*(u32*)(g_Global_141F33F58 + off + 8) == (h >> 16)) ? *(u8**)(g_Global_141F33F58 + off) : nullptr;
}

static inline const char* GetModelName(u8* pEnt)
{
    u8* pHdr = sub_1405A7500(pEnt);
    u8* pStudio = *(u8**)(pHdr + 8);
    int nameIdx = *(int*)(pStudio + 0x0C);
    return nameIdx ? (const char*)(pStudio + nameIdx) : nullptr;
}

// Validates that a weapon's first-person viewmodel exists, is active, and has the requested attachment.
// @decomp va=0x140a00800 symbol=Func_140A00800 status=cleaned name=C_WeaponX_ValidateViewmodelAttachment subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Func_140A00800(u8* self, const char* attachmentName, int* outAttachment)
{
    typedef bool(__fastcall* BoolFn)(void*);
    typedef u8* (__fastcall* PtrFn)(void*);

    u8* pOwner = ResolveClientEntity(*(u32*)(self + 0x1300));
    if (pOwner && (*(BoolFn**)pOwner)[0x4B8 / 8](pOwner))
    {
        u8* pViewEnt = (*(PtrFn**)pOwner)[0x550 / 8](pOwner);
        u8* pVM = sub_140678300(pViewEnt, self);
        if (pVM)
        {
            if (!sub_1405A7500(pVM))
            {
                if (!(*(BoolFn**)g_Global_14D415040)[0x7E8 / 8](g_Global_14D415040))
                    sub_1408DDB70("PlayWeaponParticleEffect: trying to play an effect on the viewmodel, but player's viewmodel has no model\n");
                return false;
            }

            if (ResolveClientEntity(*(u32*)(pVM + 0x1AC4)) != self)
            {
                if (!(*(BoolFn**)g_Global_14D415040)[0x7E8 / 8](g_Global_14D415040))
                {
                    const char* vmModel = GetModelName(pVM);
                    int vmIdx = *(int*)(pVM + 0x38);
                    const char* weapModel = GetModelName(self);
                    int weapIdx = *(int*)(self + 0x38);
                    sub_1408DDB70(
                        "PlayWeaponParticleEffect: trying to play 1st person effect on weapon %s (%s, %i, model:%s), but that isn't the active viewmodel (%i, model:%s)\n",
                        sub_1407DC230(self),
                        (const char*)(self + 0x16C0),
                        weapIdx,
                        weapModel,
                        vmIdx,
                        vmModel);
                }
                return false;
            }

            int idx = sub_1405F8440(pVM + 0x10, attachmentName);
            *outAttachment = idx;
            Matrix3x4Raw mat;
            if (idx < 0 || !sub_1407E81D0(pVM + 0x10, idx, &mat))
            {
                const char* vmModel = GetModelName(pVM);
                int vmIdx = *(int*)(pVM + 0x38);
                const char* vmName = sub_140620990(pVM);
                sub_1408DDB70(
                    "PlayWeaponParticleEffect: viewmodel entity %s (%s, %i, model:%s) is missing attachment %s\n",
                    sub_1407DC230(pVM),
                    vmName,
                    vmIdx,
                    vmModel,
                    attachmentName);
                return false;
            }
        }
    }
    return true;
}
