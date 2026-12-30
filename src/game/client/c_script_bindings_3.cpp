#include "tier0/platform.h"
#include "mathlib/vector.h"

// ---------------------------------------------------------------------------
// Source Engine client interface & entity Squirrel native bindings
// ---------------------------------------------------------------------------

struct SQString_CSB3
{
    u8 pad_00[0x40];
    char m_szText[1]; // +0x40
};

struct SQObject_CSB3
{
    u32 m_nType;      // +0x00
    f32 m_flVecX;     // +0x04
    union
    {
        s32 m_nInt;
        f32 m_flFloat;
        SQString_CSB3* m_pString;
        void* m_pPtr;
        struct { f32 y, z; } m_VecYZ;
    };                // +0x08
};

struct SQSharedState_CSB3
{
    u8 pad_00[0x4428];
    void* m_pErrorHandler; // +0x4428
    u8 pad_4430[0x08];
    s32 m_bHasError;       // +0x4438
};

struct SQVM_CSB3
{
    u8 pad_00[0x58];
    SQObject_CSB3* m_pStackBase;   // +0x58
    SQSharedState_CSB3* m_pShared; // +0x60
};

class IClientBoolIf_CSB3
{
public:
    virtual void pad_0() = 0;
    virtual void pad_8() = 0;
    virtual bool QueryBool_10() = 0;
    virtual bool QueryBool_18() = 0;
    virtual void pad_20() = 0;
    virtual void pad_28() = 0;
    virtual void pad_30() = 0;
    virtual void pad_38() = 0;
    virtual void pad_40() = 0;
    virtual void pad_48() = 0;
    virtual void pad_50() = 0;
    virtual void pad_58() = 0;
    virtual void pad_60() = 0;
    virtual void pad_68() = 0;
    virtual void pad_70() = 0;
    virtual void pad_78() = 0;
    virtual void pad_80() = 0;
    virtual void pad_88() = 0;
    virtual void pad_90() = 0;
    virtual void pad_98() = 0;
    virtual void pad_a0() = 0;
    virtual void pad_a8() = 0;
    virtual void pad_b0() = 0;
    virtual void pad_b8() = 0;
    virtual void pad_c0() = 0;
    virtual void pad_c8() = 0;
    virtual void pad_d0() = 0;
    virtual void pad_d8() = 0;
    virtual void pad_e0() = 0;
    virtual void pad_e8() = 0;
    virtual void pad_f0() = 0;
    virtual bool QueryBool_f8() = 0;
    virtual void pad_100() = 0;
    virtual bool QueryBool_108() = 0;
    virtual void pad_110() = 0;
    virtual void pad_118() = 0;
    virtual void pad_120() = 0;
    virtual void pad_128() = 0;
    virtual void pad_130() = 0;
    virtual void pad_138() = 0;
    virtual void pad_140() = 0;
    virtual void pad_148() = 0;
    virtual void pad_150() = 0;
    virtual void pad_158() = 0;
    virtual void pad_160() = 0;
    virtual void pad_168() = 0;
    virtual void pad_170() = 0;
    virtual void pad_178() = 0;
    virtual void pad_180() = 0;
    virtual void pad_188() = 0;
    virtual void pad_190() = 0;
    virtual void pad_198() = 0;
    virtual void pad_1a0() = 0;
    virtual void pad_1a8() = 0;
    virtual void pad_1b0() = 0;
    virtual void pad_1b8() = 0;
    virtual void pad_1c0() = 0;
    virtual void pad_1c8() = 0;
    virtual void pad_1d0() = 0;
    virtual void pad_1d8() = 0;
    virtual void pad_1e0() = 0;
    virtual void pad_1e8() = 0;
    virtual void pad_1f0() = 0;
    virtual void pad_1f8() = 0;
    virtual void pad_200() = 0;
    virtual void pad_208() = 0;
    virtual void pad_210() = 0;
    virtual void pad_218() = 0;
    virtual void pad_220() = 0;
    virtual void pad_228() = 0;
    virtual void pad_230() = 0;
    virtual void pad_238() = 0;
    virtual void pad_240() = 0;
    virtual void pad_248() = 0;
    virtual void pad_250() = 0;
    virtual void pad_258() = 0;
    virtual void pad_260() = 0;
    virtual void pad_268() = 0;
    virtual void pad_270() = 0;
    virtual void pad_278() = 0;
    virtual void pad_280() = 0;
    virtual void pad_288() = 0;
    virtual void pad_290() = 0;
    virtual void pad_298() = 0;
    virtual void pad_2a0() = 0;
    virtual void pad_2a8() = 0;
    virtual void pad_2b0() = 0;
    virtual void pad_2b8() = 0;
    virtual void pad_2c0() = 0;
    virtual void pad_2c8() = 0;
    virtual void pad_2d0() = 0;
    virtual void pad_2d8() = 0;
    virtual void pad_2e0() = 0;
    virtual void pad_2e8() = 0;
    virtual void pad_2f0() = 0;
    virtual void pad_2f8() = 0;
    virtual void pad_300() = 0;
    virtual void pad_308() = 0;
    virtual void pad_310() = 0;
    virtual void pad_318() = 0;
    virtual void pad_320() = 0;
    virtual void pad_328() = 0;
    virtual void pad_330() = 0;
    virtual void pad_338() = 0;
    virtual void pad_340() = 0;
    virtual bool QueryBool_348() = 0;
    virtual bool QueryBool_350() = 0;
    virtual void pad_358() = 0;
    virtual void pad_360() = 0;
    virtual void pad_368() = 0;
    virtual void pad_370() = 0;
    virtual void pad_378() = 0;
    virtual void pad_380() = 0;
    virtual void pad_388() = 0;
    virtual void pad_390() = 0;
    virtual void pad_398() = 0;
    virtual bool QueryBool_3a0() = 0;
    virtual bool QueryBool_3a8() = 0;
    virtual bool QueryBool_3b0() = 0;
    virtual bool QueryBool_3b8() = 0;
    virtual bool QueryBool_3c0() = 0;
    virtual bool QueryBool_3c8() = 0;
    virtual void pad_3d0() = 0;
    virtual void pad_3d8() = 0;
    virtual bool QueryBool_3e0() = 0;
    virtual void pad_3e8() = 0;
    virtual bool QueryBool_3f0() = 0;
    virtual void pad_3f8() = 0;
    virtual void pad_400() = 0;
    virtual void pad_408() = 0;
    virtual bool QueryBool_410() = 0;
    virtual bool QueryBool_418() = 0;
    virtual bool QueryBool_420() = 0;
    virtual bool QueryBool_428() = 0;
    virtual bool QueryBool_430() = 0;
    virtual bool QueryBool_438() = 0;
    virtual void pad_440() = 0;
    virtual bool QueryBool_448() = 0;
    virtual void pad_450() = 0;
    virtual void pad_458() = 0;
    virtual void pad_460() = 0;
    virtual bool QueryBool_468() = 0;
    virtual bool QueryBool_470() = 0;
    virtual void pad_478() = 0;
    virtual void pad_480() = 0;
    virtual bool QueryBool_488() = 0;
    virtual void pad_490() = 0;
    virtual void pad_498() = 0;
    virtual void pad_4a0() = 0;
    virtual void pad_4a8() = 0;
    virtual void pad_4b0() = 0;
    virtual void pad_4b8() = 0;
    virtual void pad_4c0() = 0;
    virtual void pad_4c8() = 0;
    virtual void pad_4d0() = 0;
    virtual bool QueryBool_4d8() = 0;
    virtual bool QueryBool_4e0() = 0;
    virtual void pad_4e8() = 0;
    virtual void pad_4f0() = 0;
    virtual bool QueryBool_4f8() = 0;
    virtual void pad_500() = 0;
    virtual void pad_508() = 0;
    virtual void pad_510() = 0;
    virtual void pad_518() = 0;
    virtual bool QueryBool_520() = 0;
    virtual void pad_528() = 0;
    virtual void pad_530() = 0;
    virtual bool QueryBool_538() = 0;
    virtual bool QueryBool_540() = 0;
    virtual bool QueryBool_548() = 0;
    virtual void pad_550() = 0;
    virtual bool QueryBool_558() = 0;
    virtual bool QueryBool_560() = 0;
    virtual bool QueryBool_568() = 0;
    virtual bool QueryBool_570() = 0;
    virtual bool QueryBool_578() = 0;
    virtual bool QueryBool_580() = 0;
    virtual bool QueryBool_588() = 0;
    virtual bool QueryBool_590() = 0;
    virtual bool QueryBool_598() = 0;
    virtual bool QueryBool_5a0() = 0;
    virtual void pad_5a8() = 0;
    virtual void pad_5b0() = 0;
    virtual void pad_5b8() = 0;
    virtual bool QueryBool_5c0() = 0;
    virtual bool QueryBool_5c8() = 0;
    virtual void pad_5d0() = 0;
    virtual void pad_5d8() = 0;
    virtual void pad_5e0() = 0;
    virtual void pad_5e8() = 0;
    virtual void pad_5f0() = 0;
    virtual void pad_5f8() = 0;
    virtual void pad_600() = 0;
    virtual void pad_608() = 0;
    virtual void pad_610() = 0;
    virtual bool QueryBool_618() = 0;
    virtual void pad_620() = 0;
    virtual bool QueryBool_628() = 0;
    virtual void pad_630() = 0;
    virtual void pad_638() = 0;
    virtual void pad_640() = 0;
    virtual void pad_648() = 0;
    virtual void pad_650() = 0;
    virtual void pad_658() = 0;
    virtual void pad_660() = 0;
    virtual void pad_668() = 0;
    virtual void pad_670() = 0;
    virtual void pad_678() = 0;
    virtual void pad_680() = 0;
    virtual void pad_688() = 0;
    virtual void pad_690() = 0;
    virtual void pad_698() = 0;
    virtual void pad_6a0() = 0;
    virtual void pad_6a8() = 0;
    virtual void pad_6b0() = 0;
    virtual void pad_6b8() = 0;
    virtual void pad_6c0() = 0;
    virtual void pad_6c8() = 0;
    virtual void pad_6d0() = 0;
    virtual void pad_6d8() = 0;
    virtual void pad_6e0() = 0;
    virtual void pad_6e8() = 0;
    virtual void pad_6f0() = 0;
    virtual void pad_6f8() = 0;
    virtual void pad_700() = 0;
    virtual void pad_708() = 0;
    virtual void pad_710() = 0;
    virtual void pad_718() = 0;
    virtual void pad_720() = 0;
    virtual void pad_728() = 0;
    virtual void pad_730() = 0;
    virtual void pad_738() = 0;
    virtual void pad_740() = 0;
    virtual void pad_748() = 0;
    virtual void pad_750() = 0;
    virtual void pad_758() = 0;
    virtual void pad_760() = 0;
    virtual void pad_768() = 0;
    virtual void pad_770() = 0;
    virtual void pad_778() = 0;
    virtual void pad_780() = 0;
    virtual void pad_788() = 0;
    virtual void pad_790() = 0;
    virtual void pad_798() = 0;
    virtual void pad_7a0() = 0;
    virtual void pad_7a8() = 0;
    virtual void pad_7b0() = 0;
    virtual bool QueryBool_7b8() = 0;
    virtual void pad_7c0() = 0;
    virtual void pad_7c8() = 0;
    virtual void pad_7d0() = 0;
    virtual void pad_7d8() = 0;
    virtual bool QueryBool_7e0() = 0;
    virtual void pad_7e8() = 0;
    virtual void pad_7f0() = 0;
    virtual void pad_7f8() = 0;
    virtual bool QueryBool_800() = 0;
    virtual void pad_808() = 0;
    virtual void pad_810() = 0;
    virtual void pad_818() = 0;
    virtual void pad_820() = 0;
    virtual void pad_828() = 0;
    virtual void pad_830() = 0;
    virtual void pad_838() = 0;
    virtual void pad_840() = 0;
    virtual void pad_848() = 0;
    virtual void pad_850() = 0;
    virtual void pad_858() = 0;
    virtual void pad_860() = 0;
    virtual void pad_868() = 0;
    virtual void pad_870() = 0;
    virtual void pad_878() = 0;
    virtual void pad_880() = 0;
    virtual void pad_888() = 0;
    virtual void pad_890() = 0;
    virtual void pad_898() = 0;
    virtual void pad_8a0() = 0;
    virtual void pad_8a8() = 0;
    virtual void pad_8b0() = 0;
    virtual void pad_8b8() = 0;
    virtual void pad_8c0() = 0;
    virtual void pad_8c8() = 0;
    virtual bool QueryBool_8d0() = 0;
    virtual void pad_8d8() = 0;
    virtual void pad_8e0() = 0;
    virtual void pad_8e8() = 0;
    virtual void pad_8f0() = 0;
    virtual void pad_8f8() = 0;
    virtual void pad_900() = 0;
    virtual void pad_908() = 0;
    virtual void pad_910() = 0;
    virtual void pad_918() = 0;
    virtual void pad_920() = 0;
    virtual void pad_928() = 0;
    virtual void pad_930() = 0;
    virtual void pad_938() = 0;
    virtual void pad_940() = 0;
    virtual void pad_948() = 0;
    virtual void pad_950() = 0;
    virtual void pad_958() = 0;
    virtual void pad_960() = 0;
    virtual void pad_968() = 0;
    virtual void pad_970() = 0;
    virtual void pad_978() = 0;
    virtual void pad_980() = 0;
    virtual void pad_988() = 0;
    virtual void pad_990() = 0;
    virtual void pad_998() = 0;
    virtual void pad_9a0() = 0;
    virtual void pad_9a8() = 0;
    virtual void pad_9b0() = 0;
    virtual void pad_9b8() = 0;
    virtual void pad_9c0() = 0;
    virtual void pad_9c8() = 0;
    virtual void pad_9d0() = 0;
    virtual void pad_9d8() = 0;
    virtual void pad_9e0() = 0;
    virtual void pad_9e8() = 0;
    virtual void pad_9f0() = 0;
    virtual void pad_9f8() = 0;
    virtual void pad_a00() = 0;
    virtual void pad_a08() = 0;
    virtual void pad_a10() = 0;
    virtual void pad_a18() = 0;
    virtual void pad_a20() = 0;
    virtual void pad_a28() = 0;
    virtual void pad_a30() = 0;
    virtual void pad_a38() = 0;
    virtual void pad_a40() = 0;
    virtual void pad_a48() = 0;
    virtual void pad_a50() = 0;
    virtual void pad_a58() = 0;
    virtual void pad_a60() = 0;
    virtual void pad_a68() = 0;
    virtual void pad_a70() = 0;
    virtual void pad_a78() = 0;
    virtual void pad_a80() = 0;
    virtual void pad_a88() = 0;
    virtual void pad_a90() = 0;
    virtual void pad_a98() = 0;
    virtual void pad_aa0() = 0;
    virtual void pad_aa8() = 0;
    virtual void pad_ab0() = 0;
    virtual void pad_ab8() = 0;
    virtual void pad_ac0() = 0;
    virtual void pad_ac8() = 0;
    virtual void pad_ad0() = 0;
    virtual void pad_ad8() = 0;
    virtual void pad_ae0() = 0;
    virtual void pad_ae8() = 0;
    virtual void pad_af0() = 0;
    virtual void pad_af8() = 0;
    virtual void pad_b00() = 0;
    virtual void pad_b08() = 0;
    virtual void pad_b10() = 0;
    virtual void pad_b18() = 0;
    virtual void pad_b20() = 0;
    virtual void pad_b28() = 0;
    virtual void pad_b30() = 0;
    virtual void pad_b38() = 0;
    virtual void pad_b40() = 0;
    virtual void pad_b48() = 0;
    virtual void pad_b50() = 0;
    virtual void pad_b58() = 0;
    virtual void pad_b60() = 0;
    virtual void pad_b68() = 0;
    virtual void pad_b70() = 0;
    virtual void pad_b78() = 0;
    virtual void pad_b80() = 0;
    virtual void pad_b88() = 0;
    virtual void pad_b90() = 0;
    virtual void pad_b98() = 0;
    virtual void pad_ba0() = 0;
    virtual void pad_ba8() = 0;
    virtual void pad_bb0() = 0;
    virtual void pad_bb8() = 0;
    virtual void pad_bc0() = 0;
    virtual void pad_bc8() = 0;
    virtual void pad_bd0() = 0;
    virtual void pad_bd8() = 0;
    virtual void pad_be0() = 0;
    virtual void pad_be8() = 0;
    virtual void pad_bf0() = 0;
    virtual bool QueryBool_bf8() = 0;
    virtual void pad_c00() = 0;
    virtual void pad_c08() = 0;
    virtual void pad_c10() = 0;
    virtual void pad_c18() = 0;
    virtual void pad_c20() = 0;
    virtual void pad_c28() = 0;
    virtual void pad_c30() = 0;
    virtual void pad_c38() = 0;
    virtual void pad_c40() = 0;
    virtual void pad_c48() = 0;
    virtual void pad_c50() = 0;
    virtual void pad_c58() = 0;
    virtual void pad_c60() = 0;
    virtual void pad_c68() = 0;
    virtual void pad_c70() = 0;
    virtual void pad_c78() = 0;
    virtual void pad_c80() = 0;
    virtual void pad_c88() = 0;
    virtual void pad_c90() = 0;
    virtual void pad_c98() = 0;
    virtual void pad_ca0() = 0;
    virtual void pad_ca8() = 0;
    virtual bool QueryBool_cb0() = 0;
    virtual bool QueryBool_cb8() = 0;
    virtual void pad_cc0() = 0;
    virtual void pad_cc8() = 0;
    virtual void pad_cd0() = 0;
    virtual void pad_cd8() = 0;
    virtual bool QueryBool_ce0() = 0;
    virtual bool QueryBool_ce8() = 0;
    virtual void pad_cf0() = 0;
    virtual void pad_cf8() = 0;
    virtual void pad_d00() = 0;
    virtual void pad_d08() = 0;
    virtual void pad_d10() = 0;
    virtual void pad_d18() = 0;
    virtual void pad_d20() = 0;
    virtual void pad_d28() = 0;
    virtual void pad_d30() = 0;
    virtual void pad_d38() = 0;
    virtual void pad_d40() = 0;
    virtual void pad_d48() = 0;
    virtual void pad_d50() = 0;
    virtual void pad_d58() = 0;
    virtual void pad_d60() = 0;
    virtual void pad_d68() = 0;
    virtual void pad_d70() = 0;
    virtual void pad_d78() = 0;
    virtual void pad_d80() = 0;
    virtual void pad_d88() = 0;
    virtual void pad_d90() = 0;
    virtual void pad_d98() = 0;
    virtual bool QueryBool_da0() = 0;
    virtual bool QueryBool_da8() = 0;
    virtual void pad_db0() = 0;
    virtual void pad_db8() = 0;
    virtual void pad_dc0() = 0;
    virtual void pad_dc8() = 0;
    virtual void pad_dd0() = 0;
    virtual void pad_dd8() = 0;
    virtual void pad_de0() = 0;
    virtual bool QueryBool_de8() = 0;
    virtual bool QueryBool_df0() = 0;
    virtual void pad_df8() = 0;
    virtual void pad_e00() = 0;
    virtual void pad_e08() = 0;
    virtual void pad_e10() = 0;
    virtual void pad_e18() = 0;
    virtual bool QueryBool_e20() = 0;
    virtual bool QueryBool_e28() = 0;
};

