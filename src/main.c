#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "../lib/types.h"
#include "../include/entity.h"
#include "../include/state.h"
#include "../include/global.h"
#include "../include/editor.h"
#include "../include/ui.h"
#include "../include/gfx.h"
#include "../include/npc.h"
#include "../include/player.h"
#include "../lib/hashmap.h"
#include "raylib.h"

#include <stdio.h>
#include <stdlib.h>

bool run_pre_test()
{
#if 0
	i32 s = 0;
	const u32 e = 100000;
	for(i32 i = 0; i < e; i++)
	{
		if(global_chance_roll(70)) s++;
	}
	P_LOG("%f\n", (f32) s / (f32) e * 100);
#endif
	return false;
}

int main(void) {
	srand(time(NULL));
	P_LOG("%ld\n", sizeof(Entity));

	if(run_pre_test()) return 0;
	SetTraceLogLevel(LOG_ERROR);
	//HashMap* map = hmap_new(32);
	SetConfigFlags(FLAG_VSYNC_HINT);


	const u32 monitor_width = 1920;
	const u32 monitor_height = 1080;
    InitWindow(monitor_width, monitor_height, "fRpgCrawler");
	InitAudioDevice();
	SetTargetFPS(60);

	HideCursor();
    Vector2 rectPos = { 400, 300 };
    float speed = 4.0f;
	state = state_new();

	//dynList_push(state->map->entities, state->player->entity); //This won't work later
	dynList_push(state->map->npcs, npc_new(NPC_TYPE_TOWN_MERCHANT, (Vector2) { 17.0, 4.0 } ));
	dynList_push(state->map->entities, entity_new(ENTITY_LEVEL_CHANGER, (Vector2) {20.0, 20.0} ));
#if 1
	for(i32 i = 0; i < 7; i++)
	{
	Entity* enemy = entity_new(ENTITY_PLACEHOLDER, (Vector2) {4.0, 4.0 + i} );
	enemy->target = state->player->entity; //TODO well this is really bad that is why it fails
	dynList_push(state->map->entities, enemy);
	}
#endif
#if 0
	dynList_push(state->map->entities, entity_new(ENTITY_PLACEHOLDER2, (Vector2) {5.0, 5.0} ));
	dynList_push(state->map->entities, entity_new(ENTITY_PLACEHOLDER2, (Vector2) {6.0, 5.0} ));
	dynList_push(state->map->entities, entity_new(ENTITY_PLACEHOLDER2, (Vector2) {10.0, 5.0} ));
	dynList_push(state->map->entities, entity_new(ENTITY_PLACEHOLDER2, (Vector2) {13.0, 5.0} ));
	dynList_push(state->map->entities, entity_new(ENTITY_PLACEHOLDER2, (Vector2) {5.0, 16.0} ));
	dynList_push(state->map->entities, entity_new(ENTITY_PLACEHOLDER2, (Vector2) {10.0, 22.0} ));
	dynList_push(state->map->entities, entity_new(ENTITY_PLACEHOLDER2, (Vector2) {22.0, 3.0} ));
	dynList_push(state->map->entities, entity_new(ENTITY_PLACEHOLDER2, (Vector2) {23.0, 5.0} ));
	dynList_push(state->map->entities, entity_new(ENTITY_PLACEHOLDER2, (Vector2) {33.0, 10.0} ));
	dynList_push(state->map->entities, entity_new(ENTITY_PLACEHOLDER2, (Vector2) {17.0, 12.5} ));
	dynList_push(state->map->entities, entity_new(ENTITY_PLACEHOLDER2, (Vector2) {17.0, 39.0} ));
#endif
	for(i32 i = 0; i < state->map->entities->len; i++)
	{
		entity_check_active_grid_range(dynList_get(state->map->entities, i), state);
	}

	P_LOG("Width: %d, Height: %d\n", GetScreenWidth(), GetScreenHeight());
	//state->player->path = entity_find_path(state->player, (Vector2) {16.0, 16.0}, state);

	//ValidateAndPrintPath(state->player->path, state->map->content, 32, 32);


	//dynList_push(state->map->entities, entity_new(ENTITY_PLACEHOLDER, (Vector2) {5.0, 5.0} ));

	ToggleFullscreen();
	int i = 0;
	float ft = 0.0;
    while (!WindowShouldClose()) 
	{
		state_tick(state);
		BeginDrawing();
		state_render(state);
		if(i++ % 60 == 0)
		{
			ft = GetFrameTime();
		}
		tick_tick();
		DrawText(TextFormat("%d", GetFPS()), 10, 10, 5, GREEN);
		EndDrawing();
	}

	CloseWindow();
	return 0;
}


