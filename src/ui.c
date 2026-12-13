#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "ui.h"
#include "ui_data.h"
#include "item.h"
#include "shop_data.h"
#include "skilltree.h"
#include "text_data.h"
#include "entity.h"
#include "skills.h"
#include "global.h"
#include "quest_data.h"
#include "npc.h"
#include "player.h"
#include "../include/entity_data.h"


/*--------------------------------- UI GLOBALS ---------------------------------*/

static i32 ui_local_key_timer = 0;

/*--------------------------------- UI GLOBALS ---------------------------------*/

/*--------------------------------- UI GENERIC ---------------------------------*/

Rectangle ui_pad_rectangle_inwards(Rectangle src, const f32 padding)
{
	return (Rectangle) { src.x + padding, src.y + padding, src.width - padding * 2.0, src.height - padding * 2.0 };
}

void ui_draw_element(Texture2D* tex, Rectangle src, Rectangle dst, Color tint)
{
	DrawTexturePro(*tex, src, dst, (Vector2) {0}, 0.0f, tint);
}

/*--------------------------------- UI GENERIC ---------------------------------*/


/*--------------------------------- DRAW TEXT ---------------------------------*/

void ui_draw_text(const u8* text, Vector2 pos, 
		u32 font_size, 
		Color color, 
		GameState* state)
{
	Gfx* gfx = state->gfx;
	DrawTextEx(gfx->font, text, 
			(Vector2) {pos.x, pos.y}, 
			font_size, 0.0, color);

}
#if 0
void ui_draw_outline_text(const u8* text, Vector2 pos, 
		u32 font_size, 
		Color outline_color, 
		Color color, 
		GameState* state)
{
	Gfx* gfx = state->gfx;
	DrawTextEx(gfx->font, text, 
			(Vector2) { pos.x + 1, pos.y }, 
			font_size, 0.0, outline_color);
	DrawTextEx(gfx->font, text, 
			(Vector2) { pos.x, pos.y + 1 }, 
			font_size, 0.0, outline_color);
	DrawTextEx(gfx->font, text, 
			(Vector2) {pos.x - 1, pos.y}, 
			font_size, 0.0, outline_color);
	DrawTextEx(gfx->font, text, 
			(Vector2) {pos.x, pos.y - 1}, 
			font_size, 0.0, outline_color);
	DrawTextEx(gfx->font, text, 
			(Vector2) {pos.x, pos.y}, 
			font_size, 0.0, color);

}
#endif
void ui_wrap_text_render(const u8* text,
        Vector2 pos,
        const i32 max_width,
        const u32 padding,
        const u32 font_size,
        GameState* state)
{
    Gfx* gfx = state->gfx;

    const u32 text_len = strlen(text);
    const u32 max_str_len = 128;

    u8 current_string[max_str_len];
    u8 word[max_str_len];

    i32 index = 0;
    i32 word_index = 0;
    i32 y_offset = 0;

    const i32 extra_offset = 2;

    for(i32 i = 0; i <= text_len; i++)
    {
        if(text[i] != ' ' && text[i] != '\n' && text[i] != '\0')
        {
            if(word_index < max_str_len - 1)
                word[word_index++] = text[i];

            continue;
        }

        word[word_index] = '\0';
        current_string[index] = '\0';

        if(word_index > 0)
        {
            u8 test_string[max_str_len];

            strcpy(test_string, current_string);

            if(index > 0)
                strcat(test_string, " ");

            strcat(test_string, word);

            Vector2 width = MeasureTextEx(
                    gfx->font, test_string, font_size, 0.0);

            if(width.x >= max_width && index > 0)
            {
                ui_draw_text(current_string,
                        (Vector2) {
                        pos.x + padding,
                        pos.y + padding + y_offset
                        },
                        font_size, WHITE, state);

                y_offset += font_size + extra_offset;
                index = 0;
            }

            if(index > 0)
                current_string[index++] = ' ';

            strcpy(&current_string[index], word);
            index += word_index;
        }

        word_index = 0;

        if(text[i] == '\n' || text[i] == '\0')
        {
            current_string[index] = '\0';

            if(index > 0)
            {
                ui_draw_text(current_string,
                        (Vector2) {
                        pos.x + padding,
                        pos.y + padding + y_offset
                        },
                        font_size, WHITE, state);
            }

            index = 0;
            y_offset += font_size + extra_offset;
        }
    }
}

//void ui_draw_error_text(const 

static Vector2 ui_text_box_adjust_position(Vector2 pos, Vector2 dim)
{
	return pos.x >= DEFAULT_RES_X / 2.0 ? 
		(Vector2) { pos.x - dim.x + 16, pos.y + 32 } :
		(Vector2) { pos.x + 32, pos.y + 32};
}

void ui_text_box_render_old_fast(const u8* title, const u8* text, Vector2 pos, GameState* state)
{
	Gfx* gfx = state->gfx;
	Vector2 box_dim = gfx_to_monitor_vector( (Vector2) {200, 400} );
	const i32 size = gfx_to_monitor(16);
	const u32 text_len = strlen(text);
	const i32 line_len = box_dim.x - 40;

	const i32 padding = 20;
	const i32 max_width = box_dim.x - padding * 2 - 40;

	pos = ui_text_box_adjust_position(pos, box_dim);
	DrawTexturePro(gfx->texs[TEXTURE_GAME_UI], 
			(Rectangle) {0, 80, 32, 48},
			(Rectangle) {pos.x, pos.y, box_dim.x, box_dim.y}, 
			(Vector2) {0},
			0.0,
			(Color) { 255, 255, 255, 225 });
	ui_wrap_text_render(title, pos, max_width, padding, size, state);
	pos.y += padding * 4;
	ui_wrap_text_render(text, pos, max_width, padding, size, state);
}
static i32 ui_wrap_text_measure(
        const u8* text,
        const i32 max_width,
        const i32 font_size,
        GameState* state)
{
    Gfx* gfx = state->gfx;

    const u32 text_len = strlen(text);
    const u32 max_str_len = 128;

    u8 current_string[max_str_len];
    u8 word[max_str_len];

    i32 index = 0;
    i32 word_index = 0;
    i32 lines = 1;

    for(i32 i = 0; i <= text_len; i++)
    {
        if(text[i] != ' ' && text[i] != '\n' && text[i] != '\0')
        {
            if(word_index < max_str_len - 1)
                word[word_index++] = text[i];

            continue;
        }

        word[word_index] = '\0';
        current_string[index] = '\0';

        if(word_index > 0)
        {
            u8 test_string[max_str_len];

            strcpy(test_string, current_string);

            if(index > 0)
                strcat(test_string, " ");

            strcat(test_string, word);

            Vector2 width = MeasureTextEx(
                    gfx->font, test_string, font_size, 0.0);

            if(width.x >= max_width && index > 0)
            {
                lines++;
                index = 0;
                current_string[0] = '\0';
            }

            if(index > 0)
                current_string[index++] = ' ';

            strcpy(&current_string[index], word);
            index += word_index;
        }

        word_index = 0;

        if(text[i] == '\n')
        {
            lines++;
            index = 0;
            current_string[0] = '\0';
        }
    }

    return lines;
}

void ui_text_box_render(const u8* title, const u8* text, Vector2 pos, GameState* state)
{
	Gfx* gfx = state->gfx;

	const i32 size = gfx_to_monitor(15);
	const i32 width = (300);
	const i32 padding = width / 10;
	const i32 max_width = width - padding * 2 - 40;

	const u32 title_len = strlen(title);
	const u32 max_str_len = 128;
	i32 title_index = 0;
	i32 title_lines = 1;
	u8 title_string[max_str_len];

	for(i32 i = 0; i < title_len; i++)
	{
		title_string[title_index++] = title[i];

		if(title[i] == ' ')
		{
			title_string[title_index] = '\0';

			Vector2 line_width =
				MeasureTextEx(gfx->ui_font, title_string, size, 0.0);

			if(line_width.x >= max_width)
			{
				title_lines++;
				title_index = 0;
			}
		}
		else if(title[i] == '\n')
		{
			title_lines++;
			title_index = 0;
		}
	}

	const u32 text_len = strlen(text);
	i32 text_index = 0;
	i32 text_lines = 1;
	u8 text_string[max_str_len];

	for(i32 i = 0; i < text_len; i++)
	{
		text_string[text_index++] = text[i];

		if(text[i] == ' ')
		{
			text_string[text_index] = '\0';

			Vector2 line_width =
				MeasureTextEx(gfx->ui_font, text_string, size, 0.0);

			if(line_width.x >= max_width)
			{
				text_lines++;
				text_index = 0;
			}
		}
		else if(text[i] == '\n')
		{
			text_lines++;
			text_index = 0;
		}
	}

	const i32 line_height = size + 8;

	const i32 title_height = title_lines * line_height;
	const i32 text_height = text_lines * line_height;

	const i32 box_height =
		padding * 2 +
		title_height +
		padding * 2 +
		text_height +
		padding;

	Vector2 box_dim = gfx_to_monitor_vector(
			(Vector2) {width, box_height});

	pos = ui_text_box_adjust_position(pos, box_dim);

	DrawTexturePro(gfx->texs[TEXTURE_GAME_UI],
			(Rectangle) {0, 80, 32, 48},
			(Rectangle) {pos.x, pos.y, box_dim.x, box_dim.y},
			(Vector2) {0},
			0.0,
			(Color) {255, 255, 255, 225});

	ui_wrap_text_render(title, pos, max_width, padding, size, state);

	pos.y += title_height + padding * 2;

	ui_wrap_text_render(text, pos, max_width, padding, size, state);
}

static void ui_itoa(i32 integer, u8* dst)
{
	sprintf(dst, "%d", integer);
}


static void ui_render_description_box_info(UITextRowList* rows, Vector2* pos, GameState* state)
{
	Gfx* gfx = state->gfx;
	const u32 len = rows->len;
	const f32 row_font = 18.0;
	const f32 spacing = 1.0;

	const f32 col_len = 80.0;
	u8 buffer[COMMON_UI_LABEL_MAX_LEN];
	for(i32 i = 0; i < len; i++)
	{
		UITextRow* row = ui_text_rows_get(rows, i);
		Vector2 row_pos = *pos;
		Vector2 size = { 0 };

		if(row->item1[0] == '$')
		{
			row->item1 ++;
			DrawTextEx(gfx->font, row->item1, row_pos, row_font, spacing, WHITE);
		}
		else
		{
			i32 num = (i32)*(i32*)row->item2;
			ui_itoa(num, buffer);
			DrawTextEx(gfx->font, buffer, row_pos, row_font, spacing, WHITE);
		}

		if(row->item2[0] == '$')
		{
			row->item2 ++;
			size = MeasureTextEx(gfx->font, row->item1, row_font, spacing);
			row_pos.x += col_len ;
			DrawTextEx(gfx->font, row->item2, row_pos, row_font, spacing, WHITE);
		}
		else
		{
			size = MeasureTextEx(gfx->font, row->item1, row_font, spacing);
			row_pos.x += col_len ;
			i32 num = (i32)*(i32*)row->item2;
			ui_itoa(num, buffer);
			DrawTextEx(gfx->font, buffer, row_pos, row_font, spacing, WHITE);
		}

		if(row->item3[0] == '$')
		{
			row->item3 ++;
			size = MeasureTextEx(gfx->font, row->item2, row_font, spacing);
			row_pos.x += col_len ;
			DrawTextEx(gfx->font, row->item3, row_pos, row_font, spacing, WHITE);
		}
		else
		{
			size = MeasureTextEx(gfx->font, buffer, row_font, spacing);
			row_pos.x += col_len;
			i32 num = (i32)*(i32*)row->item3;
			ui_itoa(num, buffer);
			DrawTextEx(gfx->font, buffer, row_pos, row_font, spacing, WHITE);
		}

		pos->y += row_font;
	}
}

