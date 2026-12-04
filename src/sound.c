
#include "sound.h"
#include "state.h"
#include "fstring.h"
#include "asset_data.h"
#include <dirent.h>
#include <string.h>

#define PATH_TO_SOUND_MAX_LEN 96

void sound_play(SoundType type)
{
	SoundManager* sm = state->global_sound_manager;
	SoundMultiple* smt = &sm->sound_pool[type];
	Sound sound = smt->sound[smt->counter ++];
	if(!IsSoundPlaying(sound)) { PlaySound(sound); }
	if(smt->counter >= MAX_SOUND_MULTIPLE) smt->counter = 0;
}

void sound_unload(SoundType type)
{
	SoundManager* sm = state->global_sound_manager;
	SoundMultiple* smt = &sm->sound_pool[type];

	for(i32 i = 1; i < MAX_SOUND_MULTIPLE; i++)
	{
		UnloadSoundAlias(smt->sound[i]);
	}
	UnloadSound(smt->sound[0]);
}

void sound_unload_group(SoundGroupType group_type)
{
	SoundGroup group = sound_group_table[group_type];
	const u32 len = sound_group_len(&group);
	for(i32 i = 0; i < len; i++)
	{
		SoundType type = *sound_group_get(&group, i);
	//P_LOG("GroupType: %d, Type: %d\n", group_type, type);
		sound_unload(type);
	}
}

void sound_load(SoundType type)
{
	SoundManager* sm = state->global_sound_manager;
	//P_LOG("%p\n", state);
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
	sound_manager->sound_pool = malloc(sizeof(SoundMultiple) * MAX_SOUNDS);

	return sound_manager;
}
// TODO maybe an array with global sound data, just with types in asset_data.h

void sound_manager_load_globals()
{
	SoundGroup sg = sound_globals_table;
	const u32 len = sound_group_len(&sg);
	for(i32 i = 0; i < len; i++)
	{
		SoundType type = *sound_group_get(&sg, i);
		sound_load(type);
	}
}

void sound_manager_destroy(SoundManager* sound_manager)
{
	free(sound_manager->sound_pool);
	free(sound_manager);
}

