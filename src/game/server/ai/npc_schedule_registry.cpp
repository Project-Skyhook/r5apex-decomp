// @decomp-ltcg
// Register AI schedule selectors and their public script names.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct NPC;
using Selector = int (*)(NPC*);
struct alignas(16) Method
{
    Selector callback;
    int adjustment;
};
struct Registry
{
    const char* className;
    void* byName;
};
struct Symbol
{
    u16 links[4];
    const char* text;
};
struct SymbolTable
{
    void* comparer;
    Symbol* entries;
    u16 capacity;
    byte reserved[20];
    u16 lastAlloc;
};
static_assert(sizeof(Method) == 16, "Selector method size");
static_assert(offsetof(SymbolTable, lastAlloc) == 0x26, "Last symbol index");

extern "C" int g_SelectorCount_165DB1710;
extern "C" Registry* g_Registries_165DB00D8;
extern "C" SymbolTable g_Symbols_1657893A8;
extern "C" byte g_PublicSelectors_165DB15C0[];
extern "C" int GlobalPair16Vec_AddToTail();
extern "C" u16 RBTree_FindItem_140480FF0(SymbolTable*, const char* const&);
extern "C" u16* RBTree_Links_140481d30(SymbolTable*, u16);
extern "C" const char* AllocateSymbol_14047BDA0(SymbolTable*, const char*);
extern "C" int NavVecListA_AddToTail(float, Method);
extern "C" void InsertSelector_1401B4CB0(void*, const char*, const int&);
struct PublicName
{
    const char* text;
};
extern "C" int UtlVecU64_AddToTail(void*, const PublicName&);


extern "C" int SelectSchedule_Idle_140EDBEB0(NPC*);
extern "C" int SelectNpcSchedule_140EDBF10(NPC*);
extern "C" int Engine_ReturnOne32(NPC*);
extern "C" int CAI_BaseNPC_CheckSched4A_B5(NPC*);
extern "C" int SelectSchedule_LayeredBehavior_140F43428(NPC*);
extern "C" int SelectSchedule_Flinch_140EDC320(NPC*);
extern "C" int SelectSchedule_ReactJumpedOver_140EDC380(NPC*);
extern "C" int SelectSchedule_ReactCloak_140EDC3B0(NPC*);
extern "C" int SelectSchedule_ReactSurprised_140EDC420(NPC*);
extern "C" int SelectSchedule_ReactBullet_140EDC460(NPC*);
extern "C" int sub_140edc4a0(NPC*);
extern "C" int SelectTimedNavigationSchedule(NPC*);
extern "C" int SelectSchedule_ReactToSound_140EDBD10(NPC*);
extern "C" int SelectAnimationResetSchedule(NPC*);
extern "C" int SelectSchedule_LongJump_140ED8760(NPC*);
extern "C" int SelectSchedule_ShootJump_140ED8990(NPC*);
extern "C" int SelectSchedule_MissileDodge_140ED8A90(NPC*);
extern "C" int SelectSchedule_StrafeDodge_140ED8C00(NPC*);
extern "C" int SelectEnemyConditionSchedule(NPC*);
extern "C" int SelectSchedule_ForwardDodge_140ED8D00(NPC*);
extern "C" int SelectSchedule_BackwardDodge_140ED9040(NPC*);
extern "C" int SelectEnemyGoalSchedule(NPC*);
extern "C" int SelectScheduleForCondition10(NPC*);
extern "C" int SelectSchedule_FearEnemy_140ED9260(NPC*);
extern "C" int AI_SelectEnemySchedule_140ED92E0(NPC*);
extern "C" int SelectSchedule_StationaryLowAmmo_1401E3990(NPC*);
extern "C" int SelectSchedule_EvasiveLowAmmo_1401E3990(NPC*);
extern "C" int SelectAlternateEquipmentSchedule(NPC*);
extern "C" int SelectEnemyMemorySchedule(NPC*);
extern "C" int CAI_CheckSchedule1D(NPC*);
extern "C" int SelectSchedule_TakeCoverFromUnreachableEnemy_140ED9610(NPC*);
extern "C" int CAI_GetEnemySchedFlag(NPC*);
extern "C" int SelectTargetSchedule(NPC*);
extern "C" int SelectSchedule_BreakEnemyLosIfOutsideEngageDist_140ED96A0(NPC*);
extern "C" int CAI_CheckCondBit10_1B(NPC*);
extern "C" int SelectSchedule_WeaponBlocked_140ED9710(NPC*);
extern "C" int CAI_CheckCondBit13_28(NPC*);
extern "C" int AI_SelectTargetSchedule_ED9770(NPC*);
extern "C" int SelectEnemyApproachSchedule(NPC*);
extern "C" int CAI_RangeNPC_SelectSchedule_nm4(NPC*);
extern "C" int SelectSchedule_MeleeAttackWait_140ED99E0(NPC*);
extern "C" int SelectSchedule_MeleeAttack_140ED99F0(NPC*);
extern "C" int SelectSchedule_MeleeAttackJumpUp_140ED9A20(NPC*);
extern "C" int SelectSchedule_RangeAttack_140ED9E90(NPC*);
extern "C" int SelectSchedule_RangeAttackEvasive_140ED9FA0(NPC*);
extern "C" int SelectSchedule_RangeAttack2_140ED9FF0(NPC*);
extern "C" int SelectSchedule_RangeAttackTwitch_140EDA020(NPC*);
extern "C" int SelectScheduleWithinTimedRange(NPC*);
extern "C" int CheckTargetRange_140EDA220(NPC*);
extern "C" int SelectSchedule_ShootingCover_140EDA2E0(NPC*);
extern "C" int CAI_GetSquadGoalIfUnassigned(NPC*);
extern "C" int SelectPathDeadlineSchedule(NPC*);
extern "C" int SelectScheduleAfterPair(NPC*);
extern "C" int BeginSyncedActorSequence_140EDAE90(NPC*);
extern "C" int SelectNavigationGoalSchedule(NPC*);
extern "C" int SelectSchedule_CircleStrafe_140EDB110(NPC*);
extern "C" int AI_SelectAssaultSchedule_140EDB300(NPC*);
extern "C" int SelectSchedule_ChaseEnemy_140EDB780(NPC*);
extern "C" int CAI_BaseNPC_GetCondSchedule17_B4(NPC*);
extern "C" int SelectGoalRouteSchedule(NPC*);
extern "C" int Func_140EDB920(NPC*);
extern "C" int CAI_GetOverrideOrDefaultSched(NPC*);
extern "C" int SelectSchedule_Taunt_140EDBBB0(NPC*);
extern "C" int SelectSchedule_ChangeToDesiredStance_140EDBCF0(NPC*);
extern "C" int SelectSchedule_RodeoAttack_140EDBCD0(NPC*);

