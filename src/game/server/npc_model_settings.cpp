// @decomp-ltcg
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise /d2mtschedlimit65535
#include "tier0/wide_bits.h"
#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"
#include "game/shared/attachment_transform.h"
#include "mathlib/vector.h"
#include "vscript/script_variant.h"
#include <new>
#include <assert.h>
#include <cstring>
#include <type_traits>

namespace
{
using AttachmentTransform::Matrix;
using ScriptCallback::Variant;
using ScriptCallback::ScriptCall_141055BF0;
using ScriptCallback::g_ServerVM_14D4EA680;

struct CombatCharacter;
struct StudioHdr;

struct AnimationState;
struct ModelInfo
{
    virtual void Reserved() = 0;
    virtual void* LookupModel(int modelIndex) = 0;
    virtual int FindModelIndex(const char* name) = 0;
};

struct CombatCharacter
{
    struct Methods
    {
        void* reserved00[0x80 / 8];
        void (*InvalidatePose)(CombatCharacter*, u32 flags);
        void* reserved88[(0x1b0 - 0x88) / 8];
        int (*LookupAttachment)(CombatCharacter*, const char*);
        void* reserved1b8[(0x8b8 - 0x1b8) / 8];
        float (*SequenceSpeed)(CombatCharacter*, StudioHdr*, int);
    }* methods;
    byte reserved008[0x78 - 8];
    const char* name;
    byte reserved080[0xde - 0x80];
    s16 modelIndex;
    byte reserved0e0[0xb60 - 0xe0];
    byte animation[0xda4 - 0xb60];
    u32 poseMask;
    byte reservedda8[0xfd8 - 0xda8];
    StudioHdr* studioHdr;
    byte reservedfe0[0x5b40 - 0xfe0];
    int settingsIndex;
};

struct ActivityEntry
{
    int activity;
    int first;
    int count;
    int flags;
};

struct ActivityBucket
{
    FORCEINLINE bool Find(const ActivityEntry* key, int& result) const
    {
        int n = size;
        int pos = 0;
        for (; pos < n; ++pos)
            if (entries[pos].activity == key->activity)
                break;
        result = pos != n ? pos : 0;
        return pos != IndexOps::ThroughSimd(n);
    }

