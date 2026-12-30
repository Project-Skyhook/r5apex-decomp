#include "tier0/platform.h"
#include "mathlib/vector.h"

// ---------------------------------------------------------------------------
// Source Engine client Squirrel native bindings (extended global & interface)
// ---------------------------------------------------------------------------

struct SQString_CSB4
{
    u8 pad_00[0x40];
    char m_szText[1]; // +0x40
};

struct SQObject_CSB4
{
    u32 m_nType;      // +0x00
    f32 m_flVecX;     // +0x04
    union
    {
        s32 m_nInt;
        f32 m_flFloat;
        SQString_CSB4* m_pString;
        void* m_pPtr;
        struct { f32 y, z; } m_VecYZ;
    };                // +0x08
};

struct SQSharedState_CSB4
{
    u8 pad_00[0x4428];
    void* m_pErrorHandler; // +0x4428
    u8 pad_4430[0x08];
    s32 m_bHasError;       // +0x4438
};

struct SQVM_CSB4
{
    u8 pad_00[0x58];
    SQObject_CSB4* m_pStackBase;   // +0x58
    SQSharedState_CSB4* m_pShared; // +0x60
};

struct CEntInfoSlot_CSB4
{
    void* m_pEntity;
    u32 m_nSerialNumber;
    u32 m_pad0c;
    void* m_pPrev;
    void* m_pNext;
};

union CHandleBits_CSB4
{
    u32 m_uValue;
    struct { u16 m_nIndex; u16 m_nSerial; };
};

class IClientIf4_0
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
    virtual bool Vf_ac8(s32 a0) = 0;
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
    virtual void pad_d18() = 0;
    virtual void pad_d20() = 0;
    virtual bool Vf_d28(s32 a0) = 0;
    virtual bool Vf_d30(s32 a0) = 0;
};

class IClientIf4_1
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
    virtual const char* Vf_398(s32 a0) = 0;
};

class IClientIf4_2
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
    virtual void Vf_b80(const char* a0, s32 a1) = 0;
};

class IClientIf4_3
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
    virtual void Vf_b8(const char* a0) = 0;
};

class IClientIf4_4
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
    virtual void Vf_4f8(f32 a0, f32 a1, f32 a2) = 0;
    virtual void Vf_500(f32 a0, f32 a1, f32 a2) = 0;
};

class IClientIf4_5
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
    virtual void Vf_6d0(f32 a0) = 0;
    virtual void Vf_6d8(f32 a0) = 0;
};

class IClientIf4_6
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
    virtual void Vf_e50(s32 a0, const char* a1) = 0;
};

class IClientIf4_7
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
    virtual void Vf_4a0(s32 a0, s32 a1) = 0;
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
    virtual void pad_d18() = 0;
    virtual void pad_d20() = 0;
    virtual void pad_d28() = 0;
    virtual void pad_d30() = 0;
    virtual void pad_d38() = 0;
    virtual void Vf_d40(s32 a0, s32 a1) = 0;
    virtual void Vf_d48(s32 a0, s32 a1) = 0;
};

class IClientIf4_8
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
    virtual void Vf_4b0(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4) = 0;
};

class IClientIf4_9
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
    virtual void Vf_90(s32 a0) = 0;
    virtual void Vf_98(s32 a0) = 0;
    virtual void Vf_a0(s32 a0) = 0;
};

