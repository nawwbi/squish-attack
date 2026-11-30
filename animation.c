/*
* @file: animation.c
* @authors: Nabilah
*/
#include "cprocessing.h"
#include "constants.h"
#include <stdbool.h>

static int frame = 0;
static float timer = 0.0f;
const float FRAME_DURATION = 0.50f;   // seconds per frame
const int FRAME_COUNT = 3;

static int skill_animation_frame_count = 0;
static bool is_spaceship_animation_active = false;
static bool is_meteorite_animation_active = false;
static bool is_bubble_animation_active = false;
static float skill_timer = 0.0f;
const float SKILL_FRAME_DURATION = 0.30f;
const int SKILL_ANIMATION_FRAMES = 3;

static float meteorite_movement_timer = 0.0f;
const float METEORITE_MOVEMENT_DURATION = 0.60f;

void Character_Animation(CP_Image sprite, bool is_player, bool top, float x) {

    int image_width = CP_Image_GetWidth(sprite);
    int image_height = CP_Image_GetHeight(sprite);

    timer += CP_System_GetDt();
    if (timer >= FRAME_DURATION) {
        timer -= FRAME_DURATION;
        frame = (frame + 1) % FRAME_COUNT;
    }

    float frame_width = image_width / (float)FRAME_COUNT;

    CP_Image_DrawSubImage(
        sprite,
        x,
        (is_player) ? PLAYER_Y_AXIS : ENEMY_Y_AXIS,   // where to draw
        (is_player) ? 180.0f : 220.0f,
        (is_player) ? 220.0f : 150.0f,                       // size on screen
        frame * frame_width, 
        ((top) ? 0 : image_height) / 2.0f,          // top-left of the source frame (u0, v0)
        (frame + 1) * frame_width,       // right edge of the source frame (u1)
        image_height / ((top) ? 2.0f : 1.0f),                    // bottom edge (v1)
        255
    );
}

void Spaceship_Animation(CP_Image sprite) {

    if (!is_spaceship_animation_active) {
        return;
    }

    float image_width = (float)CP_Image_GetWidth(sprite);
    float image_height = (float)CP_Image_GetHeight(sprite);

    float frame_width = image_width / (float)FRAME_COUNT;

    CP_Image_DrawSubImage(
        sprite,
        ENEMY_X_AXIS,
        ENEMY_Y_AXIS - 150,   // where to draw
        380,
        470,                       // size on screen
        frame * frame_width,
        0,          // top-left of the source frame (u0, v0)
        (frame + 1) * frame_width,       // right edge of the source frame (u1)
        image_height,                    // bottom edge (v1)
        225
    );

    skill_timer += CP_System_GetDt();
    if (skill_timer >= SKILL_FRAME_DURATION) {
        skill_timer -= SKILL_FRAME_DURATION;
    skill_animation_frame_count++;

    if (skill_animation_frame_count > SKILL_ANIMATION_FRAMES) {
        is_spaceship_animation_active = false;
        skill_animation_frame_count = 0;
        frame = 0;
            skill_timer = 0.0f;
    } else {
            frame = skill_animation_frame_count % FRAME_COUNT;
        }
    }
}

void Trigger_Spaceship_Animation(void) {
    if (!is_spaceship_animation_active) {
        is_spaceship_animation_active = true;
        skill_animation_frame_count = 0;
        frame = 0;
    }
}

void Meteorite_Animation(CP_Image sprite) {

    if (!is_meteorite_animation_active) {
        return;
    }

    float image_width = (float)CP_Image_GetWidth(sprite);
    float image_height = (float)CP_Image_GetHeight(sprite);

    float frame_width = image_width / (float)FRAME_COUNT;
    float movement_progress = meteorite_movement_timer / METEORITE_MOVEMENT_DURATION;
    if (movement_progress > 1.0f) movement_progress = 1.0f;

    float start_x = PLAYER_X_AXIS;
    float start_y = PLAYER_Y_AXIS;
    float end_x = ENEMY_X_AXIS;
    float end_y = ENEMY_Y_AXIS;

    float current_x = start_x + (end_x - start_x) * movement_progress;
    float current_y = start_y + (end_y - start_y) * movement_progress;

    CP_Image_DrawSubImage(
        sprite,
        current_x,
        current_y,   // where to draw (interpolated position)
        200,
        150,                       // size on screen
        frame * frame_width,
        0,          // top-left of the source frame (u0, v0)
        (frame + 1) * frame_width,       // right edge of the source frame (u1)
        image_height,                    // bottom edge (v1)
        225
    );

    meteorite_movement_timer += CP_System_GetDt();
    skill_timer += CP_System_GetDt();
    if (skill_timer >= SKILL_FRAME_DURATION) {
        skill_timer -= SKILL_FRAME_DURATION;
        skill_animation_frame_count++;

        if (skill_animation_frame_count > SKILL_ANIMATION_FRAMES) {
            is_meteorite_animation_active = false;
            skill_animation_frame_count = 0;
            frame = 0;
            skill_timer = 0.0f;
            meteorite_movement_timer = 0.0f;
        }
        else {
            frame = skill_animation_frame_count % FRAME_COUNT;
        }
    }
}

void Trigger_Meteorite_Animation(void) {
    if (!is_meteorite_animation_active) {
        is_meteorite_animation_active = true;
        skill_animation_frame_count = 0;
        frame = 0;
        meteorite_movement_timer = 0.0f;
    }
}

void Bubble_Animation(CP_Image sprite) {

    if (!is_bubble_animation_active) {
        return;
    }

    float image_width = (float)CP_Image_GetWidth(sprite);
    float image_height = (float)CP_Image_GetHeight(sprite);

    float frame_width = image_width / (float)FRAME_COUNT;

    CP_Image_DrawSubImage(
        sprite,
        PLAYER_X_AXIS,
        PLAYER_Y_AXIS,   // where to draw
        300,
        300,                       // size on screen
        frame * frame_width,
        0,          // top-left of the source frame (u0, v0)
        (frame + 1) * frame_width,       // right edge of the source frame (u1)
        image_height,                    // bottom edge (v1)
        225
    );

    skill_timer += CP_System_GetDt();
    if (skill_timer >= SKILL_FRAME_DURATION) {
        skill_timer -= SKILL_FRAME_DURATION;
        frame = (frame + 1) % FRAME_COUNT;
    }
}

void Trigger_Bubble_Animation(void) {
    if (!is_bubble_animation_active) {
        is_bubble_animation_active = true;
        skill_animation_frame_count = 0;
        frame = 0;
        skill_timer = 0.0f;
    }
}

void End_Bubble_Animation(void) {
    is_bubble_animation_active = false;
    skill_animation_frame_count = 0;
    frame = 0;
    skill_timer = 0.0f;
}

bool Is_Bubble_Animation_Active(void) {
    return is_bubble_animation_active;
}