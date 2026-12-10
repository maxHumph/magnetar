/**
 * @file serialize_data.h
 */

#pragma once

#include "define.h"
#include "serialization.h"
#include "serialize_prim.h"

MGAPI void serialize_string(SerializationWriter* writer, String val);
MGAPI String deserialize_string(SerializationReader* reader);
