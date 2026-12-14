/**
 * @file serialization.h
 */

#pragma once

#include "define.h"

typedef struct SerializationWriter {
  u8* buf;
  size_t capacity;
  size_t offset;
  b8 failed;
} SerializationWriter;

typedef struct SerializationReader {
  const u8* buf;
  size_t capacity;
  size_t offset;
  b8 failed;
} SerializationReader;

MGAPI void serialization_writer_init(SerializationWriter* writer, u8* buf,
				     size_t capacity);

MGAPI void serialization_reader_init(SerializationReader* reader, const u8* buf,
				     size_t capacity);


