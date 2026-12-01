
#include "sound.h"
#include "state.h"
#include "fstring.h"
#include "asset_data.h"
#include <dirent.h>
#include <string.h>

#define PATH_TO_SOUND_MAX_LEN 96

static const u8* sound_string_table[] = {
	"../soundassets/woosh.mp3",
	"../soundassets/woosh.mp3",
	"../soundassets/woosh.mp3",
	"../soundassets/woosh.mp3",
	"../soundassets/woosh.mp3",
	"../soundassets/woosh.mp3",
	"../soundassets/woosh.mp3",
};

void sound_play(SoundType type)
{
	SoundManager* sm = state->global_sound_manager;
	SoundMultiple* smt = &sm->sound_pool[type];

	PlaySound(smt->sound[smt->counter ++]);
	if(smt->counter >= MAX_SOUND_MULTIPLE) smt->counter = 0;
}

void sound_unload(SoundType type)
{
	SoundManager* sm = state->global_sound_manager;
	SoundMultiple* smt = &sm->sound_pool[type];

	for(i32 i = 0; i < MAX_SOUND_MULTIPLE; i++)
	{
		UnloadSound(smt->sound[i]);
	}
}

void sound_unload_group(SoundGroupType group_type)
{
	SoundGroup group = sound_group_table[group_type];
	const u32 len = sound_group_len(&group);
	for(i32 i = 0; i < len; i++)
	{
		SoundType type = *sound_group_get(&group, i);
		sound_unload(type);
	}
}

void sound_load(SoundType type)
{
	SoundManager* sm = state->global_sound_manager;
	SoundMultiple* smt = &sm->sound_pool[type];
	smt->sound[0] = LoadSound(sound_string_table[type]);

	for(i32 i = 1; i < MAX_SOUND_MULTIPLE; i++)
	{
		smt->sound[i] = LoadSoundAlias( smt->sound[0] );
	}
}

void sound_load_group(SoundGroupType group_type)
{
	SoundGroup group = sound_group_table[group_type];

	const u32 len = sound_group_len(&group);
	for(i32 i = 0; i < len; i++)
	{
		SoundType type = *sound_group_get(&group, i);
		sound_load(type);
	}
}

SoundManager* sound_manager_new()
{
	SoundManager* sound_manager = malloc(sizeof(SoundManager));
	sound_manager->sound_pool = malloc(sizeof(SoundManager) * MAX_SOUNDS);

	
	return sound_manager;
}
// TODO maybe an array with global sound data, just with types in asset_data.h

const SoundType sound_globals_table[] = {
	MAPSOUND_DEFAULT,
};

void sound_manager_load_globals()
{
	const u32 len = sizeof(sound_globals_table) / sizeof(SoundType);
	for(i32 i = 0; i < len; i++)
	{
		sound_load(sound_globals_table[i]);
	}
}

void sound_manager_destroy(SoundManager* sound_manager)
{
	free(sound_manager->sound_pool);
	free(sound_manager);
}

