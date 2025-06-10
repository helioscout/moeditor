#pragma once

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include <json-c/json.h>

#include "components.c"

AppSettings load_settings() {
	json_object *root = json_object_from_file("settings.json");

	if (!root) {
		printf("Couldn't load settings.json.\n");
		exit(EXIT_FAILURE);
	}

	json_object *obj_db_path = json_object_object_get(root, "db-path");
	json_object *obj_assets_path = json_object_object_get(root, "assets-path");

	char const* str_db_path = json_object_get_string(obj_db_path);
	char const* str_assets_path = json_object_get_string(obj_assets_path);

	char* db_path = malloc(strlen(str_db_path) + 1);
	char* assets_path = malloc(strlen(assets_path) + 1);

	db_path[0] = '\0';
	assets_path[0] = '\0';

	strcpy(db_path, str_db_path);
	strcpy(assets_path, str_assets_path);
	
	json_object_put(root);

	return (AppSettings) {
		.db_path = db_path,
		.assets_path = assets_path
	};
}
