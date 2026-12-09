#include "serialization.h"

void serialization_writer_init(SerializationWriter* writer, u8* buf, size_t capacity) {
  writer->buf = buf;
  writer->capacity = capacity;
  writer->offset = 0;
  writer->failed = FALSE;
}

void serialization_reader_init(SerializationReader* reader, const u8* buf, size_t capacity) {
  reader->buf = buf;
  reader->capacity = capacity;
  reader->offset = 0;
  reader->failed = FALSE;
}
