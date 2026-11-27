
#include "../include/path.h"
#include "../include/map.h"
#include "../include/state.h"
#include <assert.h>


static AStarNodePool node_pool = { 0 };
static AStarMap node_map = { 0 };
static u32 astar_map_generation = 0;

bool path_validate(WalkPath path, Tile *tiles, int width, int height)
{
    if (path.count == 0)
    {
        printf("Path is EMPTY\n");
        return false;
    }


    for (int i = path.count - 1; i >= 0; i--)
    {
        int x = path.pos[i].x;
        int y = path.pos[i].y;

       P_LOG("Step %d -> (%d, %d)\n", path.count - 1 - i, x, y);
    }

    return true;
}

bool path_line_of_sight(Vector2 start, Vector2 end, GameState* state)
{
	Map* map = state->map;
	V2 dim = map->dim;
	V2 start_pos = Vector2V2(start);
	V2 end_pos = Vector2V2(end);

	V2 pos_diff = (V2) { abs(end_pos.x - start_pos.x), abs(end_pos.y - start_pos.y) };

	V2 dir = (V2) { (start_pos.x < end_pos.x) ? 1 : -1, (start_pos.y < end_pos.y) ? 1 : -1 };

	i32 error = pos_diff.x - pos_diff.y;

	if( map->content[veci(end_pos.x, end_pos.y, dim.x)].solid )
	{
		return false;
	}

	while (true)
	{
		if (start_pos.x < 0 || start_pos.y < 0 || start_pos.x >= dim.x || start_pos.y >= dim.y)
		{
			return false;
		}

		if (map->content[veci(start_pos.x, start_pos.y, dim.x)].solid)
		{
			return false;
		}

		if (v2_eq(start_pos, end_pos))
		{
			break;
		}

		const i32 two_error = 2 * error;

		if (two_error > - pos_diff.y)
		{
			error -= pos_diff.y;
			start_pos.x += dir.x;
		}

		if (two_error < pos_diff.x)
		{
			error += pos_diff.x;
			start_pos.y += dir.y;
		}
	}

	return true;
}

WalkPath path_get_line_path(Entity* self, Vector2 end)
{
	return (WalkPath) {
		.pos[0] = Vector2Midpoint(end, Vector2Scale(self->data.dim, -1.0)),
		.count = 1,
		.current = 0,
	};
}

void a_star_min_heap_swap(AStarNode** n1, AStarNode** n2)
{
	AStarNode* tmp = *n1;
	*n1 = *n2;
	*n2 = tmp;
}

void a_star_min_heap_push(AStarMinHeap* heap, AStarNode* node)
{
	heap->nodes[heap->len++] = node;

	i32 index = heap->len - 1;

	while(index > 0)
	{
		i32 parent = (index - 1) >> 1;

		if(heap->nodes[parent]->global_goal <= heap->nodes[index]->global_goal)
		{
			break;
		}

		a_star_min_heap_swap(&heap->nodes[index], &heap->nodes[parent]);
		index = parent;
	}
}

AStarNode* a_star_min_heap_pop(AStarMinHeap* heap)
{
	if(heap->len == 0) return NULL;

	AStarNode* min_node = heap->nodes[0];

	heap->nodes[0] = heap->nodes[heap->len - 1];
	heap->len --;

	i32 index = 0;

	while(true)
	{
		i32 left_index = 2 * index + 1;
		i32 right_index = 2 * index + 2;
		i32 smallest_index = index;


		if(left_index < heap->len && heap->nodes[left_index]->global_goal < heap->nodes[smallest_index]->global_goal)
			smallest_index = left_index;
		if(right_index < heap->len && heap->nodes[right_index]->global_goal < heap->nodes[smallest_index]->global_goal)
			smallest_index = right_index;
		if(smallest_index <= index) break;
		a_star_min_heap_swap(&heap->nodes[index], &heap->nodes[smallest_index]);
		index = smallest_index;
	}

	return min_node;
}

u32 a_star_hash(V2 p)
{
    return (u32) (p.x * 73856093u) ^ (u32) (p.y * 19349663u);
}

void a_star_map_insert(AStarMap* map, V2 key, AStarNode* value)
{
    u32 index = a_star_hash(key) % ASTAR_MAP_CAPACITY;

	u32 start = index;
    while(map->entries[index].generation == astar_map_generation)
    {
        index = (index + 1) % ASTAR_MAP_CAPACITY;
		assert(index != start);
    }

    map->entries[index].generation = astar_map_generation;
    map->entries[index].key = key;
    map->entries[index].value = value;
}

