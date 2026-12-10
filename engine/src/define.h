/**
 * @file define.h
 * @brief Contains definitions for basic types, platform information and
 * function exports
 */

#pragma once

#include <stddef.h>
#include <stdint.h>
#include <float.h>

// Basic types

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

typedef float f32;
typedef double f64;

typedef u8 b8;
typedef u32 b32;

typedef u8  Mask8;
typedef u16 Mask16;
typedef u32 Mask32;
typedef u64 Mask64;

typedef u8  Bit8;
typedef u16 Bit16;
typedef u32 Bit32;
typedef u64 Bit64;

typedef u32 Handle32;
typedef u64 Handle64;

#define TRUE 1
#define FALSE 0

#define NULL_PTR (void*)0

/*
  #define U8_MAX 255
  #define U16_MAX 65535
  #define U32_MAX 4294967295
  #define U64_MAX 18446744073709551615ULL
*/

#define U8_MAX UINT8_MAX
#define I8_MAX INT8_MAX
#define U16_MAX UINT16_MAX
#define I16_MAX INT16_MAX
#define U32_MAX UINT32_MAX
#define I32_MAX INT32_MAX
#define U64_MAX UINT64_MAX
#define I64_MAX INT64_MAX

#define NULL_MASK_8  (u8)0x00
#define NULL_MASK_16 (short)0x0000
#define NULL_MASK_32 0x00000000u
#define NULL_MASK_64 0x00000000ULL

#define NULL_HANDLE_32 U32_MAX
#define NULL_HANDLE_64 U64_MAX

#define ENDL '\n'
#define NULL_TERM '\0'

// Define static assertions

#if defined(__clang__) || defined(__gcc__)
#define STATIC_ASSERT _Static_assert
#else
#define STATIC_ASSERT static_assert
#endif

// Check type sizes are consistent

STATIC_ASSERT(sizeof(u8) == 1, "Expected u8 = 1 byte.");
STATIC_ASSERT(sizeof(u16) == 2, "Expected u16 = 2 bytes.");
STATIC_ASSERT(sizeof(u32) == 4, "Expected u32 = 4 bytes.");
STATIC_ASSERT(sizeof(u64) == 8, "Expected u64 = 8 bytes.");

STATIC_ASSERT(sizeof(i8) == 1, "Expected i8 = 1 byte.");
STATIC_ASSERT(sizeof(i16) == 2, "Expected i16 = 2 bytes.");
STATIC_ASSERT(sizeof(i32) == 4, "Expected i32 = 4 bytes.");
STATIC_ASSERT(sizeof(i64) == 8, "Expected i64 = 8 bytes.");

STATIC_ASSERT(sizeof(f32) == 4, "Expected f32 = 4 bytes.");
STATIC_ASSERT(sizeof(f64) == 8, "Expected f64 = 8 bytes.");

STATIC_ASSERT(sizeof(b8) == 1, "Expected b8 = 1 byte.");
STATIC_ASSERT(sizeof(b32) == 4, "Expected b32 = 4 bytes.");

STATIC_ASSERT(sizeof(f32) == sizeof(u32), "Expected 32-bit float.");
STATIC_ASSERT(sizeof(f64) == sizeof(u64), "Expected 64-bit float.");
STATIC_ASSERT(FLT_RADIX == 2, "Expected binary floating point.");
STATIC_ASSERT(FLT_MANT_DIG == 24, "Expected binary32 precision.");
STATIC_ASSERT(DBL_MANT_DIG == 53, "Expected binary64 precision.");

// Platform detection

#if defined(WIN32) || defined(_WIN32) || defined(__WIN32__)
#define MPLATFORM_WINDOWS 1
#ifndef _WIN64
#error "Requires a 64 bit windows version."
#endif

#elif defined(__linux__) || defined(__gnu_linux__)
#define MPLATFORM_LINUX 1
#if defined(__ANDROID__)
#define MPLATFORM_ANDROID 1
#endif

#elif defined(__unix__)
#define MPLATFORM_UNIX 1

#elif defined(_POSIX_VERSION)
#define MPLATFORM_POSIX 1

#elif __APPLE__
#define MPLATFORM_APPLE 1
#include <TargetConditionals.h>

#if TARGET_IPHONE_SIMULATOR
#define MPLATFORM_IOS 1
#define MPLATFORM_IOS_SIMULATOR 1
#elif TARGET_OS_IPHONE
#define MPLATFORM_IOS 1

#elif TARGET_OS_MAC
#define MPLATFORM_MAC 1
#else
#error "Unknown apple platform."
#endif
#else
#error "Unknown platform."
#endif

#ifdef MEXPORT

// Exports
#ifdef _MSC_VER
#define MGAPI __declspec(dllexport)
#else
#define MGAPI __attribute((visibility("default")))
#endif
#else

// Imports
#ifdef _MSC_VER
#define MGAPI __declspec(dllimport)
#else
#define MGAPI
#endif
#endif

// Inlining
#ifdef _MSC_VER
#define MGINLINE static __forceinline
#define MGNOINLINE __declspec(noinline)
#else
#define MGINLINE static inline
#define MGNOINLINE
#endif
