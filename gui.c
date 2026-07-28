#pragma once

#include <stdio.h>

#include <raylib.h>

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"
#include "style_cyber.h"

#include "components.c"
#include "sprites.c"
#include "layout.c"

#if !defined(RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT)
	#define RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT 24
#endif

#if !defined(RAYGUI_WINDOW_CLOSEBUTTON_SIZE)
	#define RAYGUI_WINDOW_CLOSEBUTTON_SIZE 18
#endif

void gui_world(AppState *state, AppGui *gui, Vector2 pos, Vector2 scroll) {
    if (GuiSlider((Rectangle) {
        .x = pos.x + 20 + scroll.x,
        .y = pos.y + RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT + 10 + scroll.y,
        .width = 200,
        .height = 20 },
        "X:", TextFormat("%.0f", state->map->position.x),
        &state->map->position.x, 0.0f, state->map->width)) {
        set_map_position(state, state->map->position.x, state->map->position.y);
    }

    if (GuiSlider((Rectangle) {
        .x = pos.x + 20 + scroll.x,
        .y = pos.y + RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT + 40 + scroll.y,
        .width = 200,
        .height = 20 },
        "Y:", TextFormat("%.0f", state->map->position.y),
        &state->map->position.y, 0.0f, state->map->height)) {
        set_map_position(state, state->map->position.x, state->map->position.y);
    }

    GuiLabel((Rectangle) {
        .x = pos.x + 5 + scroll.x,
        .y = pos.y + RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT + 70 + scroll.y,
        .width = 55,
        .height = 20 }, "NAME:");

    if (GuiTextBox((Rectangle) {
        .x = pos.x + 20 + 35 + scroll.x,
        .y = pos.y + RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT + 70 + scroll.y,
        .width = 165,
        .height = 20 },
        state->map->label, 100, gui->gui_world->label_editing))
        gui->gui_world->label_editing = !gui->gui_world->label_editing;

    GuiLabel((Rectangle) {
        .x = pos.x + 5 + scroll.x,
        .y = pos.y + RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT + 100 + scroll.y,
        .width = 55,
        .height = 20 }, "WIDTH:");

    if (GuiTextBox((Rectangle) {
        .x = pos.x + 20 + 35 + scroll.x,
        .y = pos.y + RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT + 100 + scroll.y,
        .width = 165,
        .height = 20 },
        gui->gui_world->width_text, 8, gui->gui_world->width_editing)) {
        if (gui->gui_world->width_editing) {
            int width = 0;

            sscanf(gui->gui_world->width_text, "%d", &width);
            state->map->width = width < 100 ? 100 : width;
            sprintf(gui->gui_world->width_text, "%.0f", state->map->width);
        }
        
        gui->gui_world->width_editing = !gui->gui_world->width_editing;
    }

    GuiLabel((Rectangle) {
        .x = pos.x + 225 + scroll.x,
        .y = pos.y + RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT + 100 + scroll.y,
        .width = 20,
        .height = 20 }, "PX");

    GuiLabel((Rectangle) {
        .x = pos.x + 5 + scroll.x,
        .y = pos.y + RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT + 130 + scroll.y,
        .width = 55,
        .height = 20 }, "HEIGHT:");

    if (GuiTextBox((Rectangle) {
        .x = pos.x + 20 + 35 + scroll.x,
        .y = pos.y + RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT + 130 + scroll.y,
        .width = 165,
        .height = 20 },
        gui->gui_world->height_text, 8, gui->gui_world->height_editing)) {
        if (gui->gui_world->height_editing) {
            int height = 0;

            sscanf(gui->gui_world->height_text, "%d", &height);
            state->map->height = height < 100 ? 100 : height;
            sprintf(gui->gui_world->height_text, "%.0f", state->map->height);
        }
        
        gui->gui_world->height_editing = !gui->gui_world->height_editing;
    }
    
    GuiLabel((Rectangle) {
        .x = pos.x + 225 + scroll.x,
        .y = pos.y + RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT + 130 + scroll.y,
        .width = 20,
        .height = 20 }, "PX");

    if (GuiButton((Rectangle) {
        .x = pos.x + 10 + scroll.x,
        .y = pos.y + RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT + 170 + scroll.y,
        .width = 50,
        .height = 20 }, "SAVE")) {
        state->actions |= SaveWorld;
    }

    if (GuiButton((Rectangle) {
        .x = pos.x + 70 + scroll.x,
        .y = pos.y + RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT + 170 + scroll.y,
        .width = 90,
        .height = 20 }, "CREATE NEW")) {
        state->message = WorldCreating;
    }

    if (GuiButton((Rectangle) {
        .x = pos.x + 170 + scroll.x,
        .y = pos.y + RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT + 170 + scroll.y,
        .width = 100,
        .height = 20 }, "CLEAR WORLD")) {
        state->message = WorldClearing;
    }
}

