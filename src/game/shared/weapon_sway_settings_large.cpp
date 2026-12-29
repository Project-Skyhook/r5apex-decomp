// Initializes and copies weapon sway/bob/view settings fields.
#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>
#include <stdlib.h>

namespace WeaponSway
{
struct Settings
{
    char sway_rotate_attach[80];
    float sway_rotate_attach_blend_time;
    float sway_min_x;
    float sway_min_y;
    float sway_min_z;
    float sway_max_x;
    float sway_max_y;
    float sway_max_z;
    float sway_min_pitch;
    float sway_min_yaw;
    float sway_min_roll;
    float sway_max_pitch;
    float sway_max_yaw;
    float sway_max_roll;
    float sway_translate_gain;
    float sway_rotate_gain;
    float bob_cycle_time;
    float bob_min_speed;
    float bob_max_speed;
    float bob_vert_dist;
    float bob_horz_dist;
    float bob_pitch;
    float bob_yaw;
    float bob_roll;
    float bob_gain;
    float sway_move_forward_translate_x;
    float sway_move_forward_translate_y;
    float sway_move_forward_translate_z;
    float sway_move_forward_rotate_pitch;
    float sway_move_forward_rotate_yaw;
    float sway_move_forward_rotate_roll;
    float sway_move_back_translate_x;
    float sway_move_back_translate_y;
    float sway_move_back_translate_z;
    float sway_move_back_rotate_pitch;
    float sway_move_back_rotate_yaw;
    float sway_move_back_rotate_roll;
    float sway_move_left_translate_x;
    float sway_move_left_translate_y;
    float sway_move_left_translate_z;
    float sway_move_left_rotate_pitch;
    float sway_move_left_rotate_yaw;
    float sway_move_left_rotate_roll;
    float sway_move_right_translate_x;
    float sway_move_right_translate_y;
    float sway_move_right_translate_z;
    float sway_move_right_rotate_pitch;
    float sway_move_right_rotate_yaw;
    float sway_move_right_rotate_roll;
    float sway_move_up_translate_x;
    float sway_move_up_translate_y;
    float sway_move_up_translate_z;
    float sway_move_up_rotate_pitch;
    float sway_move_up_rotate_yaw;
    float sway_move_up_rotate_roll;
    float sway_move_down_translate_x;
    float sway_move_down_translate_y;
    float sway_move_down_translate_z;
    float sway_move_down_rotate_pitch;
    float sway_move_down_rotate_yaw;
    float sway_move_down_rotate_roll;
    float sway_turn_left_translate_x;
    float sway_turn_left_translate_y;
    float sway_turn_left_translate_z;
    float sway_turn_left_rotate_pitch;
    float sway_turn_left_rotate_yaw;
    float sway_turn_left_rotate_roll;
    float sway_turn_right_translate_x;
    float sway_turn_right_translate_y;
    float sway_turn_right_translate_z;
    float sway_turn_right_rotate_pitch;
    float sway_turn_right_rotate_yaw;
    float sway_turn_right_rotate_roll;
    float sway_turn_up_translate_x;
    float sway_turn_up_translate_y;
    float sway_turn_up_translate_z;
    float sway_turn_up_rotate_pitch;
    float sway_turn_up_rotate_yaw;
    float sway_turn_up_rotate_roll;
    float sway_turn_down_translate_x;
    float sway_turn_down_translate_y;
    float sway_turn_down_translate_z;
    float sway_turn_down_rotate_pitch;
    float sway_turn_down_rotate_yaw;
    float sway_turn_down_rotate_roll;
};
static_assert(sizeof(Settings) == 0x1a0, "Sway settings size");

struct Modes
{
    Settings normal;
    Settings zoomed;
    bool enableZoomed;
};

struct KeyValues
{
    u8 pad[8];
    const char* text;
    const wchar_t* wide;
    union { int integer; float number; };
    u8 reserved[12];
    signed char type;
};

extern "C" char* CopyString(char*, const char*, size_t);
extern "C" __declspec(noalias) const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" __declspec(noalias) float GetFloat_140474A20(KeyValues*, const char*, float);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);

static FORCEINLINE int GetInt(KeyValues* kv, const char* key, int fallback)
{
    KeyValues* value = FindKey_1404744E0(kv, key, false);
    if (value)
    switch (value->type)
    {
    case 1: return atoi(value->text);
    case 3: return int(value->number);
    case 5: return _wtoi(value->wide);
    case 7: return 0;
    default: return value->integer;
    }
    return fallback;
}
}
using namespace WeaponSway;
static FORCEINLINE void Q_strncpy(char* dst, const char* src, int size)
{
    CopyString(dst, src, size);
    dst[size-1] = 0;
}

