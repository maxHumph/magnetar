/**
 * @file serialize_data.h
 */

#pragma once

#include "define.h"
#include "serialization.h"
#include "serialize_prim.h"

MGAPI void serialize_string(SerializationWriter* writer, StringView val);
MGAPI String deserialize_string(SerializationReader* reader);

MGINLINE u64 serialized_size_string(StringView val) { return string_get_length(val) + sizeof(u64); }