class IClientVoidIf_CSB3
{
public:
    virtual void pad_0() = 0;
    virtual void pad_8() = 0;
    virtual void pad_10() = 0;
    virtual void pad_18() = 0;
    virtual void pad_20() = 0;
    virtual void pad_28() = 0;
    virtual void pad_30() = 0;
    virtual void pad_38() = 0;
    virtual void pad_40() = 0;
    virtual void pad_48() = 0;
    virtual void pad_50() = 0;
    virtual void pad_58() = 0;
    virtual void pad_60() = 0;
    virtual void pad_68() = 0;
    virtual void pad_70() = 0;
    virtual void pad_78() = 0;
    virtual void pad_80() = 0;
    virtual void pad_88() = 0;
    virtual void pad_90() = 0;
    virtual void pad_98() = 0;
    virtual void pad_a0() = 0;
    virtual void pad_a8() = 0;
    virtual void ExecVoid_b0() = 0;
    virtual void pad_b8() = 0;
    virtual void pad_c0() = 0;
    virtual void pad_c8() = 0;
    virtual void pad_d0() = 0;
    virtual void ExecVoid_d8() = 0;
    virtual void pad_e0() = 0;
    virtual void pad_e8() = 0;
    virtual void pad_f0() = 0;
    virtual void pad_f8() = 0;
    virtual void ExecVoid_100() = 0;
    virtual void ExecVoid_108() = 0;
    virtual void ExecVoid_110() = 0;
    virtual void pad_118() = 0;
    virtual void pad_120() = 0;
    virtual void pad_128() = 0;
    virtual void pad_130() = 0;
    virtual void pad_138() = 0;
    virtual void pad_140() = 0;
    virtual void pad_148() = 0;
    virtual void pad_150() = 0;
    virtual void pad_158() = 0;
    virtual void pad_160() = 0;
    virtual void pad_168() = 0;
    virtual void pad_170() = 0;
    virtual void pad_178() = 0;
    virtual void pad_180() = 0;
    virtual void pad_188() = 0;
    virtual void pad_190() = 0;
    virtual void pad_198() = 0;
    virtual void pad_1a0() = 0;
    virtual void pad_1a8() = 0;
    virtual void pad_1b0() = 0;
    virtual void pad_1b8() = 0;
    virtual void pad_1c0() = 0;
    virtual void pad_1c8() = 0;
    virtual void pad_1d0() = 0;
    virtual void pad_1d8() = 0;
    virtual void pad_1e0() = 0;
    virtual void pad_1e8() = 0;
    virtual void pad_1f0() = 0;
    virtual void pad_1f8() = 0;
    virtual void pad_200() = 0;
    virtual void pad_208() = 0;
    virtual void pad_210() = 0;
    virtual void pad_218() = 0;
    virtual void pad_220() = 0;
    virtual void pad_228() = 0;
    virtual void pad_230() = 0;
    virtual void ExecVoid_238() = 0;
    virtual void pad_240() = 0;
    virtual void pad_248() = 0;
    virtual void pad_250() = 0;
    virtual void pad_258() = 0;
    virtual void pad_260() = 0;
    virtual void pad_268() = 0;
    virtual void pad_270() = 0;
    virtual void pad_278() = 0;
    virtual void pad_280() = 0;
    virtual void pad_288() = 0;
    virtual void pad_290() = 0;
    virtual void pad_298() = 0;
    virtual void pad_2a0() = 0;
    virtual void pad_2a8() = 0;
    virtual void pad_2b0() = 0;
    virtual void pad_2b8() = 0;
    virtual void pad_2c0() = 0;
    virtual void pad_2c8() = 0;
    virtual void pad_2d0() = 0;
    virtual void pad_2d8() = 0;
    virtual void pad_2e0() = 0;
    virtual void pad_2e8() = 0;
    virtual void pad_2f0() = 0;
    virtual void pad_2f8() = 0;
    virtual void pad_300() = 0;
    virtual void pad_308() = 0;
    virtual void pad_310() = 0;
    virtual void pad_318() = 0;
    virtual void pad_320() = 0;
    virtual void pad_328() = 0;
    virtual void pad_330() = 0;
    virtual void pad_338() = 0;
    virtual void pad_340() = 0;
    virtual void pad_348() = 0;
    virtual void pad_350() = 0;
    virtual void pad_358() = 0;
    virtual void pad_360() = 0;
    virtual void pad_368() = 0;
    virtual void pad_370() = 0;
    virtual void pad_378() = 0;
    virtual void pad_380() = 0;
    virtual void pad_388() = 0;
    virtual void pad_390() = 0;
    virtual void pad_398() = 0;
    virtual void pad_3a0() = 0;
    virtual void pad_3a8() = 0;
    virtual void pad_3b0() = 0;
    virtual void pad_3b8() = 0;
    virtual void pad_3c0() = 0;
    virtual void pad_3c8() = 0;
    virtual void pad_3d0() = 0;
    virtual void pad_3d8() = 0;
    virtual void pad_3e0() = 0;
    virtual void pad_3e8() = 0;
    virtual void pad_3f0() = 0;
    virtual void pad_3f8() = 0;
    virtual void ExecVoid_400() = 0;
    virtual void ExecVoid_408() = 0;
    virtual void pad_410() = 0;
    virtual void pad_418() = 0;
    virtual void pad_420() = 0;
    virtual void pad_428() = 0;
    virtual void pad_430() = 0;
    virtual void pad_438() = 0;
    virtual void pad_440() = 0;
    virtual void pad_448() = 0;
    virtual void pad_450() = 0;
    virtual void pad_458() = 0;
    virtual void ExecVoid_460() = 0;
    virtual void pad_468() = 0;
    virtual void pad_470() = 0;
    virtual void pad_478() = 0;
    virtual void ExecVoid_480() = 0;
    virtual void pad_488() = 0;
    virtual void pad_490() = 0;
    virtual void ExecVoid_498() = 0;
    virtual void pad_4a0() = 0;
    virtual void pad_4a8() = 0;
    virtual void pad_4b0() = 0;
    virtual void pad_4b8() = 0;
    virtual void pad_4c0() = 0;
    virtual void pad_4c8() = 0;
    virtual void pad_4d0() = 0;
    virtual void pad_4d8() = 0;
    virtual void pad_4e0() = 0;
    virtual void ExecVoid_4e8() = 0;
    virtual void pad_4f0() = 0;
    virtual void pad_4f8() = 0;
    virtual void ExecVoid_500() = 0;
    virtual void pad_508() = 0;
    virtual void ExecVoid_510() = 0;
    virtual void ExecVoid_518() = 0;
    virtual void pad_520() = 0;
    virtual void pad_528() = 0;
    virtual void pad_530() = 0;
    virtual void pad_538() = 0;
    virtual void pad_540() = 0;
    virtual void pad_548() = 0;
    virtual void pad_550() = 0;
    virtual void pad_558() = 0;
    virtual void pad_560() = 0;
    virtual void pad_568() = 0;
    virtual void pad_570() = 0;
    virtual void pad_578() = 0;
    virtual void pad_580() = 0;
    virtual void pad_588() = 0;
    virtual void pad_590() = 0;
    virtual void pad_598() = 0;
    virtual void pad_5a0() = 0;
    virtual void pad_5a8() = 0;
    virtual void ExecVoid_5b0() = 0;
    virtual void pad_5b8() = 0;
    virtual void pad_5c0() = 0;
    virtual void pad_5c8() = 0;
    virtual void pad_5d0() = 0;
    virtual void pad_5d8() = 0;
    virtual void pad_5e0() = 0;
    virtual void pad_5e8() = 0;
    virtual void pad_5f0() = 0;
    virtual void pad_5f8() = 0;
    virtual void pad_600() = 0;
    virtual void pad_608() = 0;
    virtual void pad_610() = 0;
    virtual void pad_618() = 0;
    virtual void pad_620() = 0;
    virtual void pad_628() = 0;
    virtual void pad_630() = 0;
    virtual void pad_638() = 0;
    virtual void pad_640() = 0;
    virtual void pad_648() = 0;
    virtual void pad_650() = 0;
    virtual void pad_658() = 0;
    virtual void pad_660() = 0;
    virtual void pad_668() = 0;
    virtual void pad_670() = 0;
    virtual void pad_678() = 0;
    virtual void pad_680() = 0;
    virtual void pad_688() = 0;
    virtual void pad_690() = 0;
    virtual void pad_698() = 0;
    virtual void pad_6a0() = 0;
    virtual void pad_6a8() = 0;
    virtual void pad_6b0() = 0;
    virtual void pad_6b8() = 0;
    virtual void pad_6c0() = 0;
    virtual void pad_6c8() = 0;
    virtual void pad_6d0() = 0;
    virtual void pad_6d8() = 0;
    virtual void pad_6e0() = 0;
    virtual void pad_6e8() = 0;
    virtual void pad_6f0() = 0;
    virtual void pad_6f8() = 0;
    virtual void pad_700() = 0;
    virtual void pad_708() = 0;
    virtual void pad_710() = 0;
    virtual void pad_718() = 0;
    virtual void pad_720() = 0;
    virtual void pad_728() = 0;
    virtual void pad_730() = 0;
    virtual void pad_738() = 0;
    virtual void pad_740() = 0;
    virtual void pad_748() = 0;
    virtual void pad_750() = 0;
    virtual void pad_758() = 0;
    virtual void pad_760() = 0;
    virtual void pad_768() = 0;
    virtual void pad_770() = 0;
    virtual void pad_778() = 0;
    virtual void pad_780() = 0;
    virtual void pad_788() = 0;
    virtual void pad_790() = 0;
    virtual void pad_798() = 0;
    virtual void pad_7a0() = 0;
    virtual void pad_7a8() = 0;
    virtual void pad_7b0() = 0;
    virtual void pad_7b8() = 0;
    virtual void pad_7c0() = 0;
    virtual void pad_7c8() = 0;
    virtual void pad_7d0() = 0;
    virtual void pad_7d8() = 0;
    virtual void pad_7e0() = 0;
    virtual void pad_7e8() = 0;
    virtual void pad_7f0() = 0;
    virtual void pad_7f8() = 0;
    virtual void pad_800() = 0;
    virtual void pad_808() = 0;
    virtual void pad_810() = 0;
    virtual void pad_818() = 0;
    virtual void pad_820() = 0;
    virtual void pad_828() = 0;
    virtual void pad_830() = 0;
    virtual void pad_838() = 0;
    virtual void pad_840() = 0;
    virtual void pad_848() = 0;
    virtual void pad_850() = 0;
    virtual void pad_858() = 0;
    virtual void pad_860() = 0;
    virtual void pad_868() = 0;
    virtual void pad_870() = 0;
    virtual void pad_878() = 0;
    virtual void pad_880() = 0;
    virtual void pad_888() = 0;
    virtual void pad_890() = 0;
    virtual void pad_898() = 0;
    virtual void pad_8a0() = 0;
    virtual void pad_8a8() = 0;
    virtual void pad_8b0() = 0;
    virtual void pad_8b8() = 0;
    virtual void pad_8c0() = 0;
    virtual void pad_8c8() = 0;
    virtual void pad_8d0() = 0;
    virtual void pad_8d8() = 0;
    virtual void pad_8e0() = 0;
    virtual void pad_8e8() = 0;
    virtual void pad_8f0() = 0;
    virtual void pad_8f8() = 0;
    virtual void pad_900() = 0;
    virtual void pad_908() = 0;
    virtual void pad_910() = 0;
    virtual void pad_918() = 0;
    virtual void pad_920() = 0;
    virtual void pad_928() = 0;
    virtual void pad_930() = 0;
    virtual void pad_938() = 0;
    virtual void pad_940() = 0;
    virtual void pad_948() = 0;
    virtual void pad_950() = 0;
    virtual void pad_958() = 0;
    virtual void pad_960() = 0;
    virtual void pad_968() = 0;
    virtual void pad_970() = 0;
    virtual void pad_978() = 0;
    virtual void pad_980() = 0;
    virtual void pad_988() = 0;
    virtual void pad_990() = 0;
    virtual void pad_998() = 0;
    virtual void pad_9a0() = 0;
    virtual void pad_9a8() = 0;
    virtual void pad_9b0() = 0;
    virtual void pad_9b8() = 0;
    virtual void pad_9c0() = 0;
    virtual void pad_9c8() = 0;
    virtual void pad_9d0() = 0;
    virtual void pad_9d8() = 0;
    virtual void pad_9e0() = 0;
    virtual void pad_9e8() = 0;
    virtual void pad_9f0() = 0;
    virtual void pad_9f8() = 0;
    virtual void pad_a00() = 0;
    virtual void pad_a08() = 0;
    virtual void pad_a10() = 0;
    virtual void pad_a18() = 0;
    virtual void pad_a20() = 0;
    virtual void pad_a28() = 0;
    virtual void pad_a30() = 0;
    virtual void pad_a38() = 0;
    virtual void pad_a40() = 0;
    virtual void pad_a48() = 0;
    virtual void pad_a50() = 0;
    virtual void pad_a58() = 0;
    virtual void pad_a60() = 0;
    virtual void pad_a68() = 0;
    virtual void pad_a70() = 0;
    virtual void pad_a78() = 0;
    virtual void pad_a80() = 0;
    virtual void pad_a88() = 0;
    virtual void pad_a90() = 0;
    virtual void pad_a98() = 0;
    virtual void pad_aa0() = 0;
    virtual void pad_aa8() = 0;
    virtual void pad_ab0() = 0;
    virtual void pad_ab8() = 0;
    virtual void pad_ac0() = 0;
    virtual void pad_ac8() = 0;
    virtual void pad_ad0() = 0;
    virtual void pad_ad8() = 0;
    virtual void pad_ae0() = 0;
    virtual void pad_ae8() = 0;
    virtual void pad_af0() = 0;
    virtual void pad_af8() = 0;
    virtual void pad_b00() = 0;
    virtual void pad_b08() = 0;
    virtual void pad_b10() = 0;
    virtual void pad_b18() = 0;
    virtual void pad_b20() = 0;
    virtual void pad_b28() = 0;
    virtual void pad_b30() = 0;
    virtual void pad_b38() = 0;
    virtual void pad_b40() = 0;
    virtual void pad_b48() = 0;
    virtual void pad_b50() = 0;
    virtual void pad_b58() = 0;
    virtual void pad_b60() = 0;
    virtual void pad_b68() = 0;
    virtual void pad_b70() = 0;
    virtual void ExecVoid_b78() = 0;
    virtual void pad_b80() = 0;
    virtual void pad_b88() = 0;
    virtual void pad_b90() = 0;
    virtual void pad_b98() = 0;
    virtual void pad_ba0() = 0;
    virtual void pad_ba8() = 0;
    virtual void pad_bb0() = 0;
    virtual void pad_bb8() = 0;
    virtual void pad_bc0() = 0;
    virtual void pad_bc8() = 0;
    virtual void pad_bd0() = 0;
    virtual void pad_bd8() = 0;
    virtual void pad_be0() = 0;
    virtual void pad_be8() = 0;
    virtual void pad_bf0() = 0;
    virtual void pad_bf8() = 0;
    virtual void pad_c00() = 0;
    virtual void pad_c08() = 0;
    virtual void pad_c10() = 0;
    virtual void pad_c18() = 0;
    virtual void pad_c20() = 0;
    virtual void pad_c28() = 0;
    virtual void pad_c30() = 0;
    virtual void pad_c38() = 0;
    virtual void pad_c40() = 0;
    virtual void pad_c48() = 0;
    virtual void pad_c50() = 0;
    virtual void pad_c58() = 0;
    virtual void pad_c60() = 0;
    virtual void pad_c68() = 0;
    virtual void ExecVoid_c70() = 0;
    virtual void pad_c78() = 0;
    virtual void pad_c80() = 0;
    virtual void pad_c88() = 0;
    virtual void pad_c90() = 0;
    virtual void pad_c98() = 0;
    virtual void pad_ca0() = 0;
    virtual void pad_ca8() = 0;
    virtual void pad_cb0() = 0;
    virtual void pad_cb8() = 0;
    virtual void pad_cc0() = 0;
    virtual void pad_cc8() = 0;
    virtual void pad_cd0() = 0;
    virtual void pad_cd8() = 0;
    virtual void pad_ce0() = 0;
    virtual void pad_ce8() = 0;
    virtual void pad_cf0() = 0;
    virtual void ExecVoid_cf8() = 0;
    virtual void pad_d00() = 0;
    virtual void pad_d08() = 0;
    virtual void pad_d10() = 0;
    virtual void pad_d18() = 0;
    virtual void pad_d20() = 0;
    virtual void pad_d28() = 0;
    virtual void pad_d30() = 0;
    virtual void pad_d38() = 0;
    virtual void pad_d40() = 0;
    virtual void pad_d48() = 0;
    virtual void pad_d50() = 0;
    virtual void pad_d58() = 0;
    virtual void pad_d60() = 0;
    virtual void pad_d68() = 0;
    virtual void pad_d70() = 0;
    virtual void pad_d78() = 0;
    virtual void pad_d80() = 0;
    virtual void pad_d88() = 0;
    virtual void pad_d90() = 0;
    virtual void pad_d98() = 0;
    virtual void pad_da0() = 0;
    virtual void pad_da8() = 0;
    virtual void pad_db0() = 0;
    virtual void pad_db8() = 0;
    virtual void pad_dc0() = 0;
    virtual void pad_dc8() = 0;
    virtual void pad_dd0() = 0;
    virtual void pad_dd8() = 0;
    virtual void pad_de0() = 0;
    virtual void pad_de8() = 0;
    virtual void pad_df0() = 0;
    virtual void pad_df8() = 0;
    virtual void pad_e00() = 0;
    virtual void pad_e08() = 0;
    virtual void pad_e10() = 0;
    virtual void pad_e18() = 0;
    virtual void pad_e20() = 0;
    virtual void pad_e28() = 0;
    virtual void pad_e30() = 0;
    virtual void pad_e38() = 0;
    virtual void pad_e40() = 0;
    virtual void pad_e48() = 0;
    virtual void pad_e50() = 0;
    virtual void pad_e58() = 0;
    virtual void pad_e60() = 0;
    virtual void ExecVoid_e68() = 0;
};

