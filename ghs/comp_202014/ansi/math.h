/*
			ISO C Runtime Library

	Copyright (c) 1983-2020 Green Hills Software, Inc.

    This program is the property of Green Hills Software, Inc,
    its contents are proprietary information and no part of it
    is to be disclosed to anyone except employees of Green Hills
    Software, Inc., or as agreed in writing signed by the President
    of Green Hills Software, Inc.
*/

#ifndef _MATH_H 
#ifdef __ghs__
#pragma ghs startnomisra
#endif
#define _MATH_H
#if !defined(__NoFloat)

#include "ghs_fpclassify.h" /* defines __fpclassify*, __isnan*, etc. */

#ifdef __cplusplus
extern "C" {
#endif

/* The following macros are listed in the order they appear in ISO C99 */

#ifdef	FLT_EVAL_METHOD	/* this is repeated in math.h and float.h */
#define __FLT_EVAL_METHOD FLT_EVAL_METHOD
#elif defined(__NoDouble)
# define __FLT_EVAL_METHOD 0
#elif defined(__rs6000c) && !defined(__ghs_fprecise)
/* PPC RS6000c evaluates floats and doubles in 64-bit arithmatic expressions*/
# define __FLT_EVAL_METHOD 1
#elif (defined(__m68020) || defined(__m68030) || defined(__i386) || defined(__x86_64__)) && \
	!defined(__SoftwareDouble) && !defined(__AMD64_ABI__) && \
	(!defined(__ghs_fprecise) || defined(__GLIBC__))
/* 68020, 68030, and i386 use 80 bit precision.  When __ghs_fprecise is
 * on, the compiler generates extra code to round precisely.
 * GNU defines both float_t and double_t as long double, even when
 * __ghs_fprecise is on. */
# define __FLT_EVAL_METHOD (-1)
#else
# define __FLT_EVAL_METHOD 0
#endif

#if defined(__STRICT_ANSI__) && (!defined(__STDC_VERSION__) || (__STDC_VERSION__ < 199901L))
    /* float_t and double_t are not strictly part of C89 */
#elif defined(__NoDouble)
  typedef float  float_t;
#elif __FLT_EVAL_METHOD == 1
  typedef double double_t;
  typedef double float_t;
#elif __FLT_EVAL_METHOD == 2
  typedef long double double_t;
  typedef long double float_t;
#else
  typedef double double_t;
  typedef float  float_t;
#endif

/* deprecated as of 3/5/04:
   define HUGE		HUGE_VAL
   define HUGEFLOAT	HUGE_VALF
*/

/*
    The macro INFINITY expands to a constant expression of type float 
    representing positive or unsigned infinity, if available; else to
    a positive constant of type float that overflows at translation time.
*/
#if defined(__EDG__)
#define INFINITY      __INFINITY__
#define NAN           __NAN__
#else
# if __INT_BIT == 32
    static union { int __V_; float __f_;} __Infinity ={0x7f800000},__NaN ={0x7fc00000};
# else
    static union {long __V_; float __f_;} __Infinity ={0x7f800000},__NaN ={0x7fc00000};
# endif
#define INFINITY	__Infinity.__f_
#define NAN		__NaN.__f_
#endif

#if (defined(__cplusplus) && defined(_MSC_VER)) || defined(__NoDouble)	/* --microsoft rejects the casts */
#define HUGE_VAL	INFINITY
#define HUGE_VALF	INFINITY
#define HUGE_VALL	INFINITY
#else
#define HUGE_VAL	((double)INFINITY)
#define HUGE_VALF	INFINITY
#define HUGE_VALL	((long double)INFINITY)
#endif

#define	FP_ZERO		0
#define	FP_NORMAL	1
#define	FP_SUBNORMAL	2
#define	FP_NAN		3
#define	FP_INFINITE	4

/*
    The macro FP_FAST_FMA is optionally defined. If defined, it indicates 
    that the fma function generally executes about as fast as, or faster 
    than, a multiply and an add of double operands.
#define	FAST_FMA	1
#define	FAST_FMAF	1
#define	FAST_FMAL	1
*/

#define	FP_ILOGB0	(1+(-1 << ((__INT_BIT)-1)))	/* -INT_MAX */
#define	FP_ILOGBNAN	(-1 << ((__INT_BIT)-1))		/* INT_MIN */

/*
    If the expression math_errhandling & MATH_ERREXCEPT can be nonzero,
    the implementation shall define the macros FE_DIVBYZERO, FE_INVALID,
    and FE_OVERFLOW in <fenv.h>.
*/
#define	MATH_ERRNO	1
#define	MATH_ERREXCEPT	2
#define	math_errhandling	1

#if !defined(__ATTRIBUTES) && !defined(__attribute__)
#define	__attribute__(x)	
#define	__undefine_attribute_at_end__
#endif

#if defined(__GHS_GENERATE_FEE) && defined(__ghs__)
#pragma ghs entry_exit_history push on
#endif

#if !defined(__NoDouble)
#if !defined(_POSIX_SOURCE) && !defined(_POSIX_C_SOURCE)
double atof	(const char *);
#endif

double acos	(double);
double asin	(double);
double atan	(double) __attribute__((__const__));
double atan2	(double, double) __attribute__((__const__));
double cos	(double) __attribute__((__const__));
double sin	(double) __attribute__((__const__));
double tan	(double);

double cosh	(double);
double sinh	(double);
double tanh	(double);

double exp	(double);
double exp2	(double);
double expm1	(double);
double frexp	(double, int *);
double ldexp	(double, int);
double log	(double);
double log10	(double);
double modf	(double, double *);

double pow	(double, double);
double sqrt	(double);

/* Added by ISO C99 */
double ceil	(double) __attribute__((__const__));
double floor	(double) __attribute__((__const__));
double round	(double) __attribute__((__const__));
long   lround	(double);
#if defined(__LLONG_BIT)
long long llround (double);
#endif
double trunc	(double) __attribute__((__const__));
double fabs	(double) __attribute__((__const__));
double fmod	(double, double);
double remainder(double, double);
double log2	(double);
double logb	(double);
double scalbln	(double, long);
double cbrt     (double) __attribute__((__const__));
double remquo	(double, double, int *);
double lgamma	(double);
double tgamma	(double);
double nearbyint (double);
double rint	(double);
long   lrint	(double);
#if defined(__LLONG_BIT)
long long llrint(double);
#endif
double nextafter(double, double);
double nexttoward(double, long double);
float  nexttowardf(float, long double);
double fma	(double, double, double) __attribute__((__const__));
double copysign	(double, double) __attribute__((__const__));
#if defined(__STDC__)	/* k+r did not have long double */
long double cosl  (long double) __attribute__((__const__));
long double sinl  (long double) __attribute__((__const__));
long double tanl  (long double);
long double coshl (long double);
long double sinhl (long double);
long double tanhl (long double);

long double acosl (long double);
long double asinl (long double);
long double atanl (long double) __attribute__((__const__));
long double atan2l(long double, long double) __attribute__((__const__));

long double acoshl(long double);
long double asinhl(long double);
long double atanhl(long double);

long double sqrtl (long double);
long double ceill (long double) __attribute__((__const__));
long double floorl(long double) __attribute__((__const__));
long	  lroundl (long double);
#if defined(__LLONG_BIT)
long long llroundl(long double);
#endif

long double fabsl (long double) __attribute__((__const__));
long double frexpl(long double, int*);
long double ldexpl(long double, int);
long double fmodl (long double, long double);
long double powl  (long double, long double);
long double expl  (long double);
long double exp2l (long double);
long double expm1l(long double);
int         ilogbl(long double);
long double logl  (long double);
long double log10l(long double);
long double log1pl(long double);
long double log2l (long double);
long double logbl (long double);
long double modfl (long double, long double *);
long double scalbnl    (long double, int);
long double scalblnl   (long double, long);
long double hypotl     (long double, long double);
long double erfl       (long double);
long double erfcl      (long double);
long double remainderl (long double, long double);
long double copysignl  (long double, long double) __attribute__((__const__));
long double fminl      (long double, long double) __attribute__((__const__));
long double fmaxl      (long double, long double) __attribute__((__const__));
long double cbrtl      (long double) __attribute__((__const__));
long double fdiml      (long double,long double);
long double nanl       (const char *);
long double roundl     (long double) __attribute__((__const__));
long double truncl     (long double) __attribute__((__const__));
long double fmal       (long double, long double, long double) __attribute__((__const__));
long double remquol    (long double, long double, int *);
long double lgammal    (long double);
long double tgammal    (long double);
long double nearbyintl (long double);
long double nextafterl (long double, long double);
long double nexttowardl(long double, long double);
long double rintl      (long double);
long int    lrintl     (long double);

#if defined(__LLONG_BIT)
long long   llrintl    (long double);
#endif
#endif	/* __STDC__ */
/* End of added by ISO C99 */
#endif	/* __NoDouble */

long   lroundf	(float);
#if defined(__LLONG_BIT)
long long llroundf(float);
#endif
float  remainderf(float, float);
float  log2f	(float);
float  logbf	(float);
float  scalblnf(float, long);
float  erff	(float);
float  erfcf	(float);
float  cbrtf    (float) __attribute__((__const__));
float  remquof (float, float, int *);
float  lgammaf	(float);
float  tgammaf	(float);
float  nearbyintf(float);
float  rintf	(float);
long   lrintf	(float);
#if defined(__LLONG_BIT)
long long llrintf(float);
#endif
float  nextafterf(float, float);
float  fmaf	(float, float, float) __attribute__((__const__));
float  copysignf (float, float) __attribute__((__const__));

#if !defined(_WIN32)
#if !defined(__NoDouble)
/* Microsoft libraries do not support these extensions */
double acosh	(double);	/* part of ISO C99 */
double asinh	(double);	/* part of ISO C99 */
double atanh	(double);	/* part of ISO C99 */
double hypot	(double, double);/* part of ISO C99 */
#if !defined(__cplusplus) || (__cplusplus < 201103L)
/* ISO C says these are macros and does not require function versions */
/* In C++11 they are functions (that return bool) and are defined in <cmath> */
int isnan	(double) __attribute__((__const__));
int isinf	(double) __attribute__((__const__));
int isfinite	(double) __attribute__((__const__));
int isnormal	(double) __attribute__((__const__));
int signbit	(double) __attribute__((__const__));
#endif  /* !__cplusplus || (__cplusplus < 201103L) */
#endif	/* __NoDouble */

#if !defined(__cplusplus) || (__cplusplus < 201103L)
/* C needs to use macros for these because they are type-generic, but
 * C++11 uses overloading and provides functions for them in <cmath> */
#if defined(__EDG__) && (defined(__NoDouble) || defined(__FloatSingle))
#define isnan(__x)	__isnanf(__x)
#define isinf(__x)	__isinff(__x)
#define fpclassify(__x) __fpclassifyf(__x)
#define isnormal(__x)	__isnormalf(__x)
#define isfinite(__x)	__isfinitef(__x)
#define signbit(__x)	__signbitf(__x)
#elif defined(__EDG__) && !defined(__FloatSingle) /* && (__STDC_VERSION__>=199901L) */
#define isnan(__x)     __generic(__x, , ,__isnand,__isnanf,__isnanl,,,)(__x)
#define isinf(__x)     __generic(__x, , ,__isinfd,__isinff,__isinfl,,,)(__x)
#define fpclassify(__x) __generic(__x,, ,__fpclassifyd,__fpclassifyf,__fpclassifyl,,,)(__x)
#define isnormal(__x)  __generic(__x, , ,__isnormald,__isnormalf,__isnormall,,,)(__x)
#define isfinite(__x)  __generic(__x, , ,__isfinited,__isfinitef,__isfinitel,,,)(__x)
#define signbit(__x)   __generic(__x, , ,__signbitd,__signbitf,__signbitl,,,)(__x)
#elif defined(__EDG__) && (__LDBL_SIZE >= 12)
#define isnan(__x)	((sizeof(__x)==sizeof(float))? __isnanf(__x): \
			 (sizeof(__x)==sizeof(double))?__isnand(__x): __isnanl(__x))
