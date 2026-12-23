/* C166/C167 assembler. Register and immediate spelling select the form,
   and a relative branch wraps inside its 64 KB segment. */
#ifndef C166CC_ASM_H
#define C166CC_ASM_H

#include <stddef.h>

/* Assemble source into the concatenation of its chunks in address order.
   *out is malloc'd. Returns 0, or -1 and a message in err. */
int c166_assemble(const char *src, int org,
                  unsigned char **out, int *len,
                  char *err, size_t errcap);

/* One instruction. names/addrs are an optional label map (parallel arrays).
   Returns the byte count, or -1 and a message in err. */
int c166_assemble_one(const char *text, int off, int extr,
                      const char *const *names, const int *addrs, int nsym,
                      unsigned char *out, int outcap,
                      char *err, size_t errcap);

void c166_free(void *p);

/* The address of an SFR or ESFR by name (C167CR table), case-insensitive. Returns 1 if known. */
int c166_sfr_addr(const char *name, long *addr);

#endif