void gui_entity(AppState *state, AppGui *gui, Vector2 pos, Vector2 scroll) {
    sprite_t *sprite = get_adding_sprite(gui);

    float x = pos.x + 5 + scroll.x;
    float y = pos.y + RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT + 100 + scroll.y;
    float width = sprite->texture.width > 265.0f ? 265.0f : sprite->texture.width;
    float height = sprite->texture.height > 265.0f ? 265.0f : sprite->texture.height;
    
    DrawTexturePro(sprite->texture,
        (Rectangle) { .x = 0.0f, .y = 0.0f, .width = sprite->texture.width, .height = sprite->texture.height },
        (Rectangle) { .x = x + width / 2.0f, .y = y + width / 2.0f, .width = width, .height = height },
        (Vector2)   { .x = width / 2.0f - (265.0f - width) / 2.0f, .y = height / 2.0f - (265.0f - height) / 2.0f },
        0.0f, WHITE);

    GuiLabel((Rectangle) {
        .x = pos.x + 55 + scroll.x,
        .y = pos.y + RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT + 375 + scroll.y,
        .width = 100,
        .height = 20 }, TextFormat("WIDTH: %d", sprite->texture.width));
    
    GuiLabel((Rectangle) {
        .x = pos.x + 150 + scroll.x,
        .y = pos.y + RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT + 375 + scroll.y,
        .width = 100,
        .height = 20 }, TextFormat("HEIGHT: %d", sprite->texture.height));

    if (GuiCheckBox((Rectangle) {
        .x = pos.x + 5 + scroll.x,
        .y = pos.y + RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT + 10 + scroll.y,
        .width = 20,
        .height = 20 },
        "ADDING SPRITE:",
        &gui->gui_entity->adding)) {
        if (state->mode == Editing) state->activity.active_entity = 0;
        state->mode = gui->gui_entity->adding ? Adding : Silent;
    }

    GuiLabel((Rectangle) {
        .x = pos.x + 5 + scroll.x,
        .y = pos.y + RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT + 40 + scroll.y,
        .width = 70,
        .height = 20 }, "KEYWORD:");

    if (GuiTextBox((Rectangle) {
        .x = pos.x + 20 + 50 + scroll.x,
        .y = pos.y + RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT + 40 + scroll.y,
        .width = 170,
        .height = 20 },
        gui->gui_entity->keyword, 10, gui->gui_entity->keyword_editing)) {
        gui->gui_entity->keyword_editing = !gui->gui_entity->keyword_editing;
    	gui->gui_entity->filtered_count = filter_str(
    		(char**)sprite_keys,
    		gui->gui_entity->filtered_sprite_keys,
    		gui->gui_entity->keyword,
    		sprites_count());
        // After recreating drop down list we need to point to the first item.
        gui->gui_entity->sprite_index = 0;
    }

    if (GuiDropdownBox((Rectangle) {
        .x = pos.x + 5 + scroll.x,
        .y = pos.y + RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT + 70 + scroll.y,
        .width = 265,
        .height = 20 },
        TextJoin(gui->gui_entity->filtered_count ? (char**)gui->gui_entity->filtered_sprite_keys : sprite_keys,
                 gui->gui_entity->filtered_count ? gui->gui_entity->filtered_count : sprites_count(), ";"),
        &gui->gui_entity->sprite_index, gui->gui_entity->sprite_editing)) {
        gui->gui_entity->sprite_editing = !gui->gui_entity->sprite_editing;
    }
}

