#include "serialization/serialize_prim.h"

#include "core/mg_memory.h"

static b8 writer_check_capacity(SerializationWriter* writer, size_t size) {
  if (writer->failed) return FALSE;

  if (size > writer->capacity - writer->offset) {
    writer->failed = TRUE;
    return FALSE;
  }
  return TRUE;
}

static b8 reader_check_capacity(SerializationReader* reader, size_t size) {
  if (reader->failed) return FALSE;

  if (size > reader->capacity - reader->offset) {
    reader->failed = TRUE;
    return FALSE;
  }
  return TRUE;
}

static void write_big_endian(u8* buf, u64 val, size_t size) {
  for (size_t i = 0; i < size; i++) {
    buf[i] = (u8)(val >> (8 * (size - 1 - i)));
  }
}
  

static u64 read_big_endian(const u8* buf, size_t size) {
  u64 val = 0;
  for (size_t i = 0; i < size; i++) {
    val = (val << 8) | buf[i];
  }
  return val;
}

void serialize_u16(u8* buf, u16 val) {
  write_big_endian(buf, val, 2);
}

void serialize_i16(u8* buf, i16 val) {
  serialize_u16(buf, (u16)val);
}

void serialize_u32(u8* buf, u32 val) {
  write_big_endian(buf, val, 4);
}

void serialize_i32(u8* buf, i32 val) {
  serialize_u32(buf, (u32)val);
}

void serialize_u64(u8* buf, u64 val) {
  write_big_endian(buf, val, 8);
}

void serialize_i64(u8* buf, i64 val) {
  serialize_u64(buf, (u64)val);
}

void serialize_f32(u8* buf, f32 val) {
  u32 bits;
  mg_memcpy(&bits, &val, sizeof(bits));
  serialize_u32(buf, bits);
}

void serialize_f64(u8* buf, f64 val) {
  u64 bits;
  mg_memcpy(&bits, &val, sizeof(bits));
  serialize_u64(buf, bits);
}

void serialize_char_buf(u8* buf, char* val, u64 length) {
  mg_memcpy(buf, val, length);
}

u16 deserialize_u16(const u8* buf) {
  return (u16)read_big_endian(buf, 2);
}

i16 deserialize_i16(const u8* buf) {
  u16 val = deserialize_u16(buf);
  if (val <= I16_MAX) return (i16)val;
  return (i16)(-1 - (i16)(U16_MAX - val));
}

u32 deserialize_u32(const u8* buf) {
  return (u32)read_big_endian(buf, 4);
}

i32 deserialize_i32(const u8* buf) {
  u32 val = deserialize_u32(buf);
  if (val <= I32_MAX) return (i32)val;
  return (i32)(-1 - (i32)(U32_MAX - val));
}

u64 deserialize_u64(const u8* buf) {
  return (u64)read_big_endian(buf, 8);
}

i64 deserialize_i64(const u8* buf) {
  u64 val = deserialize_u64(buf);
  if (val <= I64_MAX) return (i64)val;
  return (i64)(-1 - (i64)(U64_MAX - val));
}

f32 deserialize_f32(const u8* buf) {
  u32 bits = deserialize_u32(buf);
  f32 val;
  mg_memcpy(&val, &bits, sizeof(val));
  return val;
}

f64 deserialize_f64(const u8* buf) {
  u64 bits = deserialize_u64(buf);
  f64 val;
  mg_memcpy(&val, &bits, sizeof(val));
  return val;
}

void deserialize_char_buf(const u8* buf, char* val, u64 length) {
  mg_memcpy(val, buf, length);
}

void writer_u16(SerializationWriter* writer, u16 val) {
  if (!writer_check_capacity(writer, 2)) return;
  serialize_u16(writer->buf + writer->offset, val);
  writer->offset += 2;
}

void writer_i16(SerializationWriter* writer, i16 val) {
  if (!writer_check_capacity(writer, 2)) return;
  serialize_i16(writer->buf + writer->offset, val);
  writer->offset += 2;
}

void writer_u32(SerializationWriter* writer, u32 val) {
  if (!writer_check_capacity(writer, 4)) return;
  serialize_u32(writer->buf + writer->offset, val);
  writer->offset += 4;
}

void writer_i32(SerializationWriter* writer, i32 val) {
  if (!writer_check_capacity(writer, 4)) return;
  serialize_i32(writer->buf + writer->offset, val);
  writer->offset += 4;
}

void writer_u64(SerializationWriter* writer, u64 val)  {
  if (!writer_check_capacity(writer, 8)) return;
  serialize_u64(writer->buf + writer->offset, val);
  writer->offset += 8;
}

void writer_i64(SerializationWriter* writer, i64 val) {
  if (!writer_check_capacity(writer, 8)) return;
  serialize_i64(writer->buf + writer->offset, val);
  writer->offset += 8;
}

void writer_f32(SerializationWriter* writer, f32 val) {
  if (!writer_check_capacity(writer, 4)) return;
  serialize_f32(writer->buf + writer->offset, val);
  writer->offset += 4;
}

void writer_f64(SerializationWriter* writer, f64 val) {
  if (!writer_check_capacity(writer, 8)) return;
  serialize_f64(writer->buf + writer->offset, val);
  writer->offset += 8;
}

void writer_char_buf(SerializationWriter* writer, char* val, u64 length) {
  if (!writer_check_capacity(writer, length)) return;
  serialize_char_buf(writer->buf + writer->offset, val, length);
  writer->offset += length;
}

u16 reader_u16(SerializationReader* reader) {
  reader_check_capacity(reader, 2);
  u16 val = deserialize_u16(reader->buf + reader->offset);
  reader->offset += 2;
  return val;
}

i16 reader_i16(SerializationReader* reader) {
  reader_check_capacity(reader, 2);
  i16 val = deserialize_i16(reader->buf + reader->offset);
  reader->offset += 2;
  return val;
}

u32 reader_u32(SerializationReader* reader) {
  reader_check_capacity(reader, 4);
  u32 val = deserialize_u32(reader->buf + reader->offset);
  reader->offset += 4;
  return val;
}

i32 reader_i32(SerializationReader* reader) {
  reader_check_capacity(reader, 4);
  i32 val = deserialize_i32(reader->buf + reader->offset);
  reader->offset += 4;
  return val;
}

u64 reader_u64(SerializationReader* reader) {
  reader_check_capacity(reader, 8);
  u64 val = deserialize_u64(reader->buf + reader->offset);
  reader->offset += 8;
  return val;
}

i64 reader_i64(SerializationReader* reader) {
  reader_check_capacity(reader, 8);
  i64 val = deserialize_i64(reader->buf + reader->offset);
  reader->offset += 8;
  return val;
}

f32 reader_f32(SerializationReader* reader) {
  reader_check_capacity(reader, 4);
  f32 val = deserialize_f32(reader->buf + reader->offset);
  reader->offset += 4;
  return val;
  
}

f64 reader_f64(SerializationReader* reader) {
  reader_check_capacity(reader, 8);
  f64 val = deserialize_f64(reader->buf + reader->offset);
  reader->offset += 8;
  return val;
}

void reader_char_buf(SerializationReader* reader, char* val, u64 length) {
  if (!reader_check_capacity(reader, length)) return;
  deserialize_char_buf(reader->buf + reader->offset, val, length);
  reader->offset += length;
}