void ui_render_description_box(const u8* title, 
		UITextRowList* row_list, 
		const u8* description, 
		Vector2 pos, 
		GameState* state)
{
	Gfx* gfx = state->gfx;
	const u32 padding = 12;
	const u32 max_width = 400;
	pos = pos.x <= DEFAULT_RES_X / 2.0 ? pos : (Vector2) { pos.x - 300.0 - padding*2, pos.y };
	Vector2 text_pos = Vector2AddValue(pos, padding);
	const f32 title_font = 20.0;
	const u32 description_font = 18.0;
	const f32 spacing = 1.0;
	Rectangle frame = { pos.x, pos.y, 300.0 + padding * 2, padding * 2 };

	const Vector2 title_size = MeasureTextEx(gfx->font, title, title_font, spacing);
	frame.height += title_size.y;
	frame.height += row_list->len * description_font;
	frame.height += ui_wrap_text_measure(description, frame.width, description_font, state) * description_font;

	const u32 outline = 4;

	ui_draw_element(&gfx->texs[TEXTURE_GAME_UI], 
			(Rectangle) { 0, 0, 16, 16 }, 
			(Rectangle) { frame.x - outline, frame.y - outline, frame.width + outline * 2, frame.height + outline * 2},
			(Color) { 65, 65, 65, 215 });
	ui_draw_element(&gfx->texs[TEXTURE_GAME_UI], 
			(Rectangle) { 0, 0, 16, 16 }, 
			frame,
			(Color) { 10, 10, 10, 145 });


	DrawTextEx(gfx->ui_font, title, text_pos, title_font, spacing, WHITE);
	text_pos.y += title_size.y;
	ui_render_description_box_info(row_list, &text_pos, state);	

	ui_wrap_text_render(description, text_pos, frame.width-padding*2, 0, description_font, state);

}

UITextRowList ui_get_skill_description_stats(ElementalPower flat, ElementalPower mult)
{
	return (UITextRowList) {
		.len = 7,
		.data = { 
			{"$(DMG)", "$Flat", "$Mult"},
			{"$Physical", (const u8*)&flat.physical, (const u8*)&mult.physical},
			{"$Magic", (const u8*)&flat.magic, (const u8*)&mult.magic},
			{"$Fire", (const u8*)&flat.fire, (const u8*)&mult.fire},
			{"$Bolt", (const u8*)&flat.bolt, (const u8*)&mult.bolt},
			{"$Holy", (const u8*)&flat.holy, (const u8*)&mult.holy},
			{"$Dark", (const u8*)&flat.dark, (const u8*)&mult.dark},
		}
	};

}

static UITextRowList ui_get_item_description_stats(ItemEquipment* equip)
{
	return (UITextRowList) {
		.len = 7,
		.data = { 
			{"$", "$Attack", "$Defense"},
			{"$Physical", (const u8*)&equip->attack.physical, (u8*)&equip->defense.physical},
			{"$Magic", (const u8*)&equip->attack.magic, (const u8*)&equip->defense.magic},
			{"$Fire", (const u8*)&equip->attack.fire, (const u8*)&equip->defense.fire},
			{"$Bolt", (const u8*)&equip->attack.bolt, (const u8*)&equip->defense.bolt},
			{"$Holy", (const u8*)&equip->attack.holy, (const u8*)&equip->defense.holy},
			{"$Dark", (const u8*)&equip->attack.dark, (const u8*)&equip->defense.dark},
		}
	};
}

void ui_render_skill_box(const u8* title,
		UITextRowList* row_list, 
		const u8* description, 
		Vector2 pos, 
		GameState* state)
{
	ui_render_description_box(title, row_list, description, pos, state);
}

/*--------------------------------- DRAW TEXT ---------------------------------*/

/*--------------------------------- NOTIFICATION ---------------------------------*/

#define MAX_NOTIFICATION_TIME 250 
void ui_notification_push(const u8* text, const Color tint, GameState* state)
{
	TextEntry entry = {
		.timer = 0,
		.stop = MAX_NOTIFICATION_TIME,
		.tint = tint,
	};
	strcpy(entry.text, text);
	if(ui_text_entries_len(&state->ui->notification) >= 4)
	{
		ui_text_entries_pop(&state->ui->notification); 
	}
	ui_text_entries_enqueue(&state->ui->notification, entry);
}

void ui_notification_render(GameState* state)
{
	UITextEntries* queue = &state->ui->notification;
	const u32 max_len = 4;
	const Vector2 default_pos = { DEFAULT_RES_X / 2.0, DEFAULT_RES_Y / 2.0 - 400.0 };
	const f32 font_size = 18.0;
	const f32 offset = 2.0;

	for(i32 i = 0; i < ui_text_entries_len(queue); i++)
	{
		TextEntry* text = ui_text_entries_get(queue, i);


		const Vector2 text_pos = ui_center_text(default_pos, text->text, font_size, state);
		const Vector2 pos = { text_pos.x, text_pos.y + (font_size + offset) * i };

		//const u32 fade = maxf32(0.0, minf32(255 - text->timer * 3, 255));
		text->timer ++;

		const u32 fade = maxu32(0, 255 - (i + 1) * 60);
		const Color tint = { text->tint.r, 
			text->tint.g, 
			text->tint.b, 
			fade };

		ui_draw_text(text->text, pos, font_size, tint, state);

		if(text->timer >= MAX_NOTIFICATION_TIME)
		{
			ui_text_entries_pop(queue); 
		}
	}
}

/*--------------------------------- NOTIFICATION ---------------------------------*/

/*--------------------------------- TEXTDISPLAY ---------------------------------*/

void ui_text_display_push(TextDisplay text_display, GameState* state)
{
	ui_text_queue_push(&state->ui->dialogue, text_display);
}

static f32 ui_text_display_text_speed_function(const f32 x)
{
	return x <= 0 ? 10.0 : 0.1 + 9.9 / ( ( 1 + (x/5)*(x/5) ) );
}

void ui_text_display_render(GameState* state)
{
	UITextQueue* queue = &state->ui->dialogue;
	const u8 index = 0;
	const u32 character_limit = 128;
	u8 frame_text[character_limit];

	if(ui_text_queue_empty(queue))
	{
		return;
	}

	TextDisplay* current_displaying_text = ui_text_queue_get(queue, index);

	const f32 text_speed = ui_text_display_text_speed_function(current_displaying_text->data.speed);
	const u32 str_len = strlen(current_displaying_text->data.text);
	const u32 remaining = str_len - current_displaying_text->text_offset;
	u32 page_len = minu32(remaining, character_limit);
	const u32 reveal_threshold = page_len * text_speed;
	bool skip_flag = false;

	if(page_len < remaining 
			&& current_displaying_text->data.text[current_displaying_text->text_offset + page_len] != ' ')
	{
		u32 trimmed = page_len;
		while(trimmed > 0 && current_displaying_text->data.text[current_displaying_text->text_offset + trimmed] != ' ') trimmed --;
		if(trimmed > 0) page_len = trimmed;
	}

	u32 advance_page = page_len;
	if(current_displaying_text->text_offset + page_len < str_len
			&& current_displaying_text->data.text[current_displaying_text->text_offset + page_len] == ' ')
	{
		advance_page ++;
	}


	u32 revealed = current_displaying_text->reveal_timer / text_speed;
	revealed = minu32(revealed, page_len);

	const u32 minimum_time_on_page = 4;

	if(IsKeyPressed(KEY_SPACE) && current_displaying_text->reveal_timer >= minimum_time_on_page)
	{
		if(revealed < page_len)
		{
			current_displaying_text->reveal_timer = reveal_threshold;
			revealed = page_len;
			skip_flag = true;
		}
		else
		{
			current_displaying_text->reveal_timer = reveal_threshold + text_speed;
		}
	}

	memcpy(frame_text, current_displaying_text->data.text + current_displaying_text->text_offset, revealed);
	frame_text[revealed] = '\0';

	if(IsKeyPressed(KEY_SPACE) && !skip_flag  && current_displaying_text->reveal_timer >= minimum_time_on_page)
	{
		if(current_displaying_text->text_offset + page_len < str_len)
		{

			//current_displaying_text->text_offset += character_limit;
			current_displaying_text->text_offset += advance_page;
			current_displaying_text->reveal_timer = 0;
		}
		else
		{
			if(current_displaying_text->owner != NULL) current_displaying_text->owner->menu.talking = false;
			ui_text_queue_del(queue, index);

		}
	}

	current_displaying_text->reveal_timer ++;

	const u32 font_size = 18;
	const Vector2 frame_str_len = MeasureTextEx(state->gfx->ui_font, frame_text, font_size, 0.0);
	const u32 text_width = 300;
	const Vector2 pos = {
		DEFAULT_RES_X / 2 - text_width / 2,
		DEFAULT_RES_Y - 100
	};
	ui_wrap_text_render(
			frame_text, 
			pos,
			text_width,
			10,
			font_size,
			state);

}

/*--------------------------------- TEXTDISPLAY ---------------------------------*/


/*--------------------------------- INVENTORY ---------------------------------*/

static u32 ui_inventory_cap(Inventory* inventory)
{
	return inventory->rows * inventory->cols;
}

static void ui_inventory_swap_items(InventoryCell* c1, InventoryCell* c2)
{
	Item tmp = c1->item;
	c1->item = c2->item;
	c2->item = tmp;
}

void ui_inventory_sort_cells(Inventory* inventory, GameState* state)
{
	const u32 len = ui_inventory_cap(inventory);
	for(i32 i = 0; i < len; i++)
	{
		for(i32 j = i + 1; j < len; j++)
		{
			InventoryCell* cell_i = &inventory->cells[i];
			InventoryCell* cell_j = &inventory->cells[j];
			if(cell_i->item.enchant.level < cell_j->item.enchant.level ||
					(cell_i->item.enchant.level == cell_j->item.enchant.level &&
					 cell_i->item.type < cell_j->item.type))
			{
				ui_inventory_swap_items(cell_i, cell_j);
			}
		}
	}

}

void ui_inventory_toggle_fire(Inventory* inventory, GameState* state)
{
	Gfx* gfx = state->gfx;
	gfx->mouse.type = gfx->mouse.type == MOUSE_TYPE_HAMMER ? MOUSE_TYPE_STANDARD : MOUSE_TYPE_HAMMER;
	inventory->mode = inventory->mode == INVENTORY_MODE_DELETE ? INVENTORY_MODE_NONE : INVENTORY_MODE_DELETE;
}

