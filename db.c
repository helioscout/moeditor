#pragma once

#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdio.h>

#include <flecs.h>
#include <sqlite3.h>

#include "sc_str.h"
#include "sc_str.c"
#include "components.c"
#include "sprites.c"
#include "helpers.c"

typedef struct sql_param_t {
	ecs_world_t* world;
	AppGui *gui;
} sql_param_t;

static int sql_worlds(void *data, int count, char **fields, char **cols) {
	gui_control_t *gui_control = (gui_control_t*)data;
	
	for (size_t i = 0; i < (size_t)count; i++) {
		if (strcmp(cols[i], "id") == 0) {
			sscanf(fields[i], "%llu", &gui_control->world_ids[gui_control->worlds_count]);
		} else if (strcmp(cols[i], "label") == 0) {
			char *label = malloc(strlen(fields[i]) + 1);

			label[0] = '\0';
			strcpy(label, fields[i]);
			
			gui_control->world_labels[gui_control->worlds_count] = label;
			gui_control->worlds_count++;
		}
	}

	return 0;
}

void load_worlds(AppGui *gui, AppSettings *settings) {
	sqlite3 *db;
	char* err;

	/* We need to clear existing worlds list. */
	for (size_t i = 0; i < gui->gui_control->worlds_count; ++i) {
		free(gui->gui_control->world_labels[i]);
	}

	gui->gui_control->worlds_count = 0;
	
	if (sqlite3_open(settings->db_path, &db) != SQLITE_OK) {
		printf("Couldn't open database: %s.\n", sqlite3_errmsg(db));
		exit(EXIT_FAILURE);
	}

	if (sqlite3_exec(db, "select id, label from world", sql_worlds, gui->gui_control, &err) != SQLITE_OK) {
		printf("SQLite error: %s.\n", err);
		sqlite3_free(err);
		exit(EXIT_FAILURE);
	}

	sqlite3_close(db);
	
    // After reloading drop down list items we need to point to the first item.
    gui->gui_control->world_index = 0;
}

void delete_world(AppState *state, AppGui *gui, AppSettings *settings) {
	/* We should delete a world only if there are at least one in the list. */
	if (gui->gui_control->worlds_count) {
		sqlite3 *db;
		char* err;
		char* sql = malloc(1000);
		char* num = malloc(100);
		uint64_t id = gui->gui_control->world_ids[gui->gui_control->world_index];

		if (sqlite3_open(settings->db_path, &db) != SQLITE_OK) {
			printf("Couldn't open database: %s.\n", sqlite3_errmsg(db));
			exit(EXIT_FAILURE);
		}
		
		strcpy(sql, "delete from world where id = ");
		sprintf(num, "%llu", id);
		strcat(sql, num);

		if (sqlite3_exec(db, sql, NULL, NULL, &err) != SQLITE_OK) {
			printf("SQLite error: %s.\n", err);
			sqlite3_free(err);
			exit(EXIT_FAILURE);
		}

		sqlite3_close(db);
		free(sql);
		free(num);

		state->message = WorldDeleted;
		state->actions |= LoadWorlds;

		/* If deleted world is the current, we update id to 0 as a sign of unsaved world. */
		if (state->map->id == id) state->map->id = 0;
	}
}

void clear_world(AppState *state, AppSettings *settings) {
	/* If the world exists in the db (has an id). */
	if (state->map->id) {
		sqlite3 *db;
		char* err;
		char* sql = malloc(1000);
		char* num = malloc(100);

		if (sqlite3_open(settings->db_path, &db) != SQLITE_OK) {
			printf("Couldn't open database: %s.\n", sqlite3_errmsg(db));
			exit(EXIT_FAILURE);
		}
		
		strcpy(sql, "delete from entity where world_id = ");
		sprintf(num, "%llu", state->map->id);
		strcat(sql, num);

		if (sqlite3_exec(db, sql, NULL, NULL, &err) != SQLITE_OK) {
			printf("SQLite error: %s.\n", err);
			sqlite3_free(err);
			exit(EXIT_FAILURE);
		}

		sqlite3_close(db);
		free(sql);
		free(num);
	}
}

