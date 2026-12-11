#pragma once

#define CONTENT_SIZE 4096
#define TILE_LEN 40

#include <stdbool.h>

#include "../lib/types.h"
#include "../lib/v2.h"
#include "entity.h"
#include "struct.h"
#include "raylib.h"


Vector2 map_get_mouse_cords(Map* map);
/* Converts from pixel-location to map-location */
Vector2 map_convert_screen_to_map(Vector2 v, Map* map);
/* Converts from map-location to pixel-location */
Vector2 map_convert_map_to_screen(Vector2 v, Map* map);
Map* map_new(V2 dim);
void map_destroy(Map* map);

bool map_load_level(GameState* state, const u8* filepath);
bool map_unload_level();
bool map_change_level(const u8* filepath);
Tile map_get_tile(Map* map, V2 pos);
void map_set_tile(Map* map, V2 pos, Tile tile);
void map_render(Map* map, Texture2D* texp);
void map_render_light(Map* map, GameState* state);
void map_generate_light_map(Map* map);
//Tile map_get_tile(Map* map, V2 pos); ???

void cam_tick(Map* map, Vector2 source);
void cam_tick_editor(Map* map, Vector2 source);


// DUNGEON
MapDungeon map_dungeon_init(Map* map, i32 type, const u32 len);
void map_load_dungeon(Map* map, i32 type);
void map_dungeon_exit(Map* map);
void map_dungeon_load_next_room(Map* map);
void map_dungeon_load_prev_room(Map* map);


#if 0
void map_reset_light(Map* map);
void map_populate_light(Map* map);
void propagate(Map* map, i32 x, i32 y, f32 value);
void map_add_entity_lights(Map* map);
#endif