class IClientStrIf_CSB3
{
public:
    virtual void pad_0() = 0;
    virtual void pad_8() = 0;
    virtual void pad_10() = 0;
    virtual void pad_18() = 0;
    virtual void pad_20() = 0;
    virtual void pad_28() = 0;
    virtual void pad_30() = 0;
    virtual void pad_38() = 0;
    virtual void pad_40() = 0;
    virtual void pad_48() = 0;
    virtual void pad_50() = 0;
    virtual void pad_58() = 0;
    virtual void pad_60() = 0;
    virtual void pad_68() = 0;
    virtual void pad_70() = 0;
    virtual void pad_78() = 0;
    virtual void pad_80() = 0;
    virtual void pad_88() = 0;
    virtual void pad_90() = 0;
    virtual void pad_98() = 0;
    virtual void pad_a0() = 0;
    virtual void pad_a8() = 0;
    virtual void pad_b0() = 0;
    virtual void pad_b8() = 0;
    virtual void pad_c0() = 0;
    virtual void pad_c8() = 0;
    virtual void pad_d0() = 0;
    virtual void pad_d8() = 0;
    virtual void pad_e0() = 0;
    virtual void pad_e8() = 0;
    virtual void pad_f0() = 0;
    virtual void pad_f8() = 0;
    virtual void pad_100() = 0;
    virtual void pad_108() = 0;
    virtual void pad_110() = 0;
    virtual void pad_118() = 0;
    virtual void pad_120() = 0;
    virtual void pad_128() = 0;
    virtual void pad_130() = 0;
    virtual void pad_138() = 0;
    virtual void pad_140() = 0;
    virtual void pad_148() = 0;
    virtual void pad_150() = 0;
    virtual void pad_158() = 0;
    virtual void pad_160() = 0;
    virtual void pad_168() = 0;
    virtual void pad_170() = 0;
    virtual void pad_178() = 0;
    virtual void pad_180() = 0;
    virtual void pad_188() = 0;
    virtual void pad_190() = 0;
    virtual void pad_198() = 0;
    virtual void pad_1a0() = 0;
    virtual void pad_1a8() = 0;
    virtual void pad_1b0() = 0;
    virtual void pad_1b8() = 0;
    virtual void pad_1c0() = 0;
    virtual void pad_1c8() = 0;
    virtual void pad_1d0() = 0;
    virtual void pad_1d8() = 0;
    virtual void pad_1e0() = 0;
    virtual void pad_1e8() = 0;
    virtual void pad_1f0() = 0;
    virtual void pad_1f8() = 0;
    virtual void pad_200() = 0;
    virtual void pad_208() = 0;
    virtual void pad_210() = 0;
    virtual void pad_218() = 0;
    virtual void pad_220() = 0;
    virtual void pad_228() = 0;
    virtual void pad_230() = 0;
    virtual void pad_238() = 0;
    virtual void pad_240() = 0;
    virtual void pad_248() = 0;
    virtual void pad_250() = 0;
    virtual void pad_258() = 0;
    virtual void pad_260() = 0;
    virtual void pad_268() = 0;
    virtual void pad_270() = 0;
    virtual void pad_278() = 0;
    virtual void pad_280() = 0;
    virtual const char* QueryStr_288() = 0;
    virtual void pad_290() = 0;
    virtual void pad_298() = 0;
    virtual void pad_2a0() = 0;
    virtual void pad_2a8() = 0;
    virtual void pad_2b0() = 0;
    virtual void pad_2b8() = 0;
    virtual void pad_2c0() = 0;
    virtual void pad_2c8() = 0;
    virtual void pad_2d0() = 0;
    virtual void pad_2d8() = 0;
    virtual void pad_2e0() = 0;
    virtual void pad_2e8() = 0;
    virtual void pad_2f0() = 0;
    virtual void pad_2f8() = 0;
    virtual void pad_300() = 0;
    virtual void pad_308() = 0;
    virtual void pad_310() = 0;
    virtual void pad_318() = 0;
    virtual void pad_320() = 0;
    virtual void pad_328() = 0;
    virtual void pad_330() = 0;
    virtual void pad_338() = 0;
    virtual void pad_340() = 0;
    virtual void pad_348() = 0;
    virtual void pad_350() = 0;
    virtual void pad_358() = 0;
    virtual void pad_360() = 0;
    virtual void pad_368() = 0;
    virtual void pad_370() = 0;
    virtual void pad_378() = 0;
    virtual void pad_380() = 0;
    virtual void pad_388() = 0;
    virtual const char* QueryStr_390() = 0;
    virtual void pad_398() = 0;
    virtual void pad_3a0() = 0;
    virtual void pad_3a8() = 0;
    virtual void pad_3b0() = 0;
    virtual void pad_3b8() = 0;
    virtual void pad_3c0() = 0;
    virtual void pad_3c8() = 0;
    virtual void pad_3d0() = 0;
    virtual void pad_3d8() = 0;
    virtual void pad_3e0() = 0;
    virtual void pad_3e8() = 0;
    virtual void pad_3f0() = 0;
    virtual const char* QueryStr_3f8() = 0;
    virtual void pad_400() = 0;
    virtual void pad_408() = 0;
    virtual void pad_410() = 0;
    virtual void pad_418() = 0;
    virtual void pad_420() = 0;
    virtual void pad_428() = 0;
    virtual void pad_430() = 0;
    virtual void pad_438() = 0;
    virtual void pad_440() = 0;
    virtual void pad_448() = 0;
    virtual void pad_450() = 0;
    virtual const char* QueryStr_458() = 0;
    virtual void pad_460() = 0;
    virtual void pad_468() = 0;
    virtual void pad_470() = 0;
    virtual void pad_478() = 0;
    virtual void pad_480() = 0;
    virtual void pad_488() = 0;
    virtual void pad_490() = 0;
    virtual void pad_498() = 0;
    virtual void pad_4a0() = 0;
    virtual void pad_4a8() = 0;
    virtual void pad_4b0() = 0;
    virtual void pad_4b8() = 0;
    virtual void pad_4c0() = 0;
    virtual void pad_4c8() = 0;
    virtual void pad_4d0() = 0;
    virtual void pad_4d8() = 0;
    virtual void pad_4e0() = 0;
    virtual void pad_4e8() = 0;
    virtual void pad_4f0() = 0;
    virtual void pad_4f8() = 0;
    virtual void pad_500() = 0;
    virtual void pad_508() = 0;
    virtual void pad_510() = 0;
    virtual void pad_518() = 0;
    virtual void pad_520() = 0;
    virtual void pad_528() = 0;
    virtual void pad_530() = 0;
    virtual void pad_538() = 0;
    virtual void pad_540() = 0;
    virtual void pad_548() = 0;
    virtual void pad_550() = 0;
    virtual void pad_558() = 0;
    virtual void pad_560() = 0;
    virtual void pad_568() = 0;
    virtual void pad_570() = 0;
    virtual void pad_578() = 0;
    virtual void pad_580() = 0;
    virtual void pad_588() = 0;
    virtual void pad_590() = 0;
    virtual void pad_598() = 0;
    virtual void pad_5a0() = 0;
    virtual void pad_5a8() = 0;
    virtual void pad_5b0() = 0;
    virtual void pad_5b8() = 0;
    virtual void pad_5c0() = 0;
    virtual void pad_5c8() = 0;
    virtual void pad_5d0() = 0;
    virtual void pad_5d8() = 0;
    virtual void pad_5e0() = 0;
    virtual void pad_5e8() = 0;
    virtual void pad_5f0() = 0;
    virtual void pad_5f8() = 0;
    virtual void pad_600() = 0;
    virtual void pad_608() = 0;
    virtual void pad_610() = 0;
    virtual void pad_618() = 0;
    virtual void pad_620() = 0;
    virtual void pad_628() = 0;
    virtual void pad_630() = 0;
    virtual void pad_638() = 0;
    virtual void pad_640() = 0;
    virtual void pad_648() = 0;
    virtual void pad_650() = 0;
    virtual void pad_658() = 0;
    virtual void pad_660() = 0;
    virtual void pad_668() = 0;
    virtual void pad_670() = 0;
    virtual void pad_678() = 0;
    virtual void pad_680() = 0;
    virtual void pad_688() = 0;
    virtual void pad_690() = 0;
    virtual void pad_698() = 0;
    virtual void pad_6a0() = 0;
    virtual void pad_6a8() = 0;
    virtual void pad_6b0() = 0;
    virtual void pad_6b8() = 0;
    virtual void pad_6c0() = 0;
    virtual void pad_6c8() = 0;
    virtual void pad_6d0() = 0;
    virtual void pad_6d8() = 0;
    virtual void pad_6e0() = 0;
    virtual void pad_6e8() = 0;
    virtual void pad_6f0() = 0;
    virtual void pad_6f8() = 0;
    virtual void pad_700() = 0;
    virtual void pad_708() = 0;
    virtual void pad_710() = 0;
    virtual void pad_718() = 0;
    virtual void pad_720() = 0;
    virtual void pad_728() = 0;
    virtual void pad_730() = 0;
    virtual void pad_738() = 0;
    virtual void pad_740() = 0;
    virtual void pad_748() = 0;
    virtual void pad_750() = 0;
    virtual void pad_758() = 0;
    virtual void pad_760() = 0;
    virtual void pad_768() = 0;
    virtual void pad_770() = 0;
    virtual void pad_778() = 0;
    virtual void pad_780() = 0;
    virtual void pad_788() = 0;
    virtual void pad_790() = 0;
    virtual void pad_798() = 0;
    virtual void pad_7a0() = 0;
    virtual void pad_7a8() = 0;
    virtual void pad_7b0() = 0;
    virtual void pad_7b8() = 0;
    virtual void pad_7c0() = 0;
    virtual void pad_7c8() = 0;
    virtual void pad_7d0() = 0;
    virtual void pad_7d8() = 0;
    virtual void pad_7e0() = 0;
    virtual void pad_7e8() = 0;
    virtual void pad_7f0() = 0;
    virtual void pad_7f8() = 0;
    virtual void pad_800() = 0;
    virtual void pad_808() = 0;
    virtual void pad_810() = 0;
    virtual void pad_818() = 0;
    virtual void pad_820() = 0;
    virtual void pad_828() = 0;
    virtual void pad_830() = 0;
    virtual void pad_838() = 0;
    virtual void pad_840() = 0;
    virtual void pad_848() = 0;
    virtual void pad_850() = 0;
    virtual void pad_858() = 0;
    virtual void pad_860() = 0;
    virtual void pad_868() = 0;
    virtual void pad_870() = 0;
    virtual void pad_878() = 0;
    virtual void pad_880() = 0;
    virtual void pad_888() = 0;
    virtual void pad_890() = 0;
    virtual void pad_898() = 0;
    virtual void pad_8a0() = 0;
    virtual void pad_8a8() = 0;
    virtual void pad_8b0() = 0;
    virtual void pad_8b8() = 0;
    virtual void pad_8c0() = 0;
    virtual void pad_8c8() = 0;
    virtual void pad_8d0() = 0;
    virtual void pad_8d8() = 0;
    virtual void pad_8e0() = 0;
    virtual void pad_8e8() = 0;
    virtual void pad_8f0() = 0;
    virtual void pad_8f8() = 0;
    virtual void pad_900() = 0;
    virtual void pad_908() = 0;
    virtual void pad_910() = 0;
    virtual void pad_918() = 0;
    virtual void pad_920() = 0;
    virtual void pad_928() = 0;
    virtual void pad_930() = 0;
    virtual void pad_938() = 0;
    virtual void pad_940() = 0;
    virtual void pad_948() = 0;
    virtual void pad_950() = 0;
    virtual void pad_958() = 0;
    virtual void pad_960() = 0;
    virtual void pad_968() = 0;
    virtual void pad_970() = 0;
    virtual void pad_978() = 0;
    virtual void pad_980() = 0;
    virtual void pad_988() = 0;
    virtual void pad_990() = 0;
    virtual void pad_998() = 0;
    virtual void pad_9a0() = 0;
    virtual void pad_9a8() = 0;
    virtual void pad_9b0() = 0;
    virtual void pad_9b8() = 0;
    virtual void pad_9c0() = 0;
    virtual void pad_9c8() = 0;
    virtual void pad_9d0() = 0;
    virtual void pad_9d8() = 0;
    virtual void pad_9e0() = 0;
    virtual void pad_9e8() = 0;
    virtual void pad_9f0() = 0;
    virtual void pad_9f8() = 0;
    virtual void pad_a00() = 0;
    virtual void pad_a08() = 0;
    virtual void pad_a10() = 0;
    virtual void pad_a18() = 0;
    virtual void pad_a20() = 0;
    virtual void pad_a28() = 0;
    virtual void pad_a30() = 0;
    virtual void pad_a38() = 0;
    virtual void pad_a40() = 0;
    virtual void pad_a48() = 0;
    virtual void pad_a50() = 0;
    virtual void pad_a58() = 0;
    virtual void pad_a60() = 0;
    virtual void pad_a68() = 0;
    virtual void pad_a70() = 0;
    virtual void pad_a78() = 0;
    virtual void pad_a80() = 0;
    virtual void pad_a88() = 0;
    virtual void pad_a90() = 0;
    virtual void pad_a98() = 0;
    virtual void pad_aa0() = 0;
    virtual void pad_aa8() = 0;
    virtual void pad_ab0() = 0;
    virtual void pad_ab8() = 0;
    virtual void pad_ac0() = 0;
    virtual void pad_ac8() = 0;
    virtual void pad_ad0() = 0;
    virtual void pad_ad8() = 0;
    virtual void pad_ae0() = 0;
    virtual void pad_ae8() = 0;
    virtual void pad_af0() = 0;
    virtual void pad_af8() = 0;
    virtual void pad_b00() = 0;
    virtual void pad_b08() = 0;
    virtual void pad_b10() = 0;
    virtual void pad_b18() = 0;
    virtual void pad_b20() = 0;
    virtual void pad_b28() = 0;
    virtual void pad_b30() = 0;
    virtual void pad_b38() = 0;
    virtual void pad_b40() = 0;
    virtual void pad_b48() = 0;
    virtual void pad_b50() = 0;
    virtual void pad_b58() = 0;
    virtual void pad_b60() = 0;
    virtual void pad_b68() = 0;
    virtual void pad_b70() = 0;
    virtual void pad_b78() = 0;
    virtual void pad_b80() = 0;
    virtual void pad_b88() = 0;
    virtual void pad_b90() = 0;
    virtual void pad_b98() = 0;
    virtual const char* QueryStr_ba0() = 0;
    virtual void pad_ba8() = 0;
    virtual void pad_bb0() = 0;
    virtual void pad_bb8() = 0;
    virtual void pad_bc0() = 0;
    virtual void pad_bc8() = 0;
    virtual void pad_bd0() = 0;
    virtual void pad_bd8() = 0;
    virtual void pad_be0() = 0;
    virtual void pad_be8() = 0;
    virtual void pad_bf0() = 0;
    virtual void pad_bf8() = 0;
    virtual void pad_c00() = 0;
    virtual void pad_c08() = 0;
    virtual void pad_c10() = 0;
    virtual void pad_c18() = 0;
    virtual void pad_c20() = 0;
    virtual void pad_c28() = 0;
    virtual void pad_c30() = 0;
    virtual void pad_c38() = 0;
    virtual void pad_c40() = 0;
    virtual void pad_c48() = 0;
    virtual void pad_c50() = 0;
    virtual void pad_c58() = 0;
    virtual void pad_c60() = 0;
    virtual void pad_c68() = 0;
    virtual void pad_c70() = 0;
    virtual void pad_c78() = 0;
    virtual void pad_c80() = 0;
    virtual const char* QueryStr_c88() = 0;
    virtual void pad_c90() = 0;
    virtual void pad_c98() = 0;
    virtual void pad_ca0() = 0;
    virtual const char* QueryStr_ca8() = 0;
    virtual void pad_cb0() = 0;
    virtual void pad_cb8() = 0;
    virtual void pad_cc0() = 0;
    virtual void pad_cc8() = 0;
    virtual void pad_cd0() = 0;
    virtual const char* QueryStr_cd8() = 0;
};

