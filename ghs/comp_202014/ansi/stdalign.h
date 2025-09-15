/*
			ISO C/C++ Runtime Library

	Copyright (c) 1983-2019 Green Hills Software, Inc.

    This program is the property of Green Hills Software, Inc,
    its contents are proprietary information and no part of it
    is to be disclosed to anyone except employees of Green Hills
    Software, Inc., or as agreed in writing signed by the President
    of Green Hills Software, Inc.
*/

#ifndef _GHS_STDALIGN_H
#ifdef __ghs__
#pragma ghs startnomisra
#endif
#define _GHS_STDALIGN_H

#if (!defined(__cplusplus) || (__cplusplus < 201103L)) && \
    (!defined(__STDC_VERSION__) || (__STDC_VERSION__ < 201112L))
#error stdalign.h is only implemented for C11/C++11 and later
#endif /* __cplusplus < 201103L && __STDC_VERSION__ < 201112L */

#if defined(__STDC_VERSION__)
#define alignas _Alignas
#define alignof _Alignof
#endif /* defined(__STDC_VERSION__) */

#define __alignas_is_defined 1
#define __alignof_is_defined 1

#ifdef __ghs__
#pragma ghs endnomisra
#endif
#endif	/* _GHS_STDALIGN_H */

