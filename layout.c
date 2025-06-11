#pragma once

#include "components.c"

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
