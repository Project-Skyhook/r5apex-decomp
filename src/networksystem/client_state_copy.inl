{
    // Retain the destination storage when copying the state header.
    auto* __restrict a = dst->a;
    auto* __restrict b = dst->b;
    auto* __restrict c = dst->c;
    auto* __restrict d = dst->d;
    auto* __restrict e = dst->e;
    auto* __restrict f = dst->f;
    auto* __restrict g = dst->g;

    *dst = *src;
    if (src->a) *a = *src->a;
    if (src->b) *b = *src->b;
    Block<152>::Copy(c, src->c);
    Block<416>::Copy(d, src->d);
    Block<40>::Copy(f, src->f);
    Block<20>::Copy(e, src->e);
    Block<204>::Copy(g, src->g);

    dst->a = a;
    dst->b = b;
    dst->c = c;
    dst->d = d;
    dst->e = e;
    dst->f = f;
    dst->g = g;
}
