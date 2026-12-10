/**
 * @file scene_compiler_types.h
 */

#pragma once

#define SCENE_BIN_SIG_SIZE 4

typedef enum SceneObjIndex {
  SCENE_OBJ_INDEX_ENTITY,
  
  SCENE_OBJ_INDEX_CODE,
  SCENE_OBJ_INDEX_MESH,
  SCENE_OBJ_INDEX_MATERIAL,
  SCENE_OBJ_INDEX_TEXTURE,
  SCENE_OBJ_INDEX_CAMERA,
  SCENE_OBJ_INDEX_BOX_COLLIDER_3D,
  SCENE_OBJ_INDEX_BALL_COLLIDER_3D,

  SCENE_OBJ_INDEX_MESH_ASSET,
  SCENE_OBJ_INDEX_TEXTURE_ASSET,

  MAX_SCENE_OBJ_INDEX
} SceneObjIndex;

typedef struct scene_bin_header_t {

  char signature[SCENE_BIN_SIG_SIZE];
  i32 obj_counts[MAX_SCENE_OBJ_INDEX];
    
} scene_bin_header_t;