extern "C" {
extern f32 g_flVal_CSB4;
extern bool g_bFlag_1423312E8;
extern bool g_bFlag_14D4D975F;
extern bool g_bFlag_160692738;
extern void* g_pEnt_14D413E28;
extern CHandleBits_CSB4 g_hEnt_CSB4;
extern CEntInfoSlot_CSB4 g_EntInfoList_CSB4[];
extern IClientIf4_0* g_pIClientIf4_0_14D415040;
extern IClientIf4_1* g_pIClientIf4_1_14D415040;
extern IClientIf4_2* g_pIClientIf4_2_14D415040;
extern IClientIf4_3* g_pIClientIf4_3_14D415040;
extern IClientIf4_4* g_pIClientIf4_4_14D40B320;
extern IClientIf4_5* g_pIClientIf4_5_14D415040;
extern IClientIf4_6* g_pIClientIf4_6_14D415040;
extern IClientIf4_7* g_pIClientIf4_7_14D415040;
extern IClientIf4_8* g_pIClientIf4_8_14D415040;
extern IClientIf4_9* g_pIClientIf4_9_14D40B2F0;

u8 sq_getentity_1410586E0(SQVM_CSB4* vm, void** outEnt);
void SQ_ReportError_141055B50(void* pHandler, SQVM_CSB4* vm);
void SQ_ScriptError_1408DDB70(const char* fmt, ...);
void sq_pushbool_141061CD0(SQVM_CSB4* vm, bool val);
void sq_pushstring_141061A50(SQVM_CSB4* vm, const char* str, s32 len);
void sq_pushentity_1405A8FB0(SQVM_CSB4* vm, void* ent);
void sq_pushentity_1405A90B0(SQVM_CSB4* vm, void* ent);
s32 Global_VMCall0_Int_140721EB0(SQVM_CSB4* vm, s32 zero);
s32 Global_VMCall0_Int_140789720(SQVM_CSB4* vm, s32 zero);
s32 Global_VMCall0_U8_CSB4(SQVM_CSB4* vm, u8 zero);
s32 Global_VMCallPlain_1406F03D0(SQVM_CSB4* vm);
s32 Global_VMCallPlain_140721340(SQVM_CSB4* vm);
s32 Global_VMCallPlain_1407744A0(SQVM_CSB4* vm);
void* Global_OptObjEnt_14082AFF0(SQObject_CSB4* pOpt);
void* Global_OptObjEnt_14082B050(SQObject_CSB4* pOpt);
void* Global_OptObjEnt_14082B0B0(SQObject_CSB4* pOpt);
u64 Global_ParseU64_CSB4(const char* str);
void Client_Call_0_140883A40(void* a0, const char* a1);
void Client_Call_1_1406900F0(void* a0, const Vector* a1, bool a2, s32 a3, f32 a4);
void Client_Call_1_140690150(void* a0, const Vector* a1, bool a2, s32 a3, f32 a4);
void Client_Call_10_1405ECCB0(void* a0, const char* a1, f32 a2);
void Client_Call_11_140702B90(s32 a0, s32 a1, s32 a2);
void Client_Call_11_1407FB050(s32 a0, s32 a1, s32 a2);
void Client_Call_12_1406EB470(const char* a0, const char* a1);
void Client_Call_12_14078D260(const char* a0, const char* a1);
const char* Client_Call_13_140789EB0(s32 a0);
const char* Client_Call_13_14082B5E0(s32 a0);
const char* Client_Call_13_14082C7F0(s32 a0);
void Client_Call_14_140789090(f32 a0);
bool Client_Call_15_140752B20(const char* a0);
bool Client_Call_15_140787310(const char* a0);
bool Client_Call_15_14088AF40(const char* a0);
void* Client_Call_16_140786F10();
void* Client_Call_16_140786F80();
void* Client_Call_16_1408B2940();
void* Client_Call_17_140773700(const char* a0, const char* a1);
void* Client_Call_17_140786230(const char* a0, const char* a1);
void* Client_Call_17_1408B2E10(const char* a0, const char* a1);
bool Client_Call_18_1407832D0(s32 a0);
bool Client_Call_18_1407FA1E0(s32 a0);
void Client_Call_19_14077FE30(s32 a0, const char* a1);
void Client_Call_2_140683CF0(void* a0, s32 a1, const Vector* a2);
const char* Client_Call_20_14077F870(const char* a0);
void Client_Call_21_140772D20(bool a0);
void Client_Call_22_1406EC590(s32 a0, f32 a1, const char* a2, const char* a3);
void Client_Call_23_1406EBA80(s32 a0, const char* a1, const char* a2, const char* a3);
void Client_Call_24_1406EB5E0(f32 a0, const char* a1, const char* a2, bool a3);
void Client_Call_25_1406EAE10(const char* a0, const char* a1, const char* a2, bool a3);
void* Client_Call_26_1407733C0(const char* a0);
void* Client_Call_26_14088B040(const char* a0);
void Client_Call_27_140771C60(f32 a0, f32 a1, s32 a2);
void* Client_Call_28_140771AA0(const Vector* a0, const char* a1, f32 a2);
void* Client_Call_29_140630A20(const Vector* a0, const Vector* a1, const Vector* a2, f32 a3);
void Client_Call_3_140683AB0(void* a0, const char* a1, const char* a2);
void* Client_Call_30_140771930(const Vector* a0, const Vector* a1, const char* a2);
void* Client_Call_31_14068FA70(const Vector* a0, const Vector* a1, f32 a2);
void Client_Call_32_140771820(f32 a0, f32 a1, f32 a2, const Vector* a3);
void Client_Call_33_1407711B0(const char* a0, const Vector* a1, const Vector* a2, const Vector* a3, const Vector* a4, f32 a5, f32 a6, f32 a7);
void Client_Call_33_140771290(const char* a0, const Vector* a1, const Vector* a2, const Vector* a3, const Vector* a4, f32 a5, f32 a6, f32 a7);
bool Client_Call_34_14082D8A0(s32 a0, s32 a1);
bool Client_Call_34_14082D9C0(s32 a0, s32 a1);
const char* Client_Call_35_14082BC10(const char* a0, const char* a1);
const char* Client_Call_35_14082C180(const char* a0, const char* a1);
const char* Client_Call_36_14082B8E0(const char* a0, const char* a1, const char* a2);
const char* Client_Call_36_14082BB30(const char* a0, const char* a1, const char* a2);
const char* Client_Call_36_14082BCE0(const char* a0, const char* a1, const char* a2);
const char* Client_Call_37_14082CDA0(const char* a0, s32 a1, s32 a2);
const char* Client_Call_38_14082CCB0(s32 a0, s32 a1);
const char* Client_Call_39_14082C8C0(const char* a0, s32 a1);
void Client_Call_4_1408693D0(void* a0, s32 a1, s32 a2, s32 a3);
void Client_Call_40_1407FAF20(s32 a0, s32 a1, const Vector* a2);
void Client_Call_40_1407FB310(s32 a0, s32 a1, const Vector* a2);
void Client_Call_41_140645470(const char* a0);
void Client_Call_42_140646170(const char* a0, f32 a1);
void Client_Call_43_1407FABD0(s32 a0, f32 a1);
void Client_Call_44_1407ECB90(s32 a0, const char* a1, const char* a2);
void Client_Call_45_1407DF490(void* a0, f32 a1, const char* a2);
void* Client_Call_46_1408B19F0(s32 a0);
void* Client_Call_46_1408B2890(s32 a0);
void Client_Call_47_140B769C0(const Vector* a0, const char* a1, bool a2, f32 a3);
extern const Vector g_ZeroAngles_167215070;
void Client_Call_48_140B768A0(const Vector* a0, const Vector* a1, const Vector* a2, const Vector* a3, s32 a4, s32 a5, s32 a6, s32 a7, f32 a8);
bool Client_Call_49_1408B6DC0(const Vector* a0, const Vector* a1, const Vector* a2, const Vector* a3, const Vector* a4, const Vector* a5, f32 a6);
void Client_Call_5_1407D52D0(void* a0, s32 a1, s32 a2, const Vector* a3);
void Client_Call_6_1407D9B20(void* a0, const Vector* a1);
void Client_Call_7_1407C22E0(void* a0, const char* a1, const Vector* a2, const Vector* a3, f32 a4);
void Client_Call_8_1407CADF0(void* a0, s32 a1, const char* a2);
void Client_Call_9_1407CAD00(void* a0, s32 a1, s32 a2);
}

static FORCEINLINE s32 SQ_CheckErr_CSB4(SQVM_CSB4* vm, s32 retCount)
{
    SQSharedState_CSB4* shared = vm->m_pShared;
    if (shared->m_bHasError == 0)
        return retCount;
    SQ_ReportError_141055B50(shared->m_pErrorHandler, vm);
    return -1;
}

static FORCEINLINE s32 SQ_CheckErrDyn_CSB4(SQVM_CSB4* vm, s32 retCount)
{
    SQSharedState_CSB4* shared = vm->m_pShared;
    if (shared->m_bHasError != 0)
    {
        SQ_ReportError_141055B50(shared->m_pErrorHandler, vm);
        return -1;
    }
    return retCount;
}

