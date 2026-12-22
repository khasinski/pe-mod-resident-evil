/* The readers the tests call, taken from the add-on: loaded before main, found by game, platform and format. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "pe_imp.h"
#include "pe_imp_addon.h"
#include "pe_imp_internal.h"

#define READER(name) extern const PeImpReader native_##name; PeImpReader name;
#include "readers.inc"
#undef READER
static const struct { const char *name; const PeImpReader *native; PeImpReader *out; } k_reader[] = {
#define READER(name) {#name, &native_##name, &name},
#include "readers.inc"
};

__attribute__((constructor)) static void through_addon(void) {
    PeImpAddonInfo info;
    char why[200] = "";
    const char *file = getenv("PE_ADDON");
    if (!file || pe_imp_addon_load(file, &info, why, sizeof why)) { fprintf(stderr, "PE_ADDON %s: %s\n", file ? file : "not set", why); exit(1); }
    for (size_t k = 0; k < sizeof k_reader / sizeof *k_reader; k++) {
        for (int i = 0; i < pe_imp_readers(); i++) {
            const PeImpReader *r = pe_imp_reader(i), *n = k_reader[k].native;
            if (!strcmp(r->game, n->game) && !strcmp(r->platform, n->platform) && !strcmp(r->format, n->format)) *k_reader[k].out = *r;
        }
        if (!k_reader[k].out->game) { fprintf(stderr, "%s is not in the add-on\n", k_reader[k].name); exit(1); }
        k_reader[k].out->version -= 1000;                          /* as the reader itself numbers it */
    }
    pe_imp_registry_reset();                                         /* a test registers what it wants */
}
