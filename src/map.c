
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "raylib.h"
#include "raymath.h"

#include "../include/map.h"
#include "../include/global.h"
#include "../include/sound.h"
#include "asset_data.h"

#define MAX_SCROLL_UP 128
#define MAX_SCROLL_DOWN 20


Vector2 map_get_mouse_cords(Map* map)
{
	return vector2(((f32)GetMouseX() / map->camera->tile_len + map->camera->offset.x), ((f32)GetMouseY() / map->camera->tile_len + map->camera->offset.y));
}

Vector2 map_convert_screen_to_map(Vector2 v, Map* map)
{
	MapCamera* cam = map->camera;
	return Vector2Add(Vector2Scale(v, (f32) 1 / (f32) cam->tile_len), cam->offset);
}

Vector2 map_convert_map_to_screen(Vector2 v, Map* map)
{
	MapCamera* cam = map->camera;
	return Vector2Scale(Vector2Subtract(v, cam->offset), cam->tile_len);
}

MapCamera* cam_new()
{
	MapCamera* mc_new = malloc(sizeof(MapCamera));
	*mc_new = (MapCamera) {
		.pos = (Vector2) {10.0, 10.0},
		.visible_tiles = (V2) {0.0, 0.0},
		.offset = (Vector2) {0.0, 0.0},
		.tile_offset = (Vector2) {0, 0},
		.tile_len = 40,
		.zoom = 0.0,
		.speed = 4.0,
	};
	return mc_new;
}

void cam_tick_editor(Map* map, Vector2 source)
{
	MapCamera* cam = map->camera;

	const f32 t = 128.0*(4096.0)/(DEFAULT_RES_Y + DEFAULT_RES_X);
	const f32 t2 = 128.0*(164.0)/(DEFAULT_RES_Y + DEFAULT_RES_X);
	cam->tile_len += GetMouseWheelMove() * 4;
	if(cam->tile_len >= (i32)t) { cam->tile_len = (i32)t; }
	else if(cam->tile_len <= t2) { cam->tile_len = t2; }


	Vector2 mouse_pos = GetMousePosition();
	cam->pos = vector2(source.x, source.y);
	cam->visible_tiles = v2_new(
			(i32) ceilf(DEFAULT_RES_X / cam->tile_len) + 1,
			(i32) ceilf(DEFAULT_RES_Y / cam->tile_len) + 1);


	f32 half_w = cam->visible_tiles.x * 0.5;
	f32 half_h = cam->visible_tiles.y * 0.5;

#if 0
	if (cam->pos.x < half_w) cam->pos.x = half_w;
	if (cam->pos.y < half_h) cam->pos.y = half_h;
	if (cam->pos.x > map->dim.x - half_w) cam->pos.x = map->dim.x - half_w;
	if (cam->pos.y > map->dim.y - half_h) cam->pos.y = map->dim.y - half_h;
#endif

	cam->offset = (Vector2) { cam->pos.x - half_w, cam->pos.y - half_h };

	cam->tile_offset = (Vector2) { (cam->offset.x - ((i32) cam->offset.x)) * cam->tile_len, (cam->offset.y - ((i32) cam->offset.y)) * cam->tile_len };
}

void cam_tick(Map* map, Vector2 source)
{
	MapCamera* cam = map->camera;

	const f32 zoom_max = 128.0*(4096.0)/(DEFAULT_RES_Y + DEFAULT_RES_X);
	const f32 zoom_low = 128.0*(164.0)/(DEFAULT_RES_Y + DEFAULT_RES_X);
	cam->tile_len += GetMouseWheelMove() * 4;
	if(cam->tile_len >= (i32) zoom_max) { cam->tile_len = (i32) zoom_max; }
	else if(cam->tile_len <=  zoom_low) { cam->tile_len =  zoom_low; }

	const Vector2 target_pos = { source.x, source.y }; //TODO this sometimes dsnt work
	const f32 dt = GetFrameTime();

	const f32 t = 1.0 - expf(- cam->speed * dt);


	cam->pos.x += (target_pos.x - cam->pos.x) * t;
	cam->pos.y += (target_pos.y - cam->pos.y) * t;

	Vector2 mouse_pos = GetMousePosition();

	cam->visible_tiles = v2_new(
			(i32) ceilf(DEFAULT_RES_X / cam->tile_len) + 1,
			(i32) ceilf(DEFAULT_RES_Y / cam->tile_len) + 1);


	f32 half_w = cam->visible_tiles.x * 0.5;
	f32 half_h = cam->visible_tiles.y * 0.5;

#if 1
	if (cam->pos.x < half_w) cam->pos.x = half_w;
	if (cam->pos.y < half_h) cam->pos.y = half_h;
	if (cam->pos.x > map->dim.x - half_w) cam->pos.x = map->dim.x - half_w;
	if (cam->pos.y > map->dim.y - half_h) cam->pos.y = map->dim.y - half_h;
#endif

	cam->offset = (Vector2) { cam->pos.x - half_w, cam->pos.y - half_h };

	cam->tile_offset = (Vector2) { (cam->offset.x - ((i32) cam->offset.x)) * cam->tile_len, (cam->offset.y - ((i32) cam->offset.y)) * cam->tile_len };
}


