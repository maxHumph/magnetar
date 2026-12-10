#include "serialization/serialize_ecs.h"

#include "core/mg_memory.h"
#include "serialize_prim.h"
#include "serialize_data.h"
#include "serialize_maths.h"

 
void serialize_entity(SerializationWriter* writer, Entity* obj) {
  serialize_transform(writer, &obj->transform);
  for (int i = 0; i < MAX_COMPONENT_INDEX; i++) {
    writer_u32(writer, obj->components[i]);
  }
}

void serialize_ccode(SerializationWriter* writer, CCode* obj) {
  MFATAL_CORE("serialize_ccode() not implemented");
}

void serialize_cmesh(SerializationWriter* writer, CMesh* obj) {
  writer_u32(writer, obj->mesh_asset_handle);
}

void serialize_cmaterial(SerializationWriter* writer, CMaterial* obj) {
  writer_u32(writer, obj->texture_handle);
}

void serialize_cctexture(SerializationWriter* writer, CCTexture* obj) {
  writer_u32(writer, obj->texture_asset_handle);
}

void serialize_cboxcollider3d(SerializationWriter* writer,
			      CBoxCollider3D* obj) {
  serialize_transform(writer, &obj->transform);
}

void serialize_cballcollider3d(SerializationWriter* writer,
			       CBallCollider3D* obj) {
  serialize_transform(writer, &obj->transform);
}

void serialize_amesh(SerializationWriter* writer, AMesh* obj) {
  serialize_string(writer, obj->model_path);
}

void serialize_atexture(SerializationWriter* writer, ATexture* obj) {
  serialize_string(writer, obj->image_path);
}

void serialize_scene_bin_header(SerializationWriter* writer,
				scene_bin_header_t* obj) {
  writer_char_buf(writer, obj->signature, SCENE_BIN_SIG_SIZE);
  for (int i = 0; i < MAX_SCENE_OBJ_INDEX; i++) {
    writer_i32(writer, obj->obj_counts[i]);
  }
}

void deserialize_entity(SerializationReader* reader, Entity* obj) {
  deserialize_transform(reader, &obj->transform);
  for (int i = 0; i < MAX_COMPONENT_INDEX; i++) {
    obj->components[i] = reader_u32(reader);
  }
}

void deserialize_ccode(SerializationReader* reader, CCode* obj) {
  MFATAL_CORE("deserialize_ccode() not implemented");
}

void deserialize_cmesh(SerializationReader* reader, CMesh* obj) {
  obj->mesh_asset_handle = reader_u32(reader);
}

void deserialize_cmaterial(SerializationReader* reader, CMaterial* obj) {
  obj->texture_handle = reader_u32(reader);
}

void deserialize_cctexture(SerializationReader* reader, CCTexture* obj) {
  obj->texture_asset_handle = reader_u32(reader);
}

void deserialize_cboxcollider3d(SerializationReader* reader,
				CBoxCollider3D* obj) {
  deserialize_transform(reader, &obj->transform);
}

void deserialize_cballcollider3d(SerializationReader* reader,
				 CBallCollider3D* obj) {
  deserialize_transform(reader, &obj->transform);
}

void deserialize_amesh(SerializationReader* reader, AMesh* obj) {
  obj->model_path = deserialize_string(reader);
}

void deserialize_atexture(SerializationReader* reader, ATexture* obj) {
  obj->image_path = deserialize_string(reader);
}

void deserialize_scene_bin_header(SerializationReader* reader,
				  scene_bin_header_t* obj) {
  reader_char_buf(reader, obj->signature, SCENE_BIN_SIG_SIZE);
  for (int i = 0; i < MAX_SCENE_OBJ_INDEX; i++) {
    obj->obj_counts[i] = reader_i32(reader);
  }
}