#define isinf(__x)	((sizeof(__x)==sizeof(float))? __isinff(__x): \
			 (sizeof(__x)==sizeof(double))?__isinfd(__x): __isinfl(__x))
#define fpclassify(__x)	((sizeof(__x)==sizeof(float))? __fpclassifyf(__x): \
			 (sizeof(__x)==sizeof(double))?__fpclassifyd(__x): __fpclassifyl(__x))
#define isnormal(__x)	((sizeof(__x)==sizeof(float))? __isnormalf(__x): \
			 (sizeof(__x)==sizeof(double))?__isnormald(__x): __isnormall(__x))
#define isfinite(__x)	((sizeof(__x)==sizeof(float))? __isfinitef(__x): \
			 (sizeof(__x)==sizeof(double))?__isfinited(__x): __isfinitel(__x))
#define signbit(__x)	((sizeof(__x)==sizeof(float))? __signbitf(__x): \
			 (sizeof(__x)==sizeof(double))?__signbitd(__x): __signbitl(__x))
#else
#define isnan(__x)	((sizeof(__x)==sizeof(float))?  __isnanf(__x): (isnan)(__x))
#define isinf(__x)	((sizeof(__x)==sizeof(float))?  __isinff(__x): (isinf)(__x))
#define fpclassify(__x) \
	((sizeof(__x)==sizeof(float))?  __fpclassifyf(__x): __fpclassifyd(__x))