// @decomp va=0x140fcbbe0 symbol=WeaponSway_LoadSettings status=cleaned name=WeaponSway_LoadSettings subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void WeaponSway_LoadSettings(Modes* __restrict settings, KeyValues* __restrict kv)
{
    Q_strncpy(settings->normal.sway_rotate_attach, GetString_140474AE0(kv, "sway_rotate_attach", ""), 80);
    settings->normal.sway_rotate_attach_blend_time = GetFloat_140474A20(kv, "sway_rotate_attach_blend_time", 0.0f);
    settings->normal.sway_min_x = GetFloat_140474A20(kv, "sway_min_x", 0.0f);
    settings->normal.sway_min_y = GetFloat_140474A20(kv, "sway_min_y", 0.0f);
    settings->normal.sway_min_z = GetFloat_140474A20(kv, "sway_min_z", 0.0f);
    settings->normal.sway_max_x = GetFloat_140474A20(kv, "sway_max_x", 0.0f);
    settings->normal.sway_max_y = GetFloat_140474A20(kv, "sway_max_y", 0.0f);
    settings->normal.sway_max_z = GetFloat_140474A20(kv, "sway_max_z", 0.0f);
    settings->normal.sway_min_pitch = GetFloat_140474A20(kv, "sway_min_pitch", 0.0f);
    settings->normal.sway_min_yaw = GetFloat_140474A20(kv, "sway_min_yaw", 0.0f);
    settings->normal.sway_min_roll = GetFloat_140474A20(kv, "sway_min_roll", 0.0f);
    settings->normal.sway_max_pitch = GetFloat_140474A20(kv, "sway_max_pitch", 0.0f);
    settings->normal.sway_max_yaw = GetFloat_140474A20(kv, "sway_max_yaw", 0.0f);
    settings->normal.sway_max_roll = GetFloat_140474A20(kv, "sway_max_roll", 0.0f);
    settings->normal.sway_translate_gain = GetFloat_140474A20(kv, "sway_translate_gain", 12.0f);
    settings->normal.sway_rotate_gain = GetFloat_140474A20(kv, "sway_rotate_gain", 12.0f);
    settings->normal.bob_cycle_time = GetFloat_140474A20(kv, "bob_cycle_time", 0.0f);
    settings->normal.bob_min_speed = GetFloat_140474A20(kv, "bob_min_speed", 0.1f);
    settings->normal.bob_max_speed = GetFloat_140474A20(kv, "bob_max_speed", 0.2f);
    settings->normal.bob_vert_dist = GetFloat_140474A20(kv, "bob_vert_dist", 0.0f);
    settings->normal.bob_horz_dist = GetFloat_140474A20(kv, "bob_horz_dist", 0.0f);
    settings->normal.bob_pitch = GetFloat_140474A20(kv, "bob_pitch", 0.0f);
    settings->normal.bob_yaw = GetFloat_140474A20(kv, "bob_yaw", 0.0f);
    settings->normal.bob_roll = GetFloat_140474A20(kv, "bob_roll", 0.0f);
    settings->normal.bob_gain = GetFloat_140474A20(kv, "bob_gain", 12.0f);
    settings->normal.sway_move_forward_translate_x = GetFloat_140474A20(kv, "sway_move_forward_translate_x", 0.0f);
    settings->normal.sway_move_forward_translate_y = GetFloat_140474A20(kv, "sway_move_forward_translate_y", 0.0f);
    settings->normal.sway_move_forward_translate_z = GetFloat_140474A20(kv, "sway_move_forward_translate_z", 0.0f);
    settings->normal.sway_move_forward_rotate_pitch = GetFloat_140474A20(kv, "sway_move_forward_rotate_pitch", 0.0f);
    settings->normal.sway_move_forward_rotate_yaw = GetFloat_140474A20(kv, "sway_move_forward_rotate_yaw", 0.0f);
    settings->normal.sway_move_forward_rotate_roll = GetFloat_140474A20(kv, "sway_move_forward_rotate_roll", 0.0f);
    settings->normal.sway_move_back_translate_x = GetFloat_140474A20(kv, "sway_move_back_translate_x", 0.0f);
    settings->normal.sway_move_back_translate_y = GetFloat_140474A20(kv, "sway_move_back_translate_y", 0.0f);
    settings->normal.sway_move_back_translate_z = GetFloat_140474A20(kv, "sway_move_back_translate_z", 0.0f);
    settings->normal.sway_move_back_rotate_pitch = GetFloat_140474A20(kv, "sway_move_back_rotate_pitch", 0.0f);
    settings->normal.sway_move_back_rotate_yaw = GetFloat_140474A20(kv, "sway_move_back_rotate_yaw", 0.0f);
    settings->normal.sway_move_back_rotate_roll = GetFloat_140474A20(kv, "sway_move_back_rotate_roll", 0.0f);
    settings->normal.sway_move_left_translate_x = GetFloat_140474A20(kv, "sway_move_left_translate_x", 0.0f);
    settings->normal.sway_move_left_translate_y = GetFloat_140474A20(kv, "sway_move_left_translate_y", 0.0f);
    settings->normal.sway_move_left_translate_z = GetFloat_140474A20(kv, "sway_move_left_translate_z", 0.0f);
    settings->normal.sway_move_left_rotate_pitch = GetFloat_140474A20(kv, "sway_move_left_rotate_pitch", 0.0f);
    settings->normal.sway_move_left_rotate_yaw = GetFloat_140474A20(kv, "sway_move_left_rotate_yaw", 0.0f);
    settings->normal.sway_move_left_rotate_roll = GetFloat_140474A20(kv, "sway_move_left_rotate_roll", 0.0f);
    settings->normal.sway_move_right_translate_x = GetFloat_140474A20(kv, "sway_move_right_translate_x", 0.0f);
    settings->normal.sway_move_right_translate_y = GetFloat_140474A20(kv, "sway_move_right_translate_y", 0.0f);
    settings->normal.sway_move_right_translate_z = GetFloat_140474A20(kv, "sway_move_right_translate_z", 0.0f);
    settings->normal.sway_move_right_rotate_pitch = GetFloat_140474A20(kv, "sway_move_right_rotate_pitch", 0.0f);
    settings->normal.sway_move_right_rotate_yaw = GetFloat_140474A20(kv, "sway_move_right_rotate_yaw", 0.0f);
    settings->normal.sway_move_right_rotate_roll = GetFloat_140474A20(kv, "sway_move_right_rotate_roll", 0.0f);
    settings->normal.sway_move_up_translate_x = GetFloat_140474A20(kv, "sway_move_up_translate_x", 0.0f);
    settings->normal.sway_move_up_translate_y = GetFloat_140474A20(kv, "sway_move_up_translate_y", 0.0f);
    settings->normal.sway_move_up_translate_z = GetFloat_140474A20(kv, "sway_move_up_translate_z", 0.0f);
    settings->normal.sway_move_up_rotate_pitch = GetFloat_140474A20(kv, "sway_move_up_rotate_pitch", 0.0f);
    settings->normal.sway_move_up_rotate_yaw = GetFloat_140474A20(kv, "sway_move_up_rotate_yaw", 0.0f);
    settings->normal.sway_move_up_rotate_roll = GetFloat_140474A20(kv, "sway_move_up_rotate_roll", 0.0f);
    settings->normal.sway_move_down_translate_x = GetFloat_140474A20(kv, "sway_move_down_translate_x", 0.0f);
    settings->normal.sway_move_down_translate_y = GetFloat_140474A20(kv, "sway_move_down_translate_y", 0.0f);
    settings->normal.sway_move_down_translate_z = GetFloat_140474A20(kv, "sway_move_down_translate_z", 0.0f);
    settings->normal.sway_move_down_rotate_pitch = GetFloat_140474A20(kv, "sway_move_down_rotate_pitch", 0.0f);
    settings->normal.sway_move_down_rotate_yaw = GetFloat_140474A20(kv, "sway_move_down_rotate_yaw", 0.0f);
    settings->normal.sway_move_down_rotate_roll = GetFloat_140474A20(kv, "sway_move_down_rotate_roll", 0.0f);
    settings->normal.sway_turn_left_translate_x = GetFloat_140474A20(kv, "sway_turn_left_translate_x", 0.0f);
    settings->normal.sway_turn_left_translate_y = GetFloat_140474A20(kv, "sway_turn_left_translate_y", 0.0f);
    settings->normal.sway_turn_left_translate_z = GetFloat_140474A20(kv, "sway_turn_left_translate_z", 0.0f);
    settings->normal.sway_turn_left_rotate_pitch = GetFloat_140474A20(kv, "sway_turn_left_rotate_pitch", 0.0f);
    settings->normal.sway_turn_left_rotate_yaw = GetFloat_140474A20(kv, "sway_turn_left_rotate_yaw", 0.0f);
    settings->normal.sway_turn_left_rotate_roll = GetFloat_140474A20(kv, "sway_turn_left_rotate_roll", 0.0f);
    settings->normal.sway_turn_right_translate_x = GetFloat_140474A20(kv, "sway_turn_right_translate_x", 0.0f);
    settings->normal.sway_turn_right_translate_y = GetFloat_140474A20(kv, "sway_turn_right_translate_y", 0.0f);
    settings->normal.sway_turn_right_translate_z = GetFloat_140474A20(kv, "sway_turn_right_translate_z", 0.0f);
    settings->normal.sway_turn_right_rotate_pitch = GetFloat_140474A20(kv, "sway_turn_right_rotate_pitch", 0.0f);
    settings->normal.sway_turn_right_rotate_yaw = GetFloat_140474A20(kv, "sway_turn_right_rotate_yaw", 0.0f);
    settings->normal.sway_turn_right_rotate_roll = GetFloat_140474A20(kv, "sway_turn_right_rotate_roll", 0.0f);
    settings->normal.sway_turn_up_translate_x = GetFloat_140474A20(kv, "sway_turn_up_translate_x", 0.0f);
    settings->normal.sway_turn_up_translate_y = GetFloat_140474A20(kv, "sway_turn_up_translate_y", 0.0f);
    settings->normal.sway_turn_up_translate_z = GetFloat_140474A20(kv, "sway_turn_up_translate_z", 0.0f);
    settings->normal.sway_turn_up_rotate_pitch = GetFloat_140474A20(kv, "sway_turn_up_rotate_pitch", 0.0f);
    settings->normal.sway_turn_up_rotate_yaw = GetFloat_140474A20(kv, "sway_turn_up_rotate_yaw", 0.0f);
    settings->normal.sway_turn_up_rotate_roll = GetFloat_140474A20(kv, "sway_turn_up_rotate_roll", 0.0f);
    settings->normal.sway_turn_down_translate_x = GetFloat_140474A20(kv, "sway_turn_down_translate_x", 0.0f);
    settings->normal.sway_turn_down_translate_y = GetFloat_140474A20(kv, "sway_turn_down_translate_y", 0.0f);
    settings->normal.sway_turn_down_translate_z = GetFloat_140474A20(kv, "sway_turn_down_translate_z", 0.0f);
    settings->normal.sway_turn_down_rotate_pitch = GetFloat_140474A20(kv, "sway_turn_down_rotate_pitch", 0.0f);
    settings->normal.sway_turn_down_rotate_yaw = GetFloat_140474A20(kv, "sway_turn_down_rotate_yaw", 0.0f);
    settings->normal.sway_turn_down_rotate_roll = GetFloat_140474A20(kv, "sway_turn_down_rotate_roll", 0.0f);

    settings->enableZoomed = GetInt(kv, "sway_enable_zoomed", 1) != 0;

    Q_strncpy(settings->zoomed.sway_rotate_attach, GetString_140474AE0(kv, "sway_rotate_attach_zoomed", ""), 80);
    settings->zoomed.sway_rotate_attach_blend_time = GetFloat_140474A20(kv, "sway_rotate_attach_blend_time_zoomed", 0.0f);
    settings->zoomed.sway_min_x = GetFloat_140474A20(kv, "sway_min_x_zoomed", 0.0f);
    settings->zoomed.sway_min_y = GetFloat_140474A20(kv, "sway_min_y_zoomed", 0.0f);
    settings->zoomed.sway_min_z = GetFloat_140474A20(kv, "sway_min_z_zoomed", 0.0f);
    settings->zoomed.sway_max_x = GetFloat_140474A20(kv, "sway_max_x_zoomed", 0.0f);
    settings->zoomed.sway_max_y = GetFloat_140474A20(kv, "sway_max_y_zoomed", 0.0f);
    settings->zoomed.sway_max_z = GetFloat_140474A20(kv, "sway_max_z_zoomed", 0.0f);
    settings->zoomed.sway_min_pitch = GetFloat_140474A20(kv, "sway_min_pitch_zoomed", 0.0f);
    settings->zoomed.sway_min_yaw = GetFloat_140474A20(kv, "sway_min_yaw_zoomed", 0.0f);
    settings->zoomed.sway_min_roll = GetFloat_140474A20(kv, "sway_min_roll_zoomed", 0.0f);
    settings->zoomed.sway_max_pitch = GetFloat_140474A20(kv, "sway_max_pitch_zoomed", 0.0f);
    settings->zoomed.sway_max_yaw = GetFloat_140474A20(kv, "sway_max_yaw_zoomed", 0.0f);
    settings->zoomed.sway_max_roll = GetFloat_140474A20(kv, "sway_max_roll_zoomed", 0.0f);
    settings->zoomed.sway_translate_gain = GetFloat_140474A20(kv, "sway_translate_gain_zoomed", 24.0f);
    settings->zoomed.sway_rotate_gain = GetFloat_140474A20(kv, "sway_rotate_gain_zoomed", 24.0f);
    settings->zoomed.bob_cycle_time = GetFloat_140474A20(kv, "bob_cycle_time_zoomed", 0.0f);
    settings->zoomed.bob_min_speed = GetFloat_140474A20(kv, "bob_min_speed_zoomed", 0.1f);
    settings->zoomed.bob_max_speed = GetFloat_140474A20(kv, "bob_max_speed_zoomed", 0.2f);
    settings->zoomed.bob_vert_dist = GetFloat_140474A20(kv, "bob_vert_dist_zoomed", 0.0f);
    settings->zoomed.bob_horz_dist = GetFloat_140474A20(kv, "bob_horz_dist_zoomed", 0.0f);
    settings->zoomed.bob_pitch = GetFloat_140474A20(kv, "bob_pitch_zoomed", 0.0f);
    settings->zoomed.bob_yaw = GetFloat_140474A20(kv, "bob_yaw_zoomed", 0.0f);
    settings->zoomed.bob_roll = GetFloat_140474A20(kv, "bob_roll_zoomed", 0.0f);
    settings->zoomed.bob_gain = GetFloat_140474A20(kv, "bob_gain_zoomed", 12.0f);
    settings->zoomed.sway_move_forward_translate_x = GetFloat_140474A20(kv, "sway_move_forward_translate_x_zoomed", 0.0f);
    settings->zoomed.sway_move_forward_translate_y = GetFloat_140474A20(kv, "sway_move_forward_translate_y_zoomed", 0.0f);
    settings->zoomed.sway_move_forward_translate_z = GetFloat_140474A20(kv, "sway_move_forward_translate_z_zoomed", 0.0f);
    settings->zoomed.sway_move_forward_rotate_pitch = GetFloat_140474A20(kv, "sway_move_forward_rotate_pitch_zoomed", 0.0f);
    settings->zoomed.sway_move_forward_rotate_yaw = GetFloat_140474A20(kv, "sway_move_forward_rotate_yaw_zoomed", 0.0f);
    settings->zoomed.sway_move_forward_rotate_roll = GetFloat_140474A20(kv, "sway_move_forward_rotate_roll_zoomed", 0.0f);
    settings->zoomed.sway_move_back_translate_x = GetFloat_140474A20(kv, "sway_move_back_translate_x_zoomed", 0.0f);
    settings->zoomed.sway_move_back_translate_y = GetFloat_140474A20(kv, "sway_move_back_translate_y_zoomed", 0.0f);
    settings->zoomed.sway_move_back_translate_z = GetFloat_140474A20(kv, "sway_move_back_translate_z_zoomed", 0.0f);
    settings->zoomed.sway_move_back_rotate_pitch = GetFloat_140474A20(kv, "sway_move_back_rotate_pitch_zoomed", 0.0f);
    settings->zoomed.sway_move_back_rotate_yaw = GetFloat_140474A20(kv, "sway_move_back_rotate_yaw_zoomed", 0.0f);
    settings->zoomed.sway_move_back_rotate_roll = GetFloat_140474A20(kv, "sway_move_back_rotate_roll_zoomed", 0.0f);
    settings->zoomed.sway_move_left_translate_x = GetFloat_140474A20(kv, "sway_move_left_translate_x_zoomed", 0.0f);
    settings->zoomed.sway_move_left_translate_y = GetFloat_140474A20(kv, "sway_move_left_translate_y_zoomed", 0.0f);
    settings->zoomed.sway_move_left_translate_z = GetFloat_140474A20(kv, "sway_move_left_translate_z_zoomed", 0.0f);
    settings->zoomed.sway_move_left_rotate_pitch = GetFloat_140474A20(kv, "sway_move_left_rotate_pitch_zoomed", 0.0f);
    settings->zoomed.sway_move_left_rotate_yaw = GetFloat_140474A20(kv, "sway_move_left_rotate_yaw_zoomed", 0.0f);
    settings->zoomed.sway_move_left_rotate_roll = GetFloat_140474A20(kv, "sway_move_left_rotate_roll_zoomed", 0.0f);
    settings->zoomed.sway_move_right_translate_x = GetFloat_140474A20(kv, "sway_move_right_translate_x_zoomed", 0.0f);
    settings->zoomed.sway_move_right_translate_y = GetFloat_140474A20(kv, "sway_move_right_translate_y_zoomed", 0.0f);
    settings->zoomed.sway_move_right_translate_z = GetFloat_140474A20(kv, "sway_move_right_translate_z_zoomed", 0.0f);
    settings->zoomed.sway_move_right_rotate_pitch = GetFloat_140474A20(kv, "sway_move_right_rotate_pitch_zoomed", 0.0f);
    settings->zoomed.sway_move_right_rotate_yaw = GetFloat_140474A20(kv, "sway_move_right_rotate_yaw_zoomed", 0.0f);
    settings->zoomed.sway_move_right_rotate_roll = GetFloat_140474A20(kv, "sway_move_right_rotate_roll_zoomed", 0.0f);
    settings->zoomed.sway_move_up_translate_x = GetFloat_140474A20(kv, "sway_move_up_translate_x_zoomed", 0.0f);
    settings->zoomed.sway_move_up_translate_y = GetFloat_140474A20(kv, "sway_move_up_translate_y_zoomed", 0.0f);
    settings->zoomed.sway_move_up_translate_z = GetFloat_140474A20(kv, "sway_move_up_translate_z_zoomed", 0.0f);
    settings->zoomed.sway_move_up_rotate_pitch = GetFloat_140474A20(kv, "sway_move_up_rotate_pitch_zoomed", 0.0f);
    settings->zoomed.sway_move_up_rotate_yaw = GetFloat_140474A20(kv, "sway_move_up_rotate_yaw_zoomed", 0.0f);
    settings->zoomed.sway_move_up_rotate_roll = GetFloat_140474A20(kv, "sway_move_up_rotate_roll_zoomed", 0.0f);
    settings->zoomed.sway_move_down_translate_x = GetFloat_140474A20(kv, "sway_move_down_translate_x_zoomed", 0.0f);
    settings->zoomed.sway_move_down_translate_y = GetFloat_140474A20(kv, "sway_move_down_translate_y_zoomed", 0.0f);
    settings->zoomed.sway_move_down_translate_z = GetFloat_140474A20(kv, "sway_move_down_translate_z_zoomed", 0.0f);
    settings->zoomed.sway_move_down_rotate_pitch = GetFloat_140474A20(kv, "sway_move_down_rotate_pitch_zoomed", 0.0f);
    settings->zoomed.sway_move_down_rotate_yaw = GetFloat_140474A20(kv, "sway_move_down_rotate_yaw_zoomed", 0.0f);
    settings->zoomed.sway_move_down_rotate_roll = GetFloat_140474A20(kv, "sway_move_down_rotate_roll_zoomed", 0.0f);
    settings->zoomed.sway_turn_left_translate_x = GetFloat_140474A20(kv, "sway_turn_left_translate_x_zoomed", 0.0f);
    settings->zoomed.sway_turn_left_translate_y = GetFloat_140474A20(kv, "sway_turn_left_translate_y_zoomed", 0.0f);
    settings->zoomed.sway_turn_left_translate_z = GetFloat_140474A20(kv, "sway_turn_left_translate_z_zoomed", 0.0f);
    settings->zoomed.sway_turn_left_rotate_pitch = GetFloat_140474A20(kv, "sway_turn_left_rotate_pitch_zoomed", 0.0f);
    settings->zoomed.sway_turn_left_rotate_yaw = GetFloat_140474A20(kv, "sway_turn_left_rotate_yaw_zoomed", 0.0f);
    settings->zoomed.sway_turn_left_rotate_roll = GetFloat_140474A20(kv, "sway_turn_left_rotate_roll_zoomed", 0.0f);
    settings->zoomed.sway_turn_right_translate_x = GetFloat_140474A20(kv, "sway_turn_right_translate_x_zoomed", 0.0f);
    settings->zoomed.sway_turn_right_translate_y = GetFloat_140474A20(kv, "sway_turn_right_translate_y_zoomed", 0.0f);
    settings->zoomed.sway_turn_right_translate_z = GetFloat_140474A20(kv, "sway_turn_right_translate_z_zoomed", 0.0f);
    settings->zoomed.sway_turn_right_rotate_pitch = GetFloat_140474A20(kv, "sway_turn_right_rotate_pitch_zoomed", 0.0f);
    settings->zoomed.sway_turn_right_rotate_yaw = GetFloat_140474A20(kv, "sway_turn_right_rotate_yaw_zoomed", 0.0f);
    settings->zoomed.sway_turn_right_rotate_roll = GetFloat_140474A20(kv, "sway_turn_right_rotate_roll_zoomed", 0.0f);
    settings->zoomed.sway_turn_up_translate_x = GetFloat_140474A20(kv, "sway_turn_up_translate_x_zoomed", 0.0f);
    settings->zoomed.sway_turn_up_translate_y = GetFloat_140474A20(kv, "sway_turn_up_translate_y_zoomed", 0.0f);
    settings->zoomed.sway_turn_up_translate_z = GetFloat_140474A20(kv, "sway_turn_up_translate_z_zoomed", 0.0f);
    settings->zoomed.sway_turn_up_rotate_pitch = GetFloat_140474A20(kv, "sway_turn_up_rotate_pitch_zoomed", 0.0f);
    settings->zoomed.sway_turn_up_rotate_yaw = GetFloat_140474A20(kv, "sway_turn_up_rotate_yaw_zoomed", 0.0f);
    settings->zoomed.sway_turn_up_rotate_roll = GetFloat_140474A20(kv, "sway_turn_up_rotate_roll_zoomed", 0.0f);
    settings->zoomed.sway_turn_down_translate_x = GetFloat_140474A20(kv, "sway_turn_down_translate_x_zoomed", 0.0f);
    settings->zoomed.sway_turn_down_translate_y = GetFloat_140474A20(kv, "sway_turn_down_translate_y_zoomed", 0.0f);
    settings->zoomed.sway_turn_down_translate_z = GetFloat_140474A20(kv, "sway_turn_down_translate_z_zoomed", 0.0f);
    settings->zoomed.sway_turn_down_rotate_pitch = GetFloat_140474A20(kv, "sway_turn_down_rotate_pitch_zoomed", 0.0f);
    settings->zoomed.sway_turn_down_rotate_yaw = GetFloat_140474A20(kv, "sway_turn_down_rotate_yaw_zoomed", 0.0f);
    settings->zoomed.sway_turn_down_rotate_roll = GetFloat_140474A20(kv, "sway_turn_down_rotate_roll_zoomed", 0.0f);
}
