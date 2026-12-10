#include "serialize_maths.h"

#include "serialize_prim.h"

void serialize_vec3(SerializationWriter* writer, Vec3* obj) {
  writer_f32(writer, obj->x);
  writer_f32(writer, obj->y);
  writer_f32(writer, obj->z);
}

void serialize_vec4(SerializationWriter* writer, Vec4* obj) {
  writer_f32(writer, obj->x);
  writer_f32(writer, obj->y);
  writer_f32(writer, obj->z);
  writer_f32(writer, obj->w);
}

void serialize_transform(SerializationWriter* writer, Transform* obj) {
  serialize_vec3(writer, &obj->position);
  serialize_vec4(writer, &obj->rotation);
  serialize_vec3(writer, &obj->scale);
}

void deserialize_vec3(SerializationReader* reader, Vec3* obj) {
  obj->x = reader_f32(reader);
  obj->y = reader_f32(reader);
  obj->z = reader_f32(reader);
}

void deserialize_vec4(SerializationReader* reader, Vec4* obj) {
  obj->x = reader_f32(reader);
  obj->y = reader_f32(reader);
  obj->z = reader_f32(reader);
  obj->w = reader_f32(reader);
}

void deserialize_transform(SerializationReader* reader, Transform* obj) {
  deserialize_vec3(reader, &obj->position);
  deserialize_vec4(reader, &obj->rotation);
  deserialize_vec3(reader, &obj->scale);
}