#define isnormal(__x)	((sizeof(__x)==sizeof(float))?  __isnormalf(__x): (__isnormald)(__x))
#define isfinite(__x)	((sizeof(__x)==sizeof(float))?  __isfinitef(__x): (__isfinited)(__x))
#define signbit(__x)	((sizeof(__x)==sizeof(float))?  __signbitf(__x): (__signbitd)(__x))
#endif

#define isunordered(__x, __y)	(isnan(__x) || isnan(__y))
#if defined(__EDG__) && defined(__NoDouble)
int __fcompare(float,float) __attribute__((__const__));
#define isgreater(__x, __y)	(__fcompare(__x,__y)==1)
#define isgreaterequal(__x,__y)	(__fcompare(__y,__x)<=0)
#define isless(__x, __y)	(__fcompare(__x,__y)< 0)
#define islessequal(__x,__y)	(__fcompare(__x,__y)<=0)
#define islessgreater(__x,__y)	(__fcompare(__x,__y)&1)
#elif defined(__EDG__) && !defined(__FloatSingle) /* && (__STDC_VERSION__>=199901L) */
int __fcompare(float,float) __attribute__((__const__));
int __dcompare(double,double) __attribute__((__const__));
int __lcompare(long double,long double) __attribute__((__const__));
#define isgreater(__x, __y)	(__generic(__x,__y,,__dcompare,__fcompare,__lcompare,,,)(__x,__y)==1)
#define isgreaterequal(__x,__y)	(__generic(__x,__y,,__dcompare,__fcompare,__lcompare,,,)(__y,__x)<=0)
#define isless(__x, __y)	(__generic(__x,__y,,__dcompare,__fcompare,__lcompare,,,)(__x,__y)< 0)
#define islessequal(__x,__y)	(__generic(__x,__y,,__dcompare,__fcompare,__lcompare,,,)(__x,__y)<=0)
#define islessgreater(__x,__y)	(__generic(__x,__y,,__dcompare,__fcompare,__lcompare,,,)(__x,__y)&1)
#else
int __fcompare(float,float) __attribute__((__const__));
int __dcompare(double,double) __attribute__((__const__));
#define isgreater(__x, __y)	(((sizeof(__x)==sizeof(float))?__fcompare(__x,__y):__dcompare(__x,__y))==1)
#define isgreaterequal(__x,__y)	(((sizeof(__x)==sizeof(float))?__fcompare(__y,__x):__dcompare(__y,__x))<=0)
#define isless(__x, __y)	(((sizeof(__x)==sizeof(float))?__fcompare(__x,__y):__dcompare(__x,__y))< 0)
#define islessequal(__x,__y)	(((sizeof(__x)==sizeof(float))?__fcompare(__x,__y):__dcompare(__x,__y))<=0)
#define islessgreater(__x,__y)	(((sizeof(__x)==sizeof(float))?__fcompare(__x,__y):__dcompare(__x,__y))&1)
#endif
#endif  /* !__cplusplus || (__cplusplus < 201103L) */