    ActivityEntry* entries;
    byte reserved08[0x10];
    int size;
    int padding;
};

struct ActivityTable
{
    ActivityBucket* buckets;
    byte reserved08[0x10];
    int size;
    byte reserved1c[6];
    bool useMask;
    u32 mask;
};

struct ActivityMap
{
    void* studioHeader;
    byte reserved08[8];
    ActivityTable table;
};

struct StudioHdr
{
    byte reserved00[8];
    void* mainHeader;
    byte reserved10[0x858 - 0x10];
    ActivityMap* activityMap;
};

struct GlobalVars
{
    byte reserved00[0x10];
    float curtime;
};

struct ModelSettings
{
    byte reserved0000[0x52];
    char sequenceName[0x148 - 0x52];
    const char* overrideModel;
    byte reserved0150[0x10d4 - 0x150];
    int sequenceOptions;
    int sequenceDefinition;
    int pairBucket;
    byte reserved10e0[0x10ec - 0x10e0];
    char focusNames[14][80];
    byte reserved154c[0x181c - 0x154c];
    char onLeechName[0x1870 - 0x181c];
    void* onLeechFunction;
    byte reserved1878[0x1944 - 0x1878];
    float speedScale;
    byte reserved1948[0x19e0 - 0x1948];
    bool initialized;
    byte reserved19e1[3];
    int referenceAttachment;
    int headAttachment;
    int chestAttachment;
    int focusCount;
    int focusAttachment[14];
    int muzzleCount;
    int muzzleAttachment[4];
    byte reserved1a40[8];
    bool canTurn;
    bool canRunUp;
    bool canWallHop;
    bool canDodgeRun;
    bool canWalkCasual;
    bool canCrouchIdle;
    bool canWalk;
    bool canFly;
    bool canAimIdle;
    bool canTurnCasual;
    byte reserved1a52;
    bool canTurn45;
    bool hasRangeAttackGesture;
    bool hasFlinchGesture;
    bool hasThreatGesture;
    bool hasReloadDodge;
    bool canMoveAiming;
    bool canStrafe;
    bool hasMeleeCharge;
    bool hasMeleeHigh;
    bool hasDirectionalKnockback;
    bool hasEvasiveAttack;
    bool allowWalk;
    bool allowCrouchIdle;
    bool allowTurn45;
    byte reserved1a61[0x1a70 - 0x1a61];
    Vector attackHead;
    Vector attackLowHead;
    Vector wallHopLeft;
    Vector wallHopRight;
    Vector attackMuzzles[4];
    Vector attackLowMuzzles[4];
    float dodgeDist;
    float dodgeFarDist;
    float dodgeForwardDist;
    float dodgeBackwardDist;
    float turnBackDist;
    float sprintSpeed;
    float runSpeed;
    byte reserved1b1c[0x1e10 - 0x1b1c];
};

static_assert(offsetof(CombatCharacter, studioHdr) == 0xfd8, "Studio header offset");
static_assert(offsetof(CombatCharacter, settingsIndex) == 0x5b40, "Model settings index offset");
static_assert(offsetof(ModelSettings, overrideModel) == 0x148, "Override model offset");
static_assert(offsetof(ModelSettings, onLeechFunction) == 0x1870, "Model callback offset");
static_assert(offsetof(ModelSettings, initialized) == 0x19e0, "Model initialization flag offset");
static_assert(offsetof(ModelSettings, attackHead) == 0x1a70, "Attachment offset");
static_assert(offsetof(ModelSettings, sprintSpeed) == 0x1b14, "Sprint speed offset");
static_assert(offsetof(ActivityMap, table) == 0x10, "Animation activity table offset");
static_assert(offsetof(StudioHdr, activityMap) == 0x858, "Studio activity map offset");
static_assert(sizeof(ModelSettings) == 0x1e10, "Model settings record size");

extern "C" ModelInfo* g_ModelInfo_14D4EC360;
extern "C" GlobalVars* g_GlobalVars_14D4EC368;
extern "C" ModelSettings* g_ModelSettings_165E4B850;
extern "C" bool g_PairBucketReady_14D4EDBF0[];
extern "C" void* g_ScriptModelWarning_141725F78;
extern "C" const char g_EmptyString_141324120[];

extern "C" void SetModelIndex_140B61940(CombatCharacter*, int);
extern "C" void CBaseAnimating_LockStudioHdr_140B4F170(CombatCharacter*);
extern "C" StudioHdr* CBaseEntity_EnsureObjFD8_140B38A40(CombatCharacter*);
extern "C" ActivityMap* BuildActivityMap_14033EC70(StudioHdr*);
extern "C" const u32 g_HashTable_141314AA0[256];
// @decomp va=0x14033f6a0 symbol=FindActivity_14033F6A0 linkage=internal caller=InitializeNpcModelSettings_140B3DB40 status=cleaned name=FindActivity subsys=particles
static DECOMP_NOINLINE u32 FindActivity_14033F6A0(ActivityTable* table, ActivityEntry* query)
{
    assert(table && query);
    const int activity = query->activity;
    // Use the same two-byte permutation hash as entity handles.
    const u64 value = static_cast<u32>(activity);
    u64 hash = g_HashTable_141314AA0[byte(value >> 8)];
    hash = g_HashTable_141314AA0[hash ^ (value >> 24)];
    hash = g_HashTable_141314AA0[(hash ^ (value >> 16)) & 0xff];
    hash = g_HashTable_141314AA0[(hash ^ (value >> 8)) & 0xff];
    const u64 low = IndexOps::ThroughSimd(static_cast<u8>(value));
    const u32 key = (static_cast<u32>(hash) << 8) | g_HashTable_141314AA0[low ^ hash];
    assert(table->size > 0);
    const int bucket = table->useMask ? key & table->mask : key % table->size;
    assert(bucket >= 0 && bucket < table->size);
    int slot = 0;
    const ActivityBucket& list = table->buckets[bucket];
    if (list.Find(query, slot))
        return (static_cast<u32>(bucket) << 16) | slot;
    return ~0u;
}
extern "C" int SelectHeaviestSequence_140B41100(StudioHdr*, int);
extern "C" bool HasActivity_140B487D0(CombatCharacter*, int);
extern "C" void ResetSequence_140B4E7C0(CombatCharacter*, int);
extern "C" void ClearAnimationState_140C2F740(AnimationState*);
extern "C" void UpdateAnimationState_140C2F830(AnimationState*, float, u32);
extern "C" bool GetLocalAttachment_140CC8510(CombatCharacter*, int, Matrix*);
extern "C" float SequenceDistance_140B4CBF0(CombatCharacter*, StudioHdr*, int);
extern "C" void UpdateModelSequence_140F21060(int, CombatCharacter*, const char*, float, int);
extern "C" bool Combat_SweepPairBuckets_140F84EE0(CombatCharacter*, int, bool);
extern "C" void* FindCallback_141055900(void*, const char*, const char*, int);
extern "C" void* ScriptInstance_140B5EB70(CombatCharacter*);
extern "C" void Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" void Warning_140464C60(const char*, ...);
extern "C" const __m128i g_ACT_90_LEFT_1415BC8D0;
extern "C" const __m128i g_ACT_90_RIGHT_1415BC8E0;
extern "C" const __m128i g_ACT_RUN_UP_1415BC760;
extern "C" const __m128i g_ACT_DODGE_LEFT_RUN_1415BC940;
extern "C" const __m128i g_ACT_DODGE_RIGHT_RUN_1415BC950;
extern "C" const __m128i g_ACT_WALK_1415BC740;
extern "C" const __m128i g_ACT_FLY_1415BC7B0;
extern "C" const __m128i g_ACT_IDLE_CASUAL_1415BC700;
extern "C" const __m128i g_ACT_WALK_CASUAL_1415BC730;
extern "C" const __m128i g_ACT_CROUCHIDLE_1415BC7E0;
extern "C" const __m128i g_ACT_CROUCHIDLE_SCAN_1415BC7F0;
extern "C" const __m128i g_ACT_IDLE_COMBAT_AIM_1415BC710;
extern "C" const __m128i g_ACT_90_LEFT_NONCOMBAT_1415BC8F0;
extern "C" const __m128i g_ACT_90_RIGHT_NONCOMBAT_1415BC900;
extern "C" const __m128i g_ACT_45_LEFT_1415BC8B0;
extern "C" const __m128i g_ACT_45_RIGHT_1415BC8C0;
extern "C" const __m128i g_ACT_GESTURE_RANGE_ATTACK1_1415BC910;
extern "C" const __m128i g_ACT_GESTURE_SMALL_FLINCH_1415BC930;
extern "C" const __m128i g_ACT_GESTURE_THREAT_DISPLAY_1415BC920;
extern "C" const __m128i g_ACT_RELOAD_DODGE_LEFT_1415BC970;
extern "C" const __m128i g_ACT_RELOAD_DODGE_RIGHT_1415BC980;
extern "C" const __m128i g_ACT_MELEE_CHARGE_HIT_1415BC810;
extern "C" const __m128i g_ACT_MELEE_CHARGE_MISS_1415BC820;
extern "C" const __m128i g_ACT_MELEE_HIGH_1415BC800;
extern "C" const __m128i g_ACT_MELEE_CHARGE_HIGH_1415BC830;
extern "C" const __m128i g_ACT_FLINCH_KNOCKBACK_FORWARD_1415BC870;
extern "C" const __m128i g_ACT_FLINCH_KNOCKBACK_BACK_1415BC8A0;
extern "C" const __m128i g_ACT_FLINCH_KNOCKBACK_LEFT_1415BC880;
extern "C" const __m128i g_ACT_FLINCH_KNOCKBACK_RIGHT_1415BC890;
extern "C" const __m128i g_ACT_RANGE_ATTACK1_EVASIVE_1415BC790;
extern "C" const __m128i g_ACT_WALK_AIM_FORWARD_1415BC750;
extern "C" const __m128i g_ACT_RUN_AIM_FORWARD_1415BC770;

struct ModelInitializationScratch
{
    struct ScriptArguments { Variant values[2]; };
    union
    {
        Matrix transform;
        ActivityEntry query;
        ScriptArguments args;
    };

