/**
 * @file serialize_ecs.h
 */

#pragma once

#include "define.h"
#include "serialization/serialization.h"
#include "ecs/ecs_types.h"
#include "ecs/scene/scene_compiler_types.h"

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