/* Added by ISO C99 */
#if !defined(__NoDouble)
int	ilogb	(double);
double	log1p	(double);
double	scalbn	(double, int);
double fdim	(double,double);
double fmax	(double,double) __attribute__((__const__));
double fmin	(double,double) __attribute__((__const__));
double	nan	(const char *) __attribute__((__const__));
double erf	(double);
double erfc	(double);
#if !defined(_POSIX_SOURCE) && !defined(_POSIX_C_SOURCE)
double gamma	(double);
#endif
#endif	/* __NoDouble */
int	ilogbf	(float);
float	log1pf	(float);
float	scalbnf	(float, int);
float  fdimf	(float, float);
float  fmaxf	(float, float) __attribute__((__const__));
float  fminf	(float, float) __attribute__((__const__));
float	nanf	(const char *) __attribute__((__const__));
/* End of added by ISO C99 */

#if (defined(__cplusplus) || !defined(__STDC__) || __STDC__==0) && !defined(_POSIX_SOURCE) && !defined(_POSIX_C_SOURCE) && !defined(__NoDouble)
/* These are all MATH EXTENSIONS */
double j0	(double);
double j1	(double);
double jn	(int, double);
double y0	(double);
double y1	(double);
double yn	(int, double);
#endif /* (defined(__cplusplus) || !defined(__STDC__) || __STDC__==0) && !defined(_POSIX_SOURCE) */

