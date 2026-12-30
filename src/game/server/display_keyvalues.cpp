// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// Server KeyValues handlers for CMovieDisplay and CVGuiScreen.
#include "tier1/stricmp.h"
#include "mathlib/vmatrix.h"
#include <intrin.h>

namespace ScreenKeyValues
{

extern "C"
{
extern Vector g_vecZero_167215060;

char* __fastcall strchr_14119e744(const char* s, s32 ch);
void __fastcall StringToVector_140C428D0(Vector* out, s32 count, const char* str);
void __fastcall AngleMatrix_140432000(VMatrix* out, const Vector* origin, const Vector* angles);
void __fastcall AxisAngleMatrix_14042C990(const Vector* axis, float angle, VMatrix* out);
void __fastcall MatrixMultiply_1404329b0(const VMatrix* a, const VMatrix* b, VMatrix* out);
void __fastcall RotationMatrix_140432F90(VMatrix* out, float angle);
void __fastcall MatrixAngles_14042AAA0(const VMatrix* mat, Vector* outAngles);
void __fastcall SetAngles_140D018F0(void* self, const Vector* angles);
void __fastcall VGuiScreen_SetPanelName_140E3FEE0(void* self, const char* panelName);
bool __fastcall BaseKeyValue_140B5B2E0(void* self, const char* key, const char* val);
}

extern "C"
{
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}
}

static FORCEINLINE void SetRotatedAngles(void* self, const char* val)
{
    Vector ang;
    StringToVector_140C428D0(&ang, 3, val);
    VMatrix mat;
    AngleMatrix_140432000(&mat, &g_vecZero_167215060, &ang);
    Vector axis = { 0.0f, 1.0f, 0.0f };
    alignas(16) VMatrix rot;
    AxisAngleMatrix_14042C990(&axis, 90.0f, &rot);
    rot.m[3][0] = 0.0f;
    rot.m[3][1] = 0.0f;
    rot.m[3][2] = 0.0f;
    rot.m[3][3] = 1.0f;
    VMatrix tmp;
    MatrixMultiply_1404329b0(&mat, &rot, &tmp);
    RotationMatrix_140432F90(&rot, 90.0f);
    MatrixMultiply_1404329b0(&tmp, &rot, &mat);
    u64 matrixAddress;
    _addcarry_u64(0, u64(&mat), 0, &matrixAddress);
    MatrixAngles_14042AAA0(reinterpret_cast<VMatrix*>(matrixAddress), &ang);
    SetAngles_140D018F0(reinterpret_cast<void*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(s64(self)))), &ang);
}

// @decomp va=0x140d6da70 size=298 status=cleaned subsys=server_and_world symbol=CMovieDisplay_KeyValue
extern "C" DECOMP_NOINLINE bool CMovieDisplay_KeyValue(void* self, const char* key, const char* val)
{
    if (Compare_140466D30(key, "angles") == 0)
    {
        SetRotatedAngles(self, val);
        return true;
    }
    return BaseKeyValue_140B5B2E0(self, key, val);
}

// @decomp va=0x140e3f990 size=351 status=cleaned subsys=server_and_world symbol=CVGuiScreen_KeyValue
extern "C" DECOMP_NOINLINE bool CVGuiScreen_KeyValue(void* self, const char* key, const char* val)
{
    char* hash = strchr_14119e744(key, '#');
    if (hash)
        *hash = '\0';
    if (Compare_140466D30(key, "panelname") == 0)
    {
        VGuiScreen_SetPanelName_140E3FEE0(self, val);
        return true;
    }
    if (Compare_140466D30(key, "angles") == 0)
    {
        SetRotatedAngles(self, val);
        return true;
    }
    return BaseKeyValue_140B5B2E0(self, key, val);
}

} // namespace ScreenKeyValues

namespace SoundscapeKeyValues
{
extern "C" char* CopyString_1411BD6D0(char*, const char*, size_t);
extern "C" bool BaseKeyValue_140E27040(u8*, const char*, const char*);

// @decomp va=0x140e09740 size=103 symbol=SoundscapeKeyValue_140E09740 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE bool SoundscapeKeyValue_140E09740(u8* self, const char* key, const char* value)
{
    if (ScreenKeyValues::Compare_140466D30(key, "soundscape_name") == 0)
    {
        char* name = reinterpret_cast<char*>(self + 0xcf0);
        CopyString_1411BD6D0(name, value, 128);
        name[127] = 0;
        return true;
    }
    return BaseKeyValue_140E27040(self, key, value);
}
}
