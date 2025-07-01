#pragma once

#include <stdlib.h>
#include <stdio.h>

#include <raylib.h>
#include <flecs.h>

#include "components.c"
#include "helpers.c"
#include "sprites.c"
#include "gui.c"
#include "layout.c"
#include "db.c"

typedef struct systems_t {
	ecs_entity_t control;
	ecs_entity_t actions;
	ecs_entity_t draw;
	ecs_entity_t activity;
	ecs_entity_t gui;
	ecs_entity_t editing;
	ecs_entity_t destroy;
} systems_t;

void control(ecs_iter_t *iter) {
	ecs_world_t *world = iter->world;

	AppState *state = ecs_field(iter, AppState, 0);
	AppGui *gui = ecs_field(iter, AppGui, 1);

	activity_t *activity = &state->activity;

	state->actions = Nothing;
	state->mouse = GetMousePosition();

	if (IsKeyDown(KEY_LEFT_CONTROL)) {
		if (IsKeyPressed(KEY_F)) {
			if (state->fullscren) state->actions |= FullscreenOff;
			else state->actions |= FullscreenOn;
		}
	}

	if (IsKeyPressed(KEY_ESCAPE) || IsMouseButtonReleased(MOUSE_RIGHT_BUTTON)) state->actions |= Escape;

	if (state->screen == EditingWorld) {
		if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
			if (state->mode == Adding) state->actions |= AddEntity;
			else {
				if (activity->map_moving) activity->map_moving = false;
				
				if (activity->entity_moving) {
					if (!activity->allowed) state->actions |= DenyMoving;
					activity->entity_moving = false;
				}
			}
		}

		if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
			if (!activity->hover_entity && !gui->gui_entity->sprite_editing &&
			    !is_point_inside_windows(gui, &state->mouse)) {
				if (state->mode != Adding) activity->map_moving = true;
			}
				
			if (activity->hover_entity && activity->hover_entity != activity->active_entity && state->mode != Adding) {
				if (ecs_is_alive(world, activity->hover_entity)) {
					ecs_entity_t entity = activity->hover_entity;

					const Position *pos = ecs_get(world, entity, Position);
					const Rotation *rot = ecs_get(world, entity, Rotation);
					const Tags *tags = ecs_get(world, entity, Tags);

					set_gui_components(gui, pos->x, pos->y, rot->angle, tags->values);

					activity->start_x = pos->x;
					activity->start_y = pos->y;
					activity->active_entity = entity;
					state->mode = Editing;
				} else {
					activity->hover_entity = 0;
				}
			}

			if (state->mode == Editing && activity->active_entity == activity->hover_entity) {
				activity->entity_moving = true;
			}
		}

		if (state->mode == Editing) {
			if (IsKeyDown(KEY_LEFT)) state->actions |= IsKeyDown(KEY_LEFT_CONTROL) ? RotateLeft10 : RotateLeft;
			if (IsKeyDown(KEY_RIGHT)) state->actions |= IsKeyDown(KEY_LEFT_CONTROL) ? RotateRight10 : RotateRight;
		}

		if (IsKeyPressed(KEY_DELETE) && activity->active_entity) state->actions |= RemoveEntity;
	}
	
	if (IsWindowResized()) {
		state->size = (Vector2) { .x = GetScreenWidth(), .y = GetScreenHeight() };
		state->actions |= Resize;
	}
}