static FORCEINLINE s32 SQ_ArgToInt_CSB4(const SQObject_CSB4* arg)
{
    return (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
}

static FORCEINLINE f32 SQ_ArgToFloat_CSB4(const SQObject_CSB4* arg)
{
    return (arg->m_nType == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
}

extern "C" {

// @decomp va=0x14069c970 symbol=SQ_Client4_gen_ent_69c970 status=cleaned name=sub_14069c970 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_ent_69c970(SQVM_CSB4* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    SQObject_CSB4* stack = vm->m_pStackBase;
    Client_Call_0_140883A40(ent, stack[1].m_pString->m_szText);
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x14069cdd0 symbol=SQ_Client4_gen_ent_69cdd0 status=cleaned name=sub_14069cdd0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_ent_69cdd0(SQVM_CSB4* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    SQObject_CSB4* stack = vm->m_pStackBase;
    Client_Call_1_140690150(ent, (const Vector*)&stack[1].m_flVecX, (stack[2].m_nInt != 0), SQ_ArgToInt_CSB4(&stack[3]), SQ_ArgToFloat_CSB4(&stack[4]));
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x14069cf20 symbol=SQ_Client4_gen_ent_69cf20 status=cleaned name=sub_14069cf20 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_ent_69cf20(SQVM_CSB4* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    SQObject_CSB4* stack = vm->m_pStackBase;
    Client_Call_1_1406900F0(ent, (const Vector*)&stack[1].m_flVecX, (stack[2].m_nInt != 0), SQ_ArgToInt_CSB4(&stack[3]), SQ_ArgToFloat_CSB4(&stack[4]));
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x14069dd10 symbol=SQ_Client4_gen_ent_69dd10 status=cleaned name=sub_14069dd10 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_ent_69dd10(SQVM_CSB4* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    SQObject_CSB4* stack = vm->m_pStackBase;
    Client_Call_2_140683CF0(ent, SQ_ArgToInt_CSB4(&stack[1]), (const Vector*)&stack[2].m_flVecX);
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x14069ddd0 symbol=SQ_Client4_gen_ent_69ddd0 status=cleaned name=sub_14069ddd0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_ent_69ddd0(SQVM_CSB4* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    SQObject_CSB4* stack = vm->m_pStackBase;
    Client_Call_3_140683AB0(ent, stack[1].m_pString->m_szText, stack[2].m_pString->m_szText);
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1406a0670 symbol=SQ_Client4_gen_ent_6a0670 status=cleaned name=sub_1406a0670 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_ent_6a0670(SQVM_CSB4* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    SQObject_CSB4* stack = vm->m_pStackBase;
    Client_Call_4_1408693D0(ent, SQ_ArgToInt_CSB4(&stack[1]), SQ_ArgToInt_CSB4(&stack[2]), SQ_ArgToInt_CSB4(&stack[3]));
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1406a6170 symbol=SQ_Client4_get_ent_global_6a6170 status=cleaned name=sub_1406a6170 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_get_ent_global_6a6170(SQVM_CSB4* vm)
{
    sq_pushentity_1405A90B0(vm, g_pEnt_14D413E28);
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x1406a64d0 symbol=SQ_Client4_gen_vcall_6a64d0 status=cleaned name=sub_1406a64d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_vcall_6a64d0(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    g_pIClientIf4_4_14D40B320->Vf_500(-1.0f, -1.0f, SQ_ArgToFloat_CSB4(&stack[1]));
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1406a6540 symbol=SQ_Client4_gen_vcall_6a6540 status=cleaned name=sub_1406a6540 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_vcall_6a6540(SQVM_CSB4* vm)
{
    g_pIClientIf4_4_14D40B320->Vf_500(-1.0f, -1.0f, 0.0010000000474974513f);
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1406a65a0 symbol=SQ_Client4_gen_vcall_6a65a0 status=cleaned name=sub_1406a65a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_vcall_6a65a0(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    g_pIClientIf4_4_14D40B320->Vf_4f8(-1.0f, -1.0f, SQ_ArgToFloat_CSB4(&stack[1]));
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1406a6610 symbol=SQ_Client4_gen_vcall_6a6610 status=cleaned name=sub_1406a6610 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_vcall_6a6610(SQVM_CSB4* vm)
{
    g_pIClientIf4_4_14D40B320->Vf_4f8(-1.0f, -1.0f, 0.0010000000474974513f);
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1406a6670 symbol=SQ_Client4_gen_vcall_6a6670 status=cleaned name=sub_1406a6670 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_vcall_6a6670(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    g_pIClientIf4_4_14D40B320->Vf_500(SQ_ArgToFloat_CSB4(&stack[1]), SQ_ArgToFloat_CSB4(&stack[2]), SQ_ArgToFloat_CSB4(&stack[3]));
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1406a6710 symbol=SQ_Client4_gen_vcall_6a6710 status=cleaned name=sub_1406a6710 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_vcall_6a6710(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    g_pIClientIf4_4_14D40B320->Vf_500(SQ_ArgToFloat_CSB4(&stack[1]), SQ_ArgToFloat_CSB4(&stack[2]), 9.999999747378752e-06f);
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1406a67a0 symbol=SQ_Client4_gen_vcall_6a67a0 status=cleaned name=sub_1406a67a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_vcall_6a67a0(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    g_pIClientIf4_4_14D40B320->Vf_4f8(SQ_ArgToFloat_CSB4(&stack[1]), SQ_ArgToFloat_CSB4(&stack[2]), SQ_ArgToFloat_CSB4(&stack[3]));
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1406a6840 symbol=SQ_Client4_gen_vcall_6a6840 status=cleaned name=sub_1406a6840 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_vcall_6a6840(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    g_pIClientIf4_4_14D40B320->Vf_4f8(SQ_ArgToFloat_CSB4(&stack[1]), SQ_ArgToFloat_CSB4(&stack[2]), 9.999999747378752e-06f);
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1406a89d0 symbol=SQ_Client4_gen_ent_6a89d0 status=cleaned name=sub_1406a89d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_ent_6a89d0(SQVM_CSB4* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    SQObject_CSB4* stack = vm->m_pStackBase;
    Client_Call_5_1407D52D0(ent, SQ_ArgToInt_CSB4(&stack[1]), SQ_ArgToInt_CSB4(&stack[2]), (const Vector*)&stack[3].m_flVecX);
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1406abfa0 symbol=SQ_Client4_gen_ent_6abfa0 status=cleaned name=sub_1406abfa0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_ent_6abfa0(SQVM_CSB4* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    SQObject_CSB4* stack = vm->m_pStackBase;
    Client_Call_6_1407D9B20(ent, (const Vector*)&stack[1].m_flVecX);
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1406afca0 symbol=SQ_Client4_gen_ent_6afca0 status=cleaned name=sub_1406afca0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_ent_6afca0(SQVM_CSB4* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    SQObject_CSB4* stack = vm->m_pStackBase;
    Client_Call_7_1407C22E0(ent, stack[1].m_pString->m_szText, (const Vector*)&stack[2].m_flVecX, (const Vector*)&stack[3].m_flVecX, SQ_ArgToFloat_CSB4(&stack[4]));
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1406b0510 symbol=SQ_Client4_gen_ent_6b0510 status=cleaned name=sub_1406b0510 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_ent_6b0510(SQVM_CSB4* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    SQObject_CSB4* stack = vm->m_pStackBase;
    Client_Call_8_1407CADF0(ent, SQ_ArgToInt_CSB4(&stack[1]), stack[2].m_pString->m_szText);
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1406b0590 symbol=SQ_Client4_gen_ent_6b0590 status=cleaned name=sub_1406b0590 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_ent_6b0590(SQVM_CSB4* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    SQObject_CSB4* stack = vm->m_pStackBase;
    Client_Call_9_1407CAD00(ent, SQ_ArgToInt_CSB4(&stack[1]), SQ_ArgToInt_CSB4(&stack[2]));
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1406b1130 symbol=SQ_Client4_gen_ent_6b1130 status=cleaned name=sub_1406b1130 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_ent_6b1130(SQVM_CSB4* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    SQObject_CSB4* stack = vm->m_pStackBase;
    Client_Call_10_1405ECCB0(ent, stack[1].m_pString->m_szText, SQ_ArgToFloat_CSB4(&stack[2]));
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x14070b9a0 symbol=SQ_Client4_gen_call_70b9a0 status=cleaned name=sub_14070b9a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_70b9a0(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    Client_Call_11_140702B90(SQ_ArgToInt_CSB4(&stack[1]), SQ_ArgToInt_CSB4(&stack[2]), SQ_ArgToInt_CSB4(&stack[3]));
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1407a3030 symbol=SQ_Client4_vm_call_plain_7a3030 status=cleaned name=sub_1407a3030 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_vm_call_plain_7a3030(SQVM_CSB4* vm)
{
    s32 ret = Global_VMCallPlain_1407744A0(vm);
    return SQ_CheckErrDyn_CSB4(vm, ret);
}

// @decomp va=0x1407a43f0 symbol=SQ_Client4_vm_call_plain_7a43f0 status=cleaned name=sub_1407a43f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_vm_call_plain_7a43f0(SQVM_CSB4* vm)
{
    s32 ret = Global_VMCallPlain_140721340(vm);
    return SQ_CheckErrDyn_CSB4(vm, ret);
}

// @decomp va=0x1407a4670 symbol=SQ_Client4_vm_call_0_7a4670 status=cleaned name=sub_1407a4670 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_vm_call_0_7a4670(SQVM_CSB4* vm)
{
    s32 ret = Global_VMCall0_Int_140721EB0(vm, 0);
    return SQ_CheckErrDyn_CSB4(vm, ret);
}

// @decomp va=0x1407a5ea0 symbol=SQ_Client4_vm_call_plain_7a5ea0 status=cleaned name=sub_1407a5ea0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_vm_call_plain_7a5ea0(SQVM_CSB4* vm)
{
    s32 ret = Global_VMCallPlain_1406F03D0(vm);
    return SQ_CheckErrDyn_CSB4(vm, ret);
}

// @decomp va=0x1407a7230 symbol=SQ_Client4_vm_call_0_7a7230 status=cleaned name=sub_1407a7230 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_vm_call_0_7a7230(SQVM_CSB4* vm)
{
    s32 ret = Global_VMCall0_Int_140789720(vm, 0);
    return SQ_CheckErrDyn_CSB4(vm, ret);
}

// @decomp va=0x1407a8550 symbol=SQ_Client4_gen_call_7a8550 status=cleaned name=sub_1407a8550 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_7a8550(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    Client_Call_12_14078D260(stack[1].m_pString->m_szText, stack[2].m_pString->m_szText);
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1407a8610 symbol=SQ_Client4_gen_vcall_7a8610 status=cleaned name=sub_1407a8610 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_vcall_7a8610(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    g_pIClientIf4_6_14D415040->Vf_e50(SQ_ArgToInt_CSB4(&stack[1]), stack[2].m_pString->m_szText);
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1407a9980 symbol=SQ_Client4_gen_vcall_7a9980 status=cleaned name=sub_1407a9980 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_vcall_7a9980(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    g_pIClientIf4_7_14D415040->Vf_d48(SQ_ArgToInt_CSB4(&stack[1]), SQ_ArgToInt_CSB4(&stack[2]));
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1407a9a00 symbol=SQ_Client4_gen_vcall_7a9a00 status=cleaned name=sub_1407a9a00 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_vcall_7a9a00(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    g_pIClientIf4_7_14D415040->Vf_d40(SQ_ArgToInt_CSB4(&stack[1]), SQ_ArgToInt_CSB4(&stack[2]));
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1407a9a80 symbol=SQ_Client4_gen_vcall_7a9a80 status=cleaned name=sub_1407a9a80 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_vcall_7a9a80(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    sq_pushbool_141061CD0(vm, g_pIClientIf4_0_14D415040->Vf_d30(SQ_ArgToInt_CSB4(&stack[1])));
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x1407a9af0 symbol=SQ_Client4_gen_vcall_7a9af0 status=cleaned name=sub_1407a9af0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_vcall_7a9af0(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    sq_pushbool_141061CD0(vm, g_pIClientIf4_0_14D415040->Vf_d28(SQ_ArgToInt_CSB4(&stack[1])));
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x1407aa3e0 symbol=SQ_Client4_gen_call_7aa3e0 status=cleaned name=sub_1407aa3e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_7aa3e0(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    const char* s = Client_Call_13_140789EB0(SQ_ArgToInt_CSB4(&stack[1]));
    sq_pushstring_141061A50(vm, s, -1);
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x1407ab2f0 symbol=SQ_Client4_get_bool_global_7ab2f0 status=cleaned name=sub_1407ab2f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_get_bool_global_7ab2f0(SQVM_CSB4* vm)
{
    sq_pushbool_141061CD0(vm, g_bFlag_160692738);
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x1407ab710 symbol=SQ_Client4_gen_vcall_7ab710 status=cleaned name=sub_1407ab710 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_vcall_7ab710(SQVM_CSB4* vm)
{
    g_pIClientIf4_3_14D415040->Vf_b8("savePlayerConfig");
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1407abf30 symbol=SQ_Client4_gen_call_7abf30 status=cleaned name=sub_1407abf30 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_7abf30(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    Client_Call_14_140789090(SQ_ArgToFloat_CSB4(&stack[1]));
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1407acaf0 symbol=SQ_Client4_gen_vcall_7acaf0 status=cleaned name=sub_1407acaf0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_vcall_7acaf0(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    const char* s = g_pIClientIf4_1_14D415040->Vf_398(SQ_ArgToInt_CSB4(&stack[1]));
    sq_pushstring_141061A50(vm, s, -1);
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x1407acc30 symbol=SQ_Client4_gen_vcall_7acc30 status=cleaned name=sub_1407acc30 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_vcall_7acc30(SQVM_CSB4* vm)
{
    g_pIClientIf4_3_14D415040->Vf_b8("matchmake_cancel");
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1407acc80 symbol=SQ_Client4_gen_vcall_7acc80 status=cleaned name=sub_1407acc80 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_vcall_7acc80(SQVM_CSB4* vm)
{
    g_pIClientIf4_3_14D415040->Vf_b8("matchmake");
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1407acfb0 symbol=SQ_Client4_gen_call_7acfb0 status=cleaned name=sub_1407acfb0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_7acfb0(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    sq_pushbool_141061CD0(vm, Client_Call_15_140787310(stack[1].m_pString->m_szText));
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x1407ad270 symbol=SQ_Client4_gen_vcall_7ad270 status=cleaned name=sub_1407ad270 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_vcall_7ad270(SQVM_CSB4* vm)
{
    sq_pushbool_141061CD0(vm, g_pIClientIf4_0_14D415040->Vf_ac8(0));
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x1407adb60 symbol=SQ_Client4_gen_call_7adb60 status=cleaned name=sub_1407adb60 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_7adb60(SQVM_CSB4* vm)
{
    sq_pushentity_1405A8FB0(vm, Client_Call_16_140786F80());
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x1407adbb0 symbol=SQ_Client4_gen_call_7adbb0 status=cleaned name=sub_1407adbb0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_7adbb0(SQVM_CSB4* vm)
{
    sq_pushentity_1405A8FB0(vm, Client_Call_16_140786F10());
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x1407adf40 symbol=SQ_Client4_gen_call_7adf40 status=cleaned name=sub_1407adf40 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_7adf40(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    sq_pushentity_1405A8FB0(vm, Client_Call_17_140786230(stack[1].m_pString->m_szText, stack[2].m_pString->m_szText));
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x1407ae130 symbol=SQ_Client4_gen_vcall_7ae130 status=cleaned name=sub_1407ae130 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_vcall_7ae130(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    g_pIClientIf4_2_14D415040->Vf_b80(stack[1].m_pString->m_szText, SQ_ArgToInt_CSB4(&stack[2]));
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1407ae640 symbol=SQ_Client4_gen_call_7ae640 status=cleaned name=sub_1407ae640 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_7ae640(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    sq_pushbool_141061CD0(vm, Client_Call_18_1407832D0(SQ_ArgToInt_CSB4(&stack[1])));
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x1407ae6b0 symbol=SQ_Client4_gen_call_7ae6b0 status=cleaned name=sub_1407ae6b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_7ae6b0(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    Client_Call_19_14077FE30(SQ_ArgToInt_CSB4(&stack[1]), stack[2].m_pString->m_szText);
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1407ae9e0 symbol=SQ_Client4_idx_check_ifvoid_7ae9e0 status=cleaned name=sub_1407ae9e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_idx_check_ifvoid_7ae9e0(SQVM_CSB4* vm)
{
    u32 idx = (u32)SQ_ArgToInt_CSB4(&vm->m_pStackBase[1]);
    if (idx > 9u)
        SQ_ScriptError_1408DDB70("Bink channel %i invalid. ID must be in the range 0 - %u\n", (s32)idx, 9);
    else
        g_pIClientIf4_9_14D40B2F0->Vf_a0((s32)idx);
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1407aea60 symbol=SQ_Client4_idx_check_ifvoid_7aea60 status=cleaned name=sub_1407aea60 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_idx_check_ifvoid_7aea60(SQVM_CSB4* vm)
{
    u32 idx = (u32)SQ_ArgToInt_CSB4(&vm->m_pStackBase[1]);
    if (idx > 9u)
        SQ_ScriptError_1408DDB70("Bink channel %i invalid. ID must be in the range 0 - %u\n", (s32)idx, 9);
    else
        g_pIClientIf4_9_14D40B2F0->Vf_98((s32)idx);
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1407aeb30 symbol=SQ_Client4_idx_check_ifvoid_7aeb30 status=cleaned name=sub_1407aeb30 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_idx_check_ifvoid_7aeb30(SQVM_CSB4* vm)
{
    u32 idx = (u32)SQ_ArgToInt_CSB4(&vm->m_pStackBase[1]);
    if (idx > 9u)
        SQ_ScriptError_1408DDB70("Bink channel %i invalid. ID must be in the range 0 - %u\n", (s32)idx, 9);
    else
        g_pIClientIf4_9_14D40B2F0->Vf_90((s32)idx);
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1407aeca0 symbol=SQ_Client4_gen_call_7aeca0 status=cleaned name=sub_1407aeca0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_7aeca0(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    const char* s = Client_Call_20_14077F870(stack[1].m_pString->m_szText);
    sq_pushstring_141061A50(vm, s, -1);
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x1407afa80 symbol=SQ_Client4_gen_vcall_7afa80 status=cleaned name=sub_1407afa80 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_vcall_7afa80(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    g_pIClientIf4_5_14D415040->Vf_6d8(SQ_ArgToFloat_CSB4(&stack[1]));
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1407afaf0 symbol=SQ_Client4_gen_vcall_7afaf0 status=cleaned name=sub_1407afaf0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_vcall_7afaf0(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    g_pIClientIf4_5_14D415040->Vf_6d0(SQ_ArgToFloat_CSB4(&stack[1]));
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1407afc20 symbol=SQ_Client4_gen_call_7afc20 status=cleaned name=sub_1407afc20 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_7afc20(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    Client_Call_21_140772D20((stack[1].m_nInt != 0));
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1407b00e0 symbol=SQ_Client4_gen_call_7b00e0 status=cleaned name=sub_1407b00e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_7b00e0(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    Client_Call_22_1406EC590(SQ_ArgToInt_CSB4(&stack[1]), SQ_ArgToFloat_CSB4(&stack[2]), stack[3].m_pString->m_szText, stack[4].m_pString->m_szText);
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1407b03b0 symbol=SQ_Client4_gen_call_7b03b0 status=cleaned name=sub_1407b03b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_7b03b0(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    Client_Call_23_1406EBA80(SQ_ArgToInt_CSB4(&stack[1]), stack[2].m_pString->m_szText, stack[3].m_pString->m_szText, stack[4].m_pString->m_szText);
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1407b04b0 symbol=SQ_Client4_gen_call_7b04b0 status=cleaned name=sub_1407b04b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_7b04b0(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    Client_Call_24_1406EB5E0(SQ_ArgToFloat_CSB4(&stack[1]), stack[2].m_pString->m_szText, stack[3].m_pString->m_szText, (stack[4].m_nInt != 0));
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1407b0530 symbol=SQ_Client4_gen_call_7b0530 status=cleaned name=sub_1407b0530 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_7b0530(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    Client_Call_12_1406EB470(stack[1].m_pString->m_szText, stack[2].m_pString->m_szText);
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1407b0630 symbol=SQ_Client4_gen_call_7b0630 status=cleaned name=sub_1407b0630 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_7b0630(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    Client_Call_25_1406EAE10(stack[1].m_pString->m_szText, stack[2].m_pString->m_szText, stack[3].m_pString->m_szText, (stack[4].m_nInt != 0));
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1407b06a0 symbol=SQ_Client4_gen_call_7b06a0 status=cleaned name=sub_1407b06a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_7b06a0(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    sq_pushentity_1405A90B0(vm, Client_Call_17_140773700(stack[1].m_pString->m_szText, stack[2].m_pString->m_szText));
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x1407b0700 symbol=SQ_Client4_gen_call_7b0700 status=cleaned name=sub_1407b0700 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_7b0700(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    sq_pushentity_1405A90B0(vm, Client_Call_26_1407733C0(stack[1].m_pString->m_szText));
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x1407b1960 symbol=SQ_Client4_gen_call_7b1960 status=cleaned name=sub_1407b1960 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_7b1960(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    Client_Call_27_140771C60(SQ_ArgToFloat_CSB4(&stack[1]), SQ_ArgToFloat_CSB4(&stack[2]), SQ_ArgToInt_CSB4(&stack[3]));
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1407b1d40 symbol=SQ_Client4_gen_call_7b1d40 status=cleaned name=sub_1407b1d40 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_7b1d40(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    sq_pushentity_1405A90B0(vm, Client_Call_28_140771AA0((const Vector*)&stack[1].m_flVecX, stack[2].m_pString->m_szText, SQ_ArgToFloat_CSB4(&stack[3])));
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x1407b1dc0 symbol=SQ_Client4_gen_call_7b1dc0 status=cleaned name=sub_1407b1dc0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_7b1dc0(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    sq_pushentity_1405A90B0(vm, Client_Call_29_140630A20((const Vector*)&stack[1].m_flVecX, (const Vector*)&stack[2].m_flVecX, (const Vector*)&stack[3].m_flVecX, SQ_ArgToFloat_CSB4(&stack[4])));
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x1407b1ec0 symbol=SQ_Client4_gen_call_7b1ec0 status=cleaned name=sub_1407b1ec0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_7b1ec0(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    sq_pushentity_1405A90B0(vm, Client_Call_30_140771930((const Vector*)&stack[1].m_flVecX, (const Vector*)&stack[2].m_flVecX, stack[3].m_pString->m_szText));
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x1407b1f20 symbol=SQ_Client4_gen_call_7b1f20 status=cleaned name=sub_1407b1f20 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_7b1f20(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    sq_pushentity_1405A90B0(vm, Client_Call_31_14068FA70((const Vector*)&stack[1].m_flVecX, (const Vector*)&stack[2].m_flVecX, SQ_ArgToFloat_CSB4(&stack[3])));
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x1407b2070 symbol=SQ_Client4_gen_call_7b2070 status=cleaned name=sub_1407b2070 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_7b2070(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    Client_Call_32_140771820(SQ_ArgToFloat_CSB4(&stack[1]), SQ_ArgToFloat_CSB4(&stack[2]), SQ_ArgToFloat_CSB4(&stack[3]), (const Vector*)&stack[4].m_flVecX);
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1407b21f0 symbol=SQ_Client4_gen_call_7b21f0 status=cleaned name=sub_1407b21f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_7b21f0(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    Client_Call_33_140771290(stack[1].m_pString->m_szText, (const Vector*)&stack[2].m_flVecX, (const Vector*)&stack[3].m_flVecX, (const Vector*)&stack[4].m_flVecX, (const Vector*)&stack[5].m_flVecX, SQ_ArgToFloat_CSB4(&stack[6]), SQ_ArgToFloat_CSB4(&stack[7]), SQ_ArgToFloat_CSB4(&stack[8]));
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1407b22c0 symbol=SQ_Client4_gen_call_7b22c0 status=cleaned name=sub_1407b22c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_7b22c0(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    Client_Call_33_1407711B0(stack[1].m_pString->m_szText, (const Vector*)&stack[2].m_flVecX, (const Vector*)&stack[3].m_flVecX, (const Vector*)&stack[4].m_flVecX, (const Vector*)&stack[5].m_flVecX, SQ_ArgToFloat_CSB4(&stack[6]), SQ_ArgToFloat_CSB4(&stack[7]), SQ_ArgToFloat_CSB4(&stack[8]));
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1407b2490 symbol=SQ_Client4_gen_call_7b2490 status=cleaned name=sub_1407b2490 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_7b2490(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    sq_pushbool_141061CD0(vm, Client_Call_15_140752B20(stack[1].m_pString->m_szText));
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x1408448f0 symbol=SQ_Client4_opt_obj_ent_8448f0 status=cleaned name=sub_1408448f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_opt_obj_ent_8448f0(SQVM_CSB4* vm)
{
    SQObject_CSB4 arg = vm->m_pStackBase[1];
    void* ent = Global_OptObjEnt_14082B0B0(arg.m_nType == 0x1000001u ? 0 : &arg);
    sq_pushentity_1405A90B0(vm, ent);
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x140844960 symbol=SQ_Client4_opt_obj_ent_844960 status=cleaned name=sub_140844960 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_opt_obj_ent_844960(SQVM_CSB4* vm)
{
    SQObject_CSB4 arg = vm->m_pStackBase[1];
    void* ent = Global_OptObjEnt_14082B050(arg.m_nType == 0x1000001u ? 0 : &arg);
    sq_pushentity_1405A90B0(vm, ent);
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x1408449d0 symbol=SQ_Client4_opt_obj_ent_8449d0 status=cleaned name=sub_1408449d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_opt_obj_ent_8449d0(SQVM_CSB4* vm)
{
    SQObject_CSB4 arg = vm->m_pStackBase[1];
    void* ent = Global_OptObjEnt_14082AFF0(arg.m_nType == 0x1000001u ? 0 : &arg);
    sq_pushentity_1405A90B0(vm, ent);
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x140844ae0 symbol=SQ_Client4_gen_call_844ae0 status=cleaned name=sub_140844ae0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_844ae0(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    const char* s = Client_Call_13_14082B5E0(SQ_ArgToInt_CSB4(&stack[1]));
    sq_pushstring_141061A50(vm, s, -1);
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x140845030 symbol=SQ_Client4_gen_call_845030 status=cleaned name=sub_140845030 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_845030(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    sq_pushbool_141061CD0(vm, Client_Call_34_14082D9C0(SQ_ArgToInt_CSB4(&stack[1]), SQ_ArgToInt_CSB4(&stack[2])));
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x1408450b0 symbol=SQ_Client4_gen_call_8450b0 status=cleaned name=sub_1408450b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_8450b0(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    sq_pushbool_141061CD0(vm, Client_Call_34_14082D8A0(SQ_ArgToInt_CSB4(&stack[1]), SQ_ArgToInt_CSB4(&stack[2])));
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x140846540 symbol=SQ_Client4_gen_vcall_846540 status=cleaned name=sub_140846540 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_vcall_846540(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    g_pIClientIf4_8_14D415040->Vf_4b0(SQ_ArgToInt_CSB4(&stack[1]), SQ_ArgToInt_CSB4(&stack[2]), SQ_ArgToInt_CSB4(&stack[3]), SQ_ArgToInt_CSB4(&stack[4]), SQ_ArgToInt_CSB4(&stack[5]));
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x140846600 symbol=SQ_Client4_gen_vcall_846600 status=cleaned name=sub_140846600 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_vcall_846600(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    g_pIClientIf4_7_14D415040->Vf_4a0(SQ_ArgToInt_CSB4(&stack[1]), SQ_ArgToInt_CSB4(&stack[2]));
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x140847da0 symbol=SQ_Client4_gen_call_847da0 status=cleaned name=sub_140847da0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_847da0(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    const char* s = Client_Call_35_14082C180(stack[1].m_pString->m_szText, stack[2].m_pString->m_szText);
    sq_pushstring_141061A50(vm, s, -1);
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x140848000 symbol=SQ_Client4_gen_call_848000 status=cleaned name=sub_140848000 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_848000(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    const char* s = Client_Call_36_14082BCE0(stack[1].m_pString->m_szText, stack[2].m_pString->m_szText, stack[3].m_pString->m_szText);
    sq_pushstring_141061A50(vm, s, -1);
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x140848070 symbol=SQ_Client4_gen_call_848070 status=cleaned name=sub_140848070 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_848070(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    const char* s = Client_Call_35_14082BC10(stack[1].m_pString->m_szText, stack[2].m_pString->m_szText);
    sq_pushstring_141061A50(vm, s, -1);
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x140848140 symbol=SQ_Client4_gen_call_848140 status=cleaned name=sub_140848140 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_848140(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    const char* s = Client_Call_36_14082BB30(stack[1].m_pString->m_szText, stack[2].m_pString->m_szText, stack[3].m_pString->m_szText);
    sq_pushstring_141061A50(vm, s, -1);
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x1408482b0 symbol=SQ_Client4_gen_call_8482b0 status=cleaned name=sub_1408482b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_8482b0(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    const char* s = Client_Call_36_14082B8E0(stack[1].m_pString->m_szText, stack[2].m_pString->m_szText, stack[3].m_pString->m_szText);
    sq_pushstring_141061A50(vm, s, -1);
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x140848560 symbol=SQ_Client4_gen_call_848560 status=cleaned name=sub_140848560 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_848560(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    const char* s = Client_Call_37_14082CDA0(stack[1].m_pString->m_szText, SQ_ArgToInt_CSB4(&stack[2]), SQ_ArgToInt_CSB4(&stack[3]));
    sq_pushstring_141061A50(vm, s, -1);
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x1408485f0 symbol=SQ_Client4_gen_call_8485f0 status=cleaned name=sub_1408485f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_8485f0(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    const char* s = Client_Call_38_14082CCB0(SQ_ArgToInt_CSB4(&stack[1]), SQ_ArgToInt_CSB4(&stack[2]));
    sq_pushstring_141061A50(vm, s, -1);
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x1408488d0 symbol=SQ_Client4_gen_call_8488d0 status=cleaned name=sub_1408488d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_8488d0(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    const char* s = Client_Call_39_14082C8C0(stack[1].m_pString->m_szText, SQ_ArgToInt_CSB4(&stack[2]));
    sq_pushstring_141061A50(vm, s, -1);
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x140848940 symbol=SQ_Client4_gen_call_848940 status=cleaned name=sub_140848940 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_848940(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    const char* s = Client_Call_13_14082C7F0(SQ_ArgToInt_CSB4(&stack[1]));
    sq_pushstring_141061A50(vm, s, -1);
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x140848cd0 symbol=SQ_Client4_gen_call_848cd0 status=cleaned name=sub_140848cd0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_848cd0(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    Client_Call_11_1407FB050(SQ_ArgToInt_CSB4(&stack[1]), SQ_ArgToInt_CSB4(&stack[2]), SQ_ArgToInt_CSB4(&stack[3]));
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x140848de0 symbol=SQ_Client4_gen_call_848de0 status=cleaned name=sub_140848de0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_848de0(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    Client_Call_40_1407FB310(SQ_ArgToInt_CSB4(&stack[1]), SQ_ArgToInt_CSB4(&stack[2]), (const Vector*)&stack[3].m_flVecX);
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x140848e60 symbol=SQ_Client4_gen_call_848e60 status=cleaned name=sub_140848e60 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_848e60(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    Client_Call_40_1407FAF20(SQ_ArgToInt_CSB4(&stack[1]), SQ_ArgToInt_CSB4(&stack[2]), (const Vector*)&stack[3].m_flVecX);
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x140848f30 symbol=SQ_Client4_gen_call_848f30 status=cleaned name=sub_140848f30 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_848f30(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    Client_Call_41_140645470(stack[1].m_pString->m_szText);
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x140849020 symbol=SQ_Client4_gen_call_849020 status=cleaned name=sub_140849020 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_849020(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    Client_Call_42_140646170(stack[1].m_pString->m_szText, SQ_ArgToFloat_CSB4(&stack[2]));
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x140849470 symbol=SQ_Client4_gen_call_849470 status=cleaned name=sub_140849470 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_849470(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    Client_Call_43_1407FABD0(SQ_ArgToInt_CSB4(&stack[1]), SQ_ArgToFloat_CSB4(&stack[2]));
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x140849610 symbol=SQ_Client4_gen_call_849610 status=cleaned name=sub_140849610 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_849610(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    sq_pushbool_141061CD0(vm, Client_Call_18_1407FA1E0(SQ_ArgToInt_CSB4(&stack[1])));
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x140849db0 symbol=SQ_Client4_gen_call_849db0 status=cleaned name=sub_140849db0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_849db0(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    Client_Call_44_1407ECB90(SQ_ArgToInt_CSB4(&stack[1]), stack[2].m_pString->m_szText, stack[3].m_pString->m_szText);
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x140849e20 symbol=SQ_Client4_gen_ent_849e20 status=cleaned name=sub_140849e20 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_ent_849e20(SQVM_CSB4* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    SQObject_CSB4* stack = vm->m_pStackBase;
    Client_Call_45_1407DF490(ent, SQ_ArgToFloat_CSB4(&stack[1]), stack[2].m_pString->m_szText);
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1408f8180 symbol=SQ_Client4_gen_call_8f8180 status=cleaned name=sub_1408f8180 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_8f8180(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    sq_pushentity_1405A90B0(vm, Client_Call_46_1408B19F0(SQ_ArgToInt_CSB4(&stack[1])));
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x1408f8720 symbol=SQ_Client4_gen_call_8f8720 status=cleaned name=sub_1408f8720 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_8f8720(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    sq_pushentity_1405A90B0(vm, Client_Call_17_1408B2E10(stack[1].m_pString->m_szText, stack[2].m_pString->m_szText));
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x1408f8a20 symbol=SQ_Client4_gen_call_8f8a20 status=cleaned name=sub_1408f8a20 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_8f8a20(SQVM_CSB4* vm)
{
    sq_pushentity_1405A90B0(vm, Client_Call_16_1408B2940());
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x1408f8a70 symbol=SQ_Client4_get_bool_global_8f8a70 status=cleaned name=sub_1408f8a70 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_get_bool_global_8f8a70(SQVM_CSB4* vm)
{
    sq_pushbool_141061CD0(vm, g_bFlag_14D4D975F);
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x1408f8e90 symbol=SQ_Client4_gen_call_8f8e90 status=cleaned name=sub_1408f8e90 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_8f8e90(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    sq_pushentity_1405A90B0(vm, Client_Call_46_1408B2890(SQ_ArgToInt_CSB4(&stack[1])));
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x1408f94a0 symbol=SQ_Client4_gen_call_8f94a0 status=cleaned name=sub_1408f94a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_8f94a0(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    Client_Call_47_140B769C0((const Vector*)&stack[1].m_flVecX, stack[2].m_pString->m_szText, (stack[3].m_nInt != 0), SQ_ArgToFloat_CSB4(&stack[4]));
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1408f96e0 symbol=SQ_Client4_gen_call_8f96e0 status=cleaned name=sub_1408f96e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_8f96e0(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    Client_Call_48_140B768A0((const Vector*)&stack[1].m_flVecX, (const Vector*)&stack[2].m_flVecX, (const Vector*)&stack[3].m_flVecX, &g_ZeroAngles_167215070, SQ_ArgToInt_CSB4(&stack[4]), SQ_ArgToInt_CSB4(&stack[5]), SQ_ArgToInt_CSB4(&stack[6]), SQ_ArgToInt_CSB4(&stack[7]), SQ_ArgToFloat_CSB4(&stack[8]));
    return SQ_CheckErr_CSB4(vm, 0);
}

// @decomp va=0x1408fa120 symbol=SQ_Client4_get_bool_global_8fa120 status=cleaned name=sub_1408fa120 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_get_bool_global_8fa120(SQVM_CSB4* vm)
{
    sq_pushbool_141061CD0(vm, g_bFlag_1423312E8);
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x1408fa340 symbol=SQ_Client4_gen_call_8fa340 status=cleaned name=sub_1408fa340 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_8fa340(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    sq_pushbool_141061CD0(vm, Client_Call_49_1408B6DC0((const Vector*)&stack[1].m_flVecX, (const Vector*)&stack[2].m_flVecX, (const Vector*)&stack[3].m_flVecX, (const Vector*)&stack[4].m_flVecX, (const Vector*)&stack[5].m_flVecX, (const Vector*)&stack[6].m_flVecX, SQ_ArgToFloat_CSB4(&stack[7])));
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x1408fc0d0 symbol=SQ_Client4_gen_call_8fc0d0 status=cleaned name=sub_1408fc0d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_8fc0d0(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    sq_pushentity_1405A90B0(vm, Client_Call_26_14088B040(stack[1].m_pString->m_szText));
    return SQ_CheckErr_CSB4(vm, 1);
}

// @decomp va=0x1408fc390 symbol=SQ_Client4_gen_call_8fc390 status=cleaned name=sub_1408fc390 subsys=client_entities
DECOMP_NOINLINE s32 SQ_Client4_gen_call_8fc390(SQVM_CSB4* vm)
{
    SQObject_CSB4* stack = vm->m_pStackBase;
    sq_pushbool_141061CD0(vm, Client_Call_15_14088AF40(stack[1].m_pString->m_szText));
    return SQ_CheckErr_CSB4(vm, 1);
}

}