class IClientIntVoidIf_CSB3
{
public:
    virtual void pad_0() = 0;
    virtual void pad_8() = 0;
    virtual void pad_10() = 0;
    virtual void pad_18() = 0;
    virtual void pad_20() = 0;
    virtual void pad_28() = 0;
    virtual void pad_30() = 0;
    virtual void pad_38() = 0;
    virtual void pad_40() = 0;
    virtual void pad_48() = 0;
    virtual void pad_50() = 0;
    virtual void pad_58() = 0;
    virtual void pad_60() = 0;
    virtual void pad_68() = 0;
    virtual void pad_70() = 0;
    virtual void pad_78() = 0;
    virtual void pad_80() = 0;
    virtual void pad_88() = 0;
    virtual void pad_90() = 0;
    virtual void pad_98() = 0;
    virtual void pad_a0() = 0;
    virtual void pad_a8() = 0;
    virtual void pad_b0() = 0;
    virtual void pad_b8() = 0;
    virtual void pad_c0() = 0;
    virtual void pad_c8() = 0;
    virtual void pad_d0() = 0;
    virtual void pad_d8() = 0;
    virtual void pad_e0() = 0;
    virtual void pad_e8() = 0;
    virtual void pad_f0() = 0;
    virtual void pad_f8() = 0;
    virtual void pad_100() = 0;
    virtual void pad_108() = 0;
    virtual void pad_110() = 0;
    virtual void ExecInt_118(s32 arg) = 0;
    virtual void pad_120() = 0;
    virtual void pad_128() = 0;
    virtual void pad_130() = 0;
    virtual void pad_138() = 0;
    virtual void pad_140() = 0;
    virtual void pad_148() = 0;
    virtual void pad_150() = 0;
    virtual void pad_158() = 0;
    virtual void pad_160() = 0;
    virtual void pad_168() = 0;
    virtual void pad_170() = 0;
    virtual void pad_178() = 0;
    virtual void pad_180() = 0;
    virtual void pad_188() = 0;
    virtual void pad_190() = 0;
    virtual void pad_198() = 0;
    virtual void pad_1a0() = 0;
    virtual void pad_1a8() = 0;
    virtual void pad_1b0() = 0;
    virtual void pad_1b8() = 0;
    virtual void pad_1c0() = 0;
    virtual void pad_1c8() = 0;
    virtual void pad_1d0() = 0;
    virtual void pad_1d8() = 0;
    virtual void pad_1e0() = 0;
    virtual void pad_1e8() = 0;
    virtual void pad_1f0() = 0;
    virtual void pad_1f8() = 0;
    virtual void pad_200() = 0;
    virtual void pad_208() = 0;
    virtual void pad_210() = 0;
    virtual void pad_218() = 0;
    virtual void pad_220() = 0;
    virtual void pad_228() = 0;
    virtual void pad_230() = 0;
    virtual void pad_238() = 0;
    virtual void pad_240() = 0;
    virtual void pad_248() = 0;
    virtual void pad_250() = 0;
    virtual void pad_258() = 0;
    virtual void pad_260() = 0;
    virtual void pad_268() = 0;
    virtual void pad_270() = 0;
    virtual void pad_278() = 0;
    virtual void pad_280() = 0;
    virtual void pad_288() = 0;
    virtual void pad_290() = 0;
    virtual void pad_298() = 0;
    virtual void pad_2a0() = 0;
    virtual void pad_2a8() = 0;
    virtual void pad_2b0() = 0;
    virtual void pad_2b8() = 0;
    virtual void pad_2c0() = 0;
    virtual void pad_2c8() = 0;
    virtual void pad_2d0() = 0;
    virtual void pad_2d8() = 0;
    virtual void pad_2e0() = 0;
    virtual void pad_2e8() = 0;
    virtual void pad_2f0() = 0;
    virtual void pad_2f8() = 0;
    virtual void pad_300() = 0;
    virtual void pad_308() = 0;
    virtual void pad_310() = 0;
    virtual void pad_318() = 0;
    virtual void pad_320() = 0;
    virtual void pad_328() = 0;
    virtual void pad_330() = 0;
    virtual void pad_338() = 0;
    virtual void pad_340() = 0;
    virtual void pad_348() = 0;
    virtual void pad_350() = 0;
    virtual void pad_358() = 0;
    virtual void pad_360() = 0;
    virtual void pad_368() = 0;
    virtual void pad_370() = 0;
    virtual void pad_378() = 0;
    virtual void pad_380() = 0;
    virtual void pad_388() = 0;
    virtual void pad_390() = 0;
    virtual void pad_398() = 0;
    virtual void pad_3a0() = 0;
    virtual void pad_3a8() = 0;
    virtual void pad_3b0() = 0;
    virtual void pad_3b8() = 0;
    virtual void pad_3c0() = 0;
    virtual void pad_3c8() = 0;
    virtual void pad_3d0() = 0;
    virtual void pad_3d8() = 0;
    virtual void pad_3e0() = 0;
    virtual void pad_3e8() = 0;
    virtual void pad_3f0() = 0;
    virtual void pad_3f8() = 0;
    virtual void pad_400() = 0;
    virtual void pad_408() = 0;
    virtual void pad_410() = 0;
    virtual void pad_418() = 0;
    virtual void pad_420() = 0;
    virtual void pad_428() = 0;
    virtual void pad_430() = 0;
    virtual void pad_438() = 0;
    virtual void pad_440() = 0;
    virtual void pad_448() = 0;
    virtual void pad_450() = 0;
    virtual void pad_458() = 0;
    virtual void pad_460() = 0;
    virtual void pad_468() = 0;
    virtual void pad_470() = 0;
    virtual void pad_478() = 0;
    virtual void pad_480() = 0;
    virtual void pad_488() = 0;
    virtual void pad_490() = 0;
    virtual void pad_498() = 0;
    virtual void pad_4a0() = 0;
    virtual void pad_4a8() = 0;
    virtual void pad_4b0() = 0;
    virtual void pad_4b8() = 0;
    virtual void pad_4c0() = 0;
    virtual void pad_4c8() = 0;
    virtual void pad_4d0() = 0;
    virtual void pad_4d8() = 0;
    virtual void pad_4e0() = 0;
    virtual void pad_4e8() = 0;
    virtual void pad_4f0() = 0;
    virtual void pad_4f8() = 0;
    virtual void pad_500() = 0;
    virtual void pad_508() = 0;
    virtual void pad_510() = 0;
    virtual void pad_518() = 0;
    virtual void pad_520() = 0;
    virtual void pad_528() = 0;
    virtual void pad_530() = 0;
    virtual void pad_538() = 0;
    virtual void pad_540() = 0;
    virtual void pad_548() = 0;
    virtual void pad_550() = 0;
    virtual void pad_558() = 0;
    virtual void pad_560() = 0;
    virtual void pad_568() = 0;
    virtual void pad_570() = 0;
    virtual void pad_578() = 0;
    virtual void pad_580() = 0;
    virtual void pad_588() = 0;
    virtual void pad_590() = 0;
    virtual void pad_598() = 0;
    virtual void pad_5a0() = 0;
    virtual void pad_5a8() = 0;
    virtual void pad_5b0() = 0;
    virtual void pad_5b8() = 0;
    virtual void pad_5c0() = 0;
    virtual void pad_5c8() = 0;
    virtual void pad_5d0() = 0;
    virtual void pad_5d8() = 0;
    virtual void pad_5e0() = 0;
    virtual void pad_5e8() = 0;
    virtual void pad_5f0() = 0;
    virtual void pad_5f8() = 0;
    virtual void pad_600() = 0;
    virtual void pad_608() = 0;
    virtual void pad_610() = 0;
    virtual void pad_618() = 0;
    virtual void pad_620() = 0;
    virtual void pad_628() = 0;
    virtual void pad_630() = 0;
    virtual void pad_638() = 0;
    virtual void pad_640() = 0;
    virtual void pad_648() = 0;
    virtual void pad_650() = 0;
    virtual void pad_658() = 0;
    virtual void pad_660() = 0;
    virtual void pad_668() = 0;
    virtual void pad_670() = 0;
    virtual void pad_678() = 0;
    virtual void pad_680() = 0;
    virtual void pad_688() = 0;
    virtual void pad_690() = 0;
    virtual void pad_698() = 0;
    virtual void pad_6a0() = 0;
    virtual void pad_6a8() = 0;
    virtual void pad_6b0() = 0;
    virtual void pad_6b8() = 0;
    virtual void pad_6c0() = 0;
    virtual void pad_6c8() = 0;
    virtual void pad_6d0() = 0;
    virtual void pad_6d8() = 0;
    virtual void pad_6e0() = 0;
    virtual void pad_6e8() = 0;
    virtual void pad_6f0() = 0;
    virtual void pad_6f8() = 0;
    virtual void pad_700() = 0;
    virtual void pad_708() = 0;
    virtual void pad_710() = 0;
    virtual void pad_718() = 0;
    virtual void pad_720() = 0;
    virtual void pad_728() = 0;
    virtual void pad_730() = 0;
    virtual void pad_738() = 0;
    virtual void pad_740() = 0;
    virtual void pad_748() = 0;
    virtual void pad_750() = 0;
    virtual void pad_758() = 0;
    virtual void pad_760() = 0;
    virtual void pad_768() = 0;
    virtual void pad_770() = 0;
    virtual void pad_778() = 0;
    virtual void pad_780() = 0;
    virtual void pad_788() = 0;
    virtual void pad_790() = 0;
    virtual void pad_798() = 0;
    virtual void pad_7a0() = 0;
    virtual void pad_7a8() = 0;
    virtual void pad_7b0() = 0;
    virtual void pad_7b8() = 0;
    virtual void pad_7c0() = 0;
    virtual void pad_7c8() = 0;
    virtual void pad_7d0() = 0;
    virtual void pad_7d8() = 0;
    virtual void pad_7e0() = 0;
    virtual void pad_7e8() = 0;
    virtual void pad_7f0() = 0;
    virtual void pad_7f8() = 0;
    virtual void pad_800() = 0;
    virtual void pad_808() = 0;
    virtual void pad_810() = 0;
    virtual void pad_818() = 0;
    virtual void pad_820() = 0;
    virtual void pad_828() = 0;
    virtual void pad_830() = 0;
    virtual void pad_838() = 0;
    virtual void pad_840() = 0;
    virtual void pad_848() = 0;
    virtual void pad_850() = 0;
    virtual void pad_858() = 0;
    virtual void pad_860() = 0;
    virtual void pad_868() = 0;
    virtual void pad_870() = 0;
    virtual void pad_878() = 0;
    virtual void pad_880() = 0;
    virtual void pad_888() = 0;
    virtual void pad_890() = 0;
    virtual void pad_898() = 0;
    virtual void pad_8a0() = 0;
    virtual void pad_8a8() = 0;
    virtual void pad_8b0() = 0;
    virtual void pad_8b8() = 0;
    virtual void pad_8c0() = 0;
    virtual void pad_8c8() = 0;
    virtual void pad_8d0() = 0;
    virtual void pad_8d8() = 0;
    virtual void pad_8e0() = 0;
    virtual void pad_8e8() = 0;
    virtual void pad_8f0() = 0;
    virtual void pad_8f8() = 0;
    virtual void pad_900() = 0;
    virtual void pad_908() = 0;
    virtual void pad_910() = 0;
    virtual void pad_918() = 0;
    virtual void pad_920() = 0;
    virtual void pad_928() = 0;
    virtual void pad_930() = 0;
    virtual void pad_938() = 0;
    virtual void pad_940() = 0;
    virtual void pad_948() = 0;
    virtual void pad_950() = 0;
    virtual void pad_958() = 0;
    virtual void pad_960() = 0;
    virtual void pad_968() = 0;
    virtual void pad_970() = 0;
    virtual void pad_978() = 0;
    virtual void pad_980() = 0;
    virtual void pad_988() = 0;
    virtual void pad_990() = 0;
    virtual void pad_998() = 0;
    virtual void pad_9a0() = 0;
    virtual void pad_9a8() = 0;
    virtual void pad_9b0() = 0;
    virtual void pad_9b8() = 0;
    virtual void pad_9c0() = 0;
    virtual void pad_9c8() = 0;
    virtual void pad_9d0() = 0;
    virtual void pad_9d8() = 0;
    virtual void pad_9e0() = 0;
    virtual void pad_9e8() = 0;
    virtual void pad_9f0() = 0;
    virtual void pad_9f8() = 0;
    virtual void pad_a00() = 0;
    virtual void pad_a08() = 0;
    virtual void pad_a10() = 0;
    virtual void pad_a18() = 0;
    virtual void pad_a20() = 0;
    virtual void pad_a28() = 0;
    virtual void pad_a30() = 0;
    virtual void pad_a38() = 0;
    virtual void pad_a40() = 0;
    virtual void pad_a48() = 0;
    virtual void pad_a50() = 0;
    virtual void pad_a58() = 0;
    virtual void pad_a60() = 0;
    virtual void pad_a68() = 0;
    virtual void pad_a70() = 0;
    virtual void pad_a78() = 0;
    virtual void pad_a80() = 0;
    virtual void pad_a88() = 0;
    virtual void pad_a90() = 0;
    virtual void pad_a98() = 0;
    virtual void pad_aa0() = 0;
    virtual void pad_aa8() = 0;
    virtual void pad_ab0() = 0;
    virtual void pad_ab8() = 0;
    virtual void pad_ac0() = 0;
    virtual void pad_ac8() = 0;
    virtual void pad_ad0() = 0;
    virtual void pad_ad8() = 0;
    virtual void pad_ae0() = 0;
    virtual void pad_ae8() = 0;
    virtual void pad_af0() = 0;
    virtual void pad_af8() = 0;
    virtual void pad_b00() = 0;
    virtual void pad_b08() = 0;
    virtual void pad_b10() = 0;
    virtual void pad_b18() = 0;
    virtual void pad_b20() = 0;
    virtual void pad_b28() = 0;
    virtual void pad_b30() = 0;
    virtual void pad_b38() = 0;
    virtual void pad_b40() = 0;
    virtual void pad_b48() = 0;
    virtual void pad_b50() = 0;
    virtual void pad_b58() = 0;
    virtual void pad_b60() = 0;
    virtual void pad_b68() = 0;
    virtual void pad_b70() = 0;
    virtual void pad_b78() = 0;
    virtual void pad_b80() = 0;
    virtual void pad_b88() = 0;
    virtual void pad_b90() = 0;
    virtual void pad_b98() = 0;
    virtual void pad_ba0() = 0;
    virtual void pad_ba8() = 0;
    virtual void pad_bb0() = 0;
    virtual void pad_bb8() = 0;
    virtual void pad_bc0() = 0;
    virtual void pad_bc8() = 0;
    virtual void pad_bd0() = 0;
    virtual void pad_bd8() = 0;
    virtual void pad_be0() = 0;
    virtual void pad_be8() = 0;
    virtual void pad_bf0() = 0;
    virtual void pad_bf8() = 0;
    virtual void pad_c00() = 0;
    virtual void pad_c08() = 0;
    virtual void pad_c10() = 0;
    virtual void pad_c18() = 0;
    virtual void pad_c20() = 0;
    virtual void pad_c28() = 0;
    virtual void pad_c30() = 0;
    virtual void pad_c38() = 0;
    virtual void pad_c40() = 0;
    virtual void pad_c48() = 0;
    virtual void pad_c50() = 0;
    virtual void pad_c58() = 0;
    virtual void pad_c60() = 0;
    virtual void pad_c68() = 0;
    virtual void pad_c70() = 0;
    virtual void pad_c78() = 0;
    virtual void pad_c80() = 0;
    virtual void pad_c88() = 0;
    virtual void pad_c90() = 0;
    virtual void pad_c98() = 0;
    virtual void pad_ca0() = 0;
    virtual void pad_ca8() = 0;
    virtual void pad_cb0() = 0;
    virtual void pad_cb8() = 0;
    virtual void pad_cc0() = 0;
    virtual void pad_cc8() = 0;
    virtual void pad_cd0() = 0;
    virtual void pad_cd8() = 0;
    virtual void pad_ce0() = 0;
    virtual void pad_ce8() = 0;
    virtual void pad_cf0() = 0;
    virtual void pad_cf8() = 0;
    virtual void pad_d00() = 0;
    virtual void pad_d08() = 0;
    virtual void pad_d10() = 0;
    virtual void ExecInt_d18(s32 arg) = 0;
    virtual void ExecInt_d20(s32 arg) = 0;
    virtual void pad_d28() = 0;
    virtual void pad_d30() = 0;
    virtual void pad_d38() = 0;
    virtual void pad_d40() = 0;
    virtual void pad_d48() = 0;
    virtual void pad_d50() = 0;
    virtual void pad_d58() = 0;
    virtual void pad_d60() = 0;
    virtual void pad_d68() = 0;
    virtual void pad_d70() = 0;
    virtual void pad_d78() = 0;
    virtual void pad_d80() = 0;
    virtual void pad_d88() = 0;
    virtual void pad_d90() = 0;
    virtual void pad_d98() = 0;
    virtual void pad_da0() = 0;
    virtual void pad_da8() = 0;
    virtual void pad_db0() = 0;
    virtual void pad_db8() = 0;
    virtual void pad_dc0() = 0;
    virtual void ExecInt_dc8(s32 arg) = 0;
    virtual void ExecInt_dd0(s32 arg) = 0;
    virtual void pad_dd8() = 0;
    virtual void pad_de0() = 0;
    virtual void pad_de8() = 0;
    virtual void pad_df0() = 0;
    virtual void pad_df8() = 0;
    virtual void pad_e00() = 0;
    virtual void pad_e08() = 0;
    virtual void ExecInt_e10(s32 arg) = 0;
    virtual void pad_e18() = 0;
    virtual void pad_e20() = 0;
    virtual void pad_e28() = 0;
    virtual void pad_e30() = 0;
    virtual void pad_e38() = 0;
    virtual void pad_e40() = 0;
    virtual void ExecInt_e48(s32 arg) = 0;
};

