/*
* @file: debug.h
* @authors: Michelle
*/
#pragma once
#include "cprocessing.h"
#include <stdbool.h>

extern bool debug_mode;

void Debug_Init(void);
void Debug_Update(void);
void Debug_Draw(void);

// true if game runs normally, false if frozen
bool Debug_Should_Update_Game(void);

// call after Game_Per_Round to save a snapshot for frame rewinding
void Debug_Record_Frame(void);

// draws collision circles when debug_mode & hitboxes are on
void Debug_Draw_Collision_Circles(void);

void Debug_Exit();