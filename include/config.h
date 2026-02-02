#ifndef KANSHI_CONFIG_H
#define KANSHI_CONFIG_H

#include <stdbool.h>
#include <wayland-client.h>

enum kanshi_output_field {
	KANSHI_OUTPUT_ENABLED = 1 << 0,
	KANSHI_OUTPUT_MODE = 1 << 1,
	KANSHI_OUTPUT_POSITION = 1 << 2,
	KANSHI_OUTPUT_SCALE = 1 << 3,
	KANSHI_OUTPUT_TRANSFORM = 1 << 4,
	KANSHI_OUTPUT_ADAPTIVE_SYNC = 1 << 5,
};

struct kanshi_profile_output {
	char *name;
	unsigned int fields; // enum kanshi_output_field
	struct wl_list link;
	bool any_number; // "...output" directive

	bool enabled;
	struct {
		bool preferred;

		int width, height;
		int refresh; // mHz
		bool custom;
	} mode;
	struct {
		int x, y;
	} position;
	float scale;
	enum wl_output_transform transform;
	bool adaptive_sync;
	char *alias;
};

struct kanshi_profile_command {
	struct wl_list link;
	char *command;
};

struct kanshi_profile {
	struct wl_list link;
	char *name;
	bool fallback; // Used when no regular profile matches
	// Wildcard outputs are stored at the end of the list
	struct wl_list outputs;
	struct wl_list commands;
};

struct kanshi_config {
	struct wl_list output_defaults;
	struct wl_list profiles;
};

struct kanshi_config *parse_config(const char *path);
void destroy_config(struct kanshi_config *config);

#endif