class IClientEntSub_CSB3
{
public:
    virtual void pad_0() = 0;
    virtual void pad_8() = 0;
    virtual void pad_10() = 0;
    virtual void pad_18() = 0;
    virtual void pad_20() = 0;
    virtual void pad_28() = 0;
    virtual void pad_30() = 0;
    virtual void pad_38() = 0;
    virtual void pad_40() = 0;
    virtual void pad_48() = 0;
    virtual void pad_50() = 0;
    virtual void pad_58() = 0;
    virtual void pad_60() = 0;
    virtual void pad_68() = 0;
    virtual void pad_70() = 0;
    virtual void pad_78() = 0;
    virtual void pad_80() = 0;
    virtual void pad_88() = 0;
    virtual void pad_90() = 0;
    virtual void pad_98() = 0;
    virtual void pad_a0() = 0;
    virtual void pad_a8() = 0;
    virtual void pad_b0() = 0;
    virtual void pad_b8() = 0;
    virtual void pad_c0() = 0;
    virtual void pad_c8() = 0;
    virtual void pad_d0() = 0;
    virtual void pad_d8() = 0;
    virtual void pad_e0() = 0;
    virtual void pad_e8() = 0;
    virtual void pad_f0() = 0;
    virtual void pad_f8() = 0;
    virtual void pad_100() = 0;
    virtual void pad_108() = 0;
    virtual void pad_110() = 0;
    virtual void pad_118() = 0;
    virtual void pad_120() = 0;
    virtual void pad_128() = 0;
    virtual void pad_130() = 0;
    virtual void pad_138() = 0;
    virtual void pad_140() = 0;
    virtual void pad_148() = 0;
    virtual void pad_150() = 0;
    virtual void pad_158() = 0;
    virtual void pad_160() = 0;
    virtual void pad_168() = 0;
    virtual void pad_170() = 0;
    virtual void pad_178() = 0;
    virtual void pad_180() = 0;
    virtual void pad_188() = 0;
    virtual void pad_190() = 0;
    virtual void pad_198() = 0;
    virtual void pad_1a0() = 0;
    virtual void pad_1a8() = 0;
    virtual void pad_1b0() = 0;
    virtual void pad_1b8() = 0;
    virtual void pad_1c0() = 0;
    virtual void pad_1c8() = 0;
    virtual void pad_1d0() = 0;
    virtual void pad_1d8() = 0;
    virtual void pad_1e0() = 0;
    virtual void pad_1e8() = 0;
    virtual void pad_1f0() = 0;
    virtual void pad_1f8() = 0;
    virtual void pad_200() = 0;
    virtual void pad_208() = 0;
    virtual void pad_210() = 0;
    virtual void pad_218() = 0;
    virtual void pad_220() = 0;
    virtual void pad_228() = 0;
    virtual void pad_230() = 0;
    virtual void pad_238() = 0;
    virtual void pad_240() = 0;
    virtual void pad_248() = 0;
    virtual void pad_250() = 0;
    virtual void pad_258() = 0;
    virtual void pad_260() = 0;
    virtual void pad_268() = 0;
    virtual void pad_270() = 0;
    virtual void pad_278() = 0;
    virtual void pad_280() = 0;
    virtual void pad_288() = 0;
    virtual void pad_290() = 0;
    virtual void pad_298() = 0;
    virtual void pad_2a0() = 0;
    virtual void pad_2a8() = 0;
    virtual void pad_2b0() = 0;
    virtual void pad_2b8() = 0;
    virtual void pad_2c0() = 0;
    virtual void pad_2c8() = 0;
    virtual void pad_2d0() = 0;
    virtual void pad_2d8() = 0;
    virtual void pad_2e0() = 0;
    virtual void pad_2e8() = 0;
    virtual void pad_2f0() = 0;
    virtual void pad_2f8() = 0;
    virtual void pad_300() = 0;
    virtual void pad_308() = 0;
    virtual void pad_310() = 0;
    virtual void pad_318() = 0;
    virtual void pad_320() = 0;
    virtual void pad_328() = 0;
    virtual void pad_330() = 0;
    virtual void pad_338() = 0;
    virtual void pad_340() = 0;
    virtual void pad_348() = 0;
    virtual void pad_350() = 0;
    virtual void pad_358() = 0;
    virtual void pad_360() = 0;
    virtual void pad_368() = 0;
    virtual void pad_370() = 0;
    virtual void pad_378() = 0;
    virtual void pad_380() = 0;
    virtual void pad_388() = 0;
    virtual void pad_390() = 0;
    virtual void pad_398() = 0;
    virtual void pad_3a0() = 0;
    virtual void pad_3a8() = 0;
    virtual void pad_3b0() = 0;
    virtual void pad_3b8() = 0;
    virtual void pad_3c0() = 0;
    virtual void pad_3c8() = 0;
    virtual void pad_3d0() = 0;
    virtual void pad_3d8() = 0;
    virtual void pad_3e0() = 0;
    virtual void pad_3e8() = 0;
    virtual void pad_3f0() = 0;
    virtual void pad_3f8() = 0;
    virtual void pad_400() = 0;
    virtual void pad_408() = 0;
    virtual void pad_410() = 0;
    virtual void pad_418() = 0;
    virtual void pad_420() = 0;
    virtual void pad_428() = 0;
    virtual void pad_430() = 0;
    virtual void pad_438() = 0;
    virtual void pad_440() = 0;
    virtual void pad_448() = 0;
    virtual void pad_450() = 0;
    virtual void pad_458() = 0;
    virtual void pad_460() = 0;
    virtual void pad_468() = 0;
    virtual void pad_470() = 0;
    virtual void pad_478() = 0;
    virtual void pad_480() = 0;
    virtual void pad_488() = 0;
    virtual void pad_490() = 0;
    virtual void pad_498() = 0;
    virtual void pad_4a0() = 0;
    virtual void pad_4a8() = 0;
    virtual void pad_4b0() = 0;
    virtual void pad_4b8() = 0;
    virtual void pad_4c0() = 0;
    virtual void pad_4c8() = 0;
    virtual void pad_4d0() = 0;
    virtual void pad_4d8() = 0;
    virtual void pad_4e0() = 0;
    virtual void pad_4e8() = 0;
    virtual void pad_4f0() = 0;
    virtual void pad_4f8() = 0;
    virtual void pad_500() = 0;
    virtual void pad_508() = 0;
    virtual void pad_510() = 0;
    virtual void pad_518() = 0;
    virtual void pad_520() = 0;
    virtual void pad_528() = 0;
    virtual void pad_530() = 0;
    virtual void pad_538() = 0;
    virtual void pad_540() = 0;
    virtual void pad_548() = 0;
    virtual void* GetSubObj_550() = 0;
};

extern "C" {
extern u8 g_EntTypeDesc_141F30CF0[];
extern u8 g_bFlag_1422C75DA;
extern u8 g_bFlag_1422C75DB;
extern u32 g_nFlag_1418755B8;
extern IClientBoolIf_CSB3* g_pBoolIf_14D415040;
extern IClientBoolIf_CSB3* g_pBoolIf_167F508D8;
extern IClientVoidIf_CSB3* g_pVoidIf_14D40B2F0;
extern IClientVoidIf_CSB3* g_pVoidIf_14D40B3B8;
extern IClientVoidIf_CSB3* g_pVoidIf_14D4138F0;
extern IClientVoidIf_CSB3* g_pVoidIf_14D415040;
extern IClientStrIf_CSB3* g_pStrIf_14D415040;
extern IClientIntVoidIf_CSB3* g_pIntVoidIf_14D415040;

u8 sq_getentity_1410586E0(SQVM_CSB3* vm, void** outEnt);
void* sq_castentity_141056980(SQVM_CSB3* vm, SQObject_CSB3* slot, void* typeDesc);
void SQ_ReportError_141055B50(void* pHandler, SQVM_CSB3* vm);
void SQ_ScriptError_1408DDB70(const char* fmt, ...);
void sq_pushbool_141061CD0(SQVM_CSB3* vm, bool val);
void sq_pushstring_141061A50(SQVM_CSB3* vm, const char* str, s32 len);
void sq_pushasset_141061B50(SQVM_CSB3* vm, const char* str, s32 len);
void sq_pushentity_1405A90B0(SQVM_CSB3* vm, void* ent);

s32 Global_VMCallInt_140721EB0(SQVM_CSB3* vm, s32 arg);
s32 Global_VMCallInt_140789720(SQVM_CSB3* vm, s32 arg);
s32 Global_VMCallU8_1407220A0(SQVM_CSB3* vm, u8 arg);
s32 Global_VMCallU8_140722D80(SQVM_CSB3* vm, u8 arg);
bool Global_EntBool_1407727C0(void* ent);
bool Global_EntBool_1407728C0(void* ent);
bool Global_EntBool_14082D500(void* ent);
bool Global_EntBool_1408CEEF0(void* ent);
bool Global_SubObjBool_140870860(void* sub);
bool Global_SubObjBool_140870920(void* sub);
bool Global_SubObjBool_1408709E0(void* sub);
void Global_IdxCall_1407504E0(s32 idx);
void Global_IdxCall_140750540(s32 idx);
void Global_IdxCall_1407506B0(s32 idx);
void Global_IdxCall_140750710(s32 idx);

void Ent_Action_140624910(void* ent);
void Ent_Action_140624DD0(void* ent);
void Ent_Action_14068FA00(void* ent);
void Ent_Action_1407D0B10(void* ent);
void Ent_Action_1407D0BF0(void* ent);
void Ent_SetBool_1406253D0(void* ent, bool val);
void Ent_SetBool_14068F710(void* ent, bool val);
void Ent_SetBool_14068F790(void* ent, bool val);
void Ent_SetBool_1407C17A0(void* ent, bool val);
void Ent_SetFloat_14067E5A0(void* ent, f32 val);
void Ent_SetFloat_14068F750(void* ent, f32 val);
void Ent_SetFloat_1407C3AA0(void* ent, f32 val);
void Ent_SetFloat_1407D0C60(void* ent, f32 val);
void Ent_SetInt_140621D00(void* ent, s32 val);
void Ent_SetInt_14068F7D0(void* ent, s32 val);
void Ent_SetInt_14068F8E0(void* ent, s32 val);
void Ent_SetVecFloat_14067DCC0(void* ent, const Vector* v, f32 val);
void Ent_SetVecFloat_1408713F0(void* ent, const Vector* v, f32 val);
void Ent_SetVecFloat_140890770(void* ent, const Vector* v, f32 val);
void Ent_SetVec2_1405E2E00(void* ent, const Vector* v1, const Vector* v2);
void Ent_SetVec2_14067C150(void* ent, const Vector* v1, const Vector* v2);
void Ent_SetVec2_1408903A0(void* ent, const Vector* v1, const Vector* v2);
void* Ent_QueryEntByStr_1407BF220(void* ent, const char* str);
void* Ent_QueryEntByStr_1407DCFB0(void* ent, const char* str);
void* Ent_QueryEntByStr_14086EE40(void* ent, const char* str);
bool Ent_QueryBoolByInt_1407CF640(void* ent, s32 idx);
bool Ent_QueryBoolByInt_1407D1350(void* ent, s32 idx);
bool Ent_QueryBoolByInt_1407D4710(void* ent, s32 idx);
const char** Ent_QueryAssetByStr_1407BEA50(void* ent, const char** outAsset, const char* str);
const char** Ent_QueryAssetByStr_140867EB0(void* ent, const char** outAsset, const char* str);
const char** Ent_QueryAssetByStr_140867EE0(void* ent, const char** outAsset, const char* str);
const char* Ent_QueryStrByInt2_14067B680(void* ent, s32 a1, s32 a2);
const char* Ent_QueryStrByInt2_14067B720(void* ent, s32 a1, s32 a2);
const char* Ent_QueryStrByInt2_1407CB140(void* ent, s32 a1, s32 a2);
}

static FORCEINLINE s32 SQ_CheckErr_CSB3(SQVM_CSB3* vm, s32 retCount)
{
    SQSharedState_CSB3* shared = vm->m_pShared;
    if (shared->m_bHasError == 0)
        return retCount;
    SQ_ReportError_141055B50(shared->m_pErrorHandler, vm);
    return -1;
}

static FORCEINLINE s32 SQ_CheckErrDyn_CSB3(SQVM_CSB3* vm, s32 retCount)
{
    SQSharedState_CSB3* shared = vm->m_pShared;
    if (shared->m_bHasError != 0)
    {
        SQ_ReportError_141055B50(shared->m_pErrorHandler, vm);
        return -1;
    }
    return retCount;
}