AStarNode* a_star_map_get(AStarMap* map, V2 key)
{
    u32 index = a_star_hash(key) % ASTAR_MAP_CAPACITY;

	u32 start = index;
    while (map->entries[index].generation == astar_map_generation)
    {
        if (map->entries[index].key.x == key.x &&
            map->entries[index].key.y == key.y)
        {
            return map->entries[index].value;
        }
		
        index = (index + 1) % ASTAR_MAP_CAPACITY;
		assert(index != start);
    }

    return NULL;
}

u32 a_star_distance(Vector2 startf, Vector2 endf)
{
	V2 start = Vector2V2(startf);
	V2 end = Vector2V2(endf);
	
	return (u32) (abs(start.x - end.x) + abs(start.y - end.y));
}

AStarNode* a_star_node_new()
{
	if( (node_pool.len) >= MAX_NODES )
	{
		return NULL;
	}

	return &node_pool.nodes[ (node_pool.len) ++ ];
}

static bool path_near_wall(Vector2 pos)
{
    Map* map = state->map;
    const V2 tile_pos = Vector2V2(pos);

    for(i32 y = -1; y <= 1; y++)
    {
        for(i32 x = -1; x <= 1; x++)
        {
            const V2 p = {
                tile_pos.x + x,
                tile_pos.y + y
            };

            if(p.x < 0 ||
               p.y < 0 ||
               p.x >= map->dim.x ||
               p.y >= map->dim.y)
                return true;

            if(map_get_tile(map, p).solid) return true;
        }
    }

    return false;
}

static bool path_can_traverse(Entity* self, Vector2 start, Vector2 end)
{
    const f32 distance = Vector2Distance(start, end);
    const f32 step_size = 0.25;

    const i32 steps = (i32) ceilf(distance / step_size);

    if(steps == 0) return !path_blocked(self, start);

    for(i32 i = 0; i <= steps; i++)
    {
        const f32 t = (f32) i / (f32) steps;

        const Vector2 pos = Vector2Lerp(start, end, t);

        if(path_blocked(self, pos))
            return false;
    }

    return true;
}

WalkPath path_reconstruct2(AStarNode* end, AStarMap* node_map)
{

	WalkPath path = {0};

	while (end->parent.x != -1.0)
	{
		path.pos[path.count] = end->pos;
		Vector2 p = end->parent;
		path.count++;
		end = a_star_map_get(node_map, Vector2V2(p));
	}
	for(i32 i = 0; i < path.count / 2; i++)
	{
		Vector2 tmp = path.pos[i];
		path.pos[i] = path.pos[path.count - 1 - i];
		path.pos[path.count - 1 - i] = tmp;
	}

	path.current = 0;

	return path;
}

WalkPath path_reconstruct(AStarNode* end, AStarMap* node_map, Entity* self)
{
    WalkPath path = { 0 };

    while(end->parent.x != -1.0)
    {
        if(path.count >= sizeof(path.pos) / sizeof(path.pos[0]))
            return (WalkPath) { 0 };

        path.pos[path.count++] = end->pos;

        end = a_star_map_get(
            node_map, Vector2V2(end->parent));
    }

    for(i32 i = 0; i < path.count / 2; i++)
    {
        Vector2 tmp = path.pos[i];
        path.pos[i] = path.pos[path.count - 1 - i];
        path.pos[path.count - 1 - i] = tmp;
    }

    Vector2 anchor = self->pos;
    i32 write_index = 0;
    i32 read_index = 0;

	while(read_index < path.count)
	{
		i32 furthest = read_index;

		if(!path_near_wall(anchor) &&
				!path_near_wall(path.pos[read_index]))
		{
			for(i32 i = read_index + 1; i < path.count; i++)
			{
				if(Vector2Distance(anchor, path.pos[i]) > 3.0f)
    				break;
				if(path_near_wall(path.pos[i]))
					break;

				if(!path_can_traverse(self, anchor, path.pos[i]))
					break;

				furthest = i;
			}
		}

		anchor = path.pos[furthest];
		path.pos[write_index++] = anchor;
		read_index = furthest + 1;
	}

	path.count = write_index;
	path.current = 0;

	return path;
}

bool path_blocked(Entity* self, Vector2 pos)
{
	Map* map = state->map;
	Hitbox* box = &self->data.hitbox;

	for(i32 i = 0; i < box->len; i++)
	{
		const Rectangle ent_box = box->data[i];

		const i32 left = floorf(pos.x + ent_box.x);
		const i32 top = floorf(pos.y + ent_box.y);

		const i32 right = ceilf(
				pos.x + ent_box.x + ent_box.width);

		const i32 bottom = ceilf(
				pos.y + ent_box.y + ent_box.height);

		if(left < 0 || top < 0 ||
			right > map->dim.x ||
			bottom > map->dim.y)
		{
			return true;
		}

		for(i32 y = top; y < bottom; y++)
		{
			for(i32 x = left; x < right; x++)
			{
				const Tile tile = map_get_tile(
						map, (V2) { x, y });

				if(tile.solid)
					return true;
			}
		}
	}

	return false;
}

