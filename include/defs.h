#pragma once

#ifdef BAREMETAL

/* ===================== stdint.h ===================== */

/* Exact-width integer types */
typedef signed char        int8_t;
typedef unsigned char      uint8_t;

typedef signed short       int16_t;
typedef unsigned short     uint16_t;

typedef signed int         int32_t;
typedef unsigned int       uint32_t;

typedef signed long long   int64_t;
typedef unsigned long long uint64_t;

/* Minimum-width integer types */
typedef int8_t   int_least8_t;
typedef uint8_t  uint_least8_t;
typedef int16_t  int_least16_t;
typedef uint16_t uint_least16_t;
typedef int32_t  int_least32_t;
typedef uint32_t uint_least32_t;
typedef int64_t  int_least64_t;
typedef uint64_t uint_least64_t;

/* Fastest minimum-width integer types */
typedef int32_t  int_fast8_t;
typedef uint32_t uint_fast8_t;
typedef int32_t  int_fast16_t;
typedef uint32_t uint_fast16_t;
typedef int32_t  int_fast32_t;
typedef uint32_t uint_fast32_t;
typedef int64_t  int_fast64_t;
typedef uint64_t uint_fast64_t;

/* Pointer-sized integer types for 32-bit */
typedef int32_t  intptr_t;
typedef uint32_t uintptr_t;

/* ===================== stdlib.h (partial) ===================== */

/* size_t for 32-bit architecture */
typedef uint32_t size_t;

/* NULL definition */
#ifndef NULL
#define NULL ((void*)0)
#endif

/* ===================== stdbool.h ===================== */

#ifndef __bool_true_false_are_defined
#define __bool_true_false_are_defined 1
typedef unsigned char bool;
#define true  1
#define false 0
#endif

#else
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#endif