void gui_components(AppState *state, AppGui *gui, Vector2 pos, Vector2 scroll) {
    GuiLabel((Rectangle) {
        .x = pos.x + 5 + scroll.x,
        .y = pos.y + RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT + 10 + scroll.y,
        .width = 55,
        .height = 20 }, "POS. X:");

    if (GuiTextBox((Rectangle) {
        .x = pos.x + 20 + 55 + scroll.x,
        .y = pos.y + RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT + 10 + scroll.y,
        .width = 145,
        .height = 20 },
        gui->gui_components->x_text, 8, gui->gui_components->x_editing)) {
        if (gui->gui_components->x_editing) {
            int x;

            sscanf(gui->gui_components->x_text, "%d", &x);
            x = x > state->map->width ? (int)state->map->width : (x < 0 ? 0 : x);
            sprintf(gui->gui_components->x_text, "%d", x);

            if (state->activity.active_entity) state->actions |= EditEntity;
        }
        
        gui->gui_components->x_editing = !gui->gui_components->x_editing;
    }

    GuiLabel((Rectangle) {
        .x = pos.x + 225 + scroll.x,
        .y = pos.y + RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT + 10 + scroll.y,
        .width = 20,
        .height = 20 }, "PX");

    GuiLabel((Rectangle) {
        .x = pos.x + 5 + scroll.x,
        .y = pos.y + RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT + 40 + scroll.y,
        .width = 55,
        .height = 20 }, "POS. Y:");

    if (GuiTextBox((Rectangle) {
        .x = pos.x + 20 + 55 + scroll.x,
        .y = pos.y + RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT + 40 + scroll.y,
        .width = 145,
        .height = 20 },
        gui->gui_components->y_text, 8, gui->gui_components->y_editing)) {
        if (gui->gui_components->y_editing) {
            int y;

            sscanf(gui->gui_components->y_text, "%d", &y);
            y = y > state->map->height ? (int)state->map->height : (y < 0 ? 0 : y);
            sprintf(gui->gui_components->y_text, "%d", y);

            if (state->activity.active_entity) state->actions |= EditEntity;
        }
        
        gui->gui_components->y_editing = !gui->gui_components->y_editing;
    }

    GuiLabel((Rectangle) {
        .x = pos.x + 225 + scroll.x,
        .y = pos.y + RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT + 40 + scroll.y,
        .width = 20,
        .height = 20 }, "PX");

    GuiLabel((Rectangle) {
        .x = pos.x + 5 + scroll.x,
        .y = pos.y + RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT + 70 + scroll.y,
        .width = 75,
        .height = 20 }, "ROTATION:");

    if (GuiTextBox((Rectangle) {
        .x = pos.x + 20 + 55 + scroll.x,
        .y = pos.y + RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT + 70 + scroll.y,
        .width = 145,
        .height = 20 },
        gui->gui_components->angle_text, 4, gui->gui_components->angle_editing)) {
        if (gui->gui_components->angle_editing) {
            int angle;

            sscanf(gui->gui_components->angle_text, "%d", &angle);
            angle = angle > 360 ? 360 : (angle < 0 ? 0 : angle);
            sprintf(gui->gui_components->angle_text, "%d", angle);

            if (state->activity.active_entity) state->actions |= EditEntity;
        }
        
        gui->gui_components->angle_editing = !gui->gui_components->angle_editing;
    }

    GuiLabel((Rectangle) {
        .x = pos.x + 225 + scroll.x,
        .y = pos.y + RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT + 70 + scroll.y,
        .width = 25,
        .height = 20 }, "DEG");

    for (size_t i = 0; i < gui->gui_components->tags_count; ++i) {
        if (GuiCheckBox((Rectangle) {
            .x = pos.x + 5 + scroll.x,
            .y = pos.y + RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT + 100 + (30 * i) + scroll.y,
            .width = 20,
            .height = 20 },
            TextToUpper(gui->gui_components->tag_names[i]),
            &gui->gui_components->tag_values[i])) {
            if (state->activity.active_entity) state->actions |= EditEntity;
        }
    }
}