    Matrix& AttachmentMatrix() { return *new (&transform) Matrix; }
    ActivityEntry& ActivityQuery() { return *new (&query) ActivityEntry; }
    ScriptArguments& CallbackArguments() { return *new (&args) ScriptArguments; }
};

static FORCEINLINE void EnsureModel(CombatCharacter* self)
{
    if (!self->studioHdr && g_ModelInfo_14D4EC360->LookupModel(self->modelIndex))
        CBaseAnimating_LockStudioHdr_140B4F170(self);
}

static FORCEINLINE StudioHdr* GetStudioHdr(CombatCharacter* self)
{
    EnsureModel(self);
    StudioHdr* studioHdr = self->studioHdr;
    return studioHdr && studioHdr->mainHeader ? studioHdr : nullptr;
}

// Combined checks need a count. Standalone checks store a single capability flag.
// Word offsets count two 64-bit words per activity entry.
template<class Result = int, bool WordOffset = false>
static FORCEINLINE Result LookupActivity(StudioHdr* studioHdr, const __m128i& key, ActivityEntry& query)
{
    if (!studioHdr)
        return 0;

    ActivityMap* map = studioHdr->activityMap;
    if (!map)
    {
        map = BuildActivityMap_14033EC70(studioHdr);
        assert(map);
        studioHdr->activityMap = map;
    }
    constexpr bool checkOnly = std::is_same<Result, bool>::value;
    int value;
    if (map->studioHeader)
    {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(&query), key);
        ActivityTable& table = map->table;
        const unsigned handle = FindActivity_14033F6A0(&table, &query);
        int bucket = IndexOps::ThroughSimd(handle) >> 16;
        if (bucket < table.size)
        {
            ActivityBucket* storage = PointerOps::ThroughCarry(table.buckets);
            u64 offset = static_cast<u64>(bucket);
            const ActivityBucket& list = storage[WideOps::ThroughSimd(offset)];
            if (u16(IndexOps::ThroughSimd(IndexOps::ThroughCarry(handle))) < list.size)
            {
                const ActivityBucket& current = storage[offset];
                const u16 index = u16(IndexOps::ThroughSimd(handle));
                if (WordOffset)
                {
                    const u64 words = WideOps::ThroughCarry((sizeof(ActivityEntry) / sizeof(u64)) * index);
                    const auto* info = reinterpret_cast<const ActivityEntry*>(reinterpret_cast<const byte*>(current.entries) + sizeof(u64) * words);
                    value = IndexOps::ThroughSimd(info->count);
                }
                else
                {
                    value = IndexOps::ThroughSimd(current.entries[index].count);
                }
                goto done;
            }
        }
    }
    value = IndexOps::ThroughCarry(0);
done:
    int count = value;
    return checkOnly ? static_cast<Result>(count > 0) : static_cast<Result>(count);
}

