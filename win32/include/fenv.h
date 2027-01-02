/**
 * This file has no copyright assigned and is placed in the Public Domain.
 * This file is part of the w64 mingw-runtime package.
 * No warranty is given; refer to the file DISCLAIMER within this package.
 */
#ifndef _FENV_H_
#define _FENV_H_

#include <_mingw.h>

#define FE_INEXACT	0x01
#define FE_UNDERFLOW	0x02
#define FE_OVERFLOW	0x04
#define FE_DIVBYZERO	0x08
#define FE_INVALID	0x10
#define FE_ALL_EXCEPT (FE_INEXACT | FE_UNDERFLOW | FE_OVERFLOW \
		       | FE_DIVBYZERO | FE_INVALID)

#define FE_TONEAREST	0x0000
#define FE_DOWNWARD	0x0100
#define FE_UPWARD	0x0200
#define FE_TOWARDZERO	0x0300

#ifndef RC_INVOKED
typedef unsigned long fexcept_t;

typedef struct
{
  unsigned long _Fe_ctl, _Fe_stat;
} fenv_t;

#ifdef __cplusplus
extern "C" {
#endif

/* 7.6.2 Exception */

extern int __cdecl feclearexcept (int);
extern int __cdecl fegetexceptflag (fexcept_t * flagp, int excepts);
extern int __cdecl fesetexceptflag (const fexcept_t *, int);
extern int __cdecl fetestexcept (int excepts);

/* 7.6.3 Rounding */

extern int __cdecl fegetround (void);
extern int __cdecl fesetround (int mode);

/* 7.6.4 Environment */

extern int __cdecl fegetenv(fenv_t * envp);
extern int __cdecl fesetenv(const fenv_t * );
extern int __cdecl feholdexcept(fenv_t *);

/* not exported by ucrtbase.dll; fexcept_t has another encoding on x86_64,
   so divide: inexact, underflow, overflow, divbyzero, invalid */
__CRT_INLINE int __cdecl feraiseexcept(int excepts)
{
  static const double num[] = { 1, 1e-300, 1e300, 1, 0 };
  static const double den[] = { 3, 1e300, 1e-300, 0, 0 };
  volatile double r;
  int i;
  for (i = 0; i < 5; ++i)
    if (excepts & 1 << i)
      r = num[i] / den[i];
  return 0;
}

__CRT_INLINE int __cdecl feupdateenv(const fenv_t *envp)
{
  int excepts = fetestexcept(FE_ALL_EXCEPT);
  return fesetenv(envp) || feraiseexcept(excepts);
}

/* the startup environment: round to nearest and no flags */
extern const fenv_t *__cdecl __fe_dfl_env(void);
#define FE_DFL_ENV (__fe_dfl_env())

#ifdef __cplusplus
}
#endif
#endif	/* Not RC_INVOKED */

#endif /* ndef _FENV_H */
