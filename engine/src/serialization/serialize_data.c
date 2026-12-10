#include "serialize_data.h"

void serialize_string(SerializationWriter* writer, StringView val) {
  u64 length = string_get_length(val);
  writer_u64(writer, length);
  writer_char_buf(writer, val, length);
}

String deserialize_string(SerializationReader* reader) {
  u64 length = reader_u64(reader);
  String str = alloc_string(length);
  reader_char_buf(reader, str, length);
  return str;
}
