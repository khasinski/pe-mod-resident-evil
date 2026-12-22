/* The importer's files save and load items here; an add-on has no files (the tests do). */
#ifndef PE_FILE_IO_H
#define PE_FILE_IO_H
#include <stdio.h>
static inline FILE *pe_file_open(const char *path, const char *mode) {
#ifdef __wasm__
    (void)path, (void)mode;
    return NULL;
#else
    return fopen(path, mode);
#endif
}
#endif
