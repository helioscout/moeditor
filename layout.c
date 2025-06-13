#pragma once

#include <raylib.h>

#if !defined(RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT)
	#define RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT 24
#endif

#include "components.c"
#include "sprites.c"

void gui_layout(AppState *state, AppGui *gui) {
	gui->w_map->position.x = state->size.x - gui->w_map->size.x - 10;
	gui->w_map->position.y = 10;

	gui->w_entity->position.x = state->size.x - gui->w_entity->size.x - 10;
	gui->w_entity->position.y = 10 + gui->w_map->size.y + 10;

	gui->w_components->position.x = state->size.x - gui->w_components->size.x - 10;
	gui->w_components->position.y = 10 + gui->w_map->size.y + 10 + gui->w_entity->size.y + 10;

	gui->w_control->position.x = state->size.x - gui->w_control->size.x - 10;
	gui->w_control->position.y = 10 + gui->w_map->size.y + 10 + gui->w_entity->size.y + 10
	                             + gui->w_components->size.y + 10;
}

Rectangle get_window_rect(window_t* win) {
	return (Rectangle) {
		.x = win->position.x,
		.y = win->position.y,
		.width = win->size.x,
		.height = win->minimized ? RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT : win->size.y
	};
}

bool is_point_inside_windows(AppGui *gui, Vector2 *point) {
	unsigned char intersect = 0;

	intersect |= CheckCollisionPointRec(*point, get_window_rect(gui->w_map));
	intersect |= CheckCollisionPointRec(*point, get_window_rect(gui->w_entity));
	intersect |= CheckCollisionPointRec(*point, get_window_rect(gui->w_components));
	intersect |= CheckCollisionPointRec(*point, get_window_rect(gui->w_control));

	return intersect;
}

bool is_rect_intersect_windows(AppGui *gui, Rectangle *rect) {
	unsigned char intersect = 0;

	intersect |= CheckCollisionRecs(*rect, get_window_rect(gui->w_map));
	intersect |= CheckCollisionRecs(*rect, get_window_rect(gui->w_entity));
	intersect |= CheckCollisionRecs(*rect, get_window_rect(gui->w_components));
	intersect |= CheckCollisionRecs(*rect, get_window_rect(gui->w_control));

	return intersect;
}

sprite_t* get_adding_sprite(AppGui *gui) {
    return sprite_get(gui->gui_entity->filtered_count
        ? (char*)gui->gui_entity->filtered_sprite_keys[gui->gui_entity->sprite_index]
        : (char*)sprite_keys[gui->gui_entity->sprite_index]);
}
