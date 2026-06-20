/* The no_std OPTIONAL type implementation for C.
   Provides an alias for pointers.

   Example:
   ```
   int count_args(optional(float) farg, optional(int) iarg) {
     int args = 0;
     if (optional_is_some(farg)) args++;
     if (optional_is_some(iarg)) args++;
     return args;
   }

   char *foo(char *arg, optional(unsigned char) flag) {
     if (optional_unwrap_or(flag, 1)) {
       arg += 4;
     }
     return arg;
   }

   int main() {
     int x = 4, y = 8;
     count_args(none, none); // returns 0
     count_args(some(x), some(y)); // returns 2
     count_args(none, some(y)); // returns 1
     count_args(none, somet(int, y)); // returns 1

     char *s = "hello world";
     unsigned char cutoff = 0;
     foo(s, none)    returns s+4 ("o world")
     foo(s, some(cutoff))    returns s ("hello world")

     return 0;
   }
   ``` */

#ifndef OPTIONAL_H
#define OPTIONAL_H

#ifndef NULL
#define NULL ((void *)0)
#endif

#ifndef bool
typedef unsigned char bool;
#define true 1
#define false 0
#define bool_fmt(value) ((value) ? "true" : "false")
#endif

#define optional(type) type *

#define none NULL
#define somet(type, v) &(type){v}
#define some(v) &(v)

static inline bool optional_is_none(optional(void) o) {
	return o == NULL;

}

static inline bool optional_is_some(optional(void) o) {
	return o != NULL;
}

#define optional_unwrap(o) *(o)
#define optional_unwrap_or(o, def) ((o) == NULL ? (def) : *(o))

#endif