void gui_control(AppState *state, AppGui *gui, Vector2 pos, Vector2 scroll) {
    GuiLabel((Rectangle) {
        .x = pos.x + 5 + scroll.x,
        .y = pos.y + RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT + 10 + scroll.y,
        .width = 250,
        .height = 20 }, TextFormat("MOUSE X: %.0f", state->map->position.x + state->mouse.x));
    
    GuiLabel((Rectangle) {
        .x = pos.x + 5 + scroll.x,
        .y = pos.y + RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT + 40 + scroll.y,
        .width = 250,
        .height = 20 }, TextFormat("MOUSE Y: %.0f", state->map->position.y + state->mouse.y));
    
    if (GuiCheckBox((Rectangle) {
        .x = pos.x + 5 + scroll.x,
        .y = pos.y + RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT + 70 + scroll.y,
        .width = 20,
        .height = 20 },
        "AUTO LAYOUT",
        &gui->auto_layout)) {
        if (gui->auto_layout) gui->layout(state, gui);
    }

    if (GuiButton((Rectangle) {
        .x = pos.x + 5 + scroll.x,
        .y = pos.y + RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT + 130 + scroll.y,
        .width = 125,
        .height = 20 }, "LOAD WORLD")) {
        /* We need prevent drop down selection clicks handling. */
        if (!gui->gui_control->worlds_editing) state->message = WorldLoading;
    }

    if (GuiButton((Rectangle) {
        .x = pos.x + 145 + scroll.x,
        .y = pos.y + RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT + 130 + scroll.y,
        .width = 125,
        .height = 20 }, "DELETE WORLD")) {
        /* We need prevent drop down selection clicks handling. */
        if (!gui->gui_control->worlds_editing) state->actions |= DeleteWorld;
    }

    if (GuiDropdownBox((Rectangle) {
        .x = pos.x + 5 + scroll.x,
        .y = pos.y + RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT + 100 + scroll.y,
        .width = 265,
        .height = 20 },
        gui->gui_control->worlds_count
            ? TextJoin((char**)gui->gui_control->world_labels, gui->gui_control->worlds_count, ";")
            : "",
        &gui->gui_control->world_index, gui->gui_control->worlds_editing)) {
        gui->gui_control->worlds_editing = !gui->gui_control->worlds_editing;
    }
}

