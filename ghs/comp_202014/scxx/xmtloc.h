/* xmtloc.h internal header */
#ifndef _XMTLOC
#define _XMTLOC
#include <ctype.h>
#include <xstate.h>
#include <xtinfo.h>
#include <xtls.h>
#include <xwctype.h>

 #if defined(__ghs)
  #pragma ghs start_cxx_lib_header
  #pragma ghs startdata
  #if defined(__ghs_max_pack_value)
   #pragma pack (push, __ghs_max_pack_value)
  #endif /* defined(__ghs_max_pack_value) */
 #endif /* defined(__ghs) */

_C_STD_BEGIN
_C_LIB_DECL
_TLS_DATA_DECL(_Statab, _Costate);
_TLS_DATA_DECL(_Statab, _WCostate);
_TLS_DATA_DECL(_Statab, _Mbstate);
_TLS_DATA_DECL(_Statab, _Wcstate);
_TLS_DATA_DECL(_Ctype_t, _Ctype);
_TLS_DATA_DECL(_PWctab, _Wctrans);
_TLS_DATA_DECL(_PWctab, _Wctype);
_TLS_DATA_DECL(_Ctype_t, _Tolotab);
_TLS_DATA_DECL(_Ctype_t, _Touptab);
_TLS_DATA_DECL(char, _Mbcurmax);
_TLS_DATA_DECL(struct lconv, _Locale);
_TLS_DATA_DECL(_Tinfo, _Times);
_END_C_LIB_DECL
_C_STD_END
 #if defined(__ghs)
  #if defined(__ghs_max_pack_value)
   #pragma pack(pop)
  #endif /* defined(__ghs_max_pack_value) */
  #pragma ghs enddata
  #pragma ghs end_cxx_lib_header
 #endif /* defined(__ghs) */
#endif /* _XMTLOC */

/*
 * Copyright (c) by P.J. Plauger. All rights reserved.
 * Consult your license regarding permissions and restrictions.
V8.03b/17:0063 */
