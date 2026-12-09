#include "renderer/renderer_frontend.h"

#include "core/log.h"
#include "core/mg_memory.h"
#include "define.h"
#include "game_interface.h"
#include "renderer/renderer_backend.h"

static RendererBackend* renderer_backend = NULL_PTR;

b8 renderer_init(Game* game_instance, PlatformState* platform_state) {
  renderer_backend =
    mg_malloc(sizeof(RendererBackend), MEMORY_TAG_RENDERER);

  if (!renderer_backend_create(game_instance->application_info.
			       renderer_api,
                               game_instance->application_info.
			       start_title,
			       renderer_backend)) {

    MFATAL_CORE("Failed to create renderer backend");
    return FALSE;
  }

  if (!renderer_backend->init(renderer_backend,
			      game_instance->
			      application_info.start_title,
                              game_instance->
			      application_info.start_width,
                              game_instance->
			      application_info.start_height,
			      platform_state)) {

    MERROR_CORE("Failed to init renderer backend");
    return FALSE;
  }

  return TRUE;
}

void renderer_shutdown() {
  renderer_backend_destroy(renderer_backend);
  mg_free(renderer_backend, sizeof(RendererBackend), MEMORY_TAG_RENDERER);
}

b8 renderer_load_scene() {
  if (!renderer_backend->load_scene()) {
    MERROR_CORE("Renderer backend failed to load scene");
    return FALSE;
  }
  return TRUE;
}

b8 renderer_unload_scene() {
  if (!renderer_backend->unload_scene()) {
    MERROR_CORE("Renderre backend failed to unload scene");
  }
  return TRUE;
}

b8 renderer_start_frame(f64 delta_time) {
  if (!renderer_backend->start_frame(renderer_backend, delta_time)) {
    MERROR_CORE("Renderer backend failed to start frame");
    return FALSE;
  }
  return TRUE;
}

b8 renderer_end_frame(f64 delta_time) {
  if (!renderer_backend->end_frame(renderer_backend, delta_time)) {
    MERROR_CORE("Renderer backend failed to end frame");
    return FALSE;
  }
  return TRUE;
}

b8 renderer_draw_frame(/* RenderData */) {
  if (!renderer_backend->draw_frame(renderer_backend)) {
    MERROR_CORE("Renderer backend failed to draw frame");
    return FALSE;
  }
  return TRUE;
}

b8 renderer_on_resize(u16 width, u16 height) {
  if (!renderer_backend->on_resize(renderer_backend, width, height)) {
    MERROR_CORE("Renderer failed to resize");
    return FALSE;
  }
  return TRUE;
}

Vec2u renderer_get_resolution() {
  return renderer_backend->get_resolution();
}

void renderer_copy_ui_vertices() {
  renderer_backend->copy_ui_vertices();
}