void map_push_entity(Entity* entity)
{
	dynList_push(state->map->entities, entity);
}

// Now we have reason to save map so loading in map_new is not bad option...
Map* map_new(V2 dim)
{
	Map* new_map = malloc(sizeof(Map));
	*new_map = (Map) { 
		.type = MAP_TYPE_DEFAULT,
		.content = malloc(sizeof(Tile) * dim.x * dim.y),
		.dim = dim,
		.entities = dynList_new(),
		.npcs = dynList_new(),
		.light_settings = (LightSettings) {
			.ambient_light = 0.15,
			.fade = WHITE,
		},
		.active_grid = (MapEntityActiveGrid) {
			.entities = dynList_new(),
			.range = 48,
		},
		.camera = cam_new(),
	};


	return new_map;
}

void map_destroy(Map* map)
{
	free(map->camera);
	dynList_destroy(map->active_grid.entities);
	dynList_destroy(map->npcs);
	free(map->content);
	free(map->camera);
	free(map);
}

static void map_unload_level_sounds(GameState* state, MapType type)
{
	Map* map = state->map;

	MapAssetData map_data = map_asset_data_table[type];

	const u32 len = sound_group_types_len(&map_data.sounds);

	for(i32 i = 0; i < len; i++)
	{
		SoundGroupType type = *sound_group_types_get(&map_data.sounds, i);
		sound_unload_group(type);
	}

}

static void map_unload_level_textures(GameState* state, MapType type)
{
	Gfx* gfx = state->gfx;
	Map* map = state->map;

	MapAssetData map_data = map_asset_data_table[type];

	const u32 len = texture_types_len(&map_data.types);

	for(i32 i = 0; i < len; i++)
	{
		TextureIndex index = *texture_types_get(&map_data.types, i);

		gfx_unload_texture(index);
	}
}

/* Unloads assets from level (Needs to be done BEFORE reading new mapdata) */
static void map_unload_level_assets(GameState* state, MapType type)
{
	map_unload_level_textures(state, type);
	map_unload_level_sounds(state, type);
}

bool map_unload_full_level()
{
	Map* map = state->map;
	dynList_clear(map->entities);
	dynList_clear(map->active_grid.entities);
	dynList_clear(map->npcs);
	map_unload_level_assets(state, map->type);
}

bool map_unload_level()
{
	Map* map = state->map;
	dynList_clear(map->entities);
	dynList_clear(map->active_grid.entities);
	dynList_clear(map->npcs);
}

static void map_load_level_textures(GameState* state, MapType type)
{
	Gfx* gfx = state->gfx;
	Map* map = state->map;

	MapAssetData map_data = map_asset_data_table[type];

	const u32 len = texture_types_len(&map_data.types);

	for(i32 i = 0; i < len; i++)
	{
		const TextureIndex index = *texture_types_get(&map_data.types, i);

		if(!IsTextureValid(gfx->texs[index])) continue;
		gfx_load_texture(index);
	}

}

static void map_load_level_sounds(GameState* state, MapType type)
{
	Map* map = state->map;

	MapAssetData map_data = map_asset_data_table[type];

	const u32 len = sound_group_types_len(&map_data.sounds);

	for(i32 i = 0; i < len; i++)
	{
		SoundGroupType type = *sound_group_types_get(&map_data.sounds, i);
		sound_load_group(type);
	}

}

/* Loads assets from level (Needs to be done AFTER reading new mapdata) */
static void map_load_level_assets(GameState* state, MapType type)
{
	Gfx* gfx = state->gfx;
	Map* map = state->map;

	map_load_level_textures(state, type);
	map_load_level_sounds(state, type);
}


static void map_load_level_entities(Map* map, FILE* fp)
{
	u32 entity_list_len = 0;
	u32 read;
	read = fread(&entity_list_len, sizeof(unsigned), 1, fp);

	for(i32 i = 0; i < entity_list_len; i++)
	{
		Entity* allocated_entity = malloc(sizeof(Entity));
		read = fread(allocated_entity, sizeof(Entity), 1, fp);
		dynList_push(map->entities, allocated_entity);
	}
	for(i32 i = 0; i < entity_list_len; i++)
	{
		Entity* ent = dynList_get(map->entities, i);
		entity_check_active_grid_range(ent, state);
	}
}

