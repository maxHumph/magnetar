/**
 * @file serialize_ecs.h
 */

#pragma once

#include "define.h"
#include "serialization.h"
#include "serialize_maths.h"
#include "ecs/ecs_types.h"
#include "ecs/scene/scene_compiler_types.h"

/* ---- Serialize ---- */

MGAPI void serialize_entity(SerializationWriter* writer, Entity* obj);
MGAPI void serialize_ccode(SerializationWriter* writer, CCode* obj);
MGAPI void serialize_cmesh(SerializationWriter* writer, CMesh* obj);
MGAPI void serialize_cmaterial(SerializationWriter* writer, CMaterial* obj);
MGAPI void serialize_cctexture(SerializationWriter* writer, CCTexture* obj);
MGAPI void serialize_cboxcollider3d(SerializationWriter* writer,
				    CBoxCollider3D* obj);
MGAPI void serialize_cballcollider3d(SerializationWriter* writer,
				     CBallCollider3D* obj);
MGAPI void serialize_amesh(SerializationWriter* writer, AMesh* obj);
MGAPI void serialize_atexture(SerializationWriter* writer, ATexture* obj);

MGAPI void serialize_scene_bin_header(SerializationWriter* writer,
				      scene_bin_header_t* obj);

/* ---- Deserialize ---- */

MGAPI void deserialize_entity(SerializationReader* reader, Entity* obj);
MGAPI void deserialize_ccode(SerializationReader* reader, CCode* obj);
MGAPI void deserialize_cmesh(SerializationReader* reader, CMesh* obj);
MGAPI void deserialize_cmaterial(SerializationReader* reader, CMaterial* obj);
MGAPI void deserialize_cctexture(SerializationReader* reader, CCTexture* obj);
MGAPI void deserialize_cboxcollider3d(SerializationReader* reader,
				    CBoxCollider3D* obj);
MGAPI void deserialize_cballcollider3d(SerializationReader* reader,
				     CBallCollider3D* obj);
MGAPI void deserialize_amesh(SerializationReader* reader, AMesh* obj);
MGAPI void deserialize_atexture(SerializationReader* reader, ATexture* obj);

MGAPI void deserialize_scene_bin_header(SerializationReader* reader,
					scene_bin_header_t* obj);

/* ---- Sizes ---- */

MGINLINE u64 serialized_size_entity(void) {
  return serialized_size_transform() + (sizeof(Handle32) * MAX_COMPONENT_INDEX);
}
/* serialized_size_ccode() */
MGINLINE u64 serialized_size_cmesh(void) { return sizeof(Handle32); }
MGINLINE u64 serialized_size_cmaterial(void) { return sizeof(Handle32); }
MGINLINE u64 serialized_size_cctexture(void) { return sizeof(Handle32); }
MGINLINE u64 serialized_size_ccamera(void) { return 3 * sizeof(f32); }
MGINLINE u64 serialized_size_cboxcollider3d(void) { return serialized_size_transform(); }
MGINLINE u64 serialized_size_cballcollider3d(void) { return serialized_size_transform(); }
MGINLINE u64 serialized_size_amesh(const AMesh* obj) { return string_get_length(obj->model_path); }
MGINLINE u64 serialized_size_atexture(const ATexture* obj) {
  return string_get_length(obj->image_path);
}
MGINLINE u64 serialized_size_scene_bin_header(void) {
  return (sizeof(char) * SCENE_BIN_SIG_SIZE) + (sizeof(i32) * MAX_SCENE_OBJ_INDEX);
}
