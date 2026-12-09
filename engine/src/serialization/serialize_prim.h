/**
 * @file serialize_prim.h
 *
 * All serialize_X functions in this file require a preallocated buffer with the correct amount
 * of space.
 */

#pragma once

#include "define.h"
#include "serialization/serialization.h"

MGAPI void serialize_u16(u8* buf, u16 val);
MGAPI void serialize_i16(u8* buf, i16 val);
MGAPI void serialize_u32(u8* buf, u32 val);
MGAPI void serialize_i32(u8* buf, i32 val);
MGAPI void serialize_u64(u8* buf, u64 val);
MGAPI void serialize_i64(u8* buf, i64 val);

MGAPI void serialize_f32(u8* buf, f32 val);
MGAPI void serialize_f64(u8* buf, f64 val);

MGAPI u16 deserialize_u16(const u8* buf);
MGAPI i16 deserialize_i16(const u8* buf);
MGAPI u32 deserialize_u32(const u8* buf);
MGAPI i32 deserialize_i32(const u8* buf);
MGAPI u64 deserialize_u64(const u8* buf);
MGAPI i64 deserialize_i64(const u8* buf);

MGAPI f32 deserialize_f32(const u8* buf);
MGAPI f64 deserialize_f64(const u8* buf);
