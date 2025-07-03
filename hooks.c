#pragma once

#include <flecs.h>

#include "components.c"

ECS_DTOR(Tags, ptr, {
	ecs_os_free(ptr->values);
});

void register_hooks(ecs_world_t *world) {
	ecs_set_hooks(world, Tags, {
		.dtor = ecs_dtor(Tags)
	});
}