float acoshf	(float);
float asinhf	(float);
float atanhf	(float);
float acosf	(float);
float asinf	(float);
float atanf	(float) __attribute__((__const__));
float atan2f	(float, float) __attribute__((__const__));
float cosf	(float) __attribute__((__const__));
float sinf	(float) __attribute__((__const__));
float tanf	(float);
float coshf	(float);
float sinhf	(float);
float tanhf	(float);
float expf	(float);
float exp2f	(float);
float expm1f	(float);
float frexpf	(float, int *);
float hypotf	(float, float);
float ldexpf	(float, int);
float logf	(float);
float log10f	(float);
float powf	(float, float);
#if defined(__STDC__) || !defined(__CCOM__) || !defined(__mips)
float sqrtf	(float);
float fabsf     (float) __attribute__((__const__));
#endif
float ceilf	(float) __attribute__((__const__));
float floorf	(float) __attribute__((__const__));
float roundf	(float) __attribute__((__const__));
float truncf	(float) __attribute__((__const__));
float fmodf	(float, float);
float modff	(float, float *);
#endif /* !defined(_WIN32) */

#if !defined(__STRICT_ANSI__) && !defined(_POSIX_SOURCE) && !defined(_POSIX_C_SOURCE)
#define M_PI	   3.1415926535897932384626433832795029
#define M_PI_2	   1.5707963267948966192313216916392515
#define M_PI_4	   0.7853981633974483096156608458
#define M_1_PI	   0.3183098861837906715377675267
#define M_2_PI	   0.6366197723675813430755350535
#define M_E	   2.7182818284590452353602874715
#define M_LN2	   0.6931471805599453094172321215
#define M_LN10	   2.3025850929940456840179914546
#define M_SQRT2	   1.4142135623730950488016887242
#define M_LOG10E   0.4342944819032518276511289189
#define M_LOG2E	   1.4426950408889634073599246810
#define M_2_SQRTPI 1.1283791670955125738961589031

#define DOMAIN		1
#define	SING		2
#define	OVERFLOW	3
#define	UNDERFLOW	4
#define	TLOSS		5
#define	PLOSS		6
#endif	/* !__STRICT_ANSI__ and !_POSIX_SOURCE and !_POSIX_C_SOURCE */

#if defined(__undefine_attribute_at_end__)
#undef	__attribute__
#endif

#if defined(__GHS_GENERATE_FEE) && defined(__ghs__)
#pragma ghs entry_exit_history pop
#endif

#ifdef __cplusplus
	}
#if defined(_WIN32)
/* Microsoft libraries do not have float versions of these functions. */
inline float acosf(float _X)	{return ((float)acos((double)_X)); }
inline float asinf(float _X)	{return ((float)asin((double)_X)); }
inline float atanf(float _X)	{return ((float)atan((double)_X)); }
inline float atan2f(float _Y, float _X)	{return ((float)atan2((double)_Y, (double)_X)); }
inline float cosf(float _X)	{return ((float)cos((double)_X)); }
inline float sinf(float _X)	{return ((float)sin((double)_X)); }
inline float tanf(float _X)	{return ((float)tan((double)_X)); }
inline float coshf(float _X)	{return ((float)cosh((double)_X)); }
inline float sinhf(float _X)	{return ((float)sinh((double)_X)); }
inline float tanhf(float _X)	{return ((float)tanh((double)_X)); }
inline float expf(float _X)	{return ((float)exp((double)_X)); }
inline float frexpf(float _X, int *_Y)	{return ((float)frexp((double)_X, _Y)); }
inline float ldexpf(float _X, int _Y)	{return ((float)ldexp((double)_X, _Y)); }
inline float logf(float _X)	{return ((float)log((double)_X)); }
inline float log10f(float _X)	{return ((float)log10((double)_X)); }
inline float sqrtf(float _X)	{return ((float)sqrt((double)_X)); }
inline float powf(float _X, float _Y)	{return ((float)pow((double)_X, (double)_Y)); }
#endif
/* According to ISO C++ 26.5, the float and long double versions of
   the transcendentals should only be available when <cmath> is included,
   and not when <math.h> alone is included.  For backwards compatibility with
   previous releases, the user may use -D__GHS_OVERLOAD_FUNCTIONS_IN_MATH_H, 
   to make those declarations visible in math.h, against the standard.
   This has the incorrect side-effect of adding the transcendentals to
   the std:: namespace, which should be done by <cmath>, not <math.h>.
   In a future release, __GHS_OVERLOAD_FUNCTIONS_IN_MATH_H will be removed.
*/
#ifdef __GHS_OVERLOAD_FUNCTIONS_IN_MATH_H
# include <cmath>
#endif
#endif /* __cplusplus */

#endif /* !defined(__NoFloat) */
#ifdef __ghs__
#pragma ghs endnomisra
#endif
#endif /* !defined(_MATH_H) */