static Item ui_inventory_get_empty_cell()
{
	return (Item) {
		.type = ITEM_TYPE_NONE,
		.data = item_info_table[ITEM_TYPE_NONE],
		.enchant = { - 1 },
	};
}

static void ui_inventory_init_cells(Inventory* inventory)
{
	const u32 cap = ui_inventory_cap(inventory);

	Vector2 dim = gfx_to_monitor_vector( (Vector2) {50, 50} );
#if 0
	Vector2 pos = gfx_to_monitor_vector( (Vector2) { 
			inventory->hitbox.x - dim.x + inventory->hitbox.width + 100, 
			inventory->hitbox.y + inventory->hitbox.height - dim.y * inventory->rows - 30
			} );
#endif
	Vector2 pos = {
		.x = inventory->hitbox.x + inventory->hitbox.width - inventory->cell_offset.x,
		.y = inventory->hitbox.y + inventory->hitbox.height - inventory->cell_offset.y,
	};
	for(i32 i = 0; i < cap; i++)
	{
		inventory->cells[i] = (InventoryCell) {
			.hitbox = {
				pos.x + ( ( (i % inventory->cols) * dim.x) ), 
				pos.y + ( (i / inventory->cols) * dim.y ), 
				dim.x, 
				dim.y },
			.item = item_empty_init(),
			.focused = false,
			.id = i,
		};
	}
}

static void ui_inventory_init_buttons(Inventory* inventory)
{
	const u32 len = TOTAL_INVENTORY_BUTTONS;
	for(i32 i = 0; i < TOTAL_INVENTORY_BUTTONS; i++)
	{
		InventoryButton* button = &inventory->buttons[i];
		(*button) = ui_buttons_table[i];
		button->hitbox = ui_buttons_table[i].hitbox;
		Vector2 offset = { button->hitbox.x, button->hitbox.y };
		Vector2 inv_pos = { inventory->hitbox.x + inventory->hitbox.width, 
			inventory->hitbox.y + inventory->hitbox.height };

		button->hitbox = (Rectangle) {
			.x = inv_pos.x - offset.x,
			.y = inv_pos.y - offset.y,
			.width = button->hitbox.width,
			.height = button->hitbox.height,
		};
	}
}



Inventory* ui_inventory_new(InventoryType type)
{
	Inventory* inv_new = malloc(sizeof(Inventory));
	InventoryData data = inventory_data_table[type];
	Vector2 pos = { data.hitbox.x, data.hitbox.y };
	Vector2 dim = { data.hitbox.width, data.hitbox.height };
	Vector2 screen_pos = gfx_to_monitor_vector( (Vector2) { pos.x - dim.x, pos.y } );
	*inv_new = (Inventory) {
		.cols = data.cols,
		.rows = data.rows,
		.hitbox = { screen_pos.x, screen_pos.y, dim.x, dim.y },
		.mode = INVENTORY_MODE_NONE,
		.moved_id = -1,
		.focus_id = -1,
		.buttons = {0},
		.active = false,
		.cell_offset = data.cell_offset,
		.tick = data.tick,
	};
	ui_inventory_init_cells(inv_new);
	if(type == INVENTORY_TYPE_PLAYER)
	{
		ui_inventory_init_buttons(inv_new);
	}


	if(type == INVENTORY_TYPE_PLAYER)
	{
		ui_inventory_add_item(inv_new, (Item) {
				.type = ITEM_TYPE_PLACEHOLDER,
				.data = item_info_table[ITEM_TYPE_PLACEHOLDER],
				.enchant = { 1 },
				} );
		ui_inventory_add_item(inv_new, (Item) {
				.type = ITEM_TYPE_PLACEHOLDER,
				.data = item_info_table[ITEM_TYPE_PLACEHOLDER],
				.enchant = { 1 },
				} );
		ui_inventory_add_item(inv_new, (Item) {
				.type = ITEM_TYPE_PLACEHOLDER,
				.data = item_info_table[ITEM_TYPE_PLACEHOLDER],
				.enchant = { 1 },
				} );
		ui_inventory_add_item(inv_new, (Item) {
				.type = ITEM_TYPE_PLACEHOLDER,
				.data = item_info_table[ITEM_TYPE_PLACEHOLDER],
				.enchant = { 1 },
				} );

		ui_inventory_add_item(inv_new, (Item) {
				.type = ITEM_TYPE_PLACEHOLDER,
				.data = item_info_table[ITEM_TYPE_PLACEHOLDER],
				.enchant = { 1 },
				} );



		ui_inventory_add_item(inv_new, (Item) {
				.type = ITEM_TYPE_SWORD,
				.data = item_info_table[ITEM_TYPE_SWORD],
				.enchant = { 3 },
				} );


		inv_new->cells[37].item = (Item) {
			.type = ITEM_TYPE_KEK_BOOTS,
			.data = item_info_table[ITEM_TYPE_KEK_BOOTS],
			.enchant = { rand() % 4 },
		};
		for(i32 i = 9; i < ui_inventory_cap(inv_new); i+=1)
		{
			//inv_new->cells[i].item = item_init(ITEM_TYPE_HEALTH_POTION, (ItemEnchant) { 0 });
		}
		inv_new->cells[5].item = item_init(ITEM_TYPE_HEALTH_POTION, (ItemEnchant) { 0 });
		inv_new->cells[5].amount = 5; //TODO REWORK THIS
		inv_new->cells[4].item.data.equipment.defense.fire += 400;
	}

	return inv_new;
}

void ui_inventory_destroy(Inventory* inventory)
{
	free(inventory);
}

static InventoryCell ui_inventory_get_cell(Inventory* inventory, Vector2 pos)
{
	const u32 cap = ui_inventory_cap(inventory);
	for(i32 i = 0; i < cap; i++)
	{
		InventoryCell cell = inventory->cells[i];
		if(AAB(cell.hitbox, pos))
		{
			return cell;
		}
	}
}

static void ui_inventory_cell_equip_item(InventoryCell* cell, Inventory* inventory, GameState* state)
{
	const Vector2 mouse_cords = GetMousePosition();
	if(inventory->mode == INVENTORY_MODE_NONE &&
			cell->item.type != ITEM_TYPE_NONE &&
			AAB(cell->hitbox, mouse_cords) &&
			IsKeyDown(KEY_LEFT_SHIFT) &&
			IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)
	  )
	{
		if(item_can_equip(&cell->item, state->player->entity, state))
		{
			Item swapped_item = item_equip_to_equipment_slot(&cell->item, state->player->entity->equipment, state);
			cell->item = swapped_item;
		}
	}
}

static void ui_inventory_cell_enable_move(InventoryCell* cell, Inventory* inventory, GameState* state)
{
	Vector2 mouse_cords = GetMousePosition();
	if(inventory->mode == INVENTORY_MODE_NONE && 
			cell->item.type != ITEM_TYPE_NONE &&
			!IsKeyDown(KEY_LEFT_SHIFT) &&
			AAB(cell->hitbox, mouse_cords) && 
			IsMouseButtonDown(MOUSE_BUTTON_LEFT))
	{
		inventory->mode = INVENTORY_MODE_MOVE;
		inventory->moved_id = cell->id;
	}
}

static void ui_inventory_cell_delete_item(InventoryCell* cell, Inventory* inventory, GameState* state)
{
	Vector2 mouse_cords = GetMousePosition();
	if(inventory->mode == INVENTORY_MODE_DELETE &&
			cell->item.type != ITEM_TYPE_NONE &&
			IsMouseButtonPressed(0) &&
			AAB(cell->hitbox, mouse_cords))
	{
		cell->item = item_empty_init();
	}
}

static void ui_inventory_cell_tick(InventoryCell* cell, Inventory* inventory, GameState* state)
{
	Vector2 mouse_cords = GetMousePosition();
	if(AAB(cell->hitbox, mouse_cords))
	{
		cell->focused = cell->id;
	} else cell->focused = -1;

	ui_inventory_cell_delete_item(cell, inventory, state);
	ui_inventory_cell_enable_move(cell, inventory, state);
	ui_inventory_cell_equip_item(cell, inventory, state);
}

static void ui_inventory_switch_items(Inventory* inventory, GameState* state)
{
	const i32 focus_id = inventory->focus_id;
	const i32 moved_id = inventory->moved_id;
	const Item tmp = inventory->cells[focus_id].item;
	inventory->cells[focus_id].item = inventory->cells[moved_id].item;
	inventory->cells[moved_id].item = tmp;
}

static void ui_inventory_move_mode(Inventory* inventory, GameState* state)
{
	if(inventory->mode == INVENTORY_MODE_MOVE && IsMouseButtonReleased(0))
	{
		inventory->mode = INVENTORY_MODE_NONE;
		ui_inventory_switch_items(inventory, state);
	}
}



void ui_inventory_buttons_tick(Inventory* inventory, GameState* state, Vector2 mp)
{
	const u32 len = TOTAL_INVENTORY_BUTTONS;
	for(i32 i = 0; i < len; i++)
	{
		InventoryButton* button = &inventory->buttons[i];
		if(AAB(button->hitbox, mp))
		{
			button->hovered = true;
			if(IsMouseButtonPressed(0) && button->on_click != NULL)
			{
				button->on_click(inventory, state);
			}
		} else button->hovered = false;
	}
}

void ui_inventory_player_toggle(Inventory* inventory, GameState* state)
{
	if(IsKeyPressed(KEY_I)) inventory->active = !inventory->active;
}

void ui_inventory_tick(Inventory* inventory, GameState* state)
{
	if(!inventory->active) return;

	const Vector2 mp = GetMousePosition();
	const u32 cap = ui_inventory_cap(inventory);

	for(i32 i = 0; i < cap; i++)
	{
		ui_inventory_cell_tick(&inventory->cells[i], inventory, state);
	}

	ItemHotBar* hotbar = &state->ui_elements->item_hotbar;
	for(i32 i = 0; i < MAX_HOTBAR_SKILLS; i++)
	{
		InventoryCell* cell = &inventory->cells[inventory->moved_id];
		if(cell == NULL) break;
		const Rectangle box = state->ui_elements->hotbar.start_location;
		const Rectangle start_box = { box.x, box.y - 52, box.width, box.height };
		const Rectangle hotbar_box = { start_box.x + (i * (start_box.width)), start_box.y, start_box.width, start_box.width };
		if(IsMouseButtonReleased(MOUSE_BUTTON_LEFT) && AAB(hotbar_box, mp))
		{
			hotbar->items[i] = item_init(cell->item.type, (ItemEnchant) { -1 });
		}
	}
	ui_inventory_buttons_tick(inventory, state, mp);
	ui_inventory_move_mode(inventory, state);
}



