/**
 * @file serialize_ecs.h
 */

#pragma once

#include "define.h"
#include "serialization/serialization.h"
#include "ecs/ecs_types.h"

#define TRANSFORM_SERIALIZED_SIZE (10 * sizeof(f32))

MGAPI b8 serialize_entity(SerializationWriter* writer, Entity* obj);
MGAPI b8 serialize_ccode(SerializationWriter* writer, CCode* obj);
MGAPI b8 serialize_cmesh(SerializationWriter* writer, CMesh* obj);
MGAPI b8 serialize_cmaterial(SerializationWriter* writer, CMaterial* obj);
MGAPI b8 serialize_cctexture(SerializationWriter* writer, CCTexture* obj);
MGAPI b8 serialize_cboxcollider3d(SerializationWriter* writer, CBoxCollider3D* obj);
MGAPI b8 serialize_cballcollider3d(SerializationWriter* writer, CBallCollider3D* obj);
MGAPI b8 serialize_amesh(SerializationWriter* writer, AMesh* obj);
MGAPI b8 serialize_atexture(SerializationWriter* writer, ATexture* obj);

