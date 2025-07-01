#pragma once

#include <math.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>

#define SPRITES_MAX_COUNT 1000
#define TAGS_MAX_COUNT 100
#define WORLDS_MAX_COUNT 1000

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

double degrees_to_radians(int degrees) {
	return degrees * M_PI / 180.0;
}

int radians_to_degrees(double radians) {
	return lround(radians * 180.0 / M_PI);
}

int str_index(size_t length, char *array[length], char *str) {
	for (size_t i = 0; i < length; ++i) {
		if (strcmp(array[i], str) == 0) return (int)i;
	}

	return -1;
}