static void map_load_level_tiles(Map* map, FILE* fp)
{
	u32 c = 0;
	if((c = fread(map->content, sizeof(Tile), map->dim.x * map->dim.y, fp)) != map->dim.x * map->dim.y)
	{
		P_ERROR("File failed to read appropriate bytes\n");
	}
}

bool map_load_level(GameState* state, const u8* filepath)
{
	Map* map = state->map;
	FILE* fp = NULL;
	u32 read; // tmp to silence compiler

	MapType type = 0;

	fp = fopen(filepath, "rb");
	if(!fp)
	{
		P_ERROR("ERROR: Failed to open file\n");
		return false;
	}

	read = fread(&map->dim, sizeof(V2), 1, fp);
	map->content = realloc(map->content, sizeof(Tile) * map->dim.x * map->dim.y);

	map_load_level_tiles(map, fp);
	map_load_level_entities(map, fp);
	if(type != map->type)
	{
		// TODO map->type needs to be loaded somehow from the level editor...
		map_load_level_assets(state, map->type); 
	}
	strcpy(map->name, filepath);

	fclose(fp);
	return true;
}

bool map_change_level(const u8* fp)
{
	map_unload_full_level();
	if(map_load_level(state, fp))
	{
		P_LOG("Entered New level\n");
	}
}

MapDungeon map_dungeon_init(Map* map, i32 type, const u32 len)
{
	MapDungeon md = (MapDungeon) {
		.current = 0,
		.valid = true,
		.maps = { 0 },
	};
	util_copy_str(md.return_map, map->name);

	for(i32 i = 0; i < len; i++)
	{
		MapName name;
		u8 full_path[COMMON_STRING_WORKING_LENGTH];
		util_copy_str(full_path, "../maps/dungeons/d");
		util_cat_int(full_path, type);
		util_cat_str(full_path, "/map");
		util_cat_int(full_path, rand() % 1);
		util_cat_str(full_path, ".tmp");
		util_copy_str(name.name, full_path);
		map_dungeon_maps_push(&md.maps, name);
		P_LOG("%s\n", map_dungeon_maps_get(&md.maps, i)->name);
	}

	return md;

}

void map_load_dungeon(Map* map, i32 type) // TODO
{
	// TODO needs to be init someway, so either like a file that describes a layout, or we flip rooms just like in roguelike or something more complex
	map->dungeon = map_dungeon_init(map, type, 4);
	map_change_level(map_dungeon_maps_get(&map->dungeon.maps, map->dungeon.current)->name);

}

void map_dungeon_exit(Map* map)
{
	MapDungeon* dungeon = &map->dungeon;
	map_change_level(dungeon->return_map);
}

void map_dungeon_load_next_room(Map* map)
{
	MapDungeon* dungeon = &map->dungeon;
	map_load_level(state, map_dungeon_maps_get(&dungeon->maps, ++ dungeon->current)->name);

	if(dungeon->current >= map_dungeon_maps_len(&dungeon->maps)) map_dungeon_exit(map);
}

void map_dungeon_load_prev_room(Map* map)
{
	MapDungeon* dungeon = &map->dungeon;
	map_load_level(state, map_dungeon_maps_get(&dungeon->maps, -- dungeon->current)->name);
}

Tile map_get_tile(Map* map, V2 pos)
{
	return pos.x >= 0 && pos.x < map->dim.x && pos.y >= 0 && pos.y < map->dim.y ? map->content[pos.y * map->dim.x + pos.x] : (Tile) {-1};
}

void map_set_tile(Map* map, V2 pos, Tile tile)
{
	if(pos.x >= 0 && pos.x < map->dim.x && pos.y >= 0 && pos.y < map->dim.y)
	{
		map->content[pos.y * map->dim.x + pos.x] = tile;
	}
}

static Rectangle tilemap_textures[] =
{
	[0] = {0, 0, 16, 16},
	[TILETYPE_TEST1] = {0, 16, 16, 16},
	[TILETYPE_TEST2] = {16, 0, 16, 16},
	[TILETYPE_TEST3] = {32, 0, 16, 16},
	[TILETYPE_TEST4] = {48, 0, 16, 16},
};

void map_render_ambient_light(Map* map)
{
	const f32 ambience = map->light_settings.ambient_light;
	Color fade = map->light_settings.fade;
	const Color ambience_color = (Color) { 
		ambience * fade.r, 
		ambience * fade.g, 
		ambience * fade.b, 
		255
	};
	ClearBackground(ambience_color);
}

