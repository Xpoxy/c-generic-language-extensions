// string.h
#include <stdlib.h>

typedef struct {
	size_t capacity;
	size_t length;
	char contents[];
} string;

static inline string *string_alloc(
	size_t capacity
) {
	string *str = malloc(sizeof(string) + capacity);
	if (str != NULL) {
		str->capacity = capacity;
	}
	return str;
}

static inline string *string_realloc(
	string *str,
	size_t capacity
) {
	string *new = realloc(str, sizeof(string) + capacity);
	if (new != NULL) {
		new->capacity = capacity;
	}
	return new;
}

static inline void string_read_stream(
	string *str,
	char *copy
) {
	size_t i = 0;
	while (*copy != '\0' && i < str->capacity) {
		str->contents[i] = *copy;
		copy++;
		i++;
	}
	str->length = i;
}

#ifndef max

#define max(a, b) ({         \
	__typeof__(a) _a = (a);  \
	__typeof__(b) _b = (b);  \
	_a > _b ? _a : _b;       \
})

#endif

static inline void string_read_stream_from(
	string *str,
	char *copy,
	size_t start
) {
	size_t i = start;
	while (*copy != '\0' && i < str->capacity) {
		str->contents[i] = *copy;
		copy++;
		i++;
	}
	const size_t starting_len = str->length;
	str->length = max(starting_len, i);
}

static inline string *string_new_empty() {
	string *str = string_alloc(0);

	return str;
}

static inline string *string_from_cstr(char *copy) {
	size_t capacity = 0;
	while (*(copy + capacity) != '\0') {
		capacity++;
	}

	string *str = string_alloc(capacity);
	string_read_stream(str, copy);

	return str;
}

static inline string *string_from_cstr_capacity(
	char *copy,
	size_t capacity
) {
	string *str = string_alloc(capacity);
	string_read_stream(str, copy);

	return str;
}

static inline string *string_from_cstr_padded(
	char *copy,
	size_t padding
) {
	size_t length = 0;
	while (*(copy + length) != '\0') {
		length++;
	}

	const size_t capacity = length + padding;
	string *str = string_alloc(capacity);
	string_read_stream(str, copy);

	return str;
}

static inline size_t string_len(string *str) {
	return str->length;
}

static inline size_t string_capacity(string *str) {
	return str->capacity;
}

static inline size_t string_padding(string *str) {
	return str->capacity - str->length;
}

static inline char *string_chars(string *str) {
	return str->contents;
}

static inline char *string_chars_from(string *str, size_t index) {
	return str->contents + index;
}

static inline char string_char_at(string *str, size_t index) {
	return *string_chars_from(str, index);
}

static inline string *string_fit(string *str) {
	str = string_realloc(str, str->length);

	return str;
}

static inline string *string_push(string *str, char *pushed) {
	size_t length = 0;
	while (*(pushed + length) != '\0') {
		length++;
	}

	const size_t new_length = str->length + length;
	if (new_length > str->capacity) {
		str = string_realloc(str, new_length);
		if (str == NULL) {
			// Out of memory
			return NULL;
		}
	}

	string_read_stream_from(str, pushed, str->length);

	return str;
}

static inline string *string_push_string(string *str, string *pushed) {
	const size_t new_length = str->length + pushed->length;
	if (new_length > str->capacity) {
		str = string_realloc(str, new_length);
		if (str == NULL) {
			// Out of memory
			return NULL;
		}
	}

	string_read_stream_from(str, pushed->contents, str->length);

	return str;
}

static inline string *string_sub(
	string *str,
	size_t start,
	size_t end
) {
	if (end <= start) {
		return string_new_empty();
	}

	const size_t caplen = end - start;
	string *sub = string_alloc(caplen);
	string_read_stream(sub, str->contents + start);

	return sub;
}

static inline string *string_truncate(string *str, size_t capacity) {
	string *sub = string_alloc(capacity);
	string_read_stream(sub, str->contents);

	return sub;
}

static inline string *string_right(
	string *str,
	size_t length
) {
	string *sub = string_alloc(length);
	const size_t offset = str->length - length;
	string_read_stream(sub, str->contents + offset);

	return sub;
}

static inline string *string_concat(string *lhs, string *rhs) {
	const size_t capacity = lhs->capacity + rhs->capacity;
	string *sub = string_alloc(capacity);
	string_read_stream(sub, lhs->contents);
	string_read_stream_from(sub, rhs->contents, lhs->length);

	return sub;
}

static inline int string_equals(string *lhs, string *rhs) {
	if (lhs->length != rhs->length) return 0;
	for (size_t i = 0; i < lhs->length; i++) {
		if (lhs->contents[i] != rhs->contents[i]) {
			return 0;
		}
	}

	return 1;
}

static inline int string_is_empty(string *str) {
	return str->length == 0;
}

static inline int string_is_empty_or_null(string *str) {
	return str == NULL || str->length == 0;
}

//#define STRING_DEBUG
#ifdef STRING_DEBUG
#include <stdio.h>

static inline void string_print(string *str) {
	for (size_t i = 0; i < str->length; i++) {
		printf("%c", str->contents[i]);
	}
}

static inline void string_print_stats(string *str) {
	printf("Address: %p\n", (void *)str);
	if (string_is_empty(str)) {
		printf("Empty String\n\n");
		return;
	}
	printf("Capacity: %ld\n", str->capacity);
	printf("Length: %ld\n", str->length);
	printf("Contents: \"");
	string_print(str);
	printf("\"\nFull Contents: [ ");
	for (size_t i = 0; i < str->capacity; i++) {
		if (i != 0) {
			printf(", ");
		}
		printf("%d", str->contents[i]);
	}
	printf(" ]\n\n");
}

static inline int run_string_tests() {
	string *hello = string_from_cstr("Hel");
	string_print_stats(hello);

	string *world = string_from_cstr_padded("World!", 8);
	string_print_stats(world);

	printf("Fit: \"World!\" (+ 8 padding)\n");
	world = string_fit(world);
	string_print_stats(world);

	printf("Push: \"Hel\" + \"lo, \"\n");
	hello = string_push(hello, "lo, ");
	string_print_stats(hello);

	printf("Concat: \"Hello, \" + \"World!\"\n");
	string *hello_world = string_concat(hello, world);
	string_print_stats(hello_world);

	printf("Substr: \"Hello, World!\":[2, 8]\n");
	string *sub0 = string_sub(hello_world, 2, 8);
	string_print_stats(sub0);

	printf("Truncate: \"Hello, World!\":[4]\n");
	string *sub1 = string_truncate(hello_world, 4);
	string_print_stats(sub1);

	printf("Right: \"Hello, World!\":[-4]\n");
	string *sub2 = string_right(hello_world, 4);
	string_print_stats(sub2);

	return 0;
}
#endif
