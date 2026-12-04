
#include "asset_data.h"

const SoundGroup sound_globals_table = {
	1,
	{ 
		SOUND_TYPE_DEFAULT,
	},
};

const SoundGroup sound_group_table[] = {
	{ 2, { SOUND_TYPE_DEFAULT, SOUND_TYPE_PLACEHOLDER1, }	},
	{ 1, { SOUND_TYPE_PLACEHOLDER1 }					},
};

const MapAssetData map_asset_data_table[] = {
	{ { 2, { TEXTURE_TILEMAP, TEXTURE_EDITOR_UI } }, { 1, { SOUNDGROUP_TYPE_PLACEHOLDER1 } } },
	{ { 1, { TEXTURE_PLACEHOLDER1, } } },
};

const u8* sound_string_table[] = {
	"../soundassets/woosh.mp3",
	"../soundassets/woosh.mp3",
	"../soundassets/woosh.mp3",
	"../soundassets/woosh.mp3",
	"../soundassets/woosh.mp3",
	"../soundassets/woosh.mp3",
	"../soundassets/woosh.mp3",
};


