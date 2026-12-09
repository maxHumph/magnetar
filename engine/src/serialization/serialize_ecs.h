/**
 * @file serialize_ecs.h
 */

#pragma once

#include "define.h"
#include "serialization/serialization.h"
#include "ecs/ecs_types.h"

SBuffer serialize_entity(Entity* obj);
SBuffer serialize_ccode(CCode* obj);
SBuffer serialize_cmesh(CMesh* obj);
SBuffer serialize_cmaterial(CMaterial* obj);
SBuffer serialize_cctexture(CCTexture* obj);
SBuffer serialize_cboxcollider3d(CBoxCollider3D* obj);
SBuffer serialize_cballcollider3d(CBallCollider3D* obj);
SBuffer serialize_amesh(AMesh* obj);
SBuffer serialize_atexture(ATexture* obj);

