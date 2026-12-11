#pragma once

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "types.h"


#define LABEL_LONG_LENGTH 256
#define LABEL_MEDIUM_LENGTH 128
#define LABEL_SHORT_LENGTH 32



void util_cat_int(u8* dst, i32 integer);
void util_cat_str(u8* dst, const u8* src);
void util_copy_str(u8* dst, const u8* src);
