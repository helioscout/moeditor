#pragma once

#include <stdlib.h>

#include <raylib.h>
#include <flecs.h>

#include "components.c"
#include "sprites.c"
#include "gui.c"

typedef struct systems_t {
	ecs_entity_t control;
	ecs_entity_t actions;
	ecs_entity_t camera;
	ecs_entity_t draw;
	ecs_entity_t gui;
	ecs_entity_t destroy;
} systems_t;

void control(ecs_iter_t *iter) {
	AppState *state = ecs_field(iter, AppState, 0);

	state->actions = Nothing;

	if (IsKeyDown(KEY_LEFT_CONTROL)) {
		if (IsKeyPressed(KEY_F)) {
			if (state->fullscren) state->actions |= FullscreenOff;
			else state->actions |= FullscreenOn;
		}
	}

	if (IsWindowResized()) {
		state->size = (Vector2) { .x = GetScreenWidth(), .y = GetScreenHeight() };
		state->actions |= Resize;
	}

	state->mouse = GetMousePosition();
	
	// printf("control\n");
}

void actions(ecs_iter_t *iter) {
	AppState *state = ecs_field(iter, AppState, 0);
	AppGui *gui = ecs_field(iter, AppGui, 1);
	Action action = state->actions;

	if (action & FullscreenOn)  { ToggleBorderlessWindowed(); state->fullscren = true; }
	if (action & FullscreenOff) { ToggleBorderlessWindowed(); state->fullscren = false; }

	if (action & Resize && gui->auto_layout) {
		gui->layout(state, gui);
	}
	
	// printf("actions\n");
}

void gui(ecs_iter_t *iter) {
	AppState *state = ecs_field(iter, AppState, 0);
	AppGui *gui = ecs_field(iter, AppGui, 1);

	gui_draw(state, gui);

	// printf("gui\n");
}

void destroy(ecs_iter_t *iter) {
	sprites_destroy();

	while (ecs_query_next(iter)) {
		AppState *state = ecs_field(iter, AppState, 0);
		AppGui *gui = ecs_field(iter, AppGui, 1);
		AppSettings *settings = ecs_field(iter, AppSettings, 2);

		for (size_t i = 0; i < gui->gui_components->tags_count; ++i) {
			free(gui->gui_components->tag_names[i]);
		}

		free(state->map->label);
		free(state->map);

		free(gui->gui_world->width_text);
		free(gui->gui_world->height_text);

		free(gui->gui_entity->keyword);

		free(gui->gui_components->x_text);
		free(gui->gui_components->y_text);
		free(gui->gui_components->angle_text);

		free(gui->w_map);
		free(gui->w_entity);
		free(gui->w_components);
		free(gui->w_control);
		
		free(gui->gui_world);
		free(gui->gui_entity);
		free(gui->gui_components);

		free(settings->db_path);
		free(settings->assets_path);
	}
	
	// printf("destroy");
}

systems_t register_systems(ecs_world_t *world) {
	ecs_entity_t _control = ecs_system(world, {
		.entity = ecs_entity(world, {
			.name = "control",
			.add = ecs_ids(ecs_dependson(EcsOnUpdate))
		}),
		.query.terms = {
			{ .id = ecs_id(AppState), .src.id = ecs_id(AppState) }
		},
		.callback = control
	});

	ecs_entity_t _actions = ecs_system(world, {
		.entity = ecs_entity(world, {
			.name = "actions",
			.add = ecs_ids(ecs_dependson(EcsOnUpdate))
		}),
		.query.terms = {
			{ .id = ecs_id(AppState), .src.id = ecs_id(AppState) },
			{ .id = ecs_id(AppGui),	  .src.id = ecs_id(AppGui) }
		},
		.callback = actions
	});

	ecs_entity_t _gui = ecs_system(world, {
		.entity = ecs_entity(world, {
			.name = "gui",
			.add = ecs_ids(ecs_dependson(EcsOnUpdate))
		}),
		.query.terms = {
			{ .id = ecs_id(AppState), .src.id = ecs_id(AppState) },
			{ .id = ecs_id(AppGui),	  .src.id = ecs_id(AppGui) }
		},
		.callback = gui
	});

	ecs_entity_t _destroy = ecs_system(world, {
		.entity = ecs_entity(world, {
			.name = "destroy"
		}),
		.query.terms = {
			{ .id = ecs_id(AppState), 	 .src.id = ecs_id(AppState) },
			{ .id = ecs_id(AppGui),		 .src.id = ecs_id(AppGui) },
			{ .id = ecs_id(AppSettings), .src.id = ecs_id(AppSettings) }
		},
		.run = destroy,
		.immediate = true
	});

	return (systems_t) {
		.control	= _control,
		.actions	= _actions,
		.gui		= _gui,
		.destroy	= _destroy
	};
}
