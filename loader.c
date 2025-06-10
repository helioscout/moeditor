#pragma once

#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <flecs.h>
#include <raylib.h>
#include <sqlite3.h>

#include "components.c"
#include "sprites.c"
#include "helpers.c"

static int sql_sprites(void *data, int count, char **fields, char **cols){
	char *key;
	char *label;
	char *file_name;
	
	for (size_t i = 0; i < (size_t)count; i++) {
		if (strcmp(cols[i], "key") == 0) key = fields[i];
		else if (strcmp(cols[i], "label") == 0) label = fields[i];
		else if (strcmp(cols[i], "file_name") == 0) file_name = fields[i];
	}

	sprite_new(key, label, file_name, (AppSettings*)data);

	return 0;
}

void register_resources(ecs_world_t *world, AppSettings *settings, Camera2D *camera) {
	sqlite3 *db;
	char* err;

	sprites_init();

	if (sqlite3_open(settings->db_path, &db) != SQLITE_OK) {
		printf("Couldn't open database: %s.\n", sqlite3_errmsg(db));
		exit(EXIT_FAILURE);
	}

	if (sqlite3_exec(db, "select key, label, file_name from sprite", sql_sprites, settings, &err) != SQLITE_OK) {
		printf("SQLite error: %s.\n", err);
		sqlite3_free(err);
		exit(EXIT_FAILURE);
	}

	sqlite3_close(db);

	world_t *map = malloc(sizeof(world_t));
	char *label = malloc(strlen("simple space") + 1);
	char *keyword = malloc(11);
	char *width_text = malloc(8);
	char *height_text = malloc(8);

	strcpy(label, "simple space");
	strcpy(keyword, "player");
	
	*map = (world_t) {
		.id		  = 0,
		.label	  = label,
		.width	  = 500000,
		.height	  = 500000,
		.position = (Vector2) { .x = 0, .y = 0 }
	};

	sprintf(width_text, "%.0f", map->width);
	sprintf(height_text, "%.0f", map->height);

	window_t *w_map = malloc(sizeof(window_t));
	window_t *w_entity = malloc(sizeof(window_t));
	window_t *w_properties = malloc(sizeof(window_t));
	window_t *w_control = malloc(sizeof(window_t));

	gui_world_t *gui_world = malloc(sizeof(gui_world_t));
	gui_entity_t *gui_entity = malloc(sizeof(gui_entity_t));
	
	*w_map = (window_t) {
		.position	= { .x = 10, .y = 10 },
		.size		= { .x = 290, .y = 200 },
		.minimized	= false,
		.moving		= false,
		.resizing	= false
	};
	
	*w_entity = (window_t) {
		.position	= { .x = 10, .y = 220 },
		.size		= { .x = 290, .y = 440 },
		.minimized	= false,
		.moving		= false,
		.resizing	= false
	};
	
	*w_properties = (window_t) {
		.position	= { .x = 10, .y = 670 },
		.size		= { .x = 200, .y = 200 },
		.minimized	= false,
		.moving		= false,
		.resizing	= false
	};
	
	*w_control = (window_t) {
		.position	= { .x = 10, .y = 880 },
		.size		= { .x = 200, .y = 200 },
		.minimized	= false,
		.moving		= false,
		.resizing	= false
	};

	*gui_world = (gui_world_t) {
		.width_text		= width_text,
		.height_text	= height_text,
		.label_editing	= false,
		.width_editing	= false,
		.height_editing = false
	};

	*gui_entity = (gui_entity_t) {
		.adding			 	 = false,
		.sprite_editing  	 = false,
		.sprite_index	 	 = 0,
		.keyword		 	 = keyword,
		.keyword_editing	 = false,
		.filtered_sprite_keys = {},
		.filtered_count		  = 0
	};
	
	ecs_set_id(world, ecs_id(AppSettings), ecs_id(AppSettings), sizeof(AppSettings), settings);
	
	ecs_singleton_set(world, AppState, {
	    .camera		= camera,
		.screen		= EditingWorld,
		.mode		= Silent,
		.actions	= Nothing,
		.fullscren	= false,
		.map		= map
	});

	ecs_singleton_set(world, AppGui, {
		.w_map		  = w_map,
		.w_entity	  = w_entity,
		.w_properties = w_properties,
		.w_control	  = w_control,
		.gui_world	  = gui_world,
		.gui_entity	  = gui_entity
	});

	gui_entity->filtered_count = filter_str(
		(char**)sprite_keys,
		gui_entity->filtered_sprite_keys,
		gui_entity->keyword,
		sprites_count());
}
