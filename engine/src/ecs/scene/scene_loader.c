#include "scene_loader.h"

#include "define.h"
#include "core/mg_memory.h"
#include "ecs/scene/scene_compiler.h"
#include "renderer/renderer_frontend.h"
#include "scene_parser.h"
#include "data/darray.h"
#include "asset/mg3d.h"
#include "asset/texture.h"
#include "ecs/ecs_manager.h"
#include "serialization/serialize_ecs.h"

#include <stdio.h>
#include <stddef.h>
#include <errno.h>
#include <string.h>

#if MPLATFORM_LINUX || MPLATFORM_APPLE
#include <unistd.h>
#elif MPLATFORM_WINDOWS
#include <direct.h>
#define getcwd(a, b) _getcwd(a, b)
#else
#error "Unsupported platform"
#endif

MGAPI b8 scene_load(StringView name) {


  String path = alloc_string(FILENAME_MAX);
  i32 path_length = snprintf(path, string_get_length(path), "%s/scene/%s.scenebin",
			     getcwd(NULL, 0), name);
  if (path_length < 0) {
    MERROR_CORE("Failed to format scene path. Returned: %d", path_length);
    return FALSE;
  }

  if (path_length > FILENAME_MAX) {
    MERROR_CORE("Scene path exceeds FILENAME_MAX (%d): %d",
		FILENAME_MAX, path_length);
    
    return FALSE;
  }

  SceneData* data = get_scene_data_ptr();

  if (!scene_load_binary(data, path)) {
    MERROR_CORE("Failed to load scene binary");
    return FALSE;
  }

  MTRACE_CORE("Loaded Scene ECS Data.");
  MTRACE("mesh asset array ptr: %ull", data->mesh_assets);

  if (!scene_load_assets(data)) {
    MERROR_CORE("Failed to load assets");
    return FALSE;
  }

  MTRACE_CORE("Loaded Scene Asset data.");

  data->scene_loaded = TRUE;

  if (!scene_get_drawable_handles(data)) {
    MERROR_CORE("Failed to get drawable handles.");
    return FALSE;
  }

  MTRACE_CORE("Got Scene Drawable Handles");

  /*

  MTRACE("%u", darray_get_length(ids->entities));
  for (u32 i = 0; i < darray_get_length(ids->entities); i++) {
    MTRACE("%s", ids->entities[i]);
  }

  for (u32 i = 0; i < darray_get_length(ids->meshes); i++) {
    MTRACE("%s", ids->meshes[i]);
  }

  for (u32 i = 0; i < darray_get_length(ids->textures); i++) {
    MTRACE("%s", ids->textures[i]);
  }

  MTRACE("%u", data->entities[1].components[COMPONENT_INDEX_MATERIAL]);
  MTRACE("%u", data->materials[0].texture_handle);

  MTRACE("%s", ids->textures[0]);
  */

  if (!renderer_load_scene()) {
    MERROR_CORE("Renderer failed to load scene: %s", name);
    return FALSE;
  }

  return TRUE;
}
/*
b8 scene_unload(StringView) {
  return FALSE;
}
*/

b8 scene_data_clean(SceneData* data) {
  data->scene_loaded = FALSE;

  if (data->entities) darray_destroy(data->entities);
  data->entities = NULL_PTR;
  if (data->drawable_handles) darray_destroy(data->drawable_handles);
  data->drawable_handles = NULL_PTR;
  
  data->active_camera_entity = NULL_HANDLE_32;

  if (data->codes) darray_destroy(data->codes);
  data->codes = NULL_PTR;
  if (data->meshes) darray_destroy(data->meshes);
  data->meshes = NULL_PTR;
  if (data->materials) darray_destroy(data->materials);
  data->materials = NULL_PTR;
  if (data->textures) darray_destroy(data->textures);
  data->textures = NULL_PTR;
  if (data->cameras) darray_destroy(data->cameras);
  data->cameras = NULL_PTR;
  if (data->box_colliders_3d) darray_destroy(data->box_colliders_3d);
  data->box_colliders_3d = NULL_PTR;
  if (data->ball_colliders_3d) darray_destroy(data->ball_colliders_3d);
  data->ball_colliders_3d = NULL_PTR;

  if (data->mesh_assets) {
    for (u32 i = 0; i < darray_get_length(data->mesh_assets); i++) {
      if (data->mesh_assets[i].model_path) {
	string_destroy(data->mesh_assets[i].model_path);
      }
    }
    darray_destroy(data->mesh_assets);
  }
  data->mesh_assets = NULL_PTR;

  if (data->texture_assets) {
    for (u32 i = 0; i < darray_get_length(data->texture_assets); i++) {
      if (data->texture_assets[i].image_path) {
	string_destroy(data->texture_assets[i].image_path);
      }
    }
    darray_destroy(data->texture_assets);
  }
  data->texture_assets = NULL_PTR;

  return TRUE;
}

