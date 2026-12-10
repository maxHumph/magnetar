/**
 * @file serialize_prim.h
 *
 * All serialize_X functions in this file require a preallocated buffer with the correct amount
 * of space.
 */

#pragma once

#include "define.h"
#include "serialization.h"
#include "data/mg_string.h"

MGAPI void serialize_u16(u8* buf, u16 val);
MGAPI void serialize_i16(u8* buf, i16 val);
MGAPI void serialize_u32(u8* buf, u32 val);
MGAPI void serialize_i32(u8* buf, i32 val);
MGAPI void serialize_u64(u8* buf, u64 val);
MGAPI void serialize_i64(u8* buf, i64 val);

MGAPI void serialize_f32(u8* buf, f32 val);
MGAPI void serialize_f64(u8* buf, f64 val);

MGAPI void serialize_char_buf(u8* buf, char* val, u64 length);

MGAPI u16 deserialize_u16(const u8* buf);
MGAPI i16 deserialize_i16(const u8* buf);
MGAPI u32 deserialize_u32(const u8* buf);
MGAPI i32 deserialize_i32(const u8* buf);
MGAPI u64 deserialize_u64(const u8* buf);
MGAPI i64 deserialize_i64(const u8* buf);

MGAPI f32 deserialize_f32(const u8* buf);
MGAPI f64 deserialize_f64(const u8* buf);

MGAPI void deserialize_char_buf(const u8* buf, char* val, u64 length);

MGAPI void writer_u16(SerializationWriter* writer, u16 val);
MGAPI void writer_i16(SerializationWriter* writer, i16 val);
MGAPI void writer_u32(SerializationWriter* writer, u32 val);
MGAPI void writer_i32(SerializationWriter* writer, i32 val);
MGAPI void writer_u64(SerializationWriter* writer, u64 val);
MGAPI void writer_i64(SerializationWriter* writer, i64 val);

MGAPI void writer_f32(SerializationWriter* writer, f32 val);
MGAPI void writer_f64(SerializationWriter* writer, f64 val);

MGAPI void writer_char_buf(SerializationWriter* writer, char* val, u64 length);

MGAPI u16 reader_u16(SerializationReader* reader);
MGAPI i16 reader_i16(SerializationReader* reader);
MGAPI u32 reader_u32(SerializationReader* reader);
MGAPI i32 reader_i32(SerializationReader* reader);
MGAPI u64 reader_u64(SerializationReader* reader);
MGAPI i64 reader_i64(SerializationReader* reader);

MGAPI f32 reader_f32(SerializationReader* reader);
MGAPI f64 reader_f64(SerializationReader* reader);

MGAPI void reader_char_buf(SerializationReader* reader, char* val, u64 length);