void actions(ecs_iter_t *iter) {
	ecs_world_t *world = iter->world;

	AppState *state = ecs_field(iter, AppState, 0);
	AppGui *gui = ecs_field(iter, AppGui, 1);
	Action action = state->actions;

	if (action & FullscreenOn)  {
		ToggleBorderlessWindowed();
		
		state->fullscren = true;
		state->size = (Vector2) { .x = GetScreenWidth(), .y = GetScreenHeight() };
		
		if (gui->auto_layout) gui->layout(state, gui);
	}
	
	if (action & FullscreenOff) {
		ToggleBorderlessWindowed();

		state->fullscren = false;
		state->size = (Vector2) { .x = GetScreenWidth(), .y = GetScreenHeight() };
		
		if (gui->auto_layout) gui->layout(state, gui);
	}

	if (action & Resize && gui->auto_layout) {
		gui->layout(state, gui);
	}

	if (action & Escape) {
		if (state->mode == Adding) {
			gui->gui_entity->adding = false;
		} else if (state->mode == Editing) {
			state->activity.active_entity = 0;
		}

		state->mode = Silent;
	}

	if (action & AddEntity) {
		activity_t* activity = &state->activity;

		if (activity->allowed) {
			bool *tag_values = malloc(TAGS_MAX_COUNT * sizeof(bool));

		    for (size_t i = 0; i < gui->gui_components->tags_count; ++i) {
		    	tag_values[i] = gui->gui_components->tag_values[i];
		    }
			
			ecs_entity_t entity = ecs_new(world);

			ecs_set(world, entity, Position, {
				.x = activity->position.x + state->map->position.x,
				.y = activity->position.y + state->map->position.y });
			ecs_set(world, entity, Rotation, { .angle = activity->angle });
			ecs_set(world, entity, Sprite,   { .key = activity->sprite->key, .texture = activity->sprite->texture });
			ecs_set(world, entity, Tags,     { .values = tag_values });
		}
	}

	if (action & RemoveEntity) {
		ecs_entity_t entity = state->activity.active_entity;
		const Tags *tags = ecs_get(world, entity, Tags);
		
		free(tags->values);
		ecs_delete(world, entity);

		state->activity.active_entity = 0;
		state->mode = Silent;

		set_gui_components(gui, 0, 0, 0, (bool[TAGS_MAX_COUNT]) {});
	}

	if (action & (RotateLeft | RotateRight | RotateLeft10 | RotateRight10)) {
		int shift = 0;

		if      (action & RotateLeft)    shift = -1;
		else if (action & RotateLeft10)  shift = -10;
		else if (action & RotateRight)   shift = 1;
		else if (action & RotateRight10) shift = 10;
		
		ecs_entity_t entity = state->activity.active_entity;
		const Position *pos = ecs_get(world, entity, Position);
		Rotation *rot = ecs_get_mut(world, entity, Rotation);
		const Tags *tags = ecs_get(world, entity, Tags);
		int angle = rot->angle + shift;

		rot->angle = angle < 0 ? 360 + angle : (angle > 360 ? angle - 360 : angle);
		
		set_gui_components(gui, pos->x, pos->y, rot->angle, tags->values);
	}

	if (state->activity.map_moving) {
		Vector2 delta = GetMouseDelta();
		set_map_position(state, state->map->position.x - delta.x, state->map->position.y - delta.y);
	}

	if (state->activity.entity_moving) {
		Vector2 delta = GetMouseDelta();
		ecs_entity_t entity = state->activity.active_entity;
		Position *pos = ecs_get_mut(world, entity, Position);
		const Rotation *rot = ecs_get(world, entity, Rotation);
		const Sprite *sprite = ecs_get(world, entity, Sprite);
		const Tags *tags = ecs_get(world, entity, Tags);
		int width = sprite->texture.width;
		int height = sprite->texture.height;
		int x = pos->x + delta.x;
		int y = pos->y + delta.y;

		if (x + width > state->map->width) x = state->map->width - width;
		if (y + height > state->map->height) y = state->map->height - height;

		pos->x = x < 0 ? 0 : x;
		pos->y = y < 0 ? 0 : y;
		
		set_gui_components(gui, pos->x, pos->y, rot->angle, tags->values);
	} else if (action & DenyMoving) {
		ecs_entity_t entity = state->activity.active_entity;
		Position *pos = ecs_get_mut(world, entity, Position);
		const Rotation *rot = ecs_get(world, entity, Rotation);
		const Tags *tags = ecs_get(world, entity, Tags);
		
		pos->x = state->activity.start_x;
		pos->y = state->activity.start_y;

		set_gui_components(gui, pos->x, pos->y, rot->angle, tags->values);
	}
}

void draw(ecs_iter_t *iter) {
	ecs_world_t *world = iter->world;
	
	const Position *pos = ecs_field(iter, Position, 0);
	const Rotation *rot = ecs_field(iter, Rotation, 1);
	const Sprite *sprite = ecs_field(iter, Sprite, 2);
	AppState *state = ecs_field(iter, AppState, 3);
	[[maybe_unused]] AppGui *gui = ecs_field(iter, AppGui, 4);

	state->activity.overlapped = false;
	state->activity.hover_entity = 0;

	bool moving = state->mode == Editing && state->activity.entity_moving;
	ecs_entity_t _entity  = moving ? state->activity.active_entity : 0;
	const Position *_pos  = moving ? ecs_get(world, _entity, Position) : 0;
	const Sprite *_sprite = moving ? ecs_get(world, _entity, Sprite) : 0;
	const Rectangle _rect = moving ? (Rectangle) {
		.x = _pos->x - state->map->position.x, .y = _pos->y - state->map->position.y,
		.width = _sprite->texture.width, .height = _sprite->texture.height } : (Rectangle) {};
	
	for (size_t i = 0; i < (size_t)iter->count; i++) {
		float x = pos[i].x - state->map->position.x;
		float y = pos[i].y - state->map->position.y;
		int width = sprite[i].texture.width;
		int height = sprite[i].texture.height;
		bool hover = false;
		bool active = iter->entities[i] == state->activity.active_entity;

		Rectangle rect = (Rectangle) { .x = x, .y = y, .width = width, .height = height };

		if (state->mode != Adding && CheckCollisionPointRec(state->mouse, rect)) {
			state->activity.hover_entity = iter->entities[i];
			hover = true;
		}

		Color tint = hover ? ORANGE : (active ? PURPLE : WHITE);

		if (moving) {
			if (iter->entities[i] != _entity) {
				bool _overlapped = CheckCollisionRecs(rect, _rect);
				state->activity.overlapped = state->activity.overlapped || _overlapped;
				if (_overlapped) tint = RED;
			} else if (!state->activity.allowed) tint = RED;
		}

		if (rot[i].angle == 0) {
			DrawTexture(sprite[i].texture, x, y, tint);
		} else {
			DrawTexturePro(
				sprite[i].texture,
				(Rectangle) { .x = 0.0f, .y = 0.0f, .width = width, .height = height },
				(Rectangle) { .x = x + width / 2.0f, .y = y + height / 2.0f, .width = width, .height = height },
				(Vector2)   { .x = width / 2.0f, .y = height / 2.0f },
				rot[i].angle,
				tint);
		}

		/* We need to check if mouse pointer is not in windows */
		/* to prevent error on ADDING SPRITE check box click.  */
		if (state->mode == Adding && !is_point_inside_windows(gui, &state->mouse)) {
			state->activity.overlapped = state->activity.overlapped || CheckCollisionRecs(
				rect,
				(Rectangle) {
					.x = state->activity.position.x, .y = state->activity.position.y,
					.width = state->activity.sprite->width, .height = state->activity.sprite->height
				});
		}
	}
}