static bool path_find_start(Entity* self, Vector2* result)
{
	const Vector2 pos = self->pos;

	const Vector2 candidates[] = {
		{ floorf(pos.x), floorf(pos.y) },
		{ ceilf(pos.x),  floorf(pos.y) },
		{ floorf(pos.x), ceilf(pos.y)  },
		{ ceilf(pos.x),  ceilf(pos.y)  }
	};

	f32 best_distance = INF;
	bool found = false;

	for(i32 i = 0; i < 4; i++)
	{
		const Vector2 candidate = candidates[i];

		if(path_blocked(self, candidate))
			continue;

		const f32 distance =
			Vector2Distance(pos, candidate);

		if(distance < best_distance)
		{
			best_distance = distance;
			*result = candidate;
			found = true;
		}
	}

	return found;
}

WalkPath path_get_any_path(Entity* self, Vector2 end_pos, GameState* state)
{
	Map* map = state->map;
	MapCamera* cam = state->map->camera;

	const V2 card_dirs[] = { {1,0}, {-1,0}, {0,1}, {0,-1} };

	Vector2 start_pos;

	if(!path_find_start(self, &start_pos))
	{
		P_LOG("Path impossible: Cannot find start position\n");
		return (WalkPath) { 0 };
	}

	const Vector2 entity_midpoint = Vector2Midpoint(self->pos, self->data.dim);

	node_pool.len = 0;

	//AStarMap node_map = { 0 };
	astar_map_generation ++;

	AStarNode* current = a_star_node_new();
	*current = (AStarNode) {
		.pos = start_pos,
		.local_goal = 0.0f,
		.global_goal = a_star_distance(start_pos, end_pos),
		.parent = { -1.0, -1.0 },
		.closed = false,
	};

	a_star_map_insert(&node_map, Vector2V2(current->pos), current);

	AStarMinHeap open = {
		.max_len = ASTAR_MINHEAP_MAX_LEN,
		.len = 0,
	};
	a_star_min_heap_push(&open, current);

	while((i32) current->pos.x != (i32) end_pos.x || (i32) current->pos.y != (i32) end_pos.y)
	{
		if(open.len == 0) 
		{
			P_LOG("Path Impossible1\n");
			return (WalkPath) { 0 };
		}

		current = a_star_min_heap_pop(&open);
		if(current == NULL)
		{
			P_ERROR("Path Impossible2\n");
			return (WalkPath) { 0 };
		}
		if(current->closed) continue;
		current->closed = true;

		for(i32 i = 0; i < sizeof(card_dirs) / sizeof(V2); i++)
		{
			V2 dir = card_dirs[i];
			V2 neighbor_pos = v2_add(Vector2V2(current->pos), dir);

			if (neighbor_pos.x < 0 ||
					neighbor_pos.y < 0 ||
					neighbor_pos.x >= map->dim.x ||
					neighbor_pos.y >= map->dim.y) continue;

			if(path_blocked(self, V2Vector2(neighbor_pos))) continue;
#if 0
			Tile tile = map_get_tile(map, neighbor_pos);
			if(tile.solid) continue;
#endif

			AStarNode* neighbor = a_star_map_get(&node_map, neighbor_pos);
			if (neighbor == NULL)
			{
				neighbor = a_star_node_new();

				if (!neighbor) return (WalkPath) { 0 };

				*neighbor = (AStarNode) {
					.global_goal = INF,
					.local_goal = INF,
					.pos = V2Vector2(neighbor_pos),
					.closed = false,
					.parent = {-1.0, -1.0},
				};

				a_star_map_insert(&node_map, neighbor_pos, neighbor);
			}

			if(neighbor->closed) continue;

			const f32 lower_goal = current->local_goal + 1.01 * a_star_distance(current->pos, neighbor->pos);

			if(lower_goal < neighbor->local_goal)
			{
				neighbor->parent = current->pos;
				neighbor->local_goal = lower_goal;
				neighbor->global_goal = neighbor->local_goal + a_star_distance(neighbor->pos, end_pos);
				neighbor->closed = false;
				a_star_min_heap_push(&open, neighbor);
			}
		}	

	}

	return path_reconstruct(current, &node_map, self);
}