static FORCEINLINE void SamplePose(CombatCharacter* self, int sequence)
{
    self->methods->InvalidatePose(self, 0x10000);
    ResetSequence_140B4E7C0(self, sequence);
    AnimationState* state = reinterpret_cast<AnimationState*>(self->animation);
    ClearAnimationState_140C2F740(state);
    UpdateAnimationState_140C2F830(state, g_GlobalVars_14D4EC368->curtime, self->poseMask);
}

static FORCEINLINE void SampleAttachment(CombatCharacter* self, int index, Vector& location, Matrix& transform)
{
    if (GetLocalAttachment_140CC8510(self, index, &transform))
    {
        location.x = transform.m[0][3];
        location.y = transform.m[1][3];
        location.z = transform.m[2][3];
    }
}

static FORCEINLINE void SampleAttackPose(CombatCharacter* self, ModelSettings& settings, int sequence, Vector& head, Vector (&muzzles)[4], Matrix& transform)
{
    SamplePose(self, sequence);
    SampleAttachment(self, settings.headAttachment, head, transform);
    for (int i = 0; i < 4; ++i)
    {
        int muzzle = settings.muzzleAttachment[i];
        if (muzzle)
            SampleAttachment(self, muzzle, muzzles[i], transform);
    }
}

static FORCEINLINE void ApplyModelSequence(CombatCharacter* self, const ModelSettings& settings)
{
    if (settings.sequenceDefinition != -1 && settings.sequenceName[0])
    {
        UpdateModelSequence_140F21060(settings.sequenceDefinition, self, settings.sequenceName,
                                      settings.sprintSpeed * (*PointerOps::ThroughCarry(&settings.speedScale)), settings.sequenceOptions);
    }
}

