// The ANY type implementation for C.
// Uses simple void pointer logic.

#ifndef ANY_H
#define ANY_H

#ifndef NULL
#define NULL ((void *)0)
#endif
#ifndef bool
typedef unsigned char bool;
#define true 1
#define false 0
#define bool_fmt(value) ((value) ? "true" : "false")
#endif

typedef struct {
	void *ptr;
} any;

#define nil ((any){ .ptr = NULL })
#define as_any(v) ((any){ .ptr = (void *)&(v) })

static inline bool any_is_nil(any o) {
	return o.ptr == NULL;
}

static inline bool any_exists(any o) {
	return o.ptr != NULL;
}

#define any_cast(type, o) *(type *)(o).ptr
#define any_cast_or(type, o, def) ((o).ptr == NULL ? (def) : *(type *)(o).ptr)

#endif