void gui_window(AppState *state, AppGui *gui, window_t *win, void (*draw_content)(AppState*, AppGui*, Vector2, Vector2),
    Vector2 content_size, const char* title) {

	int close_title_size_delta_half = (RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT - RAYGUI_WINDOW_CLOSEBUTTON_SIZE) / 2;
	Vector2 *position = &win->position;
	Vector2 *size     = &win->size;
	Vector2 *scroll   = &win->scroll;
	bool *minimized   = &win->minimized;
	bool *moving      = &win->moving;
	bool *resizing    = &win->resizing;

    // Window movement and resize input and collision check.
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && !*moving && !*resizing) {
        Vector2 mouse_position = GetMousePosition();

        Rectangle title_collision_rect = {
            .x = position->x,
            .y = position->y,
            .width = size->x - (RAYGUI_WINDOW_CLOSEBUTTON_SIZE + close_title_size_delta_half),
            .height = RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT };
        
        Rectangle resize_collision_rect = {
            .x = position->x + size->x - 20,
            .y = position->y + size->y - 20,
            .width = 20,
            .height = 20 };

        if (CheckCollisionPointRec(mouse_position, title_collision_rect)) *moving = true;
        else if(!*minimized && CheckCollisionPointRec(mouse_position, resize_collision_rect)) *resizing = true;
    }

    // Window movement and resize update.
    if (*moving) {
        Vector2 mouse_delta = GetMouseDelta();
        position->x += mouse_delta.x;
        position->y += mouse_delta.y;

        if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
            *moving = false;

            // Clamp window position keep it inside the application area.
            if (position->x < 0) position->x = 0;
            else if (position->x > GetScreenWidth() - size->x) position->x = GetScreenWidth() - size->x;
            if (position->y < 0) position->y = 0;
            else if(position->y > GetScreenHeight()) position->y = GetScreenHeight() - RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT;
        }
    } else if (*resizing) {
        Vector2 mouse = GetMousePosition();

        if (mouse.x > position->x) size->x = mouse.x - position->x;
        if (mouse.y > position->y) size->y = mouse.y - position->y;

        // Clamp window size to an arbitrary minimum value and the window size as the maximum.
        if (size->x < 100) size->x = 100;
        else if (size->x > GetScreenWidth()) size->x = GetScreenWidth();
        if (size->y < 100) size->y = 100;
        else if (size->y > GetScreenHeight()) size->y = GetScreenHeight();

        if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) *resizing = false;
    }

    // Window and content drawing with scissor and scroll area.
    if (*minimized) {
        GuiStatusBar((Rectangle) {
            .x = position->x,
            .y = position->y,
            .width = size->x,
            .height = RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT
        }, title);

        if (GuiButton((Rectangle) {
            .x = position->x + size->x - RAYGUI_WINDOW_CLOSEBUTTON_SIZE - close_title_size_delta_half,
            .y = position->y + close_title_size_delta_half,
            .width = RAYGUI_WINDOW_CLOSEBUTTON_SIZE,
            .height = RAYGUI_WINDOW_CLOSEBUTTON_SIZE
        }, "#120#")) {
            *minimized = false;
        }
    } else {
        *minimized = GuiWindowBox((Rectangle) {
            .x = position->x,
            .y = position->y,
            .width = size->x,
            .height = size->y
        }, title);

        // Scissor and draw content within a scroll panel.
        if (draw_content != NULL) {
            Rectangle scissor = { 0 };
            
            GuiScrollPanel((Rectangle) {
                .x = position->x,
                .y = position->y + RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT,
                .width = size->x,
                .height = size->y - RAYGUI_WINDOWBOX_STATUSBAR_HEIGHT
            }, NULL, (Rectangle) {
                .x = position->x,
                .y = position->y,
                .width = content_size.x,
                .height = content_size.y
            }, scroll, &scissor);

            bool require_scissor = size->x < content_size.x || size->y < content_size.y;

            if (require_scissor) BeginScissorMode(scissor.x, scissor.y, scissor.width, scissor.height);

            draw_content(state, gui, *position, *scroll);

            if (require_scissor) EndScissorMode();
        }

        // Draw the resize button/icon.
        GuiDrawIcon(71, position->x + size->x - 20, position->y + size->y - 20, 1, WHITE);
    }
}

