#include "serialization/serialize_ecs.h"

#include "core/mg_memory.h"
#include "serialization/serialize_prim.h"

b8 serialize_entity(SerializationWriter* writer, Entity* obj) {
  
}

b8 serialize_ccode(SerializationWriter* writer, CCode* obj);
b8 serialize_cmesh(SerializationWriter* writer, CMesh* obj);
b8 serialize_cmaterial(SerializationWriter* writer, CMaterial* obj);
b8 serialize_cctexture(SerializationWriter* writer, CCTexture* obj);
b8 serialize_cboxcollider3d(SerializationWriter* writer, CBoxCollider3D* obj);
b8 serialize_cballcollider3d(SerializationWriter* writer, CBallCollider3D* obj);
b8 serialize_amesh(SerializationWriter* writer, AMesh* obj);
b8 serialize_atexture(SerializationWriter* writer, ATexture* obj);