b8 scene_load_binary(SceneData* scene_data, StringView path) {

  b8 result = FALSE;

  char* file_data = NULL_PTR;
  u64 data_size = 0;

  char* sig = NULL_PTR;

  if (!scene_data_clean(scene_data)) {
    MERROR_CORE("Failed to clean scene data.");
    goto cleanup;
  }

  if (!scene_loader_get_file_data(path, &file_data, &data_size)) {
    MERROR_CORE("Failed to get data from: %s", path);
    goto cleanup;
  }

  if (data_size < sizeof(scene_bin_header_t)) {
    MERROR_CORE("File is not large enough to contain a scene_bin_header_t.");
    goto cleanup;
  }

  u64 copy_size = 0;
  u64 offset = 0;

  scene_bin_header_t header;
  
  SerializationReader reader;
  serialization_reader_init(&reader, file_data, data_size);

  deserialize_scene_bin_header(&reader, &header);
  sig = mg_malloc(SCENE_BIN_SIG_SIZE + 1, MEMORY_TAG_STRING);
  mg_memcpy(sig, header.signature, SCENE_BIN_SIG_SIZE + 1);
  sig[SCENE_BIN_SIG_SIZE] = '\0';
  if (strcmp(sig, SCENE_BIN_SIG) != 0) {
    MERROR_CORE(".scenebin file has incorrect signature: %s", sig);
    goto cleanup;
  }

  
  // @TODO: Check for file signature.

  scene_data->drawable_handles = darray_create(Handle32);

  scene_data->entities =
    darray_create_reserved(Entity, header.obj_counts[SCENE_OBJ_INDEX_ENTITY]);

  scene_data->codes =
    darray_create_reserved(CCode, header.obj_counts[SCENE_OBJ_INDEX_CODE]);
  
  scene_data->meshes =
    darray_create_reserved(CMesh, header.obj_counts[SCENE_OBJ_INDEX_MESH]);
  
  scene_data->materials =
    darray_create_reserved(CMaterial,
			   header.obj_counts[SCENE_OBJ_INDEX_MATERIAL]);
  scene_data->textures =
    darray_create_reserved(CCTexture, header.obj_counts[SCENE_OBJ_INDEX_TEXTURE]);
  
  scene_data->cameras =
    darray_create_reserved(CCamera, header.obj_counts[SCENE_OBJ_INDEX_CAMERA]);
  
  scene_data->box_colliders_3d =
    darray_create_reserved(CBoxCollider3D,
			   header.obj_counts[SCENE_OBJ_INDEX_BOX_COLLIDER_3D]);
  
  scene_data->ball_colliders_3d =
    darray_create_reserved(CBallCollider3D,
			   header.obj_counts[SCENE_OBJ_INDEX_BALL_COLLIDER_3D]);
  
  scene_data->mesh_assets =
    darray_create_reserved(AMesh, header.obj_counts[SCENE_OBJ_INDEX_MESH_ASSET]);
  
  scene_data->texture_assets =
    darray_create_reserved(ATexture,
			   header.obj_counts[SCENE_OBJ_INDEX_TEXTURE_ASSET]);




  for (u64 i = 0; i < header.obj_counts[SCENE_OBJ_INDEX_ENTITY]; i++) {
    deserialize_entity(&reader, &scene_data->entities[i]);
  }
  for (u64 i = 0; i < header.obj_counts[SCENE_OBJ_INDEX_CODE]; i++) {
    deserialize_ccode(&reader, &scene_data->codes[i]);
  }
  for (u64 i = 0; i < header.obj_counts[SCENE_OBJ_INDEX_MESH]; i++) {
    deserialize_cmesh(&reader, &scene_data->meshes[i]);
  }
  for (u64 i = 0; i < header.obj_counts[SCENE_OBJ_INDEX_MATERIAL]; i++) {
    deserialize_cmaterial(&reader, &scene_data->materials[i]);
  }
  for (u64 i = 0; i < header.obj_counts[SCENE_OBJ_INDEX_TEXTURE]; i++) {
    deserialize_cctexture(&reader, &scene_data->textures[i]);
  }
  for (u64 i = 0; i < header.obj_counts[SCENE_OBJ_INDEX_BOX_COLLIDER_3D]; i++) {
    deserialize_cboxcollider3d(&reader, &scene_data->box_colliders_3d[i]);
  }
  for (u64 i = 0; i < header.obj_counts[SCENE_OBJ_INDEX_BALL_COLLIDER_3D]; i++) {
    deserialize_cballcollider3d(&reader, &scene_data->ball_colliders_3d[i]);
  }
  for (u64 i = 0; i < header.obj_counts[SCENE_OBJ_INDEX_MESH_ASSET]; i++) {
    deserialize_amesh(&reader, &scene_data->mesh_assets[i]);
  }
  for (u64 i = 0; i < header.obj_counts[SCENE_OBJ_INDEX_TEXTURE_ASSET]; i++) {
    deserialize_atexture(&reader, &scene_data->texture_assets[i]);
  }

  /* ---- OLD ----

  MTRACE("mesh asset array ptr: %ull", scene_data->mesh_assets);

  // @TODO: This memory moght be aligned wrong.

  if (!scene_loader_helper_copy_sec(&scene_data->entities, file_data, &offset,
				    header.obj_counts[SCENE_OBJ_INDEX_ENTITY],
				    sizeof(Entity), data_size)) {
    MERROR_CORE("Failed to load entities");
    goto cleanup;
  }

  if (!scene_loader_helper_copy_sec(&scene_data->codes, file_data, &offset,
				    header.obj_counts[SCENE_OBJ_INDEX_CODE],
				    sizeof(CCode), data_size)) {
    MERROR_CORE("Failed to load code components");
    goto cleanup;
  }

  if (!scene_loader_helper_copy_sec(&scene_data->meshes, file_data, &offset,
				    header.obj_counts[SCENE_OBJ_INDEX_MESH],
				    sizeof(CMesh), data_size)) {
    MERROR_CORE("Failed to load mesh components");
    goto cleanup;
  }

  if (!scene_loader_helper_copy_sec(&scene_data->materials, file_data, &offset,
				    header.obj_counts[SCENE_OBJ_INDEX_MATERIAL],
				    sizeof(CMaterial), data_size)) {
    MERROR_CORE("Failed to load material components");
    goto cleanup;
  }

  if (!scene_loader_helper_copy_sec(&scene_data->textures, file_data, &offset,
				    header.obj_counts[SCENE_OBJ_INDEX_TEXTURE],
				    sizeof(CCTexture), data_size)) {
    MERROR_CORE("Failed to load texture components");
    goto cleanup;
  }

  if (!scene_loader_helper_copy_sec(&scene_data->cameras, file_data, &offset,
				    header.obj_counts[SCENE_OBJ_INDEX_CAMERA],
				    sizeof(CCamera), data_size)) {
    MERROR_CORE("Failed to load camera components");
    goto cleanup;
  }

  if (!scene_loader_helper_copy_sec(&scene_data->box_colliders_3d, file_data,
				    &offset, header.obj_counts
				    [SCENE_OBJ_INDEX_BOX_COLLIDER_3D],
				    sizeof(CBoxCollider3D), data_size)) {
    MERROR_CORE("Failed to load box collider 3d components");
    goto cleanup;
  }

  if (!scene_loader_helper_copy_sec(&scene_data->ball_colliders_3d, file_data,
				    &offset, header.obj_counts
				    [SCENE_OBJ_INDEX_BALL_COLLIDER_3D],
				    sizeof(CBallCollider3D), data_size)) {
    MERROR_CORE("Failed to load ball collider 3d components");
    goto cleanup;
  }

    MTRACE("before mesh asset array ptr: %ull", scene_data->mesh_assets);

  if (!scene_loader_helper_copy_sec(&scene_data->mesh_assets, file_data, &offset,
				    header.obj_counts
				    [SCENE_OBJ_INDEX_MESH_ASSET], sizeof(AMesh),
				    data_size)) {
    MERROR_CORE("Failed to load mesh assets structs");
    goto cleanup;
  }

    MTRACE("after  mesh asset array ptr: %ull", scene_data->mesh_assets);

  if (!scene_loader_helper_copy_sec(&scene_data->texture_assets, file_data,
				    &offset, header.obj_counts
				    [SCENE_OBJ_INDEX_TEXTURE_ASSET],
				    sizeof(ATexture), data_size)) {
    MERROR_CORE("Failed to load texture asset structs");
    goto cleanup;
  }

  //MTRACE_CORE("%s", file_data + offset);


  result = TRUE;

  */

  result = TRUE;

 cleanup:
  
  if (file_data) mg_free(file_data, data_size, MEMORY_TAG_SCENE);
  if (sig) mg_free(sig, SCENE_BIN_SIG_SIZE + 1, MEMORY_TAG_STRING);

  if (!result) {
    if (!scene_data_clean(scene_data)) {
      MERROR_CORE("Failed to clean scene data.");
      result = FALSE;
    }
  }


  MTRACE("%u", result);
  
  return result;
}

