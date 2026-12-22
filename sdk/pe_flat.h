/* Flat form of a Model / Animation: what crosses the add-on's border. Little-endian. */
#ifndef FLAT_H
#define FLAT_H
#include <stdlib.h>
#include <string.h>
#include "pe_imp.h"
typedef struct { uint8_t *b; size_t n, cap; int bad; } Out;
static inline void put(Out *o, const void *p, size_t n) {
    if (o->bad || !n) return;
    if (o->n + n > o->cap) {
        size_t c = o->cap ? o->cap * 2 : 65536;
        while (c < o->n + n) c *= 2;
        uint8_t *b = realloc(o->b, c);
        if (!b) { o->bad = 1; return; }
        o->b = b, o->cap = c;
    }
    memcpy(o->b + o->n, p, n), o->n += n;
}
static inline void p32(Out *o, uint32_t v) { put(o, &v, 4); }
static inline void flat_model(Out *o, const PeImpModel *m) {
    p32(o, m->bones), put(o, m->parent, 2u * m->bones), put(o, m->rel, 12u * m->bones), put(o, m->pos, 12u * m->bones);
    p32(o, m->parts);
    for (uint32_t i = 0; i < m->parts; i++) {
        const PeImpPart *p = &m->part[i];
        const uint32_t skin = (p->tri_skin ? 1u : 0) | (p->quad_skin ? 2u : 0);
        p32(o, p->tris), p32(o, p->quads), p32(o, skin);
        put(o, p->tri, p->tris * sizeof *p->tri), put(o, p->quad, p->quads * sizeof *p->quad);
        if (skin & 1) put(o, p->tri_skin, 8u * p->tris);
        if (skin & 2) put(o, p->quad_skin, 8u * p->quads);
    }
    p32(o, m->pal_rows), put(o, m->pal, 512u * m->pal_rows), p32(o, m->w), p32(o, m->h), put(o, m->image, (size_t)m->w * m->h);
}
static inline void flat_anim(Out *o, const PeImpAnimation *a) {
    p32(o, a->bones), p32(o, a->fps), p32(o, a->moves);
    for (uint32_t i = 0; i < a->moves; i++) {
        const PeImpMove *m = &a->move[i];
        p32(o, m->frames), p32(o, m->speed != NULL);
        put(o, m->data, (size_t)m->frames * (3 + 3 * a->bones) * 2), put(o, m->event, 2u * m->frames);
        if (m->speed) put(o, m->speed, 6u * m->frames);
    }
}
#endif