void activity(ecs_iter_t *iter) {
	ecs_world_t *world = iter->world;

	AppState *state = ecs_field(iter, AppState, 0);
	AppGui *gui = ecs_field(iter, AppGui, 1);

	if (state->screen == EditingWorld) {
		Vector2 *pos = &state->mouse;
		ecs_entity_t hover_entity = state->activity.hover_entity;
		ecs_entity_t active_entity = state->activity.active_entity;
		bool map_moving = state->activity.map_moving;
		bool entity_moving = state->activity.entity_moving;
		bool overlapped = state->activity.overlapped;
		int start_x = state->activity.start_x;
		int start_y = state->activity.start_y;

		if (state->mode == Adding) {
			sprite_t *sprite = get_adding_sprite(gui);
			int width = sprite->width;
			int height = sprite->height;
			Rectangle rect = (Rectangle) { .x = pos->x, .y = pos->y, .width = width, .height = height };
			int angle = atoi(gui->gui_components->angle_text);
			bool allowed = !is_point_inside_windows(gui, pos) && !is_rect_intersect_windows(gui, &rect) &&
			               /* We need to prevent entity adding on drop down selection click. */
						   !gui->gui_entity->sprite_editing &&
						   !overlapped &&
						   pos->x > 0 && pos->y > 0 &&
						   /* Entity couldn't be added outside the world. */
						   pos->x + state->map->position.x + width < state->map->width &&
						   pos->y + state->map->position.y + height < state->map->height;
			
			if (angle == 0) {
				DrawTexture(sprite->texture, pos->x, pos->y, allowed ? WHITE : RED);
			} else {
				DrawTexturePro(
					sprite->texture,
					(Rectangle) { .x = 0.0f, .y = 0.0f, .width = width, .height = height },
					(Rectangle) {
						.x = pos->x + width / 2.0f, .y = pos->y + height / 2.0f,
						.width = width, .height = height },
					(Vector2) { .x = width / 2.0f, .y = height / 2.0f },
					angle,
					allowed ? WHITE : RED);
			}

			state->activity    = (activity_t) {
				.position      = *pos,
				.angle         = angle,
				.sprite        = sprite,
				.allowed       = allowed,
				.overlapped    = overlapped,
				.start_x	   = start_x,
				.start_y	   = start_y,
				.hover_entity  = hover_entity,
				.active_entity = active_entity,
				.map_moving    = map_moving,
				.entity_moving = entity_moving
			};
		} else if (state->mode == Editing) {
			bool allowed = true;
			
			if (entity_moving) {
				const Position *_pos  = ecs_get(world, active_entity, Position);
				const Sprite *_sprite = ecs_get(world, active_entity, Sprite);
				Rectangle _rect = (Rectangle) {
					.x = _pos->x - state->map->position.x, .y = _pos->y - state->map->position.y,
					.width = _sprite->texture.width, .height = _sprite->texture.height };
				
				allowed = !is_point_inside_windows(gui, pos) &&
			              !is_rect_intersect_windows(gui, &_rect) &&
						  !overlapped;
			}

			state->activity    = (activity_t) {
				.position      = *pos,
				.allowed       = allowed,
				.overlapped    = overlapped,
				.start_x	   = start_x,
				.start_y	   = start_y,
				.hover_entity  = hover_entity,
				.active_entity = active_entity,
				.map_moving    = map_moving,
				.entity_moving = entity_moving
			};
		}
	}
}

void gui(ecs_iter_t *iter) {
	AppState *state = ecs_field(iter, AppState, 0);
	AppGui *gui = ecs_field(iter, AppGui, 1);

	gui_draw(state, gui);
}

void editing(ecs_iter_t *iter) {
	ecs_world_t *world = iter->world;

	AppState *state = ecs_field(iter, AppState, 0);
	AppGui *gui = ecs_field(iter, AppGui, 1);
	AppSettings *settings = ecs_field(iter, AppSettings, 2);
	Action action = state->actions;

	if (action & EditEntity) {
		ecs_entity_t entity = state->activity.active_entity;
		Position *pos = ecs_get_mut(world, entity, Position);
		Rotation *rot = ecs_get_mut(world, entity, Rotation);
		Tags *tags = ecs_get_mut(world, entity, Tags);

        sscanf(gui->gui_components->x_text, "%d", &pos->x);
        sscanf(gui->gui_components->y_text, "%d", &pos->y);
        sscanf(gui->gui_components->angle_text, "%d", &rot->angle);
        
	    for (size_t i = 0; i < gui->gui_components->tags_count; ++i) {
	    	tags->values[i] = gui->gui_components->tag_values[i];
	    }
	}
	
	if (action & SaveWorld) save_world(world, state, gui, settings);
	if (action & DeleteWorld) delete_world(state, gui, settings);
	/* If world has been saved/deleted in the previous actions, here we load worls list to refresh it. */
	if (state->actions & LoadWorlds) load_worlds(gui, settings);

	if (action & (ClearWorld | CreateWorld | LoadWorld)) {
		ecs_iter_t iter = ecs_each(world, Position);

		while (ecs_each_next(&iter)) {
			for (size_t i = 0; i < (size_t)iter.count; ++i) {
				ecs_clear(world, iter.entities[i]);
			}
		}

		state->activity.active_entity = 0;
		state->mode = Silent;

		if (action & CreateWorld) {
			/* In the case of creating new world we need to set current world id to zero. */
			/* It prevents from updating existing world in db after saving.               */
			state->map->id = 0;
		} else if (action & LoadWorld) load_world(world, state, gui, settings);
	}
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

		for (size_t i = 0; i < gui->gui_control->worlds_count; ++i) {
			free(gui->gui_control->world_labels[i]);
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
		free(gui->gui_control);

		free(settings->db_path);
		free(settings->assets_path);
	}
}

systems_t register_systems(ecs_world_t *world) {
	ecs_entity_t _control = ecs_system(world, {
		.entity = ecs_entity(world, {
			.name = "control",
			.add = ecs_ids(ecs_dependson(EcsOnUpdate))
		}),
		.query.terms = {
			{ .id = ecs_id(AppState), .src.id = ecs_id(AppState) },
			{ .id = ecs_id(AppGui),	  .src.id = ecs_id(AppGui) }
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

	ecs_entity_t _draw = ecs_system(world, {
		.entity = ecs_entity(world, {
			.name = "draw",
			.add = ecs_ids(ecs_dependson(EcsOnUpdate))
		}),
		.query.terms = {
			{ .id = ecs_id(Position), .inout = EcsIn },
			{ .id = ecs_id(Rotation), .inout = EcsIn },
			{ .id = ecs_id(Sprite),	  .inout = EcsIn },
			{ .id = ecs_id(AppState), .src.id = ecs_id(AppState) },
			{ .id = ecs_id(AppGui),	  .src.id = ecs_id(AppGui) }
		},
		.callback = draw
	});
	
	ecs_entity_t _activity = ecs_system(world, {
		.entity = ecs_entity(world, {
			.name = "activity",
			.add = ecs_ids(ecs_dependson(EcsOnUpdate))
		}),
		.query.terms = {
			{ .id = ecs_id(AppState), .src.id = ecs_id(AppState) },
			{ .id = ecs_id(AppGui),	  .src.id = ecs_id(AppGui) }
		},
		.callback = activity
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

	ecs_entity_t _editing = ecs_system(world, {
		.entity = ecs_entity(world, {
			.name = "editing",
			.add = ecs_ids(ecs_dependson(EcsOnUpdate))
		}),
		.query.terms = {
			{ .id = ecs_id(AppState),	 .src.id = ecs_id(AppState) },
			{ .id = ecs_id(AppGui),		 .src.id = ecs_id(AppGui) },
			{ .id = ecs_id(AppSettings), .src.id = ecs_id(AppSettings) }
		},
		.callback = editing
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
		.draw		= _draw,
		.activity	= _activity,
		.gui		= _gui,
		.editing	= _editing,
		.destroy	= _destroy
	};
}
