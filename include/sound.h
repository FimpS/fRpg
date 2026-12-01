#pragma once

#include "struct.h"

#define MAX_SOUND_STRING_LEN 32
#define MAX_MAP_SOUNDS 64

typedef struct SoundStrings
{
	char body[MAX_SOUND_STRING_LEN][MAX_MAP_SOUNDS];
	u32 len;
} SoundStrings;

void sound_play(SoundType type);

void sound_load(SoundType type);
void sound_load_group(SoundGroupType group_type);
void sound_unload(SoundType type);
void sound_unload_group(SoundGroupType group_type);

void sound_manager_load_globals();
SoundManager* sound_manager_new();

