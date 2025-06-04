#pragma once

#include <raylib.h>
#include <flecs.h>

#include "components.c"
#include "sprites.c"

typedef struct systems_t {
	ecs_entity_t control;
	ecs_entity_t actions;
	ecs_entity_t camera;
	ecs_entity_t draw;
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
	
	// printf("control\n");
}

void actions(ecs_iter_t *iter) {
	AppState *state = ecs_field(iter, AppState, 0);
	Action action = state->actions;

	if (action & FullscreenOn)  { ToggleBorderlessWindowed(); state->fullscren = true; }
	if (action & FullscreenOff) { ToggleBorderlessWindowed(); state->fullscren = false; }
	
	// printf("actions\n");
}

void destroy(ecs_iter_t *iter) {
	sprites_destroy();

	// printf("destroy");
}

systems_t register_systems(ecs_world_t *world) {
	ecs_entity_t _control = ecs_system(world, {
		.entity = ecs_entity(world, {
			.name = "control",
			.add = ecs_ids(ecs_dependson(EcsOnUpdate))
		}),
		.query.terms = {
			{ ecs_id(AppState), .src = ecs_id(AppState) }
		},
		.callback = control
	});

	ecs_entity_t _actions = ecs_system(world, {
		.entity = ecs_entity(world, {
			.name = "actions",
			.add = ecs_ids(ecs_dependson(EcsOnUpdate))
		}),
		.query.terms = {
			{ ecs_id(AppState), .src = ecs_id(AppState) }
		},
		.callback = actions
	});

	ecs_entity_t _destroy = ecs_system(world, {
		.entity = ecs_entity(world, {
			.name = "destroy"
		}),
		.query.terms = {
			{ ecs_id(AppState), .src = ecs_id(AppState) }
		},
		.run = destroy
	});

	return (systems_t) {
		.control	= _control,
		.actions	= _actions,
		.destroy	= _destroy
	};
}