static int sql_check_label(void *data, int count, [[maybe_unused]] char **fields, [[maybe_unused]] char **cols) {
	*(bool*)data = count > 0;

	return 0;
}

static int sql_insert_world(void *data, int count, char **fields, char **cols) {
	AppState *state = (AppState*)data;

	for (size_t i = 0; i < (size_t)count; i++) {
		if (strcmp(cols[i], "id") == 0) {
			sscanf(fields[i], "%llu", &state->map->id);
		}
	}

	return 0;
}

static int sql_insert_component(void *data, int count, char **fields, char **cols) {
	uint64_t *id = (uint64_t*)data;

	for (size_t i = 0; i < (size_t)count; i++) {
		if (strcmp(cols[i], "id") == 0) {
			sscanf(fields[i], "%llu", id);
		}
	}

	return 0;
}

void save_world(ecs_world_t *world, AppState *state, AppGui *gui, AppSettings *settings) {
	sqlite3 *db;
	char* err;
	char* sql = malloc(1000);
	char* num = malloc(100);
	bool exists = false;

	if (sqlite3_open(settings->db_path, &db) != SQLITE_OK) {
		printf("Couldn't open database: %s.\n", sqlite3_errmsg(db));
		exit(EXIT_FAILURE);
	}

	char* label = sc_str_create(state->map->label);
	/* We need to escape single quotes in the world label to prevent sql errors. */
	sc_str_replace(&label, "'", "''");

	/* If it is new world (id == 0) we need to insert it's record. */
	if (!state->map->id) {
		/* World label is unique, so we check for existing one. */
		strcpy(sql, "select id from world where label = '");
		strcat(sql, label);
		strcat(sql, "'");

		if (sqlite3_exec(db, sql, sql_check_label, &exists, &err) != SQLITE_OK) {
			printf("SQLite error: %s.\n", err);
			sqlite3_free(err);
			exit(EXIT_FAILURE);
		}

		if (exists) {
			state->message = WorldLabelExists;
			sqlite3_close(db);
			free(sql);
			free(num);
			return;
		}

		strcpy(sql, "insert into world (label, width, height) values ('");
		strcat(sql, label);
		strcat(sql, "', ");
		sprintf(num, "%.0f", state->map->width);
		strcat(sql, num);
		strcat(sql, ", ");
		sprintf(num, "%.0f", state->map->height);
		strcat(sql, num);
		strcat(sql, "); select last_insert_rowid() as id;");

		if (sqlite3_exec(db, sql, sql_insert_world, state, &err) != SQLITE_OK) {
			printf("SQLite error: %s.\n", err);
			sqlite3_free(err);
			exit(EXIT_FAILURE);
		}
	/* If world exists in db, we need just update it's fields. */
	} else {
		/* World label is unique, so we check for existing one in another world. */
		strcpy(sql, "select id from world where label = '");
		strcat(sql, label);
		strcat(sql, "' and id != ");
		sprintf(num, "%llu", state->map->id);
		strcat(sql, num);

		if (sqlite3_exec(db, sql, sql_check_label, &exists, &err) != SQLITE_OK) {
			printf("SQLite error: %s.\n", err);
			sqlite3_free(err);
			exit(EXIT_FAILURE);
		}

		if (exists) {
			state->message = WorldLabelExists;
			sqlite3_close(db);
			free(sql);
			free(num);
			return;
		}

		strcpy(sql, "update world set label = '");
		strcat(sql, label);
		strcat(sql, "', width = ");
		sprintf(num, "%.0f", state->map->width);
		strcat(sql, num);
		strcat(sql, ", height = ");
		sprintf(num, "%.0f", state->map->height);
		strcat(sql, num);
		strcat(sql, " where id = ");
		sprintf(num, "%llu", state->map->id);
		strcat(sql, num);
		
		if (sqlite3_exec(db, sql, NULL, NULL, &err) != SQLITE_OK) {
			printf("SQLite error: %s.\n", err);
			sqlite3_free(err);
			exit(EXIT_FAILURE);
		}

		/* We need to clear all entities fom db before inserting them.        */
		/* It's more simple than edit existing ones and insert/delete others. */
		clear_world(state, settings);
	}

	sc_str_destroy(&label);

	/* Insert components and entities. */
	ecs_query_t *query = ecs_query(world, {
	    .terms = {
			{ .id = ecs_id(Position), .inout = EcsIn },
			{ .id = ecs_id(Rotation), .inout = EcsIn },
			{ .id = ecs_id(Sprite),   .inout = EcsIn },
			{ .id = ecs_id(Tags),     .inout = EcsIn }
		},
		.cache_kind = EcsQueryCacheNone
	});

	ecs_iter_t iter = ecs_query_iter(world, query);

	while (ecs_query_next(&iter)) {
		const Position *pos    = ecs_field(&iter, Position, 0);
		const Rotation *rot    = ecs_field(&iter, Rotation, 1);
		const Sprite *sprite   = ecs_field(&iter, Sprite, 2);
		const Tags *tags       = ecs_field(&iter, Tags, 3);

		for (size_t i = 0; i < (size_t)iter.count; ++i) {
			uint64_t pos_id = 0;
			uint64_t rot_id = 0;
			uint64_t tag_id = 0;
			
			/* Insert position. */
			strcpy(sql, "insert into position (x, y) values (");
			sprintf(num, "%d", pos[i].x);
			strcat(sql, num);
			strcat(sql, ", ");
			sprintf(num, "%d", pos[i].y);
			strcat(sql, num);
			strcat(sql, "); select last_insert_rowid() as id;");

			if (sqlite3_exec(db, sql, sql_insert_component, &pos_id, &err) != SQLITE_OK) {
				printf("SQLite error: %s.\n", err);
				sqlite3_free(err);
				exit(EXIT_FAILURE);
			}

			/* Insert rotation. */
			strcpy(sql, "insert into rotation (angle) values (");
			sprintf(num, "%.20lf", degrees_to_radians(rot[i].angle));
			strcat(sql, num);
			strcat(sql, "); select last_insert_rowid() as id;");

			if (sqlite3_exec(db, sql, sql_insert_component, &rot_id, &err) != SQLITE_OK) {
				printf("SQLite error: %s.\n", err);
				sqlite3_free(err);
				exit(EXIT_FAILURE);
			}

			/* Insert tags. */
			strcpy(sql, "insert into tag (");

			for (size_t j = 0; j < gui->gui_components->tags_count; ++j) {
				strcat(sql, gui->gui_components->tag_names[j]);
				if (j < gui->gui_components->tags_count - 1) strcat(sql, ", ");
			}

			strcat(sql, ") values (");

			for (size_t j = 0; j < gui->gui_components->tags_count; ++j) {
				sprintf(num, "%d", tags[i].values[j]);
				strcat(sql, num);
				if (j < gui->gui_components->tags_count - 1) strcat(sql, ", ");
			}

			strcat(sql, "); select last_insert_rowid() as id;");

			if (sqlite3_exec(db, sql, sql_insert_component, &tag_id, &err) != SQLITE_OK) {
				printf("SQLite error: %s.\n", err);
				sqlite3_free(err);
				exit(EXIT_FAILURE);
			}

			/* Insert entity. */
			strcpy(sql, "insert into entity (world_id, position_id, rotation_id, tag_id, sprite_key) values (");
			sprintf(num, "%llu", state->map->id);
			strcat(sql, num);
			strcat(sql, ", ");
			sprintf(num, "%llu", pos_id);
			strcat(sql, num);
			strcat(sql, ", ");
			sprintf(num, "%llu", rot_id);
			strcat(sql, num);
			strcat(sql, ", ");
			sprintf(num, "%llu", tag_id);
			strcat(sql, num);
			strcat(sql, ", '");
			strcat(sql, sprite[i].key);
			strcat(sql, "');");

			if (sqlite3_exec(db, sql, NULL, NULL, &err) != SQLITE_OK) {
				printf("SQLite error: %s.\n", err);
				sqlite3_free(err);
				exit(EXIT_FAILURE);
			}
		}
	}
	
	ecs_query_fini(query);
	
	sqlite3_close(db);
	free(sql);
	free(num);

	state->message = WorldSaved;
	state->actions |= LoadWorlds;
}