static FORCEINLINE void Lookup(const char* name, const char*& result)
{
    SymbolTable& table = g_Symbols_1657893A8;
    u16 id = RBTree_FindItem_140480FF0(&table, name);
    const char* value = nullptr;
    if (id < table.capacity && id <= table.lastAlloc && *RBTree_Links_140481d30(&table, id) != id)
    {
        const auto ptr = _mm_cvtsi64_si128(reinterpret_cast<u64>(table.entries[id].text));
        value = reinterpret_cast<const char*>(_mm_cvtsi128_si64(ptr));
    }
    result = value && *value ? value : nullptr;
}

static FORCEINLINE void Register(Registry& registry, const char* name, Selector callback, bool isPublic, int flags = 0)
{
    {
        // The global selector vector consumes one aligned method descriptor.
        Method method;
        method.callback = callback;
        method.adjustment = 0;
        __m128 selector = _mm_load_ps(reinterpret_cast<const float*>(&method));
        int index = NavVecListA_AddToTail(_mm_cvtss_f32(selector), method);
        AllocateSymbol_14047BDA0(&g_Symbols_1657893A8, name);
        int id = index | flags;
        InsertSelector_1401B4CB0(registry.byName, name, id);
    }
    if (isPublic)
    {
        PublicName publicName;
        Lookup(name, publicName.text);
        UtlVecU64_AddToTail(g_PublicSelectors_165DB15C0, publicName);
    }
}
}

