#include "serialization/serialize_prim.h"

#include "core/mg_memory.h"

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