static void ui_inventory_cell_background_render(InventoryCell* cell, GameState* state)
{
	Gfx* gfx = state->gfx;

	Rectangle source_bordr = (Rectangle) {0, 0, 16, 16};

	const f32 padding = 3.0;
	DrawTexturePro(gfx->texs[TEXTURE_GAME_UI], 
			source_bordr, 
			ui_pad_rectangle_inwards(cell->hitbox, 0.0),
			(Vector2) {0}, 
			0.0, 
			(Color) { 100, 70, 55, 255 });
	DrawTexturePro(gfx->texs[TEXTURE_GAME_UI], 
			source_bordr,
			ui_pad_rectangle_inwards(cell->hitbox, 1.0), 
			(Vector2) {0}, 
			0.0, 
			enchant_to_color_table[cell->item.enchant.level]);
	DrawTexturePro(gfx->texs[TEXTURE_GAME_UI], 
			source_bordr, 
			ui_pad_rectangle_inwards(cell->hitbox, padding),
			(Vector2) {0}, 
			0.0, 
			(Color) { 100, 70, 55, 255 });
	if(cell->item.type != ITEM_TYPE_NONE)
	{
		DrawTexturePro(gfx->texs[TEXTURE_GAME_UI], 
				inventory_item_table[cell->item.type], 
				cell->hitbox, 
				(Vector2) {0}, 
				0.0, 
				WHITE);
	}
}

static void ui_inventory_cell_render(InventoryCell cell, GameState* state)
{
	Gfx* gfx = state->gfx;
	ui_inventory_cell_background_render(&cell, state);
	if(cell.item.type != ITEM_TYPE_NONE)
	{
		
		if(cell.item.data.stackable)
		{
			const u8* text = TextFormat("x%d", cell.amount);
			const Vector2 offset = { 16.0, 10.0 };
			Vector2 dim = ui_center_text( (Vector2) { cell.hitbox.x + cell.hitbox.width - offset.x, cell.hitbox.y + cell.hitbox.height - offset.y }, 
					text, 22.0, state);
			ui_draw_text(text,
					dim,
					22.0,
					(Color) { 255, 255, 255, 255 },
					state);
		}
	}
}

static InventoryCell* ui_inventory_get_type_cell(Inventory* inventory, ItemType type)
{
	const u32 len = ui_inventory_cap(inventory);
	const u32 max_stack_amount = 99;
	for(i32 i = 0; i < len; i++)
	{
		InventoryCell* cell = &inventory->cells[i];
		if(cell->item.type == type) if(cell->amount < max_stack_amount) return cell;
	}
	return NULL;
}

bool ui_inventory_add_item(Inventory* inventory, Item item)
{
	const u32 cap = ui_inventory_cap(inventory);

	if(item.data.stackable)
	{
		InventoryCell* item_cell = ui_inventory_get_type_cell(inventory, item.type);
		if(item_cell != NULL)
		{
			item_cell->amount ++;
			return true;
		}
	}

	for(i32 i = 0; i < cap; i++)
	{
		InventoryCell* cell = &inventory->cells[i];
		if(cell->item.type == ITEM_TYPE_NONE)
		{
			cell->item = item;

			return true;
		}
	}
	return false;
}

static void ui_inventory_background_render(Inventory* inventory, GameState* state)
{
	Gfx* gfx = state->gfx;
	const f32 padding = 4.0;
	const Rectangle r = {32, 80, 32, 48};
	const Rectangle tr = inventory->hitbox;
	const Rectangle tro = { tr.x - padding, tr.y - padding, tr.width + padding * 2.0, tr.height + padding * 2.0 };

	ui_draw_element(&gfx->texs[TEXTURE_GAME_UI], 
			(Rectangle) { 0, 0, 16, 16 },
			tro,
			(Color) { 100, 100, 100, 255 } );

	DrawTexturePro(gfx->texs[TEXTURE_GAME_UI], 
			(Rectangle) { 0, 0, 16, 16 }, 
			inventory->hitbox, 
			(Vector2) {0}, 
			0.0, 
			(Color) { 70, 40, 30, 140});
	}

static void ui_item_cell_text_render(Inventory* inventory, GameState* state, const i32 id)
{
	if(id != -1) 
	{
		InventoryCell cell = inventory->cells[id];
		if(cell.item.type == ITEM_TYPE_NONE) return;
		const Vector2 rpos = gfx_to_monitor_vector( (Vector2) { -200.0, 10.0 } );
		//const u8* text = ui_get_item_stats_description(&cell.item, state);
		ItemEquipment* equip = &cell.item.data.equipment;
		UITextRowList rows = ui_get_item_description_stats(equip);
		ui_render_description_box(cell.item.data.name, 
				&rows, 
				cell.item.data.description,
				(Vector2) { cell.hitbox.x, cell.hitbox.y },
				state);
	}
}

static void ui_inventory_render_moved_item(Inventory* inventory, GameState* state)
{
	Gfx* gfx = state->gfx;
	if(inventory->mode == INVENTORY_MODE_MOVE)
	{
		Vector2 mouse_cords = GetMousePosition();
		Rectangle src_rec = inventory_item_table[inventory->cells[inventory->moved_id].item.type];
		Rectangle dst_rec = inventory->cells[inventory->focus_id].hitbox;
		dst_rec.x = mouse_cords.x; dst_rec.y = mouse_cords.y;
#if 1
		const f32 padding = 3.0;
		DrawTexturePro(gfx->texs[TEXTURE_GAME_UI], 
				src_rec, 
				dst_rec, 
				(Vector2) {0}, 
				0.0, 
				WHITE);

#endif
#if 0
		Rectangle source_bordr = (Rectangle) {0, 0, 16, 16};

		const f32 padding = 3.0;
		DrawTexturePro(gfx->texs[TEXTURE_GAME_UI], 
				source_bordr, 
				ui_pad_rectangle_inwards(cell.hitbox, 0.0),
				(Vector2) {0}, 
				0.0, 
				(Color) { 100, 70, 55, 255 });
		DrawTexturePro(gfx->texs[TEXTURE_GAME_UI], 
				source_bordr,
				ui_pad_rectangle_inwards(cell.hitbox, 1.0), 
				(Vector2) {0}, 
				0.0, 
		DrawTexturePro(gfx->texs[TEXTURE_GAME_UI], 
				source_bordr, 
				ui_pad_rectangle_inwards(cell.hitbox, padding),
				(Vector2) {0}, 
				0.0, 
				(Color) { 100, 70, 55, 255 });
		if(cell->item.type != ITEM_TYPE_NONE)
		{
			DrawTexturePro(gfx->texs[TEXTURE_GAME_UI], 
					inventory_item_table[cell.item.type], 
					cell.hitbox, 
					(Vector2) {0}, 
					0.0, 
					WHITE);
		}
#endif
	}
}

static void ui_inventory_render_buttons(Inventory* inventory, GameState* state)
{
	Gfx* gfx = state->gfx;
	const u32 len = TOTAL_INVENTORY_BUTTONS;
	for(i32 i = 0; i < len; i++)
	{
		InventoryButton* button = &inventory->buttons[i];
		if(button->hovered)
		{
			DrawTexturePro(gfx->texs[TEXTURE_GAME_UI],
					button->hover_src_rec,
					button->hitbox,
					(Vector2) {0},
					0.0,
					WHITE);
		}
		else
		{
			DrawTexturePro(gfx->texs[TEXTURE_GAME_UI],
					button->src_rec,
					button->hitbox,
					(Vector2) {0},
					0.0,
					WHITE);
		}
	}

}

void ui_inventory_render(Inventory* inventory, GameState* state)
{
	Gfx* gfx = state->gfx;
	const u32 cap = ui_inventory_cap(inventory);
	i32 focused_cell_id = -1;
	ui_inventory_background_render(inventory, state);
	for(i32 i = 0; i < cap; i++)
	{
		ui_inventory_cell_render(inventory->cells[i], state);
		if(inventory->cells[i].focused != -1) 
		{
			inventory->focus_id = inventory->cells[i].id;
			focused_cell_id = inventory->cells[i].id;
		}
	}
	ui_inventory_render_buttons(inventory, state);
	ui_item_cell_text_render(inventory, state, focused_cell_id);
	ui_inventory_render_moved_item(inventory, state);
}

/*--------------------------------- INVENTORY ---------------------------------*/

/*--------------------------------- EQUIPMENT ---------------------------------*/

void ui_equipment_menu_toggle(GameState* state)
{
	UIEquipmentMenu* equipment = &state->ui_elements->equipment;

	if(IsKeyPressed(KEY_U))
	{
		equipment->active = !equipment->active;
	}
}

void ui_equipment_menu_render(GameState* state)
{
	UIEquipmentMenu* equipment_menu = &state->ui_elements->equipment;
	if(!equipment_menu->active) return;

	Gfx* gfx = state->gfx;
	EntityEquipment* equipment = state->player->entity->equipment;

	const u32 len = MAX_SLOTS_IN_EQUIPMENT;
	const u32 cell_length = 64;
	const Vector2 mouse_pos =GetMousePosition();
	for(i32 i = 0; i < len; i++)
	{
		Item* item = &equipment->items[i];
		const Rectangle background_src = { 0, 32, 16, 16 };
		const Rectangle color_src = { 0, 16, 16, 16 };
		Rectangle background_dst = { 1840, 200 + i * cell_length, cell_length, cell_length};
		ui_draw_element(&gfx->texs[TEXTURE_GAME_UI], color_src, background_dst, enchant_to_color_table[item->enchant.level]);
		ui_draw_element(&gfx->texs[TEXTURE_GAME_UI], background_src, background_dst, WHITE);

		ItemType item_type = item->type;
		if(item_type != ITEM_TYPE_NONE)
		{
			Rectangle item_src = inventory_item_table[item->type];
			ui_draw_element(&gfx->texs[TEXTURE_GAME_UI], item_src, background_dst, WHITE);
		}
		if(AAB(background_dst, mouse_pos))
		{
			if(item->type != ITEM_TYPE_NONE)
			{
				ItemEquipment* equip = &item->data.equipment;
				UITextRowList rows = ui_get_item_description_stats(equip);
				ui_render_description_box(item->data.name, 
						&rows, 
						item->data.description,
						(Vector2) { background_dst.x, background_dst.y },
						state);
			}
			if(IsMouseButtonPressed(MOUSE_BUTTON_RIGHT))
			{
				ui_inventory_add_item(state->player->inventory, *item);
				equipment->items[i] = item_empty_init();
			}
		}

	}
}






/*--------------------------------- EQUIPMENT ---------------------------------*/


/*--------------------------------- MENU ---------------------------------*/

void ui_tick_npc_menu(NPC* npc, GameState* state)
{
	NPCMenu* menu = &npc->menu;
	Inventory* player_inventory = state->player->inventory;
	if( (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) || IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ENTER) )&& menu->choice != -1)
	{
		if(!strcmp(menu->option_strings[menu->choice], "Shop")) 
		{
			npc->inventory->active = true;
			player_inventory->active = true;

		}
		if(!strcmp(menu->option_strings[menu->choice], "Quests")) 
		{
			menu->quest_menu_active = true;
		}
		if(!strcmp(menu->option_strings[menu->choice], "Conversations"))
		{
			npc->menu.talking = true;
			ui_text_display_push( (TextDisplay)	{ 
					.owner = npc,
					.data = text_data_table[ npc->text.generic ],
					.stop = 1000,
					.timer = 0,
					},
					state);
			quest_register_entry(state->player, QUEST_OBJECTIVE_TALK, (QuestObjectiveData) {
					.talk.talk_to_type = npc->type,
					}, state);
		}
		menu->active = false;
	}
}


