#include "scene_compiler.h"

#include "ecs/ecs_manager.h"
#include "ecs/scene/scene_parser.h"
#include "ecs/scene/scene_loader.h"
#include "data/darray.h"
#include "core/mg_memory.h"
#include "serialization/serialize_ecs.h"

#include <stdio.h>
#include <stddef.h>
#include <errno.h>
#include <string.h>

#if MPLATFORM_LINUX || MPLATFORM_APPLE
#include <unistd.h>
#include <limits.h>
#elif MPLATFORM_WINDOWS
#include <direct.h>
#define getcwd(a, b) _getcwd(a, b)
#define PATH_MAX MAX_PATH
#else
#error "Unsupported platform"
#endif

b8 scene_compile(SceneData* scene_data, StringView name) {
  
  String text_path = alloc_string(PATH_MAX);
  i32 text_path_length =
    snprintf(text_path, PATH_MAX, "%s/scene/%s.scene",
	     getcwd(NULL, 0), name);
  
  String bin_path = alloc_string(PATH_MAX);
  i32 bin_path_length =
    snprintf(bin_path, PATH_MAX, "%s/scene/%s.scenebin",
	     getcwd(NULL, 0), name);

  SceneIdentifiers* ids = create_scene_identifiers();
  if (!scene_open_from_text(scene_data, ids, text_path)) {
    MERROR_CORE("Failed to open: %s", text_path);
    return FALSE;
  }

  u64 size;
  u8* data = NULL_PTR;

  if (!scene_compiler_generate_data(scene_data, &data, &size)) {
    MERROR_CORE("Failed to generate scene data.");
    return FALSE;
  }

  if (!scene_compiler_write_file(bin_path, data, size)) {
    MERROR_CORE("Failed to write %s.scenebin.", bin_path);
    return FALSE;
  }

  mg_free(data, size, MEMORY_TAG_SCENE);

  if (!scene_data_clean(scene_data)) {
    MERROR_CORE("Failed to clean scene data.");
    return FALSE;
  }

  /*

  if (!scene_data_clean(scene_data)) {
    MERROR_CORE("Failed to unload scene.");
    return FALSE;
  }
  */

  return TRUE;
}

b8 scene_compiler_generate_data(SceneData* scene_data, u8** data, u64* size) {

  // @TODO_MAYBE: Find a way to make this funciton less verbose.
  
  scene_bin_header_t header = {};
  mg_memcpy(&header.signature, SCENE_BIN_SIG, SCENE_BIN_SIG_SIZE);

  String mesh_paths = NULL_PTR;
  String texture_paths = NULL_PTR;

  if (!scene_compiler_generate_header(scene_data, &header)) {
    MERROR_CORE("Failed to generate file header.");
    return FALSE;
  }

  if (!scene_compiler_calculate_size(scene_data, size, &header)) {
    MERROR_CORE("Failed to calculate output file size.");
    return FALSE;
  }

  *data = mg_malloc(*size, MEMORY_TAG_SCENE); // @TODO Free

  if(!scene_compiler_generate_buffer(scene_data, &header, *data, *size)) {
    MERROR_CORE("Failed to generate buffer data");
    return FALSE;
  }

  /*
  if (!scene_compiler_copy_data(scene_data, *data, &header)) {
    MERROR_CORE("Failed to copy data.");
    return FALSE;
  }
  */

  return TRUE;
}

b8 scene_compiler_generate_header(SceneData* scene_data,
				  scene_bin_header_t* header) {

  header->obj_counts[SCENE_OBJ_INDEX_ENTITY] =
    darray_get_length(scene_data->entities);
  
  header->obj_counts[SCENE_OBJ_INDEX_CODE] =
    darray_get_length(scene_data->codes);
  
  header->obj_counts[SCENE_OBJ_INDEX_MESH] =
    darray_get_length(scene_data->meshes);
  
  header->obj_counts[SCENE_OBJ_INDEX_MATERIAL] =
    darray_get_length(scene_data->materials);
  
  header->obj_counts[SCENE_OBJ_INDEX_TEXTURE] =
    darray_get_length(scene_data->textures);
  
  header->obj_counts[SCENE_OBJ_INDEX_CAMERA] =
    darray_get_length(scene_data->cameras);
  
  header->obj_counts[SCENE_OBJ_INDEX_BOX_COLLIDER_3D] =
    darray_get_length(scene_data->box_colliders_3d);
  
  header->obj_counts[SCENE_OBJ_INDEX_BALL_COLLIDER_3D] =
    darray_get_length(scene_data->ball_colliders_3d);

  header->obj_counts[SCENE_OBJ_INDEX_MESH_ASSET] = darray_get_length(scene_data->mesh_assets);
  
  header->obj_counts[SCENE_OBJ_INDEX_TEXTURE_ASSET] =
    darray_get_length(scene_data->texture_assets);
  
  return TRUE;
}