static int sql_world(void *data, int count, char **fields, char **cols) {
	world_t *map = (world_t*)data;

	for (size_t i = 0; i < (size_t)count; i++) {
		if (strcmp(cols[i], "label") == 0) {
			if (map->label) free(map->label);
			map->label = malloc(strlen(fields[i]) + 1);

			map->label[0] = '\0';
			strcpy(map->label, fields[i]);
		} else if (strcmp(cols[i], "width") == 0) sscanf(fields[i], "%f", &map->width);
		else if (strcmp(cols[i], "height") == 0) sscanf(fields[i], "%f", &map->height);
	}

	return 0;
}

static int sql_entities(void *data, int count, char **fields, char **cols) {
	sql_param_t *param = (sql_param_t*)data;
	ecs_world_t *world = param->world;
	AppGui *gui = param->gui;
	int x = 0, y = 0, angle = 0;
	bool *tag_values = malloc(TAGS_MAX_COUNT * sizeof(bool));
	char *key;

	for (size_t i = 0; i < (size_t)count; i++) {
		if (strcmp(cols[i], "x") == 0) sscanf(fields[i], "%d", &x);
		else if (strcmp(cols[i], "y") == 0) sscanf(fields[i], "%d", &y);
		else if (strcmp(cols[i], "angle") == 0) {
			double radians = 0;
			sscanf(fields[i], "%lf", &radians);
			angle = radians_to_degrees(radians);
		} else if (strcmp(cols[i], "sprite_key") == 0) {
			key = fields[i];
		} else {
			int index = str_index(gui->gui_components->tags_count, gui->gui_components->tag_names, cols[i]);

			if (index >= 0) {
				int value;
				sscanf(fields[i], "%d", &value);
				tag_values[index] = (bool)value;
			}
		}
	}

	sprite_t *sprite = sprite_get(key);
	ecs_entity_t entity = ecs_new(world);
	
	ecs_set(world, entity, Position, { .x = x, .y = y });
	ecs_set(world, entity, Rotation, { .angle = angle });
	ecs_set(world, entity, Sprite,   { .key = sprite->key, .texture = sprite->texture });
	ecs_set(world, entity, Tags, 	 { .values = tag_values });

	return 0;
}