static FORCEINLINE void ResolveLeechCallback(CombatCharacter* self, ModelSettings& settings, ModelInitializationScratch& workspace)
{
    if (!settings.onLeechName[0])
        return;
    settings.onLeechFunction = FindCallback_141055900(g_ServerVM_14D4EA680, settings.onLeechName, "void", 0);
    if (settings.onLeechFunction)
        return;
    char message[512];
    Format_14047CBE0(message, sizeof(message), "Unable to find on_leech_func: %s", settings.onLeechName);

    auto callback = g_ScriptModelWarning_141725F78;
    if (callback)
    {
        // Scalar variants use only the payload, flags and kind.
        Variant* args = workspace.CallbackArguments().values;
        args[0].object = ScriptInstance_140B5EB70(self);
        args[0].kind = 35;
        args[0].flags = 0;
        args[1].text = message;
        args[1].kind = 34;
        args[1].flags = 0;
        ScriptCall_141055BF0(g_ServerVM_14D4EA680, callback, args, 2, nullptr, nullptr);
    }
    else
    {
        assert(!std::strchr(message, '%'));
        Warning_140464C60(message);
    }
}

static FORCEINLINE void UpdateAttachments(CombatCharacter* self, ModelSettings& settings)
{
    settings.referenceAttachment = self->methods->LookupAttachment(self, "REF");
    settings.headAttachment = self->methods->LookupAttachment(self, "HEADFOCUS");
    settings.chestAttachment = self->methods->LookupAttachment(self, "CHESTFOCUS");
    settings.focusCount = 0;
    for (int i = 0; i < 14; ++i)
    {
        const char* name = settings.focusNames[i];
        if (name[0])
        {
            assert(static_cast<u32>(settings.focusCount) < 14);
            settings.focusAttachment[settings.focusCount] = self->methods->LookupAttachment(self, name);
            if (settings.focusAttachment[settings.focusCount] > 0)
                ++settings.focusCount;
        }
    }
    settings.muzzleCount = 1;
    int propGun = self->methods->LookupAttachment(self, "PROPGUN");
    settings.muzzleAttachment[1] = 0;
    settings.muzzleAttachment[2] = 0;
    settings.muzzleAttachment[0] = propGun;
    settings.muzzleAttachment[3] = 0;
    if (!propGun)
    {
        int firstMuzzle = self->methods->LookupAttachment(self, "muzzle_flash");
        settings.muzzleAttachment[0] = firstMuzzle;
        if (firstMuzzle)
        {
            settings.muzzleAttachment[1] = self->methods->LookupAttachment(self, "muzzle_flash2");
            settings.muzzleAttachment[2] = self->methods->LookupAttachment(self, "muzzle_flash3");
            settings.muzzleAttachment[3] = self->methods->LookupAttachment(self, "muzzle_flash4");
            for (int i = 3; i > 0; --i)
            {
                if (settings.muzzleAttachment[i] > 0)
                {
                    settings.muzzleCount = i + 1;
                    break;
                }
            }
        }
    }
}

enum Activity : int
{
    ACT_IDLE = 2,
    ACT_WALK_AIM = 12,
    ACT_RUN = 20,
    ACT_RUN_AIM = 27,
    ACT_SPRINT = 37,
    ACT_RANGE_ATTACK1 = 46,
    ACT_RANGE_ATTACK1_LOW = 49,
    ACT_DODGE_FORWARD = 242,
    ACT_DODGE_BACKWARD = 243,
    ACT_DODGE_LEFT = 244,
    ACT_DODGE_LEFT_FAR = 246,
    ACT_DODGE_LEFT_WALLHOP = 250,
    ACT_DODGE_RIGHT_WALLHOP = 251,
    ACT_STAND_TO_STRAFE_RIGHT = 313,
    ACT_STAND_TO_STRAFE_LEFT = 314,
    ACT_EXIT_BACKPEDAL_TO_FORWARD_180 = 362,
};

