/**
 * @file scene_compiler.h
 */

#pragma once

#include "define.h"
#include "data/mg_string.h"
#include "ecs/ecs_types.h"
#include "scene_compiler_types.h"

#include <stdint.h>

static const char* SCENE_BIN_SIG = "mgsb";

b8 scene_compile(SceneData* data, StringView name);

b8 scene_compiler_generate_data(SceneData* scene_data, u8** data, u64* size);

b8 scene_compiler_generate_header(SceneData* scene_data,
				  scene_bin_header_t* header);

b8 scene_compiler_calculate_size(SceneData* scene_data, u64* size,
				 scene_bin_header_t* header);

b8 scene_compiler_generate_buffer(SceneData* scene_data,
				  scene_bin_header_t* header, u8* buf,
				  size_t size);

b8 scene_compiler_write_file(StringView path, u8* data, u64 size);
