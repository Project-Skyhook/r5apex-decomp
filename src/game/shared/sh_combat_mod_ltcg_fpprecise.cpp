// @decomp-flags /fp:precise
// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from zqsl_place0.cpp ---
namespace src_m0 {
namespace
{
struct Entity;
struct Settings
{
    byte pad[0xd50];
    float minimum, maximum;
};
struct Vector
{
    float x, y, z;
};
struct Matrix
{
    float m[3][4];
    FORCEINLINE Vector Origin() const { return {m[0][3], m[1][3], m[2][3]}; }
    FORCEINLINE void SetOrigin(Vector v) { m[0][3] = v.x; m[1][3] = v.y; m[2][3] = v.z; }
};
extern "C" bool QueryPoint_1409EAEC0(const Vector* point);
extern "C" bool CheckWeaponPath_140A19350(Entity* self, const Settings* cfg, const Matrix* source, Entity* target,
    const Vector* direction, u64* first, const Matrix* frame, Entity** owner, u64* third,
    Vector* start, u64* second, Matrix* result, Entity** hit, u64* fourth, Vector* end);
extern "C" bool CheckWeaponPath_140A185A0(Entity* self, const Settings* cfg, const Matrix* source, Entity* target,
    const Vector* direction, u64* first, const Matrix* frame, Entity** owner, u64* third,
    Vector* start, u64* second, Matrix* result, Entity** hit, u64* fourth, Vector* end);
extern "C" bool CheckDefaultPath_140A17330(Entity* self, const Settings* cfg, const Matrix* source, Entity* target,
    u64* first, const Matrix* frame, Entity** owner, u64* third,
    Vector* start, u64* second, Matrix* result, Entity** hit, u64* fourth, Vector* end);
// The default path ignores the direction argument.
static DECOMP_NOINLINE bool CheckWeaponPath_140A17330(Entity* self, const Settings* cfg, const Matrix* source, Entity* target,
    const Vector* direction, u64* first, const Matrix* frame, Entity** owner, u64* third,
    Vector* start, u64* second, Matrix* result, Entity** hit, u64* fourth, Vector* end)
{
    return CheckDefaultPath_140A17330(self, cfg, source, target, first, frame, owner, third, start, second, result, hit, fourth, end);
}
}

// @decomp va=0x140a16fa0 symbol=TryWeaponPlacement_140A16FA0 status=cleaned name=TryWeaponPlacement subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool TryWeaponPlacement_140A16FA0(Entity* self, const Settings* cfg, const Matrix* source, Entity* target,
    const Vector* direction, u64* first, const Matrix* frame, Entity** owner, u64* third,
    Vector* start, u64* second, Matrix* result, Entity** hit, u64* fourth, Vector* end, bool* alternate)
{
    Vector origin = source->Origin();
    Vector point = frame->Origin();
    float x = origin.x - point.x;
    float y = origin.y - point.y;
    float z = origin.z - point.z;
    float distanceSquared = x * x + y * y + z * z;
    float minimum = cfg->minimum;
    if (distanceSquared < minimum * minimum) return false;
    if (distanceSquared > cfg->maximum * cfg->maximum) return false;
    if (!QueryPoint_1409EAEC0(&point))
        return false;

    result->SetOrigin(origin);
    bool ok;
    if (direction->z < 0.2f)
    {
        *alternate = true;
        ok = CheckWeaponPath_140A19350(self, cfg, source, target, direction, first, frame,
            owner, third, start, second, result, hit, fourth, end);
        if (!ok)
        {
            *alternate = true;
            ok = CheckWeaponPath_140A185A0(self, cfg, source, target, direction, first, frame,
                owner, third, start, second, result, hit, fourth, end);
            if (!ok)
            {
                *alternate = false;
                ok = CheckWeaponPath_140A17330(self, cfg, source, target, direction, first, frame,
                    owner, third, start, second, result, hit, fourth, end);
            }
        }
        return ok;
    }

    *alternate = false;
    return CheckWeaponPath_140A17330(self, cfg, source, target, direction, first, frame,
        owner, third, start, second, result, hit, fourth, end);
}
} // namespace src_m0