b8 scene_compiler_calculate_size(SceneData* scene_data, u64* size,
				 scene_bin_header_t* header) {

  /* OLD

  u32 mesh_paths_length = 0;
  for (u32 i = 0; i < darray_get_length(scene_data->mesh_assets); i++) {
    mesh_paths_length += string_get_raw_size(scene_data->mesh_assets[i].model_path);
  }
  
  u32 texture_paths_length = 0;
  for (u32 i = 0; i < darray_get_length(scene_data->texture_assets); i++) {
    texture_paths_length += string_get_raw_size(scene_data->texture_assets[i].image_path);
  }
  
  *size = sizeof(scene_bin_header_t) +
    (header->obj_counts[SCENE_OBJ_INDEX_ENTITY] * sizeof(Entity)) +
    (header->obj_counts[SCENE_OBJ_INDEX_CODE] * sizeof(CCode)) +
    (header->obj_counts[SCENE_OBJ_INDEX_MESH] * sizeof(CMesh)) +
    (header->obj_counts[SCENE_OBJ_INDEX_MATERIAL] * sizeof(CMaterial)) +
    (header->obj_counts[SCENE_OBJ_INDEX_TEXTURE] * sizeof(CCTexture)) +
    (header->obj_counts[SCENE_OBJ_INDEX_CAMERA] * sizeof(CCamera)) +
    (header->obj_counts[SCENE_OBJ_INDEX_BOX_COLLIDER_3D] *
     sizeof(CBoxCollider3D)) +
    (header->obj_counts[SCENE_OBJ_INDEX_BALL_COLLIDER_3D] *
     sizeof(CBallCollider3D)) +
    (header->obj_counts[SCENE_OBJ_INDEX_MESH_ASSET] * sizeof(AMesh)) +
    (header->obj_counts[SCENE_OBJ_INDEX_TEXTURE_ASSET] * sizeof(ATexture)) +
    mesh_paths_length + texture_paths_length;

  */

  *size =
    serialized_size_scene_bin_header() +
    (serialized_size_entity() * header->obj_counts[SCENE_OBJ_INDEX_ENTITY]) +
    (serialized_size_cmesh() * header->obj_counts[SCENE_OBJ_INDEX_MESH]) +
    (serialized_size_cmaterial() * header->obj_counts[SCENE_OBJ_INDEX_MATERIAL]) +
    (serialized_size_cctexture() * header->obj_counts[SCENE_OBJ_INDEX_TEXTURE]) +
    (serialized_size_ccamera() * header->obj_counts[SCENE_OBJ_INDEX_CAMERA]) +
    (serialized_size_cboxcollider3d() * header->obj_counts[SCENE_OBJ_INDEX_BOX_COLLIDER_3D]) +
    (serialized_size_cballcollider3d() * header->obj_counts[SCENE_OBJ_INDEX_BALL_COLLIDER_3D]);

  for (u64 i = 0; i < darray_get_length(scene_data->mesh_assets); i++) {
    *size += serialized_size_amesh(&scene_data->mesh_assets[i]);
  }

  for (u64 i = 0; i < darray_get_length(scene_data->texture_assets); i++) {
    *size += serialized_size_atexture(&scene_data->texture_assets[i]);
  }
  
  return TRUE;
}

b8 scene_compiler_generate_buffer(SceneData* scene_data,
				  scene_bin_header_t* header, u8* buf,
				  size_t size) {
  SerializationWriter writer;
  serialization_writer_init(&writer, buf, size);
  serialize_scene_bin_header(&writer, header);
  for (u64 i = 0; i < header->obj_counts[SCENE_OBJ_INDEX_ENTITY]; i++) {
    serialize_entity(&writer, &scene_data->entities[i]);
  }
  for (u64 i = 0; i < header->obj_counts[SCENE_OBJ_INDEX_CODE]; i++) {
    serialize_ccode(&writer, &scene_data->codes[i]);
  }
  for (u64 i = 0; i < header->obj_counts[SCENE_OBJ_INDEX_MESH]; i++) {
    serialize_cmesh(&writer, &scene_data->meshes[i]);
  }
  for (u64 i = 0; i < header->obj_counts[SCENE_OBJ_INDEX_MATERIAL]; i++) {
    serialize_cmaterial(&writer, &scene_data->materials[i]);
  }
  for (u64 i = 0; i < header->obj_counts[SCENE_OBJ_INDEX_TEXTURE]; i++) {
    serialize_cctexture(&writer, &scene_data->textures[i]);
  }
  for (u64 i = 0; i < header->obj_counts[SCENE_OBJ_INDEX_BOX_COLLIDER_3D]; i++) {
    serialize_cboxcollider3d(&writer, &scene_data->box_colliders_3d[i]);
  }
  for (u64 i = 0; i < header->obj_counts[SCENE_OBJ_INDEX_BALL_COLLIDER_3D]; i++) {
    serialize_cballcollider3d(&writer, &scene_data->ball_colliders_3d[i]);
  }
  for (u64 i = 0; i < header->obj_counts[SCENE_OBJ_INDEX_MESH_ASSET]; i++) {
    serialize_amesh(&writer, &scene_data->mesh_assets[i]);
  }
  for (u64 i = 0; i < header->obj_counts[SCENE_OBJ_INDEX_TEXTURE_ASSET]; i++) {
    serialize_atexture(&writer, &scene_data->texture_assets[i]);
  }
  return TRUE;
}


b8 scene_compiler_write_file(StringView path, u8* data, u64 size) {

  FILE* file;
  file = fopen(path, "wb");
  if (file == NULL) {
    MERROR_CORE("%d: %s", errno, strerror(errno));
    return FALSE;
  }
  if (fwrite(data, sizeof(char), size, file) != size) {
    MERROR_CORE("Failed to write file: %s", path);
    return FALSE;
  }

  fclose(file);
  
  return TRUE;
}
