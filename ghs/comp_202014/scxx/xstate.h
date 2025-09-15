/* xstate.h internal header */
#ifndef _XSTATE
#define _XSTATE
#ifndef _YVALS
 #include <yvals.h>
#endif /* _YVALS */

_C_STD_BEGIN
 #if defined(__ghs)
  #pragma ghs start_cxx_lib_header
  #pragma ghs startdata
  #if defined(__ghs_max_pack_value)
   #pragma pack (push, __ghs_max_pack_value)
  #endif /* defined(__ghs_max_pack_value) */
 #endif /* defined(__ghs) */

		/* macros for finite state machines */
#define _ST_CH		0x00ff
#define _ST_STATE	0x0f00
#define _ST_STOFF	8
#define _ST_FOLD	0x8000
#define _ST_INPUT	0x4000
#define _ST_OUTPUT	0x2000
#define _ST_ROTATE	0x1000
#define _NSTATE		16

		/* type definitions */
typedef struct
	{	/* pointer to state-machine table */
	const unsigned short *_Tab[_NSTATE];
	} _Statab;
 #if defined(__ghs)
  #if defined(__ghs_max_pack_value)
   #pragma pack(pop)
  #endif /* defined(__ghs_max_pack_value) */
  #pragma ghs enddata
  #pragma ghs end_cxx_lib_header
 #endif /* defined(__ghs) */
_C_STD_END
#endif /* _XSTATE */

/*
 * Copyright (c) by P.J. Plauger. All rights reserved.
 * Consult your license regarding permissions and restrictions.
V8.03b/17:0063 */
