#pragma once

#include <stdint.h>

#include <raylib.h>
#include <flecs.h>

#include "helpers.c"

typedef enum Action : uint_fast64_t {
	Nothing       = 0b0000000000000000000000000000000000000000000000000000000000000000,
	FullscreenOn  = 0b0000000000000000000000000000000000000000000000000000000000000001,
	FullscreenOff =	0b0000000000000000000000000000000000000000000000000000000000000010,
	Resize        = 0b0000000000000000000000000000000000000000000000000000000000000100,
	Escape        = 0b0000000000000000000000000000000000000000000000000000000000001000,
	AddEntity     = 0b0000000000000000000000000000000000000000000000000000000000010000,
	RemoveEntity  = 0b0000000000000000000000000000000000000000000000000000000000100000,
	EditEntity    = 0b0000000000000000000000000000000000000000000000000000000001000000,
	DenyMoving    = 0b0000000000000000000000000000000000000000000000000000000010000000,
	RotateLeft    = 0b0000000000000000000000000000000000000000000000000000000100000000,
	RotateRight   = 0b0000000000000000000000000000000000000000000000000000001000000000,
	RotateLeft10  = 0b0000000000000000000000000000000000000000000000000000010000000000,
	RotateRight10 = 0b0000000000000000000000000000000000000000000000000000100000000000,
	SaveWorld     = 0b0000000000000000000000000000000000000000000000000001000000000000,
	LoadWorlds    = 0b0000000000000000000000000000000000000000000000000010000000000000,
	DeleteWorld   = 0b0000000000000000000000000000000000000000000000000100000000000000,
	ClearWorld    = 0b0000000000000000000000000000000000000000000000001000000000000000,
	CreateWorld   = 0b0000000000000000000000000000000000000000000000010000000000000000,
	LoadWorld     = 0b0000000000000000000000000000000000000000000000100000000000000000
} Action;

typedef enum AppScreen {
	Menu,
	EditingWorld,
	EditingCollisions
} AppScreen;

typedef enum EditorMode {
	Silent,
	Adding,
	Editing
} EditorMode;

typedef enum AppMessage {
	None,
	WorldLabelExists,
	WorldSaved,
	WorldDeleted,
	WorldClearing,
	WorldCreating,
	WorldLoading,
	WorldLoaded
} AppMessage;

typedef struct Position {
	int x;
	int y;
} Position;

typedef struct Rotation {
	int angle;
} Rotation;

typedef struct Sprite {
	char* key;
	Texture2D texture;
} Sprite;

typedef struct Tags {
	bool* values;
} Tags;

typedef struct sprite_t {
	char* key;
	char* label;
	char* file_name;
	Texture2D texture;
	int width;
	int height;
} sprite_t;

typedef struct world_t {
	uint64_t id;
	float width;
	float height;
	char* label;
	Vector2 position;
} world_t;

typedef struct activity_t {
	Vector2 position;
	int angle;
	sprite_t* sprite;
	bool allowed;
	bool overlapped;			/*--< Sign of intersection with existing entities on the map. */
	int start_x;				/*--< X position before entity moving.                        */
	int start_y;				/*--< Y position before entity moving.                        */
	ecs_entity_t hover_entity;
	ecs_entity_t active_entity;
	bool map_moving;
	bool entity_moving;
} activity_t;

typedef struct AppState {
	Camera2D *camera;
	AppScreen screen;
	EditorMode mode;
	Action actions;
	bool fullscren;
	world_t* map;
	Vector2 mouse;				/*--< Current mouse position. */
	Vector2 size;				/*--< Current window size.    */
	activity_t activity;
	AppMessage message;
} AppState;

typedef struct window_t {
	Vector2 position;
	Vector2 size;
	Vector2 scroll;
	bool minimized;
	bool moving;
	bool resizing;
} window_t;

typedef struct gui_world_t {
	char* width_text;
	char* height_text;
	bool label_editing;
	bool width_editing;
	bool height_editing;
} gui_world_t;

typedef struct gui_entity_t {
	bool adding;
	bool sprite_editing;
	int sprite_index;
	char* keyword;
	bool keyword_editing;
	char* filtered_sprite_keys[SPRITES_MAX_COUNT];
	size_t filtered_count;
} gui_entity_t;

typedef struct gui_control_t {
	bool worlds_editing;
	int world_index;
	uint64_t world_ids[WORLDS_MAX_COUNT];
	char* world_labels[WORLDS_MAX_COUNT];
	size_t worlds_count;
} gui_control_t;

typedef struct gui_components_t {
	char* x_text;
	char* y_text;
	char* angle_text;
	bool x_editing;
	bool y_editing;
	bool angle_editing;
	size_t tags_count;
	char* tag_names[TAGS_MAX_COUNT];
	bool tag_values[TAGS_MAX_COUNT];
} gui_components_t;

typedef struct AppGui AppGui;
struct AppGui {
	window_t* w_map;
	window_t* w_entity;
	window_t* w_components;
	window_t* w_control;
	gui_world_t* gui_world;
	gui_entity_t* gui_entity;
	gui_components_t* gui_components;
	gui_control_t* gui_control;
	bool auto_layout;
	void (*layout)(AppState*, AppGui*);
};

typedef struct AppSettings {
	char* db_path;
	char* assets_path;
} AppSettings;

ECS_COMPONENT_DECLARE(AppState);
ECS_COMPONENT_DECLARE(AppGui);
ECS_COMPONENT_DECLARE(AppSettings);
ECS_COMPONENT_DECLARE(Sprite);
ECS_COMPONENT_DECLARE(Position);
ECS_COMPONENT_DECLARE(Rotation);
ECS_COMPONENT_DECLARE(Tags);

void register_components(ecs_world_t *world) {
	ECS_COMPONENT_DEFINE(world, AppState);
	ECS_COMPONENT_DEFINE(world, AppGui);
	ECS_COMPONENT_DEFINE(world, AppSettings);
	ECS_COMPONENT_DEFINE(world, Sprite);
	ECS_COMPONENT_DEFINE(world, Position);
	ECS_COMPONENT_DEFINE(world, Rotation);
	ECS_COMPONENT_DEFINE(world, Tags);
}