b8 scene_load_assets(SceneData* data) {

    MTRACE("mesh asset array ptr: %ull", data->mesh_assets);

  if (!scene_load_mesh_assets(data)) {
    MERROR_CORE("Failed to load mesh assets.");
    return FALSE;
  }

  if (!scene_load_texture_assets(data)) {
    MERROR_CORE("Failed to load texture assets.");
    return FALSE;
  }
  
  return TRUE;
}


b8 scene_load_mesh_assets(SceneData* data) {

    MTRACE("mesh asset array ptr: %ull", data->mesh_assets);

  //MTRACE_CORE("%u", darray_get_length(data->mesh_assets));
  MTRACE_CORE("%s", data->mesh_assets[0].model_path);

  for (u32 i = 0; i < darray_get_length(data->mesh_assets); i++) {
    AMesh* mesh = &data->mesh_assets[i];
    if (!mg3d_load(mesh->model_path, &mesh->vertices,
		   &mesh->vertex_count, &mesh->indices,
		   &mesh->index_count)) {
      MERROR_CORE("Failed to load mesh file: %s", mesh->model_path);
      return FALSE;
    }
  }

  return TRUE;
}

b8 scene_load_texture_assets(SceneData* data) {

  MTRACE_CORE("%u", darray_get_length(data->texture_assets));
  MTRACE_CORE("%s", data->texture_assets[0].image_path);

  for (u32 i = 0; i < darray_get_length(data->texture_assets); i++) {
    ATexture* texture = &data->texture_assets[i];
    if (!load_texture(texture->image_path, &texture->texture_data,
		      &texture->width, &texture->height,
		      &texture->channels)) {
      MERROR_CORE("Failed to load %s", texture->image_path);
      return FALSE;
    }
  }

  return TRUE;
}

