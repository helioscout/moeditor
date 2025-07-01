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
#include "layout.c"
#include "db.c"

static int sql_sprites(void *data, int count, char **fields, char **cols) {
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

static int sql_tags(void *data, int count, char **fields, char **cols) {
	gui_components_t *gui_components = (gui_components_t*)data;
	
	for (size_t i = 0; i < (size_t)count; i++) {
		if (strcmp(cols[i], "name") == 0) {
			char *name = malloc(strlen(fields[i]) + 1);

			name[0] = '\0';
			strcpy(name, fields[i]);
			
			gui_components->tag_names[gui_components->tags_count] = name;
			gui_components->tag_values[gui_components->tags_count] = false;
			gui_components->tags_count++;
		}
	}

	return 0;
}

void register_resources(ecs_world_t *world, AppSettings *settings, Camera2D *camera) {
	sqlite3 *db;
	char* err;

	char *x_text = malloc(8);
	char *y_text = malloc(8);
	char *angle_text = malloc(4);

	strcpy(x_text, "0");
	strcpy(y_text, "0");
	strcpy(angle_text, "0");

	gui_components_t *gui_components = malloc(sizeof(gui_components_t));

	*gui_components = (gui_components_t) {
		.x_text 	   = x_text,
		.y_text		   = y_text,
		.angle_text    = angle_text,
		.x_editing	   = false,
		.y_editing	   = false,
		.angle_editing = false,
		.tags_count    = 0,
		.tag_names     = {},
		.tag_values    = {}
	};
	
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

	if (sqlite3_exec(db, "select name from tags", sql_tags, gui_components, &err) != SQLITE_OK) {
		printf("SQLite error: %s.\n", err);
		sqlite3_free(err);
		exit(EXIT_FAILURE);
	}

	sqlite3_close(db);

	world_t *map = malloc(sizeof(world_t));
	char *label = malloc(101);					/*--< Max world label length (100), also should be set in gui */
	char *keyword = malloc(11);					/*    as GuiTextBox function textSize argument.               */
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
	window_t *w_components = malloc(sizeof(window_t));
	window_t *w_control = malloc(sizeof(window_t));

	gui_world_t *gui_world = malloc(sizeof(gui_world_t));
	gui_entity_t *gui_entity = malloc(sizeof(gui_entity_t));
	gui_control_t *gui_control = malloc(sizeof(gui_control_t));
	
	*w_map = (window_t) {
		.position	= { .x = 10, .y = 10 },
		.size		= { .x = 290, .y = 240 },
		.minimized	= false,
		.moving		= false,
		.resizing	= false
	};
	
	*w_entity = (window_t) {
		.position	= { .x = 10, .y = 260 },
		.size		= { .x = 290, .y = 440 },
		.minimized	= false,
		.moving		= false,
		.resizing	= false
	};
	
	*w_components = (window_t) {
		.position	= { .x = 310, .y = 10 },
		.size		= { .x = 290, .y = 140 + gui_components->tags_count * 30 },
		.minimized	= false,
		.moving		= false,
		.resizing	= false
	};
	
	*w_control = (window_t) {
		.position	= { .x = 310, .y = 160 + gui_components->tags_count * 30 },
		.size		= { .x = 290, .y = 200 },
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

	*gui_control = (gui_control_t) {
		.worlds_editing = false,
		.world_index    = 0,
		.world_ids      = {},
		.world_labels   = {},
		.worlds_count   = 0
	};
	
	ecs_set_id(world, ecs_id(AppSettings), ecs_id(AppSettings), sizeof(AppSettings), settings);
	
	ecs_singleton_set(world, AppState, {
	    .camera		= camera,
		.screen		= EditingWorld,
		.mode		= Silent,
		.actions	= Nothing,
		.fullscren	= false,
		.map		= map,
		.mouse		= (Vector2) { .x = 0, .y = 0 },
		.size		= (Vector2) { .x = DISPLAY_WIDTH, .y = DISPLAY_HEIGHT },
		.activity	= {},
		.message	= None
	});

	AppGui *gui = malloc(sizeof(AppGui));
	*gui = (AppGui) {
		.w_map		    = w_map,
		.w_entity	    = w_entity,
		.w_components   = w_components,
		.w_control	    = w_control,
		.gui_world	    = gui_world,
		.gui_entity	    = gui_entity,
		.gui_components = gui_components,
		.gui_control	= gui_control,
		.auto_layout	= true,
		.layout			= gui_layout
	};

	ecs_set_id(world, ecs_id(AppGui), ecs_id(AppGui), sizeof(AppGui), gui);

	gui_entity->filtered_count = filter_str(
		(char**)sprite_keys,
		gui_entity->filtered_sprite_keys,
		gui_entity->keyword,
		sprites_count());

	load_worlds(gui, settings);
}