static FORCEINLINE s32 SQ_ArgToInt_CSB3(const SQObject_CSB3* arg)
{
    return (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
}

static FORCEINLINE f32 SQ_ArgToFloat_CSB3(const SQObject_CSB3* arg)
{
    return (arg->m_nType == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
}

extern "C" {

// @decomp va=0x14069d090 symbol=SQ_Client_sqent_void0_69d090 status=cleaned name=sub_14069d090 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_sqent_void0_69d090(SQVM_CSB3* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    Ent_Action_14068FA00(ent);
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x14069d0e0 symbol=SQ_Client_sqent_int1_69d0e0 status=cleaned name=sub_14069d0e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_sqent_int1_69d0e0(SQVM_CSB3* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    Ent_SetInt_14068F8E0(ent, SQ_ArgToInt_CSB3(&vm->m_pStackBase[1]));
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x14069d230 symbol=SQ_Client_sqent_int1_69d230 status=cleaned name=sub_14069d230 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_sqent_int1_69d230(SQVM_CSB3* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    Ent_SetInt_14068F7D0(ent, SQ_ArgToInt_CSB3(&vm->m_pStackBase[1]));
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x14069d2a0 symbol=SQ_Client_sqent_bool1_69d2a0 status=cleaned name=sub_14069d2a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_sqent_bool1_69d2a0(SQVM_CSB3* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    Ent_SetBool_14068F790(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x14069d300 symbol=SQ_Client_sqent_flt1_69d300 status=cleaned name=sub_14069d300 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_sqent_flt1_69d300(SQVM_CSB3* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    Ent_SetFloat_14068F750(ent, SQ_ArgToFloat_CSB3(&vm->m_pStackBase[1]));
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x14069d370 symbol=SQ_Client_sqent_bool1_69d370 status=cleaned name=sub_14069d370 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_sqent_bool1_69d370(SQVM_CSB3* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    Ent_SetBool_14068F710(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x14069d3d0 symbol=SQ_Client_sqent_vec_flt_69d3d0 status=cleaned name=sub_14069d3d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_sqent_vec_flt_69d3d0(SQVM_CSB3* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    SQObject_CSB3* stack = vm->m_pStackBase;
    Ent_SetVecFloat_1408713F0(ent, (const Vector*)&stack[1].m_flVecX, SQ_ArgToFloat_CSB3(&stack[2]));
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x14069de40 symbol=SQ_Client_sqent_str1_ent_69de40 status=cleaned name=sub_14069de40 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_sqent_str1_ent_69de40(SQVM_CSB3* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    sq_pushentity_1405A90B0(vm, Ent_QueryEntByStr_14086EE40(ent, vm->m_pStackBase[1].m_pString->m_szText));
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x14069fad0 symbol=SQ_Client_sqent_flt1_69fad0 status=cleaned name=sub_14069fad0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_sqent_flt1_69fad0(SQVM_CSB3* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    Ent_SetFloat_14067E5A0(ent, SQ_ArgToFloat_CSB3(&vm->m_pStackBase[1]));
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1406a0560 symbol=SQ_Client_sqent_vec_flt_6a0560 status=cleaned name=sub_1406a0560 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_sqent_vec_flt_6a0560(SQVM_CSB3* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    SQObject_CSB3* stack = vm->m_pStackBase;
    Ent_SetVecFloat_14067DCC0(ent, (const Vector*)&stack[1].m_flVecX, SQ_ArgToFloat_CSB3(&stack[2]));
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1406a2c40 symbol=SQ_Client_sqent_flt1_6a2c40 status=cleaned name=sub_1406a2c40 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_sqent_flt1_6a2c40(SQVM_CSB3* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    Ent_SetFloat_1407D0C60(ent, SQ_ArgToFloat_CSB3(&vm->m_pStackBase[1]));
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1406a2cb0 symbol=SQ_Client_sqent_void0_6a2cb0 status=cleaned name=sub_1406a2cb0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_sqent_void0_6a2cb0(SQVM_CSB3* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    Ent_Action_1407D0BF0(ent);
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1406a2d50 symbol=SQ_Client_sqent_void0_6a2d50 status=cleaned name=sub_1406a2d50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_sqent_void0_6a2d50(SQVM_CSB3* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    Ent_Action_1407D0B10(ent);
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1406a2e90 symbol=SQ_Client_sqent_int2_str_6a2e90 status=cleaned name=sub_1406a2e90 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_sqent_int2_str_6a2e90(SQVM_CSB3* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    SQObject_CSB3* stack = vm->m_pStackBase;
    s32 a2 = SQ_ArgToInt_CSB3(&stack[2]);
    s32 a1 = SQ_ArgToInt_CSB3(&stack[1]);
    sq_pushstring_141061A50(vm, Ent_QueryStrByInt2_14067B720(ent, a1, a2), -1);
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1406a2f40 symbol=SQ_Client_sqent_int2_str_6a2f40 status=cleaned name=sub_1406a2f40 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_sqent_int2_str_6a2f40(SQVM_CSB3* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    SQObject_CSB3* stack = vm->m_pStackBase;
    s32 a2 = SQ_ArgToInt_CSB3(&stack[2]);
    s32 a1 = SQ_ArgToInt_CSB3(&stack[1]);
    sq_pushstring_141061A50(vm, Ent_QueryStrByInt2_14067B680(ent, a1, a2), -1);
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1406a3320 symbol=SQ_Client_sqent_str_asset_6a3320 status=cleaned name=sub_1406a3320 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_sqent_str_asset_6a3320(SQVM_CSB3* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    const char* outStr;
    const char** res = Ent_QueryAssetByStr_140867EE0(ent, &outStr, vm->m_pStackBase[1].m_pString->m_szText);
    sq_pushasset_141061B50(vm, *res, -1);
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1406a33c0 symbol=SQ_Client_sqent_str_asset_6a33c0 status=cleaned name=sub_1406a33c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_sqent_str_asset_6a33c0(SQVM_CSB3* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    const char* outStr;
    const char** res = Ent_QueryAssetByStr_140867EB0(ent, &outStr, vm->m_pStackBase[1].m_pString->m_szText);
    sq_pushasset_141061B50(vm, *res, -1);
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1406a4340 symbol=SQ_Client_sqent_vec2_6a4340 status=cleaned name=sub_1406a4340 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_sqent_vec2_6a4340(SQVM_CSB3* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    SQObject_CSB3* stack = vm->m_pStackBase;
    Ent_SetVec2_14067C150(ent, (const Vector*)&stack[1].m_flVecX, (const Vector*)&stack[2].m_flVecX);
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1406a6930 symbol=SQ_Client_sqent_str1_ent_6a6930 status=cleaned name=sub_1406a6930 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_sqent_str1_ent_6a6930(SQVM_CSB3* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    sq_pushentity_1405A90B0(vm, Ent_QueryEntByStr_1407DCFB0(ent, vm->m_pStackBase[1].m_pString->m_szText));
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1406a6f60 symbol=SQ_Client_sqent_bool1_6a6f60 status=cleaned name=sub_1406a6f60 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_sqent_bool1_6a6f60(SQVM_CSB3* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    Ent_SetBool_1406253D0(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1406aa0e0 symbol=SQ_Client_sqent_void0_6aa0e0 status=cleaned name=sub_1406aa0e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_sqent_void0_6aa0e0(SQVM_CSB3* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    Ent_Action_140624DD0(ent);
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1406abe80 symbol=SQ_Client_sqent_int1_6abe80 status=cleaned name=sub_1406abe80 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_sqent_int1_6abe80(SQVM_CSB3* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    Ent_SetInt_140621D00(ent, SQ_ArgToInt_CSB3(&vm->m_pStackBase[1]));
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1406ac880 symbol=SQ_Client_sqent_void0_6ac880 status=cleaned name=sub_1406ac880 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_sqent_void0_6ac880(SQVM_CSB3* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    Ent_Action_140624910(ent);
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1406ad300 symbol=SQ_Client_sqent_int1_bool_6ad300 status=cleaned name=sub_1406ad300 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_sqent_int1_bool_6ad300(SQVM_CSB3* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    sq_pushbool_141061CD0(vm, Ent_QueryBoolByInt_1407D4710(ent, SQ_ArgToInt_CSB3(&vm->m_pStackBase[1])));
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1406ae7c0 symbol=SQ_Client_sqent_int1_bool_6ae7c0 status=cleaned name=sub_1406ae7c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_sqent_int1_bool_6ae7c0(SQVM_CSB3* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    sq_pushbool_141061CD0(vm, Ent_QueryBoolByInt_1407CF640(ent, SQ_ArgToInt_CSB3(&vm->m_pStackBase[1])));
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1406ae8f0 symbol=SQ_Client_sqent_int1_bool_6ae8f0 status=cleaned name=sub_1406ae8f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_sqent_int1_bool_6ae8f0(SQVM_CSB3* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    sq_pushbool_141061CD0(vm, Ent_QueryBoolByInt_1407D1350(ent, SQ_ArgToInt_CSB3(&vm->m_pStackBase[1])));
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1406afaa0 symbol=SQ_Client_sqent_flt1_6afaa0 status=cleaned name=sub_1406afaa0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_sqent_flt1_6afaa0(SQVM_CSB3* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    Ent_SetFloat_1407C3AA0(ent, SQ_ArgToFloat_CSB3(&vm->m_pStackBase[1]));
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1406b0170 symbol=SQ_Client_sqent_int2_str_6b0170 status=cleaned name=sub_1406b0170 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_sqent_int2_str_6b0170(SQVM_CSB3* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    SQObject_CSB3* stack = vm->m_pStackBase;
    s32 a2 = SQ_ArgToInt_CSB3(&stack[2]);
    s32 a1 = SQ_ArgToInt_CSB3(&stack[1]);
    sq_pushstring_141061A50(vm, Ent_QueryStrByInt2_1407CB140(ent, a1, a2), -1);
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1406b0610 symbol=SQ_Client_sqent_bool1_6b0610 status=cleaned name=sub_1406b0610 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_sqent_bool1_6b0610(SQVM_CSB3* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    Ent_SetBool_1407C17A0(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1406b12f0 symbol=SQ_Client_sqent_vec2_6b12f0 status=cleaned name=sub_1406b12f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_sqent_vec2_6b12f0(SQVM_CSB3* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    SQObject_CSB3* stack = vm->m_pStackBase;
    Ent_SetVec2_1405E2E00(ent, (const Vector*)&stack[1].m_flVecX, (const Vector*)&stack[2].m_flVecX);
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1406b1410 symbol=SQ_Client_sqent_str1_ent_6b1410 status=cleaned name=sub_1406b1410 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_sqent_str1_ent_6b1410(SQVM_CSB3* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    sq_pushentity_1405A90B0(vm, Ent_QueryEntByStr_1407BF220(ent, vm->m_pStackBase[1].m_pString->m_szText));
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1406b1d10 symbol=SQ_Client_sqent_str_asset_6b1d10 status=cleaned name=sub_1406b1d10 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_sqent_str_asset_6b1d10(SQVM_CSB3* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    const char* outStr;
    const char** res = Ent_QueryAssetByStr_1407BEA50(ent, &outStr, vm->m_pStackBase[1].m_pString->m_szText);
    sq_pushasset_141061B50(vm, *res, -1);
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1407a46b0 symbol=SQ_Client_vm_int_7a46b0 status=cleaned name=sub_1407a46b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_vm_int_7a46b0(SQVM_CSB3* vm)
{
    s32 ret = Global_VMCallInt_140721EB0(vm, 1);
    return SQ_CheckErrDyn_CSB3(vm, ret);
}

// @decomp va=0x1407a48b0 symbol=SQ_Client_vm_u8_7a48b0 status=cleaned name=sub_1407a48b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_vm_u8_7a48b0(SQVM_CSB3* vm)
{
    s32 ret = Global_VMCallU8_1407220A0(vm, 1);
    return SQ_CheckErrDyn_CSB3(vm, ret);
}

// @decomp va=0x1407a48f0 symbol=SQ_Client_vm_u8_7a48f0 status=cleaned name=sub_1407a48f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_vm_u8_7a48f0(SQVM_CSB3* vm)
{
    s32 ret = Global_VMCallU8_1407220A0(vm, 2);
    return SQ_CheckErrDyn_CSB3(vm, ret);
}

// @decomp va=0x1407a4930 symbol=SQ_Client_vm_u8_7a4930 status=cleaned name=sub_1407a4930 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_vm_u8_7a4930(SQVM_CSB3* vm)
{
    s32 ret = Global_VMCallU8_1407220A0(vm, 12);
    return SQ_CheckErrDyn_CSB3(vm, ret);
}

// @decomp va=0x1407a5b20 symbol=SQ_Client_vm_u8_7a5b20 status=cleaned name=sub_1407a5b20 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_vm_u8_7a5b20(SQVM_CSB3* vm)
{
    s32 ret = Global_VMCallU8_140722D80(vm, 3);
    return SQ_CheckErrDyn_CSB3(vm, ret);
}

// @decomp va=0x1407a5b60 symbol=SQ_Client_vm_u8_7a5b60 status=cleaned name=sub_1407a5b60 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_vm_u8_7a5b60(SQVM_CSB3* vm)
{
    s32 ret = Global_VMCallU8_140722D80(vm, 4);
    return SQ_CheckErrDyn_CSB3(vm, ret);
}

// @decomp va=0x1407a5ba0 symbol=SQ_Client_vm_u8_7a5ba0 status=cleaned name=sub_1407a5ba0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_vm_u8_7a5ba0(SQVM_CSB3* vm)
{
    s32 ret = Global_VMCallU8_140722D80(vm, 5);
    return SQ_CheckErrDyn_CSB3(vm, ret);
}

// @decomp va=0x1407a5be0 symbol=SQ_Client_vm_u8_7a5be0 status=cleaned name=sub_1407a5be0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_vm_u8_7a5be0(SQVM_CSB3* vm)
{
    s32 ret = Global_VMCallU8_140722D80(vm, 6);
    return SQ_CheckErrDyn_CSB3(vm, ret);
}

// @decomp va=0x1407a5c20 symbol=SQ_Client_vm_u8_7a5c20 status=cleaned name=sub_1407a5c20 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_vm_u8_7a5c20(SQVM_CSB3* vm)
{
    s32 ret = Global_VMCallU8_140722D80(vm, 7);
    return SQ_CheckErrDyn_CSB3(vm, ret);
}

// @decomp va=0x1407a5c60 symbol=SQ_Client_vm_u8_7a5c60 status=cleaned name=sub_1407a5c60 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_vm_u8_7a5c60(SQVM_CSB3* vm)
{
    s32 ret = Global_VMCallU8_140722D80(vm, 8);
    return SQ_CheckErrDyn_CSB3(vm, ret);
}

// @decomp va=0x1407a5ca0 symbol=SQ_Client_vm_u8_7a5ca0 status=cleaned name=sub_1407a5ca0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_vm_u8_7a5ca0(SQVM_CSB3* vm)
{
    s32 ret = Global_VMCallU8_140722D80(vm, 1);
    return SQ_CheckErrDyn_CSB3(vm, ret);
}

// @decomp va=0x1407a7270 symbol=SQ_Client_vm_int_7a7270 status=cleaned name=sub_1407a7270 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_vm_int_7a7270(SQVM_CSB3* vm)
{
    s32 ret = Global_VMCallInt_140789720(vm, 1);
    return SQ_CheckErrDyn_CSB3(vm, ret);
}

// @decomp va=0x1407a72b0 symbol=SQ_Client_vm_int_7a72b0 status=cleaned name=sub_1407a72b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_vm_int_7a72b0(SQVM_CSB3* vm)
{
    s32 ret = Global_VMCallInt_140789720(vm, 2);
    return SQ_CheckErrDyn_CSB3(vm, ret);
}

// @decomp va=0x1407a8230 symbol=SQ_Client_if_void0_7a8230 status=cleaned name=sub_1407a8230 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_void0_7a8230(SQVM_CSB3* vm)
{
    g_pVoidIf_14D40B3B8->ExecVoid_238();
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1407a82c0 symbol=SQ_Client_set_flag_u8_7a82c0 status=cleaned name=sub_1407a82c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_set_flag_u8_7a82c0(SQVM_CSB3* vm)
{
    g_bFlag_1422C75DB = 0;
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1407a8300 symbol=SQ_Client_set_flag_u8_7a8300 status=cleaned name=sub_1407a8300 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_set_flag_u8_7a8300(SQVM_CSB3* vm)
{
    g_bFlag_1422C75DB = 1;
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1407a85b0 symbol=SQ_Client_if_bool0_7a85b0 status=cleaned name=sub_1407a85b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_7a85b0(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_bf8());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1407a8880 symbol=SQ_Client_if_int1_void_7a8880 status=cleaned name=sub_1407a8880 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_int1_void_7a8880(SQVM_CSB3* vm)
{
    s32 arg = SQ_ArgToInt_CSB3(&vm->m_pStackBase[1]);
    g_pIntVoidIf_14D415040->ExecInt_e48(arg);
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1407a8bc0 symbol=SQ_Client_if_bool0_7a8bc0 status=cleaned name=sub_1407a8bc0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_7a8bc0(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_e28());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1407a8c20 symbol=SQ_Client_if_bool0_7a8c20 status=cleaned name=sub_1407a8c20 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_7a8c20(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_e20());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1407a8c80 symbol=SQ_Client_if_int1_void_7a8c80 status=cleaned name=sub_1407a8c80 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_int1_void_7a8c80(SQVM_CSB3* vm)
{
    s32 arg = SQ_ArgToInt_CSB3(&vm->m_pStackBase[1]);
    g_pIntVoidIf_14D415040->ExecInt_e10(arg);
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1407a8fc0 symbol=SQ_Client_if_bool0_7a8fc0 status=cleaned name=sub_1407a8fc0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_7a8fc0(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_df0());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1407a9020 symbol=SQ_Client_if_bool0_7a9020 status=cleaned name=sub_1407a9020 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_7a9020(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_de8());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1407a9080 symbol=SQ_Client_if_int1_void_7a9080 status=cleaned name=sub_1407a9080 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_int1_void_7a9080(SQVM_CSB3* vm)
{
    s32 arg = SQ_ArgToInt_CSB3(&vm->m_pStackBase[1]);
    g_pIntVoidIf_14D415040->ExecInt_dc8(arg);
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1407a9150 symbol=SQ_Client_if_int1_void_7a9150 status=cleaned name=sub_1407a9150 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_int1_void_7a9150(SQVM_CSB3* vm)
{
    s32 arg = SQ_ArgToInt_CSB3(&vm->m_pStackBase[1]);
    g_pIntVoidIf_14D415040->ExecInt_dd0(arg);
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1407a9490 symbol=SQ_Client_if_bool0_7a9490 status=cleaned name=sub_1407a9490 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_7a9490(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_da8());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1407a94f0 symbol=SQ_Client_if_bool0_7a94f0 status=cleaned name=sub_1407a94f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_7a94f0(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_da0());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1407a9550 symbol=SQ_Client_if_void0_7a9550 status=cleaned name=sub_1407a9550 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_void0_7a9550(SQVM_CSB3* vm)
{
    g_pVoidIf_14D415040->ExecVoid_e68();
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1407a98c0 symbol=SQ_Client_if_int1_void_7a98c0 status=cleaned name=sub_1407a98c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_int1_void_7a98c0(SQVM_CSB3* vm)
{
    s32 arg = SQ_ArgToInt_CSB3(&vm->m_pStackBase[1]);
    g_pIntVoidIf_14D415040->ExecInt_d20(arg);
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1407a9920 symbol=SQ_Client_if_int1_void_7a9920 status=cleaned name=sub_1407a9920 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_int1_void_7a9920(SQVM_CSB3* vm)
{
    s32 arg = SQ_ArgToInt_CSB3(&vm->m_pStackBase[1]);
    g_pIntVoidIf_14D415040->ExecInt_d18(arg);
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1407a9b60 symbol=SQ_Client_if_bool0_7a9b60 status=cleaned name=sub_1407a9b60 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_7a9b60(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_ce8());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1407a9bc0 symbol=SQ_Client_if_bool0_7a9bc0 status=cleaned name=sub_1407a9bc0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_7a9bc0(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_ce0());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1407a9c20 symbol=SQ_Client_if_str0_7a9c20 status=cleaned name=sub_1407a9c20 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_str0_7a9c20(SQVM_CSB3* vm)
{
    sq_pushstring_141061A50(vm, g_pStrIf_14D415040->QueryStr_cd8(), -1);
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1407a9d00 symbol=SQ_Client_if_bool0_7a9d00 status=cleaned name=sub_1407a9d00 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_7a9d00(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_cb8());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1407a9d60 symbol=SQ_Client_if_bool0_7a9d60 status=cleaned name=sub_1407a9d60 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_7a9d60(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_cb0());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1407a9f00 symbol=SQ_Client_if_str0_7a9f00 status=cleaned name=sub_1407a9f00 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_str0_7a9f00(SQVM_CSB3* vm)
{
    sq_pushstring_141061A50(vm, g_pStrIf_14D415040->QueryStr_ca8(), -1);
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1407a9f60 symbol=SQ_Client_if_void0_7a9f60 status=cleaned name=sub_1407a9f60 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_void0_7a9f60(SQVM_CSB3* vm)
{
    g_pVoidIf_14D415040->ExecVoid_cf8();
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1407aa070 symbol=SQ_Client_if_str0_7aa070 status=cleaned name=sub_1407aa070 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_str0_7aa070(SQVM_CSB3* vm)
{
    sq_pushstring_141061A50(vm, g_pStrIf_14D415040->QueryStr_c88(), -1);
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1407aa170 symbol=SQ_Client_if_str0_7aa170 status=cleaned name=sub_1407aa170 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_str0_7aa170(SQVM_CSB3* vm)
{
    sq_pushstring_141061A50(vm, g_pStrIf_14D415040->QueryStr_ba0(), -1);
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1407aab10 symbol=SQ_Client_if_void0_7aab10 status=cleaned name=sub_1407aab10 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_void0_7aab10(SQVM_CSB3* vm)
{
    g_pVoidIf_14D415040->ExecVoid_b78();
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1407aab60 symbol=SQ_Client_if_void0_7aab60 status=cleaned name=sub_1407aab60 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_void0_7aab60(SQVM_CSB3* vm)
{
    g_pVoidIf_14D415040->ExecVoid_110();
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1407aabb0 symbol=SQ_Client_if_void0_7aabb0 status=cleaned name=sub_1407aabb0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_void0_7aabb0(SQVM_CSB3* vm)
{
    g_pVoidIf_14D415040->ExecVoid_108();
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1407aac00 symbol=SQ_Client_if_void0_7aac00 status=cleaned name=sub_1407aac00 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_void0_7aac00(SQVM_CSB3* vm)
{
    g_pVoidIf_14D415040->ExecVoid_100();
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1407aac50 symbol=SQ_Client_if_bool0_7aac50 status=cleaned name=sub_1407aac50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_7aac50(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_f8());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1407aacb0 symbol=SQ_Client_if_void0_7aacb0 status=cleaned name=sub_1407aacb0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_void0_7aacb0(SQVM_CSB3* vm)
{
    g_pVoidIf_14D415040->ExecVoid_518();
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1407aad00 symbol=SQ_Client_if_int1_void_7aad00 status=cleaned name=sub_1407aad00 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_int1_void_7aad00(SQVM_CSB3* vm)
{
    s32 arg = SQ_ArgToInt_CSB3(&vm->m_pStackBase[1]);
    g_pIntVoidIf_14D415040->ExecInt_118(arg);
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1407aad60 symbol=SQ_Client_if_bool0_7aad60 status=cleaned name=sub_1407aad60 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_7aad60(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_4f8());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1407acb70 symbol=SQ_Client_if_str0_7acb70 status=cleaned name=sub_1407acb70 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_str0_7acb70(SQVM_CSB3* vm)
{
    sq_pushstring_141061A50(vm, g_pStrIf_14D415040->QueryStr_390(), -1);
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1407ad760 symbol=SQ_Client_if_bool0_7ad760 status=cleaned name=sub_1407ad760 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_7ad760(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_618());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1407ad7c0 symbol=SQ_Client_if_bool0_7ad7c0 status=cleaned name=sub_1407ad7c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_7ad7c0(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_628());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1407aeae0 symbol=SQ_Client_if_void0_7aeae0 status=cleaned name=sub_1407aeae0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_void0_7aeae0(SQVM_CSB3* vm)
{
    g_pVoidIf_14D40B2F0->ExecVoid_d8();
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1407aed90 symbol=SQ_Client_if_bool0_7aed90 status=cleaned name=sub_1407aed90 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_7aed90(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_167F508D8->QueryBool_108());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1407af080 symbol=SQ_Client_ent_check_bool_7af080 status=cleaned name=sub_1407af080 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_ent_check_bool_7af080(SQVM_CSB3* vm)
{
    SQObject_CSB3 arg = vm->m_pStackBase[1];
    IClientEntSub_CSB3* ent = (IClientEntSub_CSB3*)sq_castentity_141056980(vm, &arg, g_EntTypeDesc_141F30CF0);
    bool res;
    if (!ent)
    {
        SQ_ScriptError_1408DDB70("IsPlayingParentedFirstAndThirdPersonAnimation(): No entity given\n");
        res = false;
    }
    else
    {
        void* sub = ent->GetSubObj_550();
        if (!sub)
        {
            SQ_ScriptError_1408DDB70("IsPlayingParentedFirstAndThirdPersonAnimation(): Given entity is not a player\n");
            res = false;
        }
        else
        {
            res = Global_SubObjBool_1408709E0(sub);
        }
    }
    sq_pushbool_141061CD0(vm, res);
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1407af130 symbol=SQ_Client_ent_check_bool_7af130 status=cleaned name=sub_1407af130 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_ent_check_bool_7af130(SQVM_CSB3* vm)
{
    SQObject_CSB3 arg = vm->m_pStackBase[1];
    IClientEntSub_CSB3* ent = (IClientEntSub_CSB3*)sq_castentity_141056980(vm, &arg, g_EntTypeDesc_141F30CF0);
    bool res;
    if (!ent)
    {
        SQ_ScriptError_1408DDB70("IsPlayingFirstAndThirdPersonAnimation(): No entity given\n");
        res = false;
    }
    else
    {
        void* sub = ent->GetSubObj_550();
        if (!sub)
        {
            SQ_ScriptError_1408DDB70("IsPlayingFirstAndThirdPersonAnimation(): Given entity is not a player\n");
            res = false;
        }
        else
        {
            res = Global_SubObjBool_140870920(sub);
        }
    }
    sq_pushbool_141061CD0(vm, res);
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1407af1e0 symbol=SQ_Client_ent_check_bool_7af1e0 status=cleaned name=sub_1407af1e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_ent_check_bool_7af1e0(SQVM_CSB3* vm)
{
    SQObject_CSB3 arg = vm->m_pStackBase[1];
    IClientEntSub_CSB3* ent = (IClientEntSub_CSB3*)sq_castentity_141056980(vm, &arg, g_EntTypeDesc_141F30CF0);
    bool res;
    if (!ent)
    {
        SQ_ScriptError_1408DDB70("IsPlayingFirstPersonAnimation(): No entity given\n");
        res = false;
    }
    else
    {
        void* sub = ent->GetSubObj_550();
        if (!sub)
        {
            SQ_ScriptError_1408DDB70("IsPlayingFirstPersonAnimation(): Given entity is not a player\n");
            res = false;
        }
        else
        {
            res = Global_SubObjBool_140870860(sub);
        }
    }
    sq_pushbool_141061CD0(vm, res);
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1407af5d0 symbol=SQ_Client_set_flag_u8_7af5d0 status=cleaned name=sub_1407af5d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_set_flag_u8_7af5d0(SQVM_CSB3* vm)
{
    g_bFlag_1422C75DA = 0;
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1407af610 symbol=SQ_Client_set_flag_u8_7af610 status=cleaned name=sub_1407af610 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_set_flag_u8_7af610(SQVM_CSB3* vm)
{
    g_bFlag_1422C75DA = 1;
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1407af930 symbol=SQ_Client_if_void0_7af930 status=cleaned name=sub_1407af930 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_void0_7af930(SQVM_CSB3* vm)
{
    g_pVoidIf_14D4138F0->ExecVoid_b0();
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1407afc70 symbol=SQ_Client_if_void0_7afc70 status=cleaned name=sub_1407afc70 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_void0_7afc70(SQVM_CSB3* vm)
{
    g_pVoidIf_14D415040->ExecVoid_c70();
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1407b0810 symbol=SQ_Client_ent_bool_7b0810 status=cleaned name=sub_1407b0810 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_ent_bool_7b0810(SQVM_CSB3* vm)
{
    SQObject_CSB3 arg = vm->m_pStackBase[1];
    void* ent = sq_castentity_141056980(vm, &arg, g_EntTypeDesc_141F30CF0);
    sq_pushbool_141061CD0(vm, Global_EntBool_1407728C0(ent));
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1407b0880 symbol=SQ_Client_ent_bool_7b0880 status=cleaned name=sub_1407b0880 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_ent_bool_7b0880(SQVM_CSB3* vm)
{
    SQObject_CSB3 arg = vm->m_pStackBase[1];
    void* ent = sq_castentity_141056980(vm, &arg, g_EntTypeDesc_141F30CF0);
    sq_pushbool_141061CD0(vm, Global_EntBool_1407727C0(ent));
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1407b0990 symbol=SQ_Client_if_bool0_7b0990 status=cleaned name=sub_1407b0990 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_7b0990(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_800());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1407b0da0 symbol=SQ_Client_if_bool0_7b0da0 status=cleaned name=sub_1407b0da0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_7b0da0(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_7b8());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1407b2540 symbol=SQ_Client_idx_check_void_7b2540 status=cleaned name=sub_1407b2540 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_idx_check_void_7b2540(SQVM_CSB3* vm)
{
    u32 idx = (u32)SQ_ArgToInt_CSB3(&vm->m_pStackBase[1]);
    if (idx <= 2u)
        Global_IdxCall_1407504E0((s32)idx);
    else
        SQ_ScriptError_1408DDB70("PlayVideo invalid VideoPanelContext: should be between 0 and %d\n", 2);
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1407b25b0 symbol=SQ_Client_idx_check_void_7b25b0 status=cleaned name=sub_1407b25b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_idx_check_void_7b25b0(SQVM_CSB3* vm)
{
    u32 idx = (u32)SQ_ArgToInt_CSB3(&vm->m_pStackBase[1]);
    if (idx <= 2u)
        Global_IdxCall_140750710((s32)idx);
    else
        SQ_ScriptError_1408DDB70("PlayVideo invalid VideoPanelContext: should be between 0 and %d\n", 2);
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1407b2620 symbol=SQ_Client_idx_check_void_7b2620 status=cleaned name=sub_1407b2620 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_idx_check_void_7b2620(SQVM_CSB3* vm)
{
    u32 idx = (u32)SQ_ArgToInt_CSB3(&vm->m_pStackBase[1]);
    if (idx <= 2u)
        Global_IdxCall_1407506B0((s32)idx);
    else
        SQ_ScriptError_1408DDB70("PlayVideo invalid VideoPanelContext: should be between 0 and %d\n", 2);
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1407b2700 symbol=SQ_Client_idx_check_void_7b2700 status=cleaned name=sub_1407b2700 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_idx_check_void_7b2700(SQVM_CSB3* vm)
{
    u32 idx = (u32)SQ_ArgToInt_CSB3(&vm->m_pStackBase[1]);
    if (idx <= 2u)
        Global_IdxCall_140750540((s32)idx);
    else
        SQ_ScriptError_1408DDB70("PlayVideo invalid VideoPanelContext: should be between 0 and %d\n", 2);
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x140844e10 symbol=SQ_Client_if_str0_844e10 status=cleaned name=sub_140844e10 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_str0_844e10(SQVM_CSB3* vm)
{
    sq_pushstring_141061A50(vm, g_pStrIf_14D415040->QueryStr_288(), -1);
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x140845180 symbol=SQ_Client_if_bool0_845180 status=cleaned name=sub_140845180 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_845180(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_3e0());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1408451e0 symbol=SQ_Client_if_bool0_8451e0 status=cleaned name=sub_1408451e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_8451e0(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_3c8());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x140845240 symbol=SQ_Client_if_bool0_845240 status=cleaned name=sub_140845240 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_845240(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_3c0());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1408452a0 symbol=SQ_Client_if_bool0_8452a0 status=cleaned name=sub_1408452a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_8452a0(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_3b8());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x140845300 symbol=SQ_Client_if_bool0_845300 status=cleaned name=sub_140845300 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_845300(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_3b0());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x140845360 symbol=SQ_Client_if_bool0_845360 status=cleaned name=sub_140845360 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_845360(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_3a8());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1408453c0 symbol=SQ_Client_if_bool0_8453c0 status=cleaned name=sub_1408453c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_8453c0(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_3a0());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1408460a0 symbol=SQ_Client_ent_bool_8460a0 status=cleaned name=sub_1408460a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_ent_bool_8460a0(SQVM_CSB3* vm)
{
    SQObject_CSB3 arg = vm->m_pStackBase[1];
    void* ent = sq_castentity_141056980(vm, &arg, g_EntTypeDesc_141F30CF0);
    sq_pushbool_141061CD0(vm, Global_EntBool_14082D500(ent));
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1408461f0 symbol=SQ_Client_if_void0_8461f0 status=cleaned name=sub_1408461f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_void0_8461f0(SQVM_CSB3* vm)
{
    g_pVoidIf_14D415040->ExecVoid_4e8();
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x140846240 symbol=SQ_Client_if_bool0_846240 status=cleaned name=sub_140846240 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_846240(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_4e0());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1408462a0 symbol=SQ_Client_if_bool0_8462a0 status=cleaned name=sub_1408462a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_8462a0(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_4d8());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x140846680 symbol=SQ_Client_if_bool0_846680 status=cleaned name=sub_140846680 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_846680(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_470());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1408466e0 symbol=SQ_Client_if_bool0_8466e0 status=cleaned name=sub_1408466e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_8466e0(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_468());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x140846740 symbol=SQ_Client_if_void0_846740 status=cleaned name=sub_140846740 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_void0_846740(SQVM_CSB3* vm)
{
    g_pVoidIf_14D415040->ExecVoid_460();
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x140846790 symbol=SQ_Client_if_bool0_846790 status=cleaned name=sub_140846790 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_846790(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_448());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1408467f0 symbol=SQ_Client_if_bool0_8467f0 status=cleaned name=sub_1408467f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_8467f0(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_438());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x140846850 symbol=SQ_Client_if_bool0_846850 status=cleaned name=sub_140846850 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_846850(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_430());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1408468b0 symbol=SQ_Client_if_void0_8468b0 status=cleaned name=sub_1408468b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_void0_8468b0(SQVM_CSB3* vm)
{
    g_pVoidIf_14D415040->ExecVoid_498();
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x140846970 symbol=SQ_Client_if_bool0_846970 status=cleaned name=sub_140846970 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_846970(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_488());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1408469d0 symbol=SQ_Client_if_void0_8469d0 status=cleaned name=sub_1408469d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_void0_8469d0(SQVM_CSB3* vm)
{
    g_pVoidIf_14D415040->ExecVoid_480();
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x140846ac0 symbol=SQ_Client_if_bool0_846ac0 status=cleaned name=sub_140846ac0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_846ac0(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_428());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x140846b20 symbol=SQ_Client_if_str0_846b20 status=cleaned name=sub_140846b20 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_str0_846b20(SQVM_CSB3* vm)
{
    sq_pushstring_141061A50(vm, g_pStrIf_14D415040->QueryStr_458(), -1);
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x140846b80 symbol=SQ_Client_if_bool0_846b80 status=cleaned name=sub_140846b80 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_846b80(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_420());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x140846be0 symbol=SQ_Client_if_bool0_846be0 status=cleaned name=sub_140846be0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_846be0(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_418());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x140846c40 symbol=SQ_Client_if_bool0_846c40 status=cleaned name=sub_140846c40 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_846c40(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_410());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x140846ca0 symbol=SQ_Client_if_void0_846ca0 status=cleaned name=sub_140846ca0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_void0_846ca0(SQVM_CSB3* vm)
{
    g_pVoidIf_14D415040->ExecVoid_408();
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x140846cf0 symbol=SQ_Client_if_void0_846cf0 status=cleaned name=sub_140846cf0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_void0_846cf0(SQVM_CSB3* vm)
{
    g_pVoidIf_14D415040->ExecVoid_400();
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x140846d40 symbol=SQ_Client_if_str0_846d40 status=cleaned name=sub_140846d40 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_str0_846d40(SQVM_CSB3* vm)
{
    sq_pushstring_141061A50(vm, g_pStrIf_14D415040->QueryStr_3f8(), -1);
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x140846da0 symbol=SQ_Client_if_bool0_846da0 status=cleaned name=sub_140846da0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_846da0(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_3f0());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x140846e00 symbol=SQ_Client_if_bool0_846e00 status=cleaned name=sub_140846e00 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_846e00(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_588());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x140846e60 symbol=SQ_Client_if_bool0_846e60 status=cleaned name=sub_140846e60 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_846e60(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_590());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x140846ec0 symbol=SQ_Client_if_bool0_846ec0 status=cleaned name=sub_140846ec0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_846ec0(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_5c8());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x140846f20 symbol=SQ_Client_if_bool0_846f20 status=cleaned name=sub_140846f20 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_846f20(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_5c0());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x140847020 symbol=SQ_Client_if_void0_847020 status=cleaned name=sub_140847020 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_void0_847020(SQVM_CSB3* vm)
{
    g_pVoidIf_14D415040->ExecVoid_5b0();
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x140847110 symbol=SQ_Client_if_bool0_847110 status=cleaned name=sub_140847110 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_847110(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_5a0());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x140847170 symbol=SQ_Client_if_bool0_847170 status=cleaned name=sub_140847170 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_847170(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_598());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1408471d0 symbol=SQ_Client_if_bool0_8471d0 status=cleaned name=sub_1408471d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_8471d0(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_580());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x140847230 symbol=SQ_Client_if_bool0_847230 status=cleaned name=sub_140847230 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_847230(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_578());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x140847290 symbol=SQ_Client_if_bool0_847290 status=cleaned name=sub_140847290 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_847290(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_570());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1408472f0 symbol=SQ_Client_if_bool0_8472f0 status=cleaned name=sub_1408472f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_8472f0(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_568());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x140847350 symbol=SQ_Client_if_bool0_847350 status=cleaned name=sub_140847350 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_847350(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_560());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1408473b0 symbol=SQ_Client_if_bool0_8473b0 status=cleaned name=sub_1408473b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_8473b0(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_558());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x140847490 symbol=SQ_Client_if_bool0_847490 status=cleaned name=sub_140847490 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_847490(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_520());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1408474f0 symbol=SQ_Client_if_void0_8474f0 status=cleaned name=sub_1408474f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_void0_8474f0(SQVM_CSB3* vm)
{
    g_pVoidIf_14D415040->ExecVoid_510();
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x140847540 symbol=SQ_Client_if_void0_847540 status=cleaned name=sub_140847540 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_void0_847540(SQVM_CSB3* vm)
{
    g_pVoidIf_14D415040->ExecVoid_500();
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x140847630 symbol=SQ_Client_if_bool0_847630 status=cleaned name=sub_140847630 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_847630(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_548());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x140847690 symbol=SQ_Client_if_bool0_847690 status=cleaned name=sub_140847690 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_847690(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_540());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1408476f0 symbol=SQ_Client_if_bool0_8476f0 status=cleaned name=sub_1408476f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_8476f0(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_538());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x140847840 symbol=SQ_Client_if_bool0_847840 status=cleaned name=sub_140847840 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_847840(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_18());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1408478a0 symbol=SQ_Client_if_bool0_8478a0 status=cleaned name=sub_1408478a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_8478a0(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_10());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x140848370 symbol=SQ_Client_if_bool0_848370 status=cleaned name=sub_140848370 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_848370(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_350());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1408483d0 symbol=SQ_Client_if_bool0_8483d0 status=cleaned name=sub_1408483d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_8483d0(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_348());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1408f85d0 symbol=SQ_Client_if_bool0_8f85d0 status=cleaned name=sub_1408f85d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_8f85d0(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_7e0());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1408f8e20 symbol=SQ_Client_ent_bool_8f8e20 status=cleaned name=sub_1408f8e20 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_ent_bool_8f8e20(SQVM_CSB3* vm)
{
    SQObject_CSB3 arg = vm->m_pStackBase[1];
    void* ent = sq_castentity_141056980(vm, &arg, g_EntTypeDesc_141F30CF0);
    sq_pushbool_141061CD0(vm, Global_EntBool_1408CEEF0(ent));
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1408f97c0 symbol=SQ_Client_if_bool0_8f97c0 status=cleaned name=sub_1408f97c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_if_bool0_8f97c0(SQVM_CSB3* vm)
{
    sq_pushbool_141061CD0(vm, g_pBoolIf_14D415040->QueryBool_8d0());
    return SQ_CheckErr_CSB3(vm, 1);
}

// @decomp va=0x1408fbce0 symbol=SQ_Client_sqent_vec_flt_8fbce0 status=cleaned name=sub_1408fbce0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_sqent_vec_flt_8fbce0(SQVM_CSB3* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    SQObject_CSB3* stack = vm->m_pStackBase;
    Ent_SetVecFloat_140890770(ent, (const Vector*)&stack[1].m_flVecX, SQ_ArgToFloat_CSB3(&stack[2]));
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1408fbe00 symbol=SQ_Client_sqent_vec2_8fbe00 status=cleaned name=sub_1408fbe00 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_sqent_vec2_8fbe00(SQVM_CSB3* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    SQObject_CSB3* stack = vm->m_pStackBase;
    Ent_SetVec2_1408903A0(ent, (const Vector*)&stack[1].m_flVecX, (const Vector*)&stack[2].m_flVecX);
    return SQ_CheckErr_CSB3(vm, 0);
}

// @decomp va=0x1408fc430 symbol=SQ_Client_set_flag_u32_8fc430 status=cleaned name=sub_1408fc430 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client_set_flag_u32_8fc430(SQVM_CSB3* vm)
{
    g_nFlag_1418755B8 = 4294967295;
    return SQ_CheckErr_CSB3(vm, 0);
}

}
