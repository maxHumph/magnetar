#include "game.h"

#include <core/log.h>
#include <core/mg_memory.h>
#include <core/input.h>
#include <ecs/ecs.h>
#include <ecs/scene/scene_loader.h>
#include <ecs/scene/scene_compiler.h>
#include <asset/mg3d.h>

#include "player/player_movement.h"

static SceneData* scene_data;
static Entity* player;
static Entity* dognut;

b8 game_initalize(Game* game_instance) {

  MDEBUG("game_initialize() was called");
  MINFO(get_memory_usage_string());

  //mg3d_from_obj("../test/res/models/crate.obj", "../test/res/models/crate.mg3d");
  /* 
  if (!scene_load(&test_scene)) {
    MERROR_CORE("Failed to load scene: %s", test_scene.name);
    return FALSE;
  }
  MTRACE("|| Scene: %s || -------- (%u) entities --------", test_scene.name, test_scene.entity_count);
  */

  scene_data = get_scene_data_ptr();


  MINFO(get_memory_usage_string());


  return TRUE;
}

b8 on_update(Game* game_instance, f64 delta_time) {

  if (key_down(KEY_C) && !key_down_prev(KEY_C)) {
    if (!scene_compile(scene_data, "test_scene")) {
      MERROR("Faile to compile test scene.");
      return FALSE;
    }
  }
  if (key_down(KEY_L) && !scene_data->scene_loaded &&
      !key_down_prev(KEY_L)) {
    if (!scene_load("test_scene")) {
      MERROR("Failed to load test scene.");
      return FALSE;
    }
    if(!camera_set_active(0)) {
      MERROR("Failed to set player camera");
      return FALSE;
    }
    player = &scene_data->entities[0];
    //dognut = &scene_data->entities[1];
  }

  if (key_down(KEY_U) && scene_data->scene_loaded) {
    scene_unload();
  }

  if (scene_data->scene_loaded) {
    do_player_movement(player);
    /*
    dognut->transform.rotation =
      quat_mul(dognut->transform.rotation,
	       quat_from_euler((Vec3){M_TO_RAD(3.0f),
	       0.0f, 0.0f}));
	       */
  }




  return TRUE;
}

b8 on_render(Game* game_instance, f64 delta_time) {
  /* MDEBUG("on_render() was called"); */
  return TRUE;
}

void on_resize(Game* game_instance, u16 width, u16 height) {
  MDEBUG("on_resize() was called");
}
