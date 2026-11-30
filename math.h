/*
* @file: math.h
* @authors: Nabilah
*/
#pragma once
#include <stdbool.h>

int Is_Area_Clicked(float area_center_x, float area_center_y, float area_width, float area_height, float click_x, float click_y);
bool Are_Circles_Intersecting(float c1_x, float c1_y, float r1, float c2_x, float c2_y, float r2);