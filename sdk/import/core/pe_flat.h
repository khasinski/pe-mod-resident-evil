/* Flat form of a Model / Animation: what crosses the add-on's border. Little-endian. */
#ifndef FLAT_H
#define FLAT_H
#include <stdlib.h>
#include <string.h>
#include "pe_imp.h"
#include "pe_imp_logic.h"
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
static inline void flat_sound(Out *o, const PeImpSound *s) { p32(o, s->rate), p32(o, s->frames), put(o, s->pcm, 2u * (size_t)s->frames); }
static inline void flat_song(Out *o, const PeImpSong *s) {
    p32(o, s->format), p32(o, s->seq_size[0]), p32(o, s->seq_size[1]), p32(o, s->instrument_size), p32(o, s->sample_size);
    put(o, s->payload, (size_t)s->seq_size[0] + s->seq_size[1] + s->instrument_size + s->sample_size);
}
static inline void flat_pictures(Out *o, const PeImpImageSet *s) {
    size_t bytes = 0;
    p32(o, s->format), p32(o, s->width), p32(o, s->height), p32(o, s->count);
    put(o, s->size, 4u * s->count), put(o, s->extra, 4u * s->count);
    for (uint32_t i = 0; i < s->count; i++) bytes += (size_t)s->size[i] + s->extra[i];
    put(o, s->payload, bytes);
}
/* room logic, door scenes, item tables and pictures */
static inline void flat_records(Out *o, const PeImpRoomLogic *l) {
    p32(o, l->game), p32(o, l->player), p32(o, l->stage), p32(o, l->room), put(o, l->payload, l->size);
}
#endif