static FORCEINLINE void UpdateMovementDistances(CombatCharacter* self, ModelSettings& settings)
{
    int dodge = SelectHeaviestSequence_140B41100(CBaseEntity_EnsureObjFD8_140B38A40(self), ACT_DODGE_LEFT);
    settings.dodgeDist = dodge != -1 ? SequenceDistance_140B4CBF0(self, CBaseEntity_EnsureObjFD8_140B38A40(self), dodge) : 0.0f;

    int farDodge = SelectHeaviestSequence_140B41100(CBaseEntity_EnsureObjFD8_140B38A40(self), ACT_DODGE_LEFT_FAR);
    if (farDodge != -1)
    {
        float distance = SequenceDistance_140B4CBF0(self, CBaseEntity_EnsureObjFD8_140B38A40(self), farDodge);
        settings.dodgeFarDist = distance;
        if (settings.dodgeDist > distance)
            Warning_140464C60("Dodge far distance is shorter than dodge dist for '%s'\n", self->name ? self->name : g_EmptyString_141324120);
    }

    else
    {
        settings.dodgeFarDist = 0.0f;
    }

    int forwardDodge = SelectHeaviestSequence_140B41100(CBaseEntity_EnsureObjFD8_140B38A40(self), ACT_DODGE_FORWARD);
    if (forwardDodge != -1)
        settings.dodgeForwardDist = SequenceDistance_140B4CBF0(self, CBaseEntity_EnsureObjFD8_140B38A40(self), forwardDodge);

    int backwardDodge = SelectHeaviestSequence_140B41100(CBaseEntity_EnsureObjFD8_140B38A40(self), ACT_DODGE_BACKWARD);
    if (backwardDodge != -1)
        settings.dodgeBackwardDist = SequenceDistance_140B4CBF0(self, CBaseEntity_EnsureObjFD8_140B38A40(self), backwardDodge);

    int turnBack = SelectHeaviestSequence_140B41100(CBaseEntity_EnsureObjFD8_140B38A40(self), ACT_EXIT_BACKPEDAL_TO_FORWARD_180);
    if (turnBack != -1)
        settings.turnBackDist = SequenceDistance_140B4CBF0(self, CBaseEntity_EnsureObjFD8_140B38A40(self), turnBack);
}

