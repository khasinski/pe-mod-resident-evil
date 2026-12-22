/* The importer's own checks and frees (parasite-eve-pc, mods/import/core), so a reader decides here as
 * it does in the game. The game checks everything again on its side. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "pe_imp.h"

static int fail(char *why, size_t n, const char *fmt, long a, long b) {
    if (why) snprintf(why, n, fmt, a, b);
    return -1;
}

void pe_imp_model_free(PeImpModel *m) {
    if (!m) return;
    if (m->part)
        for (uint32_t p = 0; p < m->parts; p++)
            free(m->part[p].tri), free(m->part[p].quad), free(m->part[p].tri_skin), free(m->part[p].quad_skin);
    free(m->parent), free(m->rel), free(m->pos), free(m->part), free(m->pal), free(m->image);
    memset(m, 0, sizeof *m);
}

int pe_imp_model_check(const PeImpModel *m, char *why, size_t n) {
    if (!m->bones || m->bones > PE_IMP_MODEL_BONES_MAX) return fail(why, n, "model: %ld bones", (long)m->bones, 0);
    if (m->parts > PE_IMP_MODEL_PARTS_MAX) return fail(why, n, "model: %ld parts", (long)m->parts, 0);
    if (!m->parent || !m->rel || !m->pos || (m->parts && !m->part)) return fail(why, n, "model: missing arrays", 0, 0);
    for (uint32_t i = 0; i < m->bones; i++) {
        int p = m->parent[i];
        if (p != -1 && (p < 0 || (uint32_t)p >= m->bones || (uint32_t)p == i))
            return fail(why, n, "model: bone %ld has parent %ld", (long)i, p);
        uint32_t b = i, steps = 0;                    /* every chain ends at a root */
        while (m->parent[b] != -1) {
            b = (uint32_t)m->parent[b];
            if (++steps > m->bones) return fail(why, n, "model: bone %ld's chain loops", (long)i, 0);
        }
    }
    uint32_t faces = 0;
    for (uint32_t p = 0; p < m->parts; p++) {
        const PeImpPart *pt = &m->part[p];
        if ((pt->tris && !pt->tri) || (pt->quads && !pt->quad)) return fail(why, n, "model: part %ld has no faces", (long)p, 0);
        faces += pt->tris + pt->quads;
        if ((pt->tri_skin || pt->quad_skin) && ((pt->tris && !pt->tri_skin) || (pt->quads && !pt->quad_skin)))
            return fail(why, n, "model: part %ld is half skinned", (long)p, 0);
        for (uint32_t i = 0; i < pt->tris + pt->quads && (pt->tri_skin || pt->quad_skin); i++) {
            const uint8_t (*c)[2] = i < pt->tris ? pt->tri_skin[i] : pt->quad_skin[i - pt->tris];
            for (int k = 0; k < (i < pt->tris ? 3 : 4); k++)
                if (c[k][0] >= m->bones || (c[k][1] != PE_IMP_NO_BONE && c[k][1] >= m->bones))
                    return fail(why, n, "model: part %ld follows bone %ld", (long)p, c[k][0] >= m->bones ? c[k][0] : c[k][1]);
        }
        if (faces > PE_IMP_MODEL_FACES_MAX) return fail(why, n, "model: more than %ld faces", PE_IMP_MODEL_FACES_MAX, 0);
    }
    if (!m->w || !m->h || m->w > 1024 || m->h > 1024 || !m->image) return fail(why, n, "model: image %ldx%ld", (long)m->w, (long)m->h);
    if (!m->pal_rows || m->pal_rows > 256 || !m->pal) return fail(why, n, "model: %ld palettes", (long)m->pal_rows, 0);
    return 0;
}

void pe_imp_animation_free(PeImpAnimation *a) {
    if (!a) return;
    if (a->move)
        for (uint32_t i = 0; i < a->moves; i++) free(a->move[i].data), free(a->move[i].event), free(a->move[i].speed);
    free(a->move);
    memset(a, 0, sizeof *a);
}

int pe_imp_animation_check(const PeImpAnimation *a, char *why, size_t n) {
    if (!a->bones || a->bones > PE_IMP_MODEL_BONES_MAX) return fail(why, n, "animation: %ld bones", (long)a->bones, 0);
    if (!a->fps || a->fps > 120) return fail(why, n, "animation: %ld frames a second", (long)a->fps, 0);
    if (!a->moves || a->moves > PE_IMP_ANIM_MOVES_MAX || !a->move) return fail(why, n, "animation: %ld moves", (long)a->moves, 0);
    for (uint32_t i = 0; i < a->moves; i++) {
        const PeImpMove *m = &a->move[i];
        if (m->frames > PE_IMP_ANIM_FRAMES_MAX) return fail(why, n, "animation: move %ld has %ld frames", (long)i, (long)m->frames);
        if (m->frames && (!m->data || !m->event)) return fail(why, n, "animation: move %ld has no frames", (long)i, 0);
    }
    return 0;
}