// @decomp va=0x140ef5d90 symbol=RegisterNPCScheduleSelectors status=cleaned name=RegisterNPCScheduleSelectors subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void RegisterNPCScheduleSelectors()
{
    g_SelectorCount_165DB1710 = 0;
    Registry& registry = g_Registries_165DB00D8[GlobalPair16Vec_AddToTail()];
    Lookup("CAI_BaseNPC", registry.className);
    if (!registry.className)
    {
        const char* value = AllocateSymbol_14047BDA0(&g_Symbols_1657893A8, "CAI_BaseNPC");
        registry.className = value && *value ? value : nullptr;
    }
    Register(registry, "SelectSchedule_Idle", SelectSchedule_Idle_140EDBEB0, true);
    Register(registry, "SelectSchedule_Alert", SelectNpcSchedule_140EDBF10, true);
    Register(registry, "SelectSchedule_IdleStand", Engine_ReturnOne32, true);
    Register(registry, "SelectSchedule_PatrolRun", CAI_BaseNPC_CheckSched4A_B5, false);
    Register(registry, "SelectSchedule_LayeredBehavior", SelectSchedule_LayeredBehavior_140F43428, true);
    Register(registry, "SelectSchedule_Flinch", SelectSchedule_Flinch_140EDC320, true);
    Register(registry, "SelectSchedule_ReactJumpedOver", SelectSchedule_ReactJumpedOver_140EDC380, false, 1 << 19);
    Register(registry, "SelectSchedule_ReactCloak", SelectSchedule_ReactCloak_140EDC3B0, false, 1 << 20);
    Register(registry, "SelectSchedule_ReactSurprised", SelectSchedule_ReactSurprised_140EDC420, false, 1 << 21);
    Register(registry, "SelectSchedule_ReactBullet", SelectSchedule_ReactBullet_140EDC460, false);
    Register(registry, "SelectSchedule_ReactFriendlyPlayer", sub_140edc4a0, false);
    Register(registry, "SelectSchedule_DangerousClusterStandoff", SelectTimedNavigationSchedule, false);
    Register(registry, "SelectSchedule_ReactToSound", SelectSchedule_ReactToSound_140EDBD10, false);
    Register(registry, "SelectSchedule_FallToGround", SelectAnimationResetSchedule, false);
    Register(registry, "SelectSchedule_LongJump", SelectSchedule_LongJump_140ED8760, false);
    Register(registry, "SelectSchedule_ShootJump", SelectSchedule_ShootJump_140ED8990, false);
    Register(registry, "SelectSchedule_MissileDodge", SelectSchedule_MissileDodge_140ED8A90, false, 1 << 16);
    Register(registry, "SelectSchedule_StrafeDodge", SelectSchedule_StrafeDodge_140ED8C00, false, 1 << 17);
    Register(registry, "SelectSchedule_EnemyAimDodge", SelectEnemyConditionSchedule, false);
    Register(registry, "SelectSchedule_ForwardDodge", SelectSchedule_ForwardDodge_140ED8D00, false);
    Register(registry, "SelectSchedule_BackwardDodge", SelectSchedule_BackwardDodge_140ED9040, false);
    Register(registry, "SelectSchedule_AtEnemyLKP", SelectEnemyGoalSchedule, false);
    Register(registry, "SelectSchedule_WaitInCover", SelectScheduleForCondition10, false);
    Register(registry, "SelectSchedule_FearEnemy", SelectSchedule_FearEnemy_140ED9260, false);
    Register(registry, "SelectSchedule_AntiMassiveEnemy", AI_SelectEnemySchedule_140ED92E0, false);
    Register(registry, "SelectSchedule_StationaryLowAmmo", SelectSchedule_StationaryLowAmmo_1401E3990, false);
    Register(registry, "SelectSchedule_EvasiveLowAmmo", SelectSchedule_EvasiveLowAmmo_1401E3990, false);
    Register(registry, "SelectSchedule_SwitchWeapon", SelectAlternateEquipmentSchedule, false);
    Register(registry, "SelectSchedule_CantSeeEnemy", SelectEnemyMemorySchedule, false);
    Register(registry, "SelectSchedule_TakeCoverFromEnemy", CAI_CheckSchedule1D, false);
    Register(registry, "SelectSchedule_TakeCoverFromUnreachableEnemy", SelectSchedule_TakeCoverFromUnreachableEnemy_140ED9610, false);
    Register(registry, "SelectSchedule_RunFromEnemy", CAI_GetEnemySchedFlag, false);
    Register(registry, "SelectSchedule_DisplaceFromDangerousArea", SelectTargetSchedule, false, 1 << 18);
    Register(registry, "SelectSchedule_BreakEnemyLosIfOutsideEngageDist", SelectSchedule_BreakEnemyLosIfOutsideEngageDist_140ED96A0, false);
    Register(registry, "SelectSchedule_EnemyTooClose", CAI_CheckCondBit10_1B, false);
    Register(registry, "SelectSchedule_WeaponBlocked", SelectSchedule_WeaponBlocked_140ED9710, false);
    Register(registry, "SelectSchedule_WeaponBlockedByFriend", CAI_CheckCondBit13_28, false);
    Register(registry, "SelectSchedule_MoveToWeaponRange", AI_SelectTargetSchedule_ED9770, false);
    Register(registry, "SelectSchedule_EngagementDistMin", SelectEnemyApproachSchedule, false);
    Register(registry, "SelectSchedule_EngagementDistMax", CAI_RangeNPC_SelectSchedule_nm4, false);
    Register(registry, "SelectSchedule_MeleeAttackWait", SelectSchedule_MeleeAttackWait_140ED99E0, true);
    Register(registry, "SelectSchedule_MeleeAttack", SelectSchedule_MeleeAttack_140ED99F0, true);
    Register(registry, "SelectSchedule_MeleeAttackJumpUp", SelectSchedule_MeleeAttackJumpUp_140ED9A20, false);
    Register(registry, "SelectSchedule_RangeAttack", SelectSchedule_RangeAttack_140ED9E90, true);
    Register(registry, "SelectSchedule_RangeAttackEvasive", SelectSchedule_RangeAttackEvasive_140ED9FA0, true);
    Register(registry, "SelectSchedule_RangeAttack2", SelectSchedule_RangeAttack2_140ED9FF0, true);
    Register(registry, "SelectSchedule_RangeAttackTwitch", SelectSchedule_RangeAttackTwitch_140EDA020, false);
    Register(registry, "SelectSchedule_SpecialAttack", SelectScheduleWithinTimedRange, false);
    Register(registry, "SelectSchedule_ThrowGrenade", CheckTargetRange_140EDA220, false);
    Register(registry, "SelectSchedule_ShootingCover", SelectSchedule_ShootingCover_140EDA2E0, true);
    Register(registry, "SelectSchedule_ShootingCover_PathOnly", CAI_GetSquadGoalIfUnassigned, true);
    Register(registry, "SelectSchedule_MoveToBattleLocation", SelectPathDeadlineSchedule, false);
    Register(registry, "SelectSchedule_DisengageAfterMeleeAttack", SelectScheduleAfterPair, false);
    Register(registry, "SelectSchedule_SyncedMeleeAttack", BeginSyncedActorSequence_140EDAE90, false, 1 << 22);
    Register(registry, "SelectSchedule_PressToInitiateSyncedMeleeAttack", SelectNavigationGoalSchedule, false, 1 << 23);
    Register(registry, "SelectSchedule_CircleStrafe", SelectSchedule_CircleStrafe_140EDB110, false);
    Register(registry, "SelectSchedule_AttackRun", AI_SelectAssaultSchedule_140EDB300, false);
    Register(registry, "SelectSchedule_ChaseEnemy", SelectSchedule_ChaseEnemy_140EDB780, false);
    Register(registry, "SelectSchedule_ChargeApproach", CAI_BaseNPC_GetCondSchedule17_B4, false);
    Register(registry, "SelectSchedule_RamAttack", SelectGoalRouteSchedule, false);
    Register(registry, "SelectSchedule_NewEnemySignal", Func_140EDB920, false);
    Register(registry, "SelectSchedule_CombatFace", CAI_GetOverrideOrDefaultSched, true);
    Register(registry, "SelectSchedule_Taunt", SelectSchedule_Taunt_140EDBBB0, false);
    Register(registry, "SelectSchedule_ChangeToDesiredStance", SelectSchedule_ChangeToDesiredStance_140EDBCF0, false);
    Register(registry, "SelectSchedule_RodeoAttack", SelectSchedule_RodeoAttack_140EDBCD0, true);
}
