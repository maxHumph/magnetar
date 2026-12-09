/**
 * @file mg_string.h
 *
 * @brief Strings that arent C strings
 */

#pragma once

#include "define.h"

typedef char* String;

eGAPI String string_create(char* str_in);

MGAPI void string_destroy(String str);
