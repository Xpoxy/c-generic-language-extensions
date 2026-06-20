#include <stddef.h>
#include <stdlib.h>

#define VECTOR_DEFINITION(type, name) typedef struct { \
	size_t length; \
	size_t capacity; \
	type contents[]; \
} name; \
\
static inline size_t name##_element_size() { \
	return sizeof(type); \
}\
\
static inline name *name##_alloc(size_t capacity) { \
	name *vec = malloc(sizeof(name) + capacity * sizeof(type)); \
	if (vec != NULL) { \
		vec->capacity = capacity; \
	} \
	return vec; \
}\
\
static inline name *name##_realloc(name *vec, size_t capacity) { \
	name *n_vec = realloc(vec, sizeof(name) + capacity * sizeof(type)); \
	if (n_vec != NULL) { \
		n_vec->capacity = capacity; \
	} \
	return n_vec; \
}\
\
static inline name *name##_expand(name *vec) { \
	size_t capacity = 2 * vec->capacity; \
	if (capacity < 1) { \
		capacity = 4; \
	} \
	name *n_vec = realloc(vec, sizeof(name) + capacity * sizeof(type)); \
	if (n_vec != NULL) { \
		n_vec->capacity = capacity; \
	} \
	return n_vec; \
}\
\
static inline name *name##_new_empty() { \
	name *vec = name##_alloc(0); \
	return vec; \
}\
\
static inline name *name##_from_array(type *array, size_t capacity) { \
	name *vec = name##_alloc(capacity); \
	for (size_t i = 0; i < capacity; i++) { \
		vec->contents[i] = array[i]; \
	} \
	vec->length = capacity; \
	return vec; \
}\
\
static inline size_t name##_space_left(name *vec) { \
	return vec->capacity - vec->length; \
}\
\
static inline name *name##_push(name *vec, type value) { \
	if (name##_space_left(vec) <= 0) { \
		vec = name##_expand(vec); \
		if (vec == NULL) { \
			return NULL; \
		} \
	} \
	vec->contents[vec->length] = value; \
	vec->length++; \
	return vec; \
}\
\
static inline name *name##_push_array( \
	name *vec, \
	type *array, \
	size_t added_capacity \
) { \
	const size_t old_capacity = vec->capacity; \
	const size_t new_capacity = vec->capacity + added_capacity; \
	if (new_capacity > vec->capacity) { \
		vec = name##_expand(vec); \
		if (vec == NULL) { \
			return NULL; \
		} \
	} \
	for (size_t i = 0; i < added_capacity; i++) { \
		vec->contents[old_capacity + i] = array[i]; \
	} \
	vec->length += added_capacity; \
	return vec; \
}

VECTOR_DEFINITION(unsigned char, uchar_vec);
VECTOR_DEFINITION(signed char, char_vec);
VECTOR_DEFINITION(unsigned short, ushort_vec);
VECTOR_DEFINITION(signed short, short_vec);
VECTOR_DEFINITION(unsigned int, uint_vec);
VECTOR_DEFINITION(signed int, int_vec);
VECTOR_DEFINITION(unsigned long, ulong_vec);
VECTOR_DEFINITION(signed long, long_vec);
VECTOR_DEFINITION(unsigned long long, ulong_long_vec);
VECTOR_DEFINITION(signed long long, long_long_vec);

VECTOR_DEFINITION(size_t, size_vec);

VECTOR_DEFINITION(float, float_vec);
VECTOR_DEFINITION(double, double_vec);

//#define VECTOR_DEBUG
#ifdef VECTOR_DEBUG
#include <stdio.h>
#include <time.h>

void print_int_vec(int_vec *vec) {
	const size_t cap = vec->capacity - 1;
	printf("(len: %ld capacity: %ld) { ", vec->length, cap + 1);
	for (size_t i = 0; i < cap; i++) {
		printf("%d, ", vec->contents[i]);
	}
	printf("%d }", vec->contents[cap]);
}

int main() {
	const int times = 1000000000;

	clock_t push_start = clock();
	int_vec *ivec = int_vec_new_empty();
	for (size_t i = 0; i < times; i++) {
		ivec = int_vec_push(ivec, i);
	}
	clock_t push_end = clock();
	printf(
		"Pushing %d times from empty took %ld ticks\n",
		times,
		push_end - push_start
	);
	printf(
		"And that introduced %ld element overhead for the vector.\n",
		int_vec_space_left(ivec)
	);

	clock_t capacity_start = clock();
	int_vec *ivec2 = int_vec_alloc(times);
	for (size_t i = 0; i < times; i++) {
		ivec2 = int_vec_push(ivec2, i);
	}
	clock_t capacity_end = clock();
	printf(
		"Pushing %d times from initial capacity took %ld ticks\n",
		times,
		capacity_end - capacity_start
	);
	printf(
		"And that introduced %ld element overhead for the vector.\n",
		int_vec_space_left(ivec2)
	);

	return 0;
}
#endif
