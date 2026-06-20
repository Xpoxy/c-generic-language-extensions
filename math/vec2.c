#define VEC2_DEFINITION(type, name) typedef struct { \
	type x;                                           \
	type y;                                           \
} name

#define vec2_new(x_val, y_val) { .x = (x_val), .y = (y_val) }
#define vec2_splat(val) { .x = (val), .y = (val) }

#define vec2_len_sq(vec) (((vec).x * (vec).x) + ((vec).y * (vec).y))
#ifndef VEC_NO_MATH
#define vec2_len(vec) sqrt((double)vec2_len_sq(vec))
#define vec2_lenf(vec) sqrtf((float)vec2_len_sq(vec))
#endif

#define vec2_add(lhs, rhs) vec2_new((lhs).x + (rhs).x, (lhs).y + (rhs).y)
#define vec2_sub(lhs, rhs) vec2_new((lhs).x - (rhs).x, (lhs).y - (rhs).y)
#define vec2_mul(lhs, rhs) vec2_new((lhs).x * (rhs).x, (lhs).y * (rhs).y)
#define vec2_div(lhs, rhs) vec2_new((lhs).x / (rhs).x, (lhs).y / (rhs).y)
#define vec2_dot(lhs, rhs) ((lhs).x * (rhs).x + (lhs).y * (rhs).y)

#define vec2_args(vec) (vec).x, (vec).y

VEC2_DEFINITION(float, vec2);
#define VEC2_FMT "(%.3f, %.3f)"
VEC2_DEFINITION(double, dvec2);
#define DVEC2_FMT "(%.3lf, %.3lf)"
VEC2_DEFINITION(int, ivec2);
#define IVEC2_FMT "(%d, %d)"