static FORCEINLINE void UpdateCapabilities(CombatCharacter* self, ModelSettings& settings, ActivityEntry& query)
{
    settings.canTurn = LookupActivity<int, true>(GetStudioHdr(self), g_ACT_90_LEFT_1415BC8D0, query) > 0 &&
        LookupActivity<int, true>(GetStudioHdr(self), g_ACT_90_RIGHT_1415BC8E0, query) > 0;
    settings.canRunUp = LookupActivity<bool>(GetStudioHdr(self), g_ACT_RUN_UP_1415BC760, query);
    settings.canDodgeRun = LookupActivity(GetStudioHdr(self), g_ACT_DODGE_LEFT_RUN_1415BC940, query) > 0 &&
        LookupActivity(GetStudioHdr(self), g_ACT_DODGE_RIGHT_RUN_1415BC950, query) > 0;
    settings.canWalk = settings.allowWalk &&
        LookupActivity(GetStudioHdr(self), g_ACT_WALK_1415BC740, query) > 0;
    settings.canFly = LookupActivity<bool>(GetStudioHdr(self), g_ACT_FLY_1415BC7B0, query);
    settings.canWalkCasual = LookupActivity<int, true>(GetStudioHdr(self), g_ACT_IDLE_CASUAL_1415BC700, query) > 0 &&
        LookupActivity<int, true>(GetStudioHdr(self), g_ACT_WALK_CASUAL_1415BC730, query) > 0;
    settings.canCrouchIdle = settings.allowCrouchIdle &&
        (LookupActivity(GetStudioHdr(self), g_ACT_CROUCHIDLE_1415BC7E0, query) > 0 || LookupActivity(GetStudioHdr(self), g_ACT_CROUCHIDLE_SCAN_1415BC7F0, query) > 0);
    settings.canAimIdle = LookupActivity<bool>(GetStudioHdr(self), g_ACT_IDLE_COMBAT_AIM_1415BC710, query);
    settings.canTurnCasual = LookupActivity<int, true>(GetStudioHdr(self), g_ACT_90_LEFT_NONCOMBAT_1415BC8F0, query) > 0 &&
        LookupActivity<int, true>(CBaseEntity_EnsureObjFD8_140B38A40(self), g_ACT_90_RIGHT_NONCOMBAT_1415BC900, query) > 0;
    settings.canTurn45 = settings.allowTurn45 &&
        LookupActivity<int, true>(CBaseEntity_EnsureObjFD8_140B38A40(self), g_ACT_45_LEFT_1415BC8B0, query) > 0 &&
        LookupActivity<int, true>(CBaseEntity_EnsureObjFD8_140B38A40(self), g_ACT_45_RIGHT_1415BC8C0, query) > 0;
    {
        StudioHdr* header = CBaseEntity_EnsureObjFD8_140B38A40(self);
        settings.hasRangeAttackGesture = header ? LookupActivity<bool>(header, g_ACT_GESTURE_RANGE_ATTACK1_1415BC910, query) : false;
    }
    {
        StudioHdr* header = CBaseEntity_EnsureObjFD8_140B38A40(self);
        settings.hasFlinchGesture = header ? LookupActivity<bool>(header, g_ACT_GESTURE_SMALL_FLINCH_1415BC930, query) : false;
    }
    {
        StudioHdr* header = CBaseEntity_EnsureObjFD8_140B38A40(self);
        settings.hasThreatGesture = header ? LookupActivity<bool>(header, g_ACT_GESTURE_THREAT_DISPLAY_1415BC920, query) : false;
    }
    settings.hasReloadDodge = LookupActivity(CBaseEntity_EnsureObjFD8_140B38A40(self), g_ACT_RELOAD_DODGE_LEFT_1415BC970, query) > 0 &&
        LookupActivity<int, true>(CBaseEntity_EnsureObjFD8_140B38A40(self), g_ACT_RELOAD_DODGE_RIGHT_1415BC980, query) > 0;
    settings.hasMeleeCharge = LookupActivity<int, true>(CBaseEntity_EnsureObjFD8_140B38A40(self), g_ACT_MELEE_CHARGE_HIT_1415BC810, query) > 0 &&
        LookupActivity<int, true>(CBaseEntity_EnsureObjFD8_140B38A40(self), g_ACT_MELEE_CHARGE_MISS_1415BC820, query) > 0;
    settings.hasMeleeHigh = LookupActivity<int, true>(CBaseEntity_EnsureObjFD8_140B38A40(self), g_ACT_MELEE_HIGH_1415BC800, query) > 0 &&
        LookupActivity(CBaseEntity_EnsureObjFD8_140B38A40(self), g_ACT_MELEE_CHARGE_HIGH_1415BC830, query) > 0;
    settings.hasDirectionalKnockback = LookupActivity(CBaseEntity_EnsureObjFD8_140B38A40(self), g_ACT_FLINCH_KNOCKBACK_FORWARD_1415BC870, query) > 0 &&
        LookupActivity(CBaseEntity_EnsureObjFD8_140B38A40(self), g_ACT_FLINCH_KNOCKBACK_BACK_1415BC8A0, query) > 0 &&
        LookupActivity(CBaseEntity_EnsureObjFD8_140B38A40(self), g_ACT_FLINCH_KNOCKBACK_LEFT_1415BC880, query) > 0 &&
        LookupActivity(CBaseEntity_EnsureObjFD8_140B38A40(self), g_ACT_FLINCH_KNOCKBACK_RIGHT_1415BC890, query) > 0;
    {
        StudioHdr* header = CBaseEntity_EnsureObjFD8_140B38A40(self);
        settings.hasEvasiveAttack = header ? LookupActivity<bool>(header, g_ACT_RANGE_ATTACK1_EVASIVE_1415BC790, query) : false;
    }
    settings.canMoveAiming = (LookupActivity(CBaseEntity_EnsureObjFD8_140B38A40(self), g_ACT_WALK_AIM_FORWARD_1415BC750, query) > 0 &&
        LookupActivity(CBaseEntity_EnsureObjFD8_140B38A40(self), g_ACT_RUN_AIM_FORWARD_1415BC770, query) > 0) ||
        (HasActivity_140B487D0(self, ACT_WALK_AIM) && HasActivity_140B487D0(self, ACT_RUN_AIM));
    settings.canStrafe = HasActivity_140B487D0(self, ACT_STAND_TO_STRAFE_LEFT) &&
        HasActivity_140B487D0(self, ACT_STAND_TO_STRAFE_RIGHT);
}