static void ui_check_keys_npc_menu(GameState* state, u32 len, i8* pick, i8* selected)
{
	if(IsKeyReleased(KEY_DOWN) && ui_local_key_timer>= 4)
	{
		if(*pick < len - 1) (*pick) ++;
		ui_local_key_timer = 0;
	}
	if(IsKeyReleased(KEY_UP) && ui_local_key_timer >= 4)
	{
		if(*pick > 0) (*pick) --;
		ui_local_key_timer = 0;
	}
	ui_local_key_timer ++;
	*selected = *pick;
}


void ui_render_npc_menu(NPC* npc, GameState* state)
{
	Gfx* gfx = state->gfx;
	NPCMenu* menu = &npc->menu;
	const f32 font_size = 16.0f;
	const Vector2 npc_dim = map_convert_map_to_screen(npc->entity->data.dim, state->map);
	const f32 menu_offset = 40.0;
	const Vector2 first_pos = Vector2Add(map_convert_map_to_screen(npc->entity->pos, state->map), 
			(Vector2) { menu_offset, menu_offset });

	const f32 box_height = font_size + 2.0;
	const f32 box_width = 120.0;

	const Vector2 mouse_pos = GetMousePosition();

	i8 pick = menu->choice;
	i8 selected = menu->choice;

	for(i32 i = 0; i < menu->len; i++)
	{
		const u8* str = menu->option_strings[i];
		const Vector2 str_len = MeasureTextEx(gfx->ui_font, str, font_size, 0.0);

		const Vector2 pos = { first_pos.x, first_pos.y + i * (font_size + 1) };

		const Rectangle box = { pos.x, pos.y, box_width, box_height }; 
		const Rectangle src = { 0, 0, 16, 16 }; 

		const Vector2 text_pos = { pos.x + box.width / 2.0 - str_len.x / 2.0, pos.y };

		Color tint = WHITE;

		if(AAB(box, mouse_pos))
		{
			selected = i;
			pick = i;
		}

		if(selected == i)
		{
			tint = (Color) { 130, 130, 130, 100 };
		}


		DrawTexturePro(state->gfx->texs[TEXTURE_GAME_UI], src, box, (Vector2) { 0 }, 0.0f, tint);

		ui_draw_text(str, text_pos, font_size, WHITE, state);
	}
	ui_check_keys_npc_menu(state, menu->len, &pick, &selected);


	menu->choice = pick;

}

/*--------------------------------- MENU ---------------------------------*/


/*--------------------------------- QUEST ---------------------------------*/

static const Color quest_class_to_color_table[] = {
	{255, 0, 0, 255},
	{255, 255, 0, 255},
	{0, 0, 0, 255},
	{0, 0, 0, 255},
};

static const Color quest_status_to_color_table[] = {
	{0, 0, 0, 255},
	{255, 255, 0, 255},
	{0, 0, 0, 255},
	{0, 0, 0, 255},
};

static const u8* quest_status_text[] = {
	"[Ongoing]",
	"[Complete]",
	"[Finished]",
};

static void ui_player_quest_get_objective_kill_string(Player* player, QuestObjective quest_objective, u8* dst)
{
	strcpy(dst, "Slay: ");
	strcat(dst, entity_get_name(quest_objective.objective.kill.kill_type));
}

static void ui_player_quest_get_objective_talk_string(Player* player, QuestObjective quest_objective, u8* dst)
{
	strcpy(dst, "Talk to: ");
	strcat(dst,	npc_get_name(quest_objective.objective.talk.talk_to_type));
}

void (*const objective_to_string_function_table[])(Player* player, QuestObjective quest_objective, u8* dst) = {
	ui_player_quest_get_objective_kill_string,
	ui_player_quest_get_objective_talk_string,
};

f32 ui_player_quest_render(Player* player, GameState* state, Quest* quest, f32 y_offset)
{
	f32 offset = y_offset;
	const f32 x_offset = 52.0;
	const f32 font_size = 14.0;

	u8 objective_string[COMMON_UI_LABEL_MAX_LEN];

	for(i32 i = 0; i < quest->data.objectives_len; i++)
	{
		if(i != 0) offset += font_size;
		QuestObjective objective = quest->data.objectives[i];
		const i32 target = objective.target;
		const i32 current = quest->quest_counters[i];
		objective_to_string_function_table[objective.type](player, objective, objective_string);
		ui_draw_text(
				TextFormat("%5.20s (%.2d/%.2d)", objective_string, current, target), 
				(Vector2) { x_offset, offset }, 
				font_size, 
				WHITE,
				state);
	}
	offset += font_size;
	return offset;
}

void ui_player_quest_log_render(Player* player, GameState* state)
{
	QuestManager* qm = player->quest_manager;
	const u32 quest_amount = quest_manager_list_len(&qm->quests);

	const f32 x_offset = 50.0;
	f32 y_offset = 50.0;
	const f32 font_size = 20.0;

	char text[COMMON_UI_LABEL_MAX_LEN];
	ui_draw_text("Quest Log:", (Vector2) {x_offset, y_offset}, font_size, WHITE, state);
	y_offset += font_size + 4.0;
	for(i32 i = 0; i < quest_amount; i++)
	{
		Quest* quest = &qm->quests.data[i];
		const Color text_color = quest_class_to_color_table[quest->data.class];
		strcpy(text, quest->data.name);
		strcat(text, " ");
		strcat(text, quest_status_text[quest->status]);
		ui_draw_text(
				text, 
				(Vector2) { x_offset, y_offset }, 
				font_size, 
				text_color,
				state);
		y_offset += font_size;
		y_offset = ui_player_quest_render(player, state, quest, y_offset);
	}
}

// PROBLEM: tick grabs it from the full npc-questlist, but the pick is from the available quests
// temp solution to remake the list in tick, remaking the available quest list should be onödigt
void ui_tick_npc_quest_menu(NPC* npc, GameState* state)
{
	NPCMenu* menu = &npc->menu;
	NPCQuestData* quests = &npc->quests;
	QuestManager* qm = state->player->quest_manager;
	u32 available_quests_len = 0;

	QuestData available_quests[MAX_QUESTS_ALLOWED];
	for(i32 i = 0; i < quests->len; i++)
	{
		if(!(quests->completed[i] || !npc_is_quest_available(npc, &quests->data[i], state))) 
		{
			available_quests[available_quests_len ++] = quests->data[i];
		}
	}

	if(IsKeyPressed(KEY_BACKSPACE) && menu->quest_choice != -1)
	{
		QuestData quest_data = available_quests[menu->quest_choice];
		Quest* player_quest = quest_manager_get_quest(qm, quest_data.type);
		if(player_quest != NULL && player_quest->status == QUEST_STATUS_ACCEPTED)
		{
			quest_manager_delete_quest(qm, quest_data.type);
		}
	}
	else if( (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) || IsKeyPressed(KEY_SPACE) ) && menu->quest_choice != -1)
	{
		QuestData quest_data = available_quests[menu->quest_choice];
		Quest* player_quest = quest_manager_get_quest(qm, quest_data.type);
		if(player_quest != NULL)
		{
			switch(player_quest->status)
			{
				case QUEST_STATUS_COMPLETE: 
					npc_finish_quest(npc, player_quest, menu->quest_choice, state);
					npc->menu.talking = true;
					ui_text_display_push( (TextDisplay)	{ 
							.owner = npc,
							.data = text_data_table[ npc->text.quests[ menu->quest_choice ].completion ],
							.stop = 1000,
							.timer = 0,
							},
							state);
					break;
				case QUEST_STATUS_ACCEPTED:
					npc->menu.talking = true;
					ui_text_display_push( (TextDisplay)	{ 
							.owner = npc,
							.data = text_data_table[ npc->text.quests[ menu->quest_choice ].information ],
							.stop = 1000,
							.timer = 0,
							},
							state);
					break;
			}
		} 
		else
		{
			npc->menu.talking = true;
			ui_text_display_push( (TextDisplay)	{ 
					.owner = npc,
					.data = text_data_table[ npc->text.quests[ menu->quest_choice ].information ],
					.stop = 1000,
					.timer = 0,
					},
					state);
			quest_manager_push_quest(qm, (Quest) {
					.status = QUEST_STATUS_ACCEPTED,
					.data = quest_data_table[quest_data.type],
					.quest_counters = { 0 },
					.quest_giver = npc->type,
					} );
		}
		menu->quest_menu_active = false;
		menu->quest_choice = 0;
	}
}


void ui_render_npc_quest_menu(NPC* npc, GameState* state)
{
	Gfx* gfx = state->gfx;
	QuestManager* qm = state->player->quest_manager;
	NPCQuestData* quests = &npc->quests;

	const f32 font_size = 16.0f;
	const Vector2 npc_dim = map_convert_map_to_screen(npc->entity->data.dim, state->map);
	const Vector2 first_pos = Vector2Add(map_convert_map_to_screen(npc->entity->pos, state->map), 
			(Vector2) { npc_dim.x + 10.0, npc_dim.y / 2.0 });

	const f32 box_height = font_size + 2.0;
	const f32 box_width = 240.0;

	const Vector2 mouse_pos = GetMousePosition();

	u8 str[COMMON_UI_LABEL_MAX_LEN];

	i8 pick = npc->menu.quest_choice;
	i8 selected = npc->menu.quest_choice;


	u32 available_quests_len = 0;
	QuestData available_quests[MAX_QUESTS_ALLOWED];
	for(i32 i = 0; i < quests->len; i++)
	{
		if(!(quests->completed[i] || !npc_is_quest_available(npc, &quests->data[i], state))) 
		{
			available_quests[available_quests_len ++] = quests->data[i];
		}
	}
	P_LOG("%d\n", available_quests_len);

	for(i32 i = 0; i < available_quests_len ; i++)
	{
		const Vector2 pos = { first_pos.x, first_pos.y + (i) * (font_size + 1) };
		const Rectangle box = { pos.x, pos.y, box_width, box_height }; 
		const Rectangle src = { 0, 0, 16, 16 }; 
		Color tint = WHITE;

		if(i == 0) 
		{
			Rectangle title_box = { box.x, box.y - font_size, box.width, box.height };
			const u8* title_str = "[Quests]";
			const Vector2 title_str_len = MeasureTextEx(gfx->ui_font, title_str, font_size, 0.0);

			const Vector2 title_text_pos = { pos.x + title_box.width / 2.0 - title_str_len.x / 2.0, pos.y - font_size};

			DrawTexturePro(state->gfx->texs[TEXTURE_GAME_UI], src, title_box, (Vector2) { 0 }, 0.0f, tint);
			ui_draw_text(title_str, title_text_pos, font_size, WHITE, state);
		}

		//const u8* str = quests->data[i].name;
		Color text_tint = WHITE;

		strcpy(str, "");
		for(i32 j = 0; j < quest_manager_list_len(&qm->quests); j++)
		{
			if(available_quests[i].type == qm->quests.data[j].data.type)
			{
				if(qm->quests.data[j].status == QUEST_STATUS_COMPLETE) 
				{
					text_tint = (Color) { 10, 210, 10, 255 };
				}
				if(qm->quests.data[j].status == QUEST_STATUS_ACCEPTED) 
				{
					text_tint = (Color) { 20, 20, 210, 255 };
				}
				strcpy(str, quest_status_text[qm->quests.data[j].status]);
				strcat(str, " ");
				j = quest_manager_list_len(&qm->quests);
			}
		}
		strcat(str, available_quests[i].name);

		const Vector2 str_len = MeasureTextEx(gfx->ui_font, str, font_size, 0.0);

		const Vector2 text_pos = { pos.x + box.width / 2.0 - str_len.x / 2.0, pos.y };


#if 0
		if(AAB(box, mouse_pos))
		{
			pick = i;
			tint = (Color) { 130, 130, 130, 100 };
		}
#endif 

		if(AAB(box, mouse_pos))
		{
			selected = i;
			pick = i;
		}

		if(selected == i)
		{
			tint = (Color) { 130, 130, 130, 100 };
		}

		DrawTexturePro(state->gfx->texs[TEXTURE_GAME_UI], src, box, (Vector2) { 0 }, 0.0f, tint);
		ui_draw_text(str, text_pos, font_size, text_tint, state);
	}

	i8 old_pick = pick;
	ui_check_keys_npc_menu(state, available_quests_len, &pick, &selected);

	npc->menu.quest_choice = pick;
}

