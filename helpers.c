#pragma once

#include <math.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>

#define SPRITES_MAX_COUNT 1000
#define TAGS_MAX_COUNT 100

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

float degrees_to_radians(int degrees) {
	return (float)(degrees * M_PI / 180.0f);
}

int radians_to_degrees(float radians) {
	return lroundf((float)(radians * 180.0f / M_PI));
}
