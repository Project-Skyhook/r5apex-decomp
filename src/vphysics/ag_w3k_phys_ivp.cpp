// vphysics / ivp: compact surface scaling and option buffer formatting.
#include "tier0/platform.h"

namespace IVPW3K {

struct IVP_Compact_Triangle {
    u32 flags;
    u16 v0;
    u16 pad6;
    u32 v1;
    u32 v2;
};

struct IVP_Compact_Ledge {
    s32 c_point_offset;
    s32 pad4;
    s32 pad8;
    s16 n_triangles;
    s16 padE;
    IVP_Compact_Triangle triangles[1];
};

struct IVP_Compact_Ledgetree_Node {
    s32 offset_right_node;
    s32 offset_compact_ledge;
    float center[3];
    float radius;
};

extern "C" {
u64 __cdecl strlen(const char* s);
#pragma intrinsic(strlen)
void __fastcall IVP_ScalePoint_140588c50_w3kivp(void* pt, float factor, void* hash);
extern char g_qh_options_14d410f5c_w3kivp[512];
extern s32 g_qh_option_len_14d41115c_w3kivp;
int __cdecl sprintf_1401dbd00_w3kivp(char* buf, const char* fmt, ...);
char* __fastcall strncat_1411c1a80_w3kivp(char* dst, const char* src, u64 count);
}

} // namespace IVPW3K

using namespace IVPW3K;

// @decomp va=0x140588ce0 size=328 status=cleaned symbol=IVP_ScaleLedgetree_w3k
extern "C" DECOMP_NOINLINE void IVP_ScaleLedgetree_w3k(IVP_Compact_Ledgetree_Node* node, float factor, void* hash) {
    if (node->offset_right_node != 0) {
        IVP_ScaleLedgetree_w3k(
            reinterpret_cast<IVP_Compact_Ledgetree_Node*>(
                reinterpret_cast<char*>(node) + 0x1c),
            factor, hash);
        IVP_ScaleLedgetree_w3k(
            reinterpret_cast<IVP_Compact_Ledgetree_Node*>(
                reinterpret_cast<char*>(node) + node->offset_right_node),
            factor, hash);
    }

    if (node->offset_compact_ledge != 0) {
        IVP_Compact_Ledge* ledge = reinterpret_cast<IVP_Compact_Ledge*>(
            reinterpret_cast<char*>(node) + node->offset_compact_ledge);
        if (ledge) {
            char* pts = reinterpret_cast<char*>(ledge) + ledge->c_point_offset;
            for (s32 i = 0; i < ledge->n_triangles; i++) {
                IVP_Compact_Triangle* tri = &ledge->triangles[i];
                u16 idx0 = tri->v0;
                u32 idx1 = tri->v1;
                u32 idx2 = tri->v2;
                IVP_ScalePoint_140588c50_w3kivp(pts + (static_cast<u64>(idx0) << 4), factor, hash);
                IVP_ScalePoint_140588c50_w3kivp(pts + (static_cast<u64>(static_cast<u16>(idx1)) << 4), factor, hash);
                IVP_ScalePoint_140588c50_w3kivp(pts + (static_cast<u64>(static_cast<u16>(idx2)) << 4), factor, hash);
            }
        }
    }

    node->center[0] *= factor;
    node->center[1] *= factor;
    node->center[2] *= factor;
    node->radius *= factor;
}

// @decomp va=0x140567220 size=332 status=cleaned symbol=qh_option_w3k
extern "C" DECOMP_NOINLINE void qh_option_w3k(const char* option, s32* i, double* r) {
    char buf[200];
    sprintf_1401dbd00_w3kivp(buf, "  %s", option);
    if (i) {
        sprintf_1401dbd00_w3kivp(buf + (buf[0] ? static_cast<s32>(strlen(buf)) : 0), " %d", *i);
    }
    if (r) {
        sprintf_1401dbd00_w3kivp(buf + (buf[0] ? static_cast<s32>(strlen(buf)) : 0), " %2.2g", *r);
    }
    s32 len = buf[0] ? static_cast<s32>(strlen(buf)) : 0;
    g_qh_option_len_14d41115c_w3kivp += len;
    s32 maxlen = 0x1ff - len;
    if (maxlen < 0) maxlen = 0;
    if (g_qh_option_len_14d41115c_w3kivp >= 80 && maxlen > 0) {
        g_qh_option_len_14d41115c_w3kivp = len;
        strncat_1411c1a80_w3kivp(g_qh_options_14d410f5c_w3kivp, "\n", static_cast<u64>(maxlen));
        maxlen--;
    }
    strncat_1411c1a80_w3kivp(g_qh_options_14d410f5c_w3kivp, buf, static_cast<u64>(maxlen));
}