// Update the shared NPC settings for the entity's active model.
// @decomp va=0x140b3db40 symbol=InitializeNpcModelSettings_140B3DB40 status=cleaned name=InitializeNpcModelSettings subsys=particles
extern "C" DECOMP_NOINLINE void InitializeNpcModelSettings_140B3DB40(CombatCharacter* self)
{
    assert(self && self->settingsIndex >= 0);
    ModelSettings& initial = g_ModelSettings_165E4B850[self->settingsIndex];
    int oldModel = self->modelIndex;
    if (initial.overrideModel && initial.overrideModel[0])
    {
        int model = g_ModelInfo_14D4EC360->FindModelIndex(initial.overrideModel);
        if (model >= 0 && oldModel != model)
        {
            SetModelIndex_140B61940(self, model);
            initial.initialized = false;
        }
    }

    EnsureModel(self);
    StudioHdr* model = self->studioHdr;
    if (!model || !model->mainHeader)
        return;

    ModelSettings& settings = g_ModelSettings_165E4B850[self->settingsIndex];
    if (settings.initialized)
    {
        ApplyModelSequence(self, settings);
    }
    else
    {
        settings.initialized = true;
        UpdateAttachments(self, settings);

        int run = SelectHeaviestSequence_140B41100(GetStudioHdr(self), ACT_RUN);
        float runSpeed = run != -1 ? self->methods->SequenceSpeed(self, GetStudioHdr(self), run) : 100.0f;
        settings.runSpeed = runSpeed;
        settings.sprintSpeed = runSpeed;
        int sprint = SelectHeaviestSequence_140B41100(GetStudioHdr(self), ACT_SPRINT);
        if (sprint != -1)
            settings.sprintSpeed = self->methods->SequenceSpeed(self, GetStudioHdr(self), sprint);

        ApplyModelSequence(self, settings);
        ModelInitializationScratch workspace;
        ResolveLeechCallback(self, settings, workspace);

        Matrix& transform = workspace.AttachmentMatrix();
        int attack = SelectHeaviestSequence_140B41100(GetStudioHdr(self), ACT_RANGE_ATTACK1);
        if (attack == -1)
            attack = SelectHeaviestSequence_140B41100(GetStudioHdr(self), ACT_IDLE);
        if (attack != -1)
            SampleAttackPose(self, settings, attack, settings.attackHead, settings.attackMuzzles, transform);

        int attackLow = SelectHeaviestSequence_140B41100(GetStudioHdr(self), ACT_RANGE_ATTACK1_LOW);
        if (attackLow != -1)
            SampleAttackPose(self, settings, attackLow, settings.attackLowHead, settings.attackLowMuzzles, transform);

        int wallHopLeft = SelectHeaviestSequence_140B41100(GetStudioHdr(self), ACT_DODGE_LEFT_WALLHOP);
        settings.canWallHop = wallHopLeft != -1;
        int wallHopRight = SelectHeaviestSequence_140B41100(GetStudioHdr(self), ACT_DODGE_RIGHT_WALLHOP);
        if (wallHopLeft != -1 && wallHopRight != -1)
        {
            SamplePose(self, wallHopLeft);
            SampleAttachment(self, settings.referenceAttachment, settings.wallHopLeft, transform);
            SamplePose(self, wallHopRight);
            SampleAttachment(self, settings.referenceAttachment, settings.wallHopRight, transform);
        }

        UpdateCapabilities(self, settings, workspace.ActivityQuery());
        UpdateMovementDistances(self, settings);
    }

    int bucket = g_ModelSettings_165E4B850[self->settingsIndex].pairBucket;
    assert(bucket >= 0);
    if (bucket != 19 && !g_PairBucketReady_14D4EDBF0[bucket])
    {
        bool forward = Combat_SweepPairBuckets_140F84EE0(self, bucket, false);
        bool reverse = Combat_SweepPairBuckets_140F84EE0(self, bucket, true);
        bool ready = forward && reverse;
        g_PairBucketReady_14D4EDBF0[bucket] = ready;
    }
}
}