static b8 scene_get_drawable_handles(SceneData* data) {

  for (u32 i = 0; i < darray_get_length(data->entities); i++) {
    if (data->entities[i].components[COMPONENT_INDEX_MESH] !=
	NULL_HANDLE_32) {

      darray_push(data->drawable_handles, i);
    }
  }

  return TRUE;
}

static b8 scene_loader_get_file_data(StringView path, char** data, u64* size) {

  FILE* file;
  file = fopen(path, "rb");
  if (file == NULL) {
    MERROR_CORE("%d: %s", errno, strerror(errno));
    return FALSE;
  }

  fseek(file, 0, SEEK_END);
  *size = ftell(file);
  *data = mg_malloc(*size * sizeof(char), MEMORY_TAG_SCENE);

  fseek(file, 0, SEEK_SET);
  if (*data) {
    fread(*data, sizeof(char), *size, file);
  } else {
    MERROR_CORE("%d: %s", errno, strerror(errno));
    return FALSE;
  }

  fclose(file);

  return TRUE;
}

static b8 scene_loader_helper_copy_sec(void* dest, void* src, u64* offset,
				       u64 count, u64 stride, u64 data_size) {

  u64 copy_size = count * stride;
   
  if (copy_size > data_size - *offset) {
    MERROR_CORE("Invalid scenebin section size");
    return FALSE;
  }

  mg_memcpy(dest, src + *offset, copy_size);
  darray_set_length(dest, count);
  *offset += copy_size;
  return TRUE;
}
