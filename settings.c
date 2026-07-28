#pragma once

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "ini.c"
#include "components.c"

void check_ini_value(const char* value, const char* message) {
	if (!value) {
		printf(message);
		exit(EXIT_FAILURE);
	}
}

AppSettings load_settings() {
	ini_t* config = ini_load("settings.ini");

	const char* ini_db_path = ini_get(config, "database", "path");
	check_ini_value(ini_db_path, "Couldn't load database path from settings.ini.\n");
	
	const char* ini_assets_path = ini_get(config, "assets", "path");
	check_ini_value(ini_db_path, "Couldn't load assets path from settings.ini.\n");
	
	char* db_path = malloc(strlen(ini_db_path) + 1);
	char* assets_path = malloc(strlen(ini_assets_path) + 1);

	db_path[0] = '\0';
	assets_path[0] = '\0';

	strcpy(db_path, ini_db_path);
	strcpy(assets_path, ini_assets_path);
	
	ini_free(config);

	return (AppSettings) {
		.db_path = db_path,
		.assets_path = assets_path
	};
}