// --- Merged from zqsl_place1.cpp ---
namespace src_m1 {
namespace
{
struct Entity;
struct Settings
{
    byte pad[0xd50];
    float minimum, maximum;
};
struct Vector
{
    float x, y, z;
};
struct Matrix
{
    float m[3][4];
    FORCEINLINE Vector Origin() const { return {m[0][3], m[1][3], m[2][3]}; }
    FORCEINLINE void SetOrigin(Vector v) { m[0][3] = v.x; m[1][3] = v.y; m[2][3] = v.z; }
};
extern "C" bool QueryPoint_140FB0380(const Vector* point);
extern "C" bool CheckWeaponPath_140FDE3C0(Entity* self, const Settings* cfg, const Matrix* source, Entity* target,
    const Vector* direction, u64* first, const Matrix* frame, Entity** owner, u64* third,
    Vector* start, u64* second, Matrix* result, Entity** hit, u64* fourth, Vector* end);
extern "C" bool CheckWeaponPath_140FDD650(Entity* self, const Settings* cfg, const Matrix* source, Entity* target,
    const Vector* direction, u64* first, const Matrix* frame, Entity** owner, u64* third,
    Vector* start, u64* second, Matrix* result, Entity** hit, u64* fourth, Vector* end);
extern "C" bool CheckDefaultPath_140FDC800(Entity* self, const Settings* cfg, const Matrix* source, Entity* target,
    u64* first, const Matrix* frame, Entity** owner, u64* third,
    Vector* start, u64* second, Matrix* result, Entity** hit, u64* fourth, Vector* end);
// The default path ignores the direction argument.
static DECOMP_NOINLINE bool CheckWeaponPath_140FDC800(Entity* self, const Settings* cfg, const Matrix* source, Entity* target,
    const Vector* direction, u64* first, const Matrix* frame, Entity** owner, u64* third,
    Vector* start, u64* second, Matrix* result, Entity** hit, u64* fourth, Vector* end)
{
    return CheckDefaultPath_140FDC800(self, cfg, source, target, first, frame, owner, third, start, second, result, hit, fourth, end);
}
}

// @decomp va=0x140fdc450 symbol=TryWeaponPlacement_140FDC450 status=cleaned name=TryWeaponPlacement subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool TryWeaponPlacement_140FDC450(Entity* self, const Settings* cfg, const Matrix* source, Entity* target,
    const Vector* direction, u64* first, const Matrix* frame, Entity** owner, u64* third,
    Vector* start, u64* second, Matrix* result, Entity** hit, u64* fourth, Vector* end, bool* alternate)
{
    Vector origin = source->Origin();
    Vector point = frame->Origin();
    float x = origin.x - point.x;
    float y = origin.y - point.y;
    float z = origin.z - point.z;
    float distanceSquared = x * x + y * y + z * z;
    float minimum = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(0.f), _mm_set_ss(cfg->minimum - 1.0f)));
    if (distanceSquared < minimum * minimum) return false;
    if (distanceSquared > cfg->maximum * cfg->maximum) return false;
    if (!QueryPoint_140FB0380(&point))
        return false;

    result->SetOrigin(origin);
    bool ok;
    if (direction->z < 0.2f)
    {
        *alternate = true;
        ok = CheckWeaponPath_140FDE3C0(self, cfg, source, target, direction, first, frame,
            owner, third, start, second, result, hit, fourth, end);
        if (!ok)
        {
            *alternate = true;
            ok = CheckWeaponPath_140FDD650(self, cfg, source, target, direction, first, frame,
                owner, third, start, second, result, hit, fourth, end);
            if (!ok)
            {
                *alternate = false;
                ok = CheckWeaponPath_140FDC800(self, cfg, source, target, direction, first, frame,
                    owner, third, start, second, result, hit, fourth, end);
            }
        }
        return ok;
    }

    *alternate = false;
    return CheckWeaponPath_140FDC800(self, cfg, source, target, direction, first, frame,
        owner, third, start, second, result, hit, fourth, end);
}
} // namespace src_m1
