#pragma once
#include "networksystem/polygon_indices.h"
#include <intrin.h>

extern "C" s32 SimdBatch_Transform_1402FEF50(const __m128* matrix, void* transform, void* polygon,
    PolygonDraw::IndexBuffer* __restrict dst, PolygonDraw::Project check);