/*--------------------------------- QUEST ---------------------------------*/


/*--------------------------------- NPC INVENTORY ---------------------------------*/

//TODO money logic
static void ui_shop_buy_item(InventoryCell* cell, Inventory* shop_inventory, GameState* state)
{
	Item item_to_buy = cell->item;
	const Vector2 mouse_cords = GetMousePosition();
	Inventory* player_inventory = state->player->inventory;

	const u32 cost = item_to_buy.data.cost;
	if(IsMouseButtonPressed(MOUSE_BUTTON_RIGHT) && 
			AAB(cell->hitbox, mouse_cords) )
	{
		state->player->bound_items.gold -= cost;
		//PlaySound
		ui_inventory_add_item(player_inventory, item_to_buy);
	}
}

static void ui_shop_cell_tick(InventoryCell* cell, Inventory* shop_inventory, GameState* state)
{
	const Vector2 mouse_cords = GetMousePosition();
	if(AAB(cell->hitbox, mouse_cords))
	{
		cell->focused = cell->id;
	} 
	else 
	{
		cell->focused = -1;
	}

	ui_shop_buy_item(cell, shop_inventory, state);

}

void ui_shop_tick(Inventory* shop_inventory, GameState* state)
{
	if(!state->player->inventory->active) return; // ???

	const Vector2 mp = GetMousePosition();
	const u32 cap = ui_inventory_cap(shop_inventory);

	for(i32 i = 0; i < cap; i++)
	{
		ui_shop_cell_tick(&shop_inventory->cells[i], shop_inventory, state);
	}
}

static void ui_smith_cell_tick(InventoryCell* cell, Inventory* smith_inventory, GameState* state)
{
	const Vector2 mouse_cords = GetMousePosition();
	cell->focused = -1;
	if(AAB(cell->hitbox, mouse_cords) && IsMouseButtonPressed(MOUSE_BUTTON_RIGHT) && cell->item.type != ITEM_TYPE_NONE)
	{
		ui_inventory_add_item(state->player->inventory, cell->item);
		cell->item = ui_inventory_get_empty_cell();
	}

}

static void ui_smith_select_item(Inventory* smith_inventory, GameState* state)
{
	Inventory* player_inventory = state->player->inventory;
	const Vector2 mouse_cords = GetMousePosition();
	for(i32 i = 0; i < ui_inventory_cap(player_inventory); i++)
	{
		InventoryCell* cell = &player_inventory->cells[i];
		if(AAB(cell->hitbox, mouse_cords) &&
				IsMouseButtonPressed(MOUSE_BUTTON_RIGHT))
		{
			ui_inventory_swap_items(&smith_inventory->cells[0], cell);
		}
	}
}

void ui_smith_tick(Inventory* smith_inventory, GameState* state)
{
	if(!state->player->inventory->active) return;
	const Vector2 mp = GetMousePosition();
	const u32 cap = ui_inventory_cap(smith_inventory);

	for(i32 i = 0; i < cap; i++)
	{
		ui_smith_cell_tick(&smith_inventory->cells[i], smith_inventory, state);
	}
	ui_smith_select_item(smith_inventory, state);
}

/*--------------------------------- NPC INVENTORY ---------------------------------*/

/*--------------------------------- SKILL TREE ---------------------------------*/

const Color class_to_color_table[] = {
	[CHARACTER_CLASS_WARLOCK] = { 190, 150, 190, 255 },
	[CHARACTER_CLASS_WARRIOR] = { 210, 190, 190, 255 },
	[CHARACTER_CLASS_NONE] = 	{ 255, 255, 255, 255 },
};

const u8* class_to_string_table[] = {
	[CHARACTER_CLASS_WARLOCK] = "Warlock",
	[CHARACTER_CLASS_WARRIOR] = "Warrior",
	[CHARACTER_CLASS_NONE] = "No Class",
};

static void skill_tree_draw_background(GameState* state)
{
	Gfx* gfx = state->gfx;
	SkillTree* tree = state->player->skill_tree;

	const Rectangle src = 		{ 0, 0, 16, 16 };
	const Rectangle src_inner = { 32, 80, 32, 48 };
	const Rectangle dst = 		{ 35, 124, 286, 100 };
	const Rectangle dst_inner = { 40, 160, 400, 740 };
	const Rectangle dst_outer = { 35, 154, 410, 752 };
	Color class_color = class_to_color_table[state->player->skill_tree->active_skill_tree];

	ui_draw_element(&gfx->texs[TEXTURE_GAME_UI], src, dst_outer, (Color) { 75, 75, 75, 255 });
	ui_draw_element(&gfx->texs[TEXTURE_GAME_UI], src, dst, (Color) { 75, 75, 75, 255 });
	ui_draw_element(&gfx->texs[TEXTURE_GAME_UI], src_inner, dst_inner, class_color);
	DrawLineEx( (Vector2) { dst_inner.x, dst_inner.y }, 
			(Vector2) { dst_inner.x + dst_inner.width, dst_inner.y }, 
			6.0, (Color) { 35, 35, 35, 255 });
}

Vector2 ui_center_text(Vector2 pos, const u8* text, const f32 font_size, GameState* state)
{
	Gfx* gfx = state->gfx;
	Vector2 text_dim = MeasureTextEx(gfx->ui_font, text, font_size, 0.0);

	return 	(Vector2) { pos.x - text_dim.x / 2.0, pos.y - text_dim.y / 2.0 };
}

