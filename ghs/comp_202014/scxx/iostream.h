// iostream.h standard header
#ifndef _IOSTREAM_H_
#define _IOSTREAM_H_
#include <istream>
_STD_BEGIN
#if defined(__GHS_PRAGMAS)
#pragma ghs start_cxx_lib_header
#pragma ghs startdata
#endif
#if defined(__ghs) && defined(__ghs_max_pack_value)
#pragma pack (push, __ghs_max_pack_value)
#endif

/* This header is deprecated, and gone in V6.44, but the deprecated header
   is quite simple and thus still works as it always has. */

		// OBJECTS
static ios_base::Init _Ios_init0;
extern istream cin;
extern ostream cout;
extern ostream cerr, clog;
#if defined(__ghs) && defined(__ghs_max_pack_value)
#pragma pack(pop)
#endif
#if defined(__GHS_PRAGMAS)
#pragma ghs enddata
#pragma ghs end_cxx_lib_header
#endif
_STD_END

 #if _HAS_NAMESPACE
using namespace std;
 #endif /* _HAS_NAMESPACE */

#endif /* _IOSTREAM_H_ */

/*
 * Copyright (c) 1992-2003 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V4.02:0324 */