void gui_draw(AppState *state, AppGui *gui) {
	if (state->screen == EditingWorld) {
		gui_window(state, gui, gui->w_map, gui_world, (Vector2) { .x = 270, .y = 210 },
		    GuiIconText(ICON_BOX_GRID, "WORLD"));
		gui_window(state, gui, gui->w_components, gui_components,
		    (Vector2) { .x = 270, .y = 110 + gui->gui_components->tags_count * 30 },
		    GuiIconText(ICON_GEAR_BIG, "COMPONENTS"));
		gui_window(state, gui, gui->w_control, gui_control, (Vector2) { .x = 270, .y = 170 },
		    GuiIconText(ICON_CPU, "CONTROL"));
		/* We need to draw entity window last because sprite drop down should be visible. */
		/* In the other case it is overlapped by nearby placed windows.                   */
		gui_window(state, gui, gui->w_entity, gui_entity, (Vector2) { .x = 270, .y = 410 },
		    GuiIconText(ICON_PLAYER, "ENTITY"));

		if (state->message == WorldLabelExists) {
            int result;

            GuiMessageBox((Rectangle) {
                .x = GetScreenWidth() / 2.0f - 125.0f, .y = GetScreenHeight() / 2.0f - 65.0f,
                .width = 250.0f, .height = 130.0f },
                GuiIconText(ICON_INFO_BOX, "WORLD SAVING"),
                "The world was not saved.\nLabel already exists.", "Ok", &result);
            
            if (result == 0 || result == 1) state->message = None;
		}

		if (state->message == WorldSaved) {
            int result;

            GuiMessageBox((Rectangle) {
                .x = GetScreenWidth() / 2.0f - 150.0f, .y = GetScreenHeight() / 2.0f - 50.0f,
                .width = 300.0f, .height = 100.0f },
                GuiIconText(ICON_INFO_BOX, "WORLD SAVING"),
                "The world has been saved successfully.", "Ok", &result);
            
            if (result == 0 || result == 1) state->message = None;
		}

		if (state->message == WorldDeleted) {
            int result;

            GuiMessageBox((Rectangle) {
                .x = GetScreenWidth() / 2.0f - 150.0f, .y = GetScreenHeight() / 2.0f - 50.0f,
                .width = 300.0f, .height = 100.0f },
                GuiIconText(ICON_INFO_BOX, "WORLD DELETING"),
                "The world has been deleted successfully.", "Ok", &result);
            
            if (result == 0 || result == 1) state->message = None;
		}

		if (state->message == WorldLoaded) {
            int result;

            GuiMessageBox((Rectangle) {
                .x = GetScreenWidth() / 2.0f - 150.0f, .y = GetScreenHeight() / 2.0f - 50.0f,
                .width = 300.0f, .height = 100.0f },
                GuiIconText(ICON_INFO_BOX, "WORLD LOADING"),
                "The world has been loaded successfully.", "Ok", &result);
            
            if (result == 0 || result == 1) state->message = None;
		}

		if (state->message == WorldClearing) {
            int result;

            GuiMessageBox((Rectangle) {
                .x = GetScreenWidth() / 2.0f - 200.0f, .y = GetScreenHeight() / 2.0f - 80.0f,
                .width = 400.0f, .height = 160.0f },
                GuiIconText(ICON_INFO_BOX, "WORLD CLEARING"),
                "Do you really want to clean up the world?\n"
                "All unsaved changes will be lost. This operation\n"
                " does not affect the world data stored in the database.", "Yes;No", &result);

            if (result >= 0) {
                state->message = None;
                if (result == 1) state->actions |= ClearWorld;
            }
		}

		if (state->message == WorldCreating) {
            int result;

            GuiMessageBox((Rectangle) {
                .x = GetScreenWidth() / 2.0f - 200.0f, .y = GetScreenHeight() / 2.0f - 80.0f,
                .width = 400.0f, .height = 160.0f },
                GuiIconText(ICON_INFO_BOX, "NEW WORLD CREATING"),
                "Do you really want to create new world?\n"
                "All unsaved changes will be lost. This operation\n"
                " does not affect the world data stored in the database.", "Yes;No", &result);

            if (result >= 0) {
                state->message = None;
                if (result == 1) state->actions |= CreateWorld;
            }
		}

		if (state->message == WorldLoading) {
            int result;

            GuiMessageBox((Rectangle) {
                .x = GetScreenWidth() / 2.0f - 200.0f, .y = GetScreenHeight() / 2.0f - 65.0f,
                .width = 400.0f, .height = 130.0f },
                GuiIconText(ICON_INFO_BOX, "WORLD LOADING"),
                "Do you really want to load the world?\n"
                "All unsaved changes in the current world will be lost.", "Yes;No", &result);

            if (result >= 0) {
                state->message = None;
                if (result == 1) state->actions |= LoadWorld;
            }
		}
	}
}
