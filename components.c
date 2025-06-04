#pragma once

#include <stdint.h>

#include <raylib.h>
#include <flecs.h>

typedef enum Action : uint_fast64_t {
	Nothing =		0b0000000000000000000000000000000000000000000000000000000000000000,
	FullscreenOn =	0b0000000000000000000000000000000000000000000000000000000000000001,
	FullscreenOff =	0b0000000000000000000000000000000000000000000000000000000000000010
} Action;

typedef enum AppScreen {
	Menu,
	EditingWorld,
	EditingCollisions
} AppScreen;

typedef struct Position {
	int x;
	int y;
} Position;

typedef struct Rotation {
	float angle;
} Rotation;

typedef struct Sprite {
	char* key;
} Sprite;

typedef struct AppState {
	Camera2D *camera;
	AppScreen screen;
	Action actions;
	Vector2 position;
	bool fullscren;
} AppState;

typedef struct window_t {
	Vector2 position;
	Vector2 size;
	Vector2 scroll;
	bool minimized;
	bool moving;
	bool resizing;
} window_t;

typedef struct AppGui {
	window_t* w_map;
	window_t* w_properties;
	window_t* w_control;
} AppGui;

ECS_COMPONENT_DECLARE(AppState);
ECS_COMPONENT_DECLARE(AppGui);
ECS_COMPONENT_DECLARE(Sprite);
ECS_COMPONENT_DECLARE(Position);
ECS_COMPONENT_DECLARE(Rotation);

ECS_TAG_DECLARE(Player);
ECS_TAG_DECLARE(Asteroid);
ECS_TAG_DECLARE(Enemy);

void register_components(ecs_world_t *world) {
	ECS_COMPONENT_DEFINE(world, AppState);
	ECS_COMPONENT_DEFINE(world, AppGui);
	ECS_COMPONENT_DEFINE(world, Sprite);
	ECS_COMPONENT_DEFINE(world, Position);
	ECS_COMPONENT_DEFINE(world, Rotation);

	ECS_TAG_DEFINE(world, Player);
	ECS_TAG_DEFINE(world, Asteroid);
	ECS_TAG_DEFINE(world, Enemy);
}
