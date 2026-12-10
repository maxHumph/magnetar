/**
 * @file serialize_maths.h
 */

#pragma once

#include "define.h"
#include "serialization.h"
#include "maths/vector.h"
#include "maths/transform.h"

MGAPI void serialize_vec3(SerializationWriter* writer, Vec3* obj);
MGAPI void serialize_vec4(SerializationWriter* writer, Vec4* obj);

MGAPI void serialize_transform(SerializationWriter* writer, Transform* obj);

MGAPI void deserialize_vec3(SerializationReader* reader, Vec3* obj);
MGAPI void deserialize_vec4(SerializationReader* reader, Vec4* obj);

MGAPI void deserialize_transform(SerializationReader* reader, Transform* obj);

MGINLINE u64 serialized_size_vec3(void) { return 3 * sizeof(f32); }
MGINLINE u64 serialized_size_vec4(void) { return 4 * sizeof(f32); }
MGINLINE u64 serialized_size_transform(void) {
  return (2 * serialized_size_vec3()) + serialized_size_vec4();
}
