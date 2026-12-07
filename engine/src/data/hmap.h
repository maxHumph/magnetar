/**
 * @file hmap.h
 */

#pragma once

#include "define.h"

#include "data/llist.h"

#define HMAP_DEFAULT_SIZE

typedef struct HMap {
  u64 stride;
  u64 size;
} HMap;
