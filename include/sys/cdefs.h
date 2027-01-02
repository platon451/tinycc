#include_next <sys/cdefs.h>
#if defined __linux__
/* glibc's sys/cdefs.h defines __attribute__ to nothing when __GNUC__ is
   not defined (which is the case for tcc except on macOS).  Keep the
   keyword usable for user code and our headers. */
#undef __attribute__
#endif
