#pragma once

#include <stddef.h>
#include <string.h>
#include <stdio.h>

#define SPRITES_MAX_COUNT 1000

const int DISPLAY_WIDTH = 800;
const int DISPLAY_HEIGHT = 800;

size_t filter_str(char** source, char** dest, char const* keyword, size_t count) {
	size_t found = 0;

	for (size_t i = 0; i < count; ++i) {
		if (strstr(source[i], keyword)) {
			dest[found++] = source[i];
		}
	}

	return found;
}
