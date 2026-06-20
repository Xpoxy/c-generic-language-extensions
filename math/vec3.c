#define VEC3_DEFINITION(type, name) typedef struct { \
	type x;                                             \
	type y;                                             \
	type z;                                             \
} name

#define vec3_new(x_val, y_val, z_val) { .x = (x_val), .y = (y_val), .z = (z_val) }
#define vec3_splat(val) { .x = (val), .y = (val), .z = (val) }

#define vec3_len_sq(vec) (((vec).x * (vec).x) + ((vec).y * (vec).y) + ((vec).z * (vec).z))
#ifndef VEC_NO_MATH
#define vec3_len(vec) sqrt((double)vec3_len_sq(vec))
#define vec3_lenf(vec) sqrtf((float)vec3_len_sq(vec))
#endif

#define vec3_add(lhs, rhs) vec3_new((lhs).x + (rhs).x, (lhs).y + (rhs).y, (lhs).z + (rhs).z)
#define vec3_sub(lhs, rhs) vec3_new((lhs).x - (rhs).x, (lhs).y - (rhs).y, (lhs).z - (rhs).z)
#define vec3_mul(lhs, rhs) vec3_new((lhs).x * (rhs).x, (lhs).y * (rhs).y, (lhs).z * (rhs).z)
#define vec3_div(lhs, rhs) vec3_new((lhs).x / (rhs).x, (lhs).y / (rhs).y, (lhs).z / (rhs).z)
#define vec3_dot(lhs, rhs) ((lhs).x * (rhs).x + (lhs).y * (rhs).y + (lhs).z * (rhs).z)
#define vec3_cross(lhs, rhs) (lhs).y * (rhs.z) - (rhs).z * (lhs).y

#define vec3_args(vec) (vec).x, (vec).y, (vec.z)

VEC3_DEFINITION(float, vec3);
#define VEC3_FMT "(%.3f, %.3f, %.3f)"
VEC3_DEFINITION(double, dvec3);
#define DVEC3_FMT "(%.3lf, %.3lf, %.3lf)"
VEC3_DEFINITION(int, ivec3);
#define IVEC3_FMT "(%d, %d, %d)"