static bool skill_tree_button(GameState* state, const i32 index)
{
	Gfx* gfx = state->gfx;
	const i32 class_type[] = {
		state->player->class.class_1,
		state->player->class.class_2,
		state->player->class.class_3,
	};
	const u8* class_name = class_to_string_table[class_type[index]];

	const f32 class_name_font_size = 12.0f;
	const f32 class_name_font_spacing = 1.0f;

	bool selected = false;

	const Vector2 str_box_len = MeasureTextEx(gfx->ui_font, class_name, class_name_font_size, class_name_font_spacing);
	const Vector2 mouse_position = GetMousePosition();

	const f32 box_height = 32.0f;
	const f32 box_width = 92.0f;
	Rectangle src = { 0, 128, 16, 16 };
	Rectangle dst = { 40 + (index) * box_width, 160 - box_height, box_width, box_height };
	Color button_tint = (Color) { 170, 170, 170, 255 };
	if(AAB(dst, mouse_position))
	{
		button_tint = (Color) { 140, 140, 140, 255 };
		if(IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
		{
			selected = true;
		}
	}

	ui_draw_element(&gfx->texs[TEXTURE_GAME_UI], src, dst, button_tint);
	ui_draw_text(class_name, (Vector2) {
			(dst.x + box_width / 2.0) - str_box_len.x / 2.0, 
			(dst.y + box_height / 2.0) - str_box_len.y / 2.0 }, 
			class_name_font_size, WHITE, state);

	return selected;
}

#define MAX_SKILL_TREES_PER_CHAR 3
static void skill_tree_buttons(GameState* state)
{
	const u32 len = MAX_SKILL_TREES_PER_CHAR;
	for(i32 i = 0; i < len; i++)
	{
		bool selected = skill_tree_button(state, i);
		if(selected) 
		{
			switch(i)
			{
				case 0: state->player->skill_tree->active_skill_tree = state->player->class.class_1; break;
				case 1: state->player->skill_tree->active_skill_tree = state->player->class.class_2; break;
				case 2: state->player->skill_tree->active_skill_tree = state->player->class.class_3; break;
			}
		}
	}
}

void ui_skill_tree_toggle(GameState* state)
{
	SkillTree* tree = state->player->skill_tree;
	if(IsKeyPressed(KEY_K))
	{
		tree->active = !tree->active;
	}
}

void ui_skill_tree_render(GameState* state)
{
	SkillTree* tree = state->player->skill_tree;

	if(!tree->active) return; 
	skill_tree_draw_background(state);

	skill_tree_render(tree->root[state->player->skill_tree->active_skill_tree], state);

	skill_tree_buttons(state);
	ui_draw_text(TextFormat("Skill Points: %d\n", tree->skill_points), (Vector2) { 200, 50 }, 24, YELLOW, state);
}

void ui_draw_progress_bar_outline(GameState* state, const u8* label, const Rectangle box)
{
	Gfx* gfx = state->gfx;
	const Rectangle back_src = { 64, 0, 320, 16 };
	const Rectangle label_src = { 64, 16, 32, 16 };
	const Rectangle label_dst = { box.x - 32, box.y, 32, 16 };
	const f32 font_size = 14.0;

	if(label[0] != '\0') 
	{
		Vector2 label_dim = ui_center_text( (Vector2) { label_dst.x + label_dst.width / 2.0, 
				label_dst.y + label_dst.height / 2.0}, 
				label, font_size, state);

		ui_draw_element(&gfx->texs[TEXTURE_GAME_UI], label_src, label_dst, WHITE);
		ui_draw_text(label, label_dim, font_size, WHITE, state);
	}
	ui_draw_element(&gfx->texs[TEXTURE_GAME_UI], back_src, box, WHITE);

}
/*--------------------------------- SKILL TREE ---------------------------------*/

/*--------------------------------- STATUSEFFECTS / PLAYERHEALTH ---------------------------------*/

#define HEALTH_DECAY_LIMIT 32

static void ui_player_healthmana_render(GameState* state)
{
	Gfx* gfx = state->gfx;
	Entity* player = state->player->entity;

	const u32 start_x = 100;
	const u32 start_y = 1000 - 16;
	const u32 max_width = 480;
	const Rectangle src = { 0, 0, 16, 16 };
	const Rectangle back_mp_dst = { start_x, start_y, max_width, 16 };
	const Rectangle back_hp_dst = { start_x, start_y - back_mp_dst.height, max_width, 16 };


	i32 *health_display = &state->ui_elements->stats.health_display;
	i32 *mana_display = &state->ui_elements->stats.mana_display;
	const i32 speed = 8;
	if(state->ui_elements->stats.health_decay_timer ++ >= HEALTH_DECAY_LIMIT && player->stats.health < *health_display)
	{
		state->ui_elements->stats.health_display = maxi32(*health_display - speed, player->stats.health);
	}
	if(player->stats.health > *health_display)
	{
		state->ui_elements->stats.health_display = mini32(*health_display + speed, player->stats.health);
	}

	if(state->ui_elements->stats.mana_decay_timer ++ >= HEALTH_DECAY_LIMIT && player->stats.mana < *mana_display)
	{
		state->ui_elements->stats.mana_display = maxi32(*mana_display - speed, player->stats.mana);
	}
	if(player->stats.mana > *mana_display)
	{
		state->ui_elements->stats.mana_display = mini32(*mana_display + speed, player->stats.mana);
	}

	const i32 dyn_health = maxi32(state->ui_elements->stats.health_display, 0);
	const i32 dyn_mana = maxi32(state->ui_elements->stats.mana_display, 0);

	const u32 hp_dyn_width = (back_hp_dst.width) * dyn_health / player->data.base_health;
	const Rectangle health_dyn_dst = { back_hp_dst.x, back_hp_dst.y, hp_dyn_width, back_hp_dst.height };

	const u32 mp_dyn_width = (back_mp_dst.width) * dyn_mana / player->data.base_health;
	const Rectangle mana_dyn_dst = { back_mp_dst.x, back_mp_dst.y, mp_dyn_width, back_mp_dst.height };

	const i32 health = maxi32(player->stats.health, 0);
	const i32 mana = maxi32(player->stats.mana, 0);

	const u32 hp_width = (back_hp_dst.width) * health / player->data.base_health;
	const Rectangle health_dst = { back_hp_dst.x, back_hp_dst.y, hp_width, back_hp_dst.height };
	const Rectangle mana_dst = { back_hp_dst.x, back_hp_dst.y + 16, (back_hp_dst.width) * mana / 1000, back_hp_dst.height };

	const f32 font_size = 15.0;
	const u8* health_text = TextFormat("%d / %d", health, player->stats.max_health);
	const u8* mana_text = TextFormat("%d / %d", mana, player->stats.max_mana);
	const Vector2 health_text_dim = ui_center_text( (Vector2) { back_hp_dst.x + back_hp_dst.width / 2.0, back_hp_dst.y + back_hp_dst.height / 2.0 }, health_text, font_size, state);
	const Vector2 mana_text_dim = ui_center_text( (Vector2) { back_mp_dst.x + back_mp_dst.width / 2.0, back_mp_dst.y + back_mp_dst.height / 2.0 }, mana_text, font_size, state);

	ui_draw_element(&gfx->texs[TEXTURE_GAME_UI], src, health_dyn_dst, (Color) { 230, 60, 60, 160} );
	ui_draw_element(&gfx->texs[TEXTURE_GAME_UI], src, health_dst, (Color) { 230, 60, 60, 255 } );
	ui_draw_text(health_text, health_text_dim, font_size, WHITE, state);
	ui_draw_element(&gfx->texs[TEXTURE_GAME_UI], src, mana_dyn_dst, (Color) { 70, 70, 230, 160} );
	ui_draw_element(&gfx->texs[TEXTURE_GAME_UI], src, mana_dst, (Color) { 70, 70, 230, 255 } );
	ui_draw_text(mana_text, mana_text_dim, font_size, WHITE, state);
	ui_draw_progress_bar_outline(state, "MP", back_mp_dst);
	ui_draw_progress_bar_outline(state, "HP", back_hp_dst);
}

/*--------------------------------- STATUSEFFECTS / PLAYERHEALTH ---------------------------------*/



/*--------------------------------- EXPERIENCE/LEVEL ---------------------------------*/

static void ui_experience_render(GameState* state)
{
	Gfx* gfx = state->gfx;
	Entity* player = state->player->entity;
	const u32 max_width = 800;
	const u32 exp = player->stats.experience;
	const u32 exp_max = experience_level_table[player->stats.level];

	const u32 start_x = 100;
	const u32 start_y = 1000;

	const Rectangle experience_bar = { start_x, start_y, max_width, 16 };
	const Rectangle experience_progress_bar = { start_x, start_y, (max_width) * (f32) exp / exp_max, 16 };
	const Rectangle experience_src = { 0, 0, 16, 16 };

	const u8* text = TextFormat("%.1f%%", 100*(f32) player->stats.experience / experience_level_table[player->stats.level]);
	Vector2 text_dim = ui_center_text( (Vector2) { start_x + experience_bar.width / 2.0, start_y + experience_bar.height / 2.0}, text, 16.0, state);

	ui_draw_element(&gfx->texs[TEXTURE_GAME_UI], experience_src, experience_progress_bar, GREEN);
	ui_draw_progress_bar_outline(state, "EXP", experience_bar);
	ui_draw_text(text,
			(Vector2) { text_dim.x, text_dim.y }, 16.0, WHITE, state);
	ui_draw_text(TextFormat("%d", player->stats.level, experience_level_table[player->stats.level]),
			(Vector2) { experience_bar.x, experience_bar.y + 20.0 }, 16.0, WHITE, state);

}

static void ui_player_render_bounded_items(GameState* state)
{
	Player* player = state->player;

	const u8* text = TextFormat("Gold: %d", player->bound_items.gold);
	ui_draw_text(text, (Vector2) { 100, 100 }, 18.0, GOLD, state);
}

void ui_player_stats_render(GameState* state)
{
	ui_player_render_bounded_items(state);
	ui_experience_render(state);
	ui_player_healthmana_render(state);
}





/*--------------------------------- EXPERIENCE/LEVEL ---------------------------------*/

/*--------------------------------- SKILL HOTBAR ---------------------------------*/

static const i32 item_keys[] = {
	KEY_ONE,
	KEY_TWO,
	KEY_THREE,
	KEY_FOUR,
	KEY_FIVE,
	KEY_SIX,
	KEY_SEVEN,
	KEY_EIGHT,
};

void ui_item_hotbar_tick()
{
	ItemHotBar* hotbar = &state->ui_elements->item_hotbar;

	const u32 len = MAX_HOTBAR_SKILLS;
	for(i32 i = 0; i < len; i++)
	{
		if(IsKeyPressed( item_keys[i] ))
		{
			Item* item = &hotbar->items[i];
			item_use_hotbar_item(item, state->player->entity);
		}
	}
}

static void ui_item_hotbar_render_frames(GameState* state)
{
	Gfx* gfx = state->gfx;
	ItemHotBar* hotbar = &state->ui_elements->item_hotbar;

	const Vector2 mouse_pos = GetMousePosition();
	const u32 total_len = MAX_HOTBAR_SKILLS;

	const u32 width = 52;
	const Rectangle outline_src = (Rectangle){0,0,16,16};
	const f32 outline_padding = 5.0;
	const Rectangle dst_outline = (Rectangle) {450, 795 - width - 4, width * MAX_HOTBAR_SKILLS + outline_padding * 2, width + outline_padding * 2};
	ui_draw_element(&gfx->texs[TEXTURE_GAME_UI], outline_src, dst_outline, (Color) { 75, 75, 75, 255 });
	for(i32 i = 0; i < total_len; i++)
	{
		Item* item = &hotbar->items[i];
		const u8 frame_character[2] = { item_keys[i] - KEY_A + 'A', '\0'};
		const SkillType frame_item_type = hotbar->items[i].type; //TODO no table to find rec, just make it mathematical with a new tilemap const Rectangle frame_src = (Rectangle)	 {32,128,16,16};
		
		const Rectangle item_src = { 0, 0, 16, 16 };
		hotbar->start_location = (Rectangle) { 455, 800 - width, width, width };
		const Rectangle dst = (Rectangle)	 {455 + (i * (width)),800 - width - 4,width,width};

		if(IsMouseButtonDown(MOUSE_BUTTON_RIGHT) && AAB(dst, mouse_pos))
		{
			hotbar->items[i] = item_empty_init();
		}

		DrawTexturePro(gfx->texs[TEXTURE_GAME_UI],
				item_src,
				dst,
				(Vector2) {0},
				0.0f,
				WHITE
				);

		const f32 font = 24.0;
		if(frame_item_type != ITEM_TYPE_NONE) 
		{
			ui_draw_element(&gfx->texs[TEXTURE_SKILL_DISPLAY], item_src, dst, WHITE);
			const u8* amount_text = TextFormat("x%d", item->data.stackable);
			const Vector2 text_dim = MeasureTextEx(gfx->ui_font, amount_text, 16, 1.0);
			const Vector2 text_pos = { dst.x + dst.width - text_dim.x, dst.y  };
			ui_draw_text(amount_text, text_pos, font, WHITE, state);
		}

		ui_draw_text( frame_character, (Vector2) { dst.x + 1, dst.y + dst.height - 16}, font, YELLOW, state);
		if(item->data.use.timer < item->data.use.cooldown)
		{
			const f32 timer = (f32) (- item->data.use.timer + item->data.use.cooldown) / 60.0f;
			const f32 descending_height = ( 1.0f - (f32) item->data.use.timer / item->data.use.cooldown) * dst.height;
			Rectangle dst_cooldown_cover = { dst.x, dst.y + dst.height - descending_height, dst.width, descending_height };
			//ui_draw_element(&gfx->texs[TEXTURE_GAME_UI], (Rectangle) {0,0,16,16}, dst_cooldown_cover, (Color) {50, 50, 50, 150} );
			//DrawCircleSector( (Vector2) { dst.x, dst.y }, dst.width, 0.0, descending_height, 10.0, RED);
			const f32 radius = sqrtf(dst.width * dst.width + dst.height * dst.height) / 2.0;
			const f32 remaining = 1.0 - (f32) item->data.use.timer / item->data.use.cooldown;
			const Vector2 center = { dst.x + dst.width / 2.0, dst.y + dst.height / 2.0 };
			const f32 angle = remaining * 360.0;
			BeginScissorMode(dst.x, dst.y, dst.width, dst.height);
			DrawCircleSector(center,
					radius,
					270.0 - angle,
					270.0,
					64,
					(Color) { 20, 20, 20, 170 }
					);
			EndScissorMode();
			const u8* coolddown_text = timer < 1.0 ? 
				TextFormat("%.1fs", (f32) timer) : 
				timer >= 60.0 ? 
				TextFormat("%dmin", (u32) timer / 60) : TextFormat("%ds", (u32) timer);

			const u32 font_size = 18;
			const Vector2 text_dim = MeasureTextEx(gfx->ui_font, coolddown_text, font_size, 1.0);
			ui_draw_text(coolddown_text, (Vector2) { dst.x + dst.width / 2.0 - text_dim.x / 2.0, 
					dst.y + dst.height / 2.0 - text_dim.y / 2.0}, 
					font_size, WHITE, state);
		}
	}
}

static const i32 skill_keys[] = {
	KEY_E,
	KEY_R,
	KEY_T,
	KEY_Y,
	KEY_F,
	KEY_G,
	KEY_X,
	KEY_C,
};

void ui_skill_hotbar_tick(GameState* state)
{
	SkillHotBar* hotbar = &state->ui_elements->hotbar;
	const i32 skill_class = state->player->skill_tree->active_skill_tree;

	const u32 len = MAX_HOTBAR_SKILLS;
	for(i32 i = 0; i < len; i++)
	{
		hotbar->skills[i].cooldown_timer ++;
		if(IsKeyPressed( skill_keys[i] ) && hotbar->skills[i].cooldown_timer >= hotbar->skills[i].data.base_cooldown)
		{
			const SkillType type = hotbar->skills[i].data.type;
			if(type == SKILL_TYPE_NONE) continue;

			skills_use_skill(&hotbar->skills[i], state, state->player->entity);
		}
	}
}

static void ui_skill_hotbar_render_frames(GameState* state)
{
	Gfx* gfx = state->gfx;
	SkillHotBar* hotbar = &state->ui_elements->hotbar;

	const Vector2 mouse_pos = GetMousePosition();
	const u32 total_len = MAX_HOTBAR_SKILLS;

	const u32 width = 52;
	const Rectangle outline_src = (Rectangle){0,0,16,16};
	const f32 outline_padding = 5.0;
	const Rectangle dst_outline = (Rectangle) {450, 795, width * MAX_HOTBAR_SKILLS + outline_padding * 2, width + outline_padding * 2};
	ui_draw_element(&gfx->texs[TEXTURE_GAME_UI], outline_src, dst_outline, (Color) { 75, 75, 75, 255 });
	for(i32 i = 0; i < total_len; i++)
	{
		Skill* skill = &hotbar->skills[i];
		const u8 frame_character[2] = {skill_keys[i] - KEY_A + 'A', '\0'};
		const SkillType frame_skill_type = hotbar->skills[i].data.type; //TODO no table to find rec, just make it mathematical with a new tilemap
		const Rectangle frame_src = (Rectangle)	 {32,128,16,16};
		const Rectangle skill_src = skills_get_skill_src(hotbar->skills[i].data.type, state->player->class.class_1);
		hotbar->start_location = (Rectangle) { 455, 800, width, width };
		const Rectangle dst = (Rectangle)	 {455 + (i * (width)),800,width,width};

		if(IsMouseButtonDown(MOUSE_BUTTON_RIGHT) && AAB(dst, mouse_pos))
		{
			hotbar->skills[i] = skills_skill_init(SKILL_TYPE_NONE);
		}

		DrawTexturePro(gfx->texs[TEXTURE_GAME_UI],
				frame_src,
				dst,
				(Vector2) {0},
				0.0f,
				WHITE
				);

		const f32 font = 24.0;
		if(frame_skill_type != SKILL_TYPE_NONE) 
		{
			ui_draw_element(&gfx->texs[TEXTURE_SKILL_DISPLAY], skill_src, dst, WHITE);
			const u8* mana_text = TextFormat("%d", skill->data.base_cost);
			//const Vector2 text_pos = ui_center_text( (Vector2) { dst.x + dst.width - 6, dst.y + 8 }, mana_text, 16.0, state);
			const Vector2 text_dim = MeasureTextEx(gfx->ui_font, mana_text, 16, 1.0);
			const Vector2 text_pos = { dst.x + dst.width - text_dim.x, dst.y  };
			ui_draw_text(mana_text, text_pos, font, WHITE, state);
		}

		ui_draw_text( frame_character, (Vector2) { dst.x + 1, dst.y + dst.height - 16}, font, YELLOW, state);
		if(skill->cooldown_timer < skill->data.base_cooldown)
		{
			const f32 timer = (f32) (- skill->cooldown_timer + skill->data.base_cooldown) / 60.0f;
			const f32 descending_height = ( 1.0f - (f32) skill->cooldown_timer / skill->data.base_cooldown) * dst.height;
			Rectangle dst_cooldown_cover = { dst.x, dst.y + dst.height - descending_height, dst.width, descending_height };
			//ui_draw_element(&gfx->texs[TEXTURE_GAME_UI], (Rectangle) {0,0,16,16}, dst_cooldown_cover, (Color) {50, 50, 50, 150} );
			//DrawCircleSector( (Vector2) { dst.x, dst.y }, dst.width, 0.0, descending_height, 10.0, RED);
			const f32 radius = sqrtf(dst.width * dst.width + dst.height * dst.height) / 2.0;
			const f32 remaining = 1.0 - (f32) skill->cooldown_timer / skill->data.base_cooldown;
			const Vector2 center = { dst.x + dst.width / 2.0, dst.y + dst.height / 2.0 };
			const f32 angle = remaining * 360.0;
			BeginScissorMode(dst.x, dst.y, dst.width, dst.height);
			DrawCircleSector(center,
					radius,
					270.0 - angle,
					270.0,
					64,
					(Color) { 20, 20, 20, 170 }
					);
			EndScissorMode();
			const u8* coolddown_text = timer < 1.0 ? 
				TextFormat("%.1fs", (f32) timer) : 
				timer >= 60.0 ? 
				TextFormat("%dmin", (u32) timer / 60) : TextFormat("%ds", (u32) timer);

			const u32 font_size = 18;
			const Vector2 text_dim = MeasureTextEx(gfx->ui_font, coolddown_text, font_size, 1.0);
			ui_draw_text(coolddown_text, (Vector2) { dst.x + dst.width / 2.0 - text_dim.x / 2.0, 
					dst.y + dst.height / 2.0 - text_dim.y / 2.0}, 
					font_size, WHITE, state);
		}
	}
}

void ui_skill_hotbar_render(GameState* state)
{
	SkillHotBar* hotbar = &state->ui_elements->hotbar;
	ui_skill_hotbar_render_frames(state);	
}


/*--------------------------------- SKILL HOTBAR ---------------------------------*/


/*--------------------------------- UIQUEUES ---------------------------------*/

void ui_text_entity_status_add(const u8* text, const Vector2 pos, const Vector2 dim, Color tint, GameState* state)
{
	if(strlen(text) >= MAX_ENTITY_STATUS_TEXT_LEN) return;

	const f32 rand_offset = 0.5;

	UIEntityStatusText entry = (UIEntityStatusText) {
		.pos = (Vector2) { pos.x + dim.x / 2.0 + frand(-rand_offset, rand_offset), pos.y + dim.y / 2.0 + frand(-rand_offset, rand_offset) },
		.timer = 0,
		.acceleration = 1.0,
		.tint = tint,
	};
	strcpy(entry.text, text);
	ui_entity_status_text_list_push(&state->ui_elements->status_text_list, entry);
}

void ui_text_damage_add(const u32 damage, const Vector2 pos, const Vector2 dim, Color tint, GameState* state)
{
	ui_text_entity_status_add(TextFormat("%u", damage), pos, dim, tint, state);
}

#define MAX_TEXT_DAMAGE_TIMER 64
void ui_text_damage_render(GameState* state)
{	
	Gfx* gfx = state->gfx;
	const f32 offset_speed = 0.045;
	const f32 deacceleration = 0.025;
	UIEntityStatusTextList* list = &state->ui_elements->status_text_list;
	const u32 len = ui_entity_status_text_list_len(list);
	u32 remove_len = 0;
	static i32 indeces[MAX_UI_DAMAGE_TEXT]; // TODO replace with pop-swap
	for(i32 i = 0; i < len; i++)
	{
		UIEntityStatusText* current = ui_entity_status_text_list_get(list, i);

		current->pos.y -= maxf32(0.0, offset_speed * current->acceleration); //TODO
		current->acceleration = maxf32(0.0, current->acceleration - deacceleration);

		const Vector2 map_pos = map_convert_map_to_screen(current->pos, state->map);
		const Vector2 text_dim = MeasureTextEx(gfx->font, current->text, 16, 1.0);
		const Vector2 final_pos = Vector2Subtract(map_pos, Vector2Scale(text_dim, 0.5));

		const u32 fade = maxu32(0, 255 - (current->timer + 1)*3);
		const Color base = current->tint;
		const Color tint = { base.r, base.g, base.b, fade };

		const f32 font_size = 24.0;

		ui_draw_text(current->text, final_pos, font_size, tint, state);
		if(current->timer ++ >= MAX_TEXT_DAMAGE_TIMER) 
		{
			indeces[remove_len ++] = i;
		}
	}
	for(i32 i = 0; i < remove_len; i++)
	{
		ui_entity_status_text_list_del(list, indeces[i]);
	}
}


UIElements* ui_elements_new()
{
	UIElements* ui = malloc(sizeof(UIElements));

	(*ui) = (UIElements) {
		.hotbar = (SkillHotBar) {
			.skills = {0},

		},
		.equipment = { .active = false },
		.stats = {
			.health_display = 0,
			.mana_display = 0,
		},
	};
	for(i32 i = 0; i < MAX_HOTBAR_SKILLS; i++)
	{
		ui->hotbar.skills[i] = skills_skill_init(SKILL_TYPE_NONE);
	}
	ui->hotbar.skills[6] = skills_skill_init(SKILL_TYPE_FIREBALL);

	return ui;
}


UIQueues* ui_queues_new()
{
	UIQueues* queues = malloc(sizeof(UIQueues));
	*queues = (UIQueues) {
		.dialogue = ui_text_queue_init(),
		.notification = ui_text_entries_init(),
	};

	return queues;
}

void ui_queues_destroy(UIQueues* q)
{
	free(q);
}

/*--------------------------------- UIQUEUES ---------------------------------*/


/*--------------------------------- UI RENDER ---------------------------------*/

void ui_render(GameState* state)
{
	Player* player = state->player;
	DynList* npcs = state->map->npcs;
	Inventory* player_inventory = state->player->inventory;

	ui_skill_hotbar_tick(state);
	ui_item_hotbar_tick(state);

	ui_player_quest_log_render(player, state);
	ui_skill_hotbar_render(state);
	ui_item_hotbar_render_frames(state);

	npcs_ui_render(npcs, state);
	ui_skill_tree_render(state);

	if(player_inventory->active)
	{
		ui_inventory_render(player_inventory, state);
	}
	ui_equipment_menu_toggle(state);
	ui_equipment_menu_render(state);
	ui_text_damage_render(state);
	ui_player_stats_render(state);
	ui_text_display_render(state);
	ui_notification_render(state);	
	gfx_render_mouse(state->gfx);
}

/*--------------------------------- UI RENDER ---------------------------------*/





