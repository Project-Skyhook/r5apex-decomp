#include "tier0/platform.h"
#include <utility>

// ---------------------------------------------------------------------------
// Source Engine client state helper: bulk field copy between client state structs.
// ---------------------------------------------------------------------------

struct ClientGlobals
{
    u8 unknown[0x10];
    u32 field10;
};

extern ClientGlobals* g_clientGlobals; // 0x14171f448

struct ClientStatePair
{
    u32 first, second;
};

struct ClientState
{
    u8 base[0x1b8];
    u32 values[48];
    u32 left[8], right[8];
    ClientStatePair pairs[6];
    u32 field2E8, field2EC;
    u32 fields[4];
    ClientStatePair extra;
    u32 tail[7];
    u8 gap[0x5c];
    u8 flag;
    u32 last[2];
};

// Preserve scalar access order instead of letting MSVC form a vectorized copy.
template<size_t... I>
static DECOMP_FORCEINLINE void CopyWords(volatile u32* dst, const volatile u32* src, std::index_sequence<I...>*)
{
    int unused[] = { (dst[I] = src[I], 0)... };
}

template<size_t... I>
static DECOMP_FORCEINLINE void CopySides(ClientState* dst, const ClientState* src, std::index_sequence<I...>*)
{
    int unused[] = { (dst->left[I] = src->left[I], dst->right[I] = src->right[I], 0)... };
}

// @decomp va=0x140611990 symbol=ClientState_CopyFields status=cleaned name=ClientState_CopyFields subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientState_CopyFields(ClientState* dst, const ClientState* src)
{
    CopyWords(dst->values, src->values, static_cast<std::make_index_sequence<48>*>(nullptr));
    CopySides(dst, src, static_cast<std::make_index_sequence<8>*>(nullptr));
    dst->pairs[0].first = src->pairs[0].first;
    dst->pairs[1].first = src->pairs[1].first;
    dst->pairs[2].first = src->pairs[2].first;
    dst->pairs[3].first = src->pairs[3].first;
    dst->pairs[4].first = src->pairs[4].first;
    dst->pairs[5].first = src->pairs[5].first;
    dst->extra.first = src->extra.first;
    dst->pairs[0].second = src->pairs[0].second;
    dst->pairs[1].second = src->pairs[1].second;
    dst->pairs[2].second = src->pairs[2].second;
    dst->pairs[3].second = src->pairs[3].second;
    dst->pairs[4].second = src->pairs[4].second;
    dst->pairs[5].second = src->pairs[5].second;
    dst->extra.second = src->extra.second;
    dst->field2E8 = src->field2E8;
    dst->field2EC = g_clientGlobals->field10;
    CopyWords(dst->fields, src->fields, static_cast<std::make_index_sequence<4>*>(nullptr));
    CopyWords(dst->tail, src->tail, static_cast<std::make_index_sequence<7>*>(nullptr));
    dst->flag = src->flag;
    dst->last[0] = src->last[0];
    dst->last[1] = src->last[1];
}
