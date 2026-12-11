
#include "util.h"


void util_cat_int(u8* dst, i32 integer)
{
	u8 tmp[LABEL_SHORT_LENGTH];
	sprintf(tmp, "%d", integer);
	strcat(dst, tmp);
}

void util_cat_str(u8* dst, const u8* src)
{
	strcat(dst, src);
}

void util_copy_str(u8* dst, const u8* src)
{
	strcpy(dst, src);
}