f32 map_entity_light_pulse(Entity* self)
{
	LightPulse* pulse = &self->data.light.pulse;
	if(!pulse->enable) return self->data.light.distance;
	const f32 pulse_depth = self->data.light.distance * (1.0 - pulse->depth);
	const f32 pulse_speed = 100.0 * pulse->speed;
	return self->data.light.distance - fabsf(sin( (f32) self->light_frequency / pulse_speed ) * pulse_depth);
}

f32 map_entity_light_flicker(Entity* self)
{
	if(!self->data.light.flicker.enable || self->data.light.flicker.frequency == 0) return 1.0;
	return self->light_frequency % self->data.light.flicker.frequency == rand() % 4 ? 
		frand(self->data.light.flicker.min, self->data.light.flicker.max) :
		self->data.light.flicker.max;
}

void map_render_entity_light(Entity* self, Map* map)
{
	MapCamera* cam = map->camera;
	const Vector2 midpoint = Vector2Midpoint(self->pos, self->data.dim);

	if(!self->data.light.light_source) return;

	const f32 light_intensity_flicker = map_entity_light_flicker(self);
	const f32 frame_light = self->data.light.value * light_intensity_flicker;
	const Color inner_color = { 
		frame_light * self->data.light.tint.r,
		frame_light * self->data.light.tint.g,
		frame_light * self->data.light.tint.b,
		255
	};
	const Color outer_color = {
		0,
		0,
		0,
		255	 //Diffuse can be changed for interesting effects, It effects how fast the light level decreases, Can maybe be a parameter
	};

	const f32 light_radius = map_entity_light_pulse(self);
	DrawCircleGradient(
			(midpoint.x - cam->offset.x) * cam->tile_len, 
			(midpoint.y - cam->offset.y) * cam->tile_len, 
			(light_radius * cam->tile_len) * light_intensity_flicker,
			inner_color,
			outer_color);

	self->light_frequency ++;

}

void map_render_add_entity_lights(Map* map, GameState* state)
{
	MapCamera* cam = map->camera;
	DynList* entities = map->entities;
	DynList* npcs = map->npcs;
	BeginBlendMode(BLEND_ADDITIVE);
	for(i32 i = 0; i < dynList_len(entities); i++)
	{
		Entity* self = dynList_get(entities, i);
		map_render_entity_light(self, map);
	}

	for(i32 i = 0; i < dynList_len(map->npcs); i++)
	{
		NPC* self = dynList_get(npcs, i);
		map_render_entity_light(self->entity, map);
	}

	map_render_entity_light(state->player->entity, map);

	EndBlendMode();

}

void map_render_apply_light_map(Map* map, GameState* state)
{
	DrawTextureRec(
			state->gfx->light_map->map.texture,
			(Rectangle){0, 0, DEFAULT_RES_X, -DEFAULT_RES_Y},
			(Vector2){0, 0},
			WHITE
			);

}

void map_generate_light_map(Map* map)
{
	BeginTextureMode(state->gfx->light_map->map);

	map_render_ambient_light(map);
	map_render_add_entity_lights(map, state);

	EndTextureMode();
}


void map_render_light(Map* map, GameState* state)
{
	MapCamera* cam = map->camera;
	DynList* entities = map->entities;

	BeginBlendMode(BLEND_MULTIPLIED);
	map_render_apply_light_map(map, state);
	EndBlendMode();
}

void map_render(Map* map, Texture2D* texp)
{
	MapCamera* cam = map->camera;
	Texture2D tex = *texp;
	i32 tile = cam->tile_len;

	i32 start_x = (i32)floorf(cam->offset.x);
	i32 start_y = (i32)floorf(cam->offset.y);

	Vector2 mouse = GetMousePosition();
	V2 mp = {
		(i32)floorf(mouse.x / tile + cam->offset.x),
		(i32)floorf(mouse.y / tile + cam->offset.y)
	};
	for (i32 x = 0; x < cam->visible_tiles.x + 1; x++)
	{
		for (i32 y = 0; y < cam->visible_tiles.y + 1; y++)
		{
			i32 tx = start_x + x;
			i32 ty = start_y + y;

			Rectangle dst = {
				(tx - cam->offset.x) * tile,
				(ty - cam->offset.y) * tile,
				tile,
				tile
			};

			Tile tile_data = map_get_tile(map, (V2){tx, ty});
			Rectangle src = tilemap_textures[tile_data.type];
			const f32 light_level =   1.0;// sqrtf(tile_data.light);	
			Color diffuse = (Color) {255 * light_level, 255 * light_level, 255 * light_level, 255};

			DrawTexturePro(tex, src, dst, (Vector2) {0}, 0, diffuse);
		}
	}	
}