void load_world(ecs_world_t *world, AppState *state, AppGui *gui, AppSettings *settings) {
	/* We should load a world only if there are at least one in the list. */
	if (gui->gui_control->worlds_count) {
		sqlite3 *db;
		char* err;
		char* sql = malloc(1000);
		char* num = malloc(100);
		uint64_t id = gui->gui_control->world_ids[gui->gui_control->world_index];

		if (sqlite3_open(settings->db_path, &db) != SQLITE_OK) {
			printf("Couldn't open database: %s.\n", sqlite3_errmsg(db));
			exit(EXIT_FAILURE);
		}

		strcpy(sql, "select label, width, height from world where id = ");
		sprintf(num, "%llu", id);
		strcat(sql, num);

		if (sqlite3_exec(db, sql, sql_world, state->map, &err) != SQLITE_OK) {
			printf("SQLite error: %s.\n", err);
			sqlite3_free(err);
			exit(EXIT_FAILURE);
		}

		strcpy(sql,
			"select p.x as x, p.y as y, r.angle as angle, sprite_key, t.* "
			"from entity e "
			"inner join position p on p.id = e.position_id "
			"inner join rotation r on r.id = e.rotation_id "
			"inner join tag t on t.id = e.tag_id "
			"where e.world_id = ");
		strcat(sql, num);

		if (sqlite3_exec(db, sql, sql_entities, &(sql_param_t) { .world = world, .gui = gui }, &err) != SQLITE_OK) {
			printf("SQLite error: %s.\n", err);
			sqlite3_free(err);
			exit(EXIT_FAILURE);
		}

		sqlite3_close(db);
		free(sql);
		free(num);

        sprintf(gui->gui_world->width_text, "%.0f", state->map->width);
        sprintf(gui->gui_world->height_text, "%.0f", state->map->height);

		state->map->id = id;
		state->message = WorldLoaded;
	}
}
