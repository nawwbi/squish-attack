/*
* @file: endmenu.c
* @authors: Nikita
*/
#include "cprocessing.h"
#include "game.h"
#include "math.h"
#include "ui.h"
#include "combat.h"
#include "endmenu.h"
#include "constants.h"
#include "audio.h"
#include "levelintro.h"
#include <stdio.h>

CP_Image end_background;
CP_Image end_banner;
CP_Image end_button;

bool end_confirm_quit = false;
bool player_won = false;

float end_menu_fade = 255.0f;

// stores whether the player won or lost
void Set_End_Result(bool won)
{
    player_won = won;
}

void End_Menu_Init(void)
{
	CP_Settings_RectMode(CP_POSITION_CENTER);

	end_background = CP_Image_Load("./Assets/background.png");
	end_banner = CP_Image_Load("./Assets/title-banner1.png");
	end_button = CP_Image_Load("./Assets/game-button.png");

	// confirmation popup starts closed
	end_confirm_quit = false;

    // start fade in
    end_menu_fade = 255.0f;

    // play win or lose music
    Audio_Play_End_Screen(player_won);
}

void End_Menu_Update(void)
{
	CP_Graphics_ClearBackground(CP_Color_Create(200, 200, 200, 255));

	CP_Settings_Tint(CP_Color_Create(0, 0, 0, 100));
	CP_Image_Draw(end_background, 800, 450, 1600, 900, 255);
	CP_Settings_NoTint();

	CP_Image_Draw(end_banner, 800, 450, 1600, 900, 255);

	CP_Settings_Fill(CP_Color_Create(255, 255, 255, 255));
	CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_MIDDLE);

    if (player_won == true)
    {
        CP_Settings_TextSize(60);
        CP_Font_DrawText("Game Complete", 800.0f, 70.0f);
    }
    else
    {
        CP_Settings_TextSize(60);
        CP_Font_DrawText("Game Over", 800.0f, 70.0f);
    }

    // normal buttons only work when confirmation popup is closed
    if (end_confirm_quit == false)
    {
        // display win or lose message
        if (player_won == true)
        {
            CP_Settings_TextSize(100);
            CP_Font_DrawText("You Win!", 800.0f, 260.0f);
        }
        else
        {
            CP_Settings_TextSize(100);
            CP_Font_DrawText("You Lose!", 800.0f, 260.0f);
        }

        CP_Settings_TextSize(40);
        char score_val[50];
        snprintf(score_val, 50, "Score: %d", score);
        CP_Font_DrawText(score_val, 800.0f, 330.0f);

        CP_Settings_TextSize(40);
        char highscore_val[50];
        snprintf(highscore_val, 50, "High Score: %d", highscore);
        CP_Font_DrawText(highscore_val, 800.0f, 370.0f);


        CP_Image_Draw(end_button, 800, 480, 350, 360, 255); // play again button
        CP_Image_Draw(end_button, 800, 600, 350, 360, 255); // quit button

        CP_Settings_TextSize(50);
        CP_Font_DrawText("Play Again", 800.0f, 465.0f);
        CP_Font_DrawText("Quit", 800.0f, 585.0f);
        
        int play_clicked = Is_Area_Clicked(800.0f, 480.0f, 400.0f, 120.0f, CP_Input_GetMouseX(), CP_Input_GetMouseY());

        if (play_clicked == 1)
        {
            Audio_Play_Button_Click();
            CP_Engine_SetNextGameState(Level_Intro_Init, Level_Intro_Update, Level_Intro_Exit);
        }

        int quit_clicked = Is_Area_Clicked(800.0f, 600.0f, 400.0f, 120.0f, CP_Input_GetMouseX(), CP_Input_GetMouseY());

        if (quit_clicked == 1)
        {
            Audio_Play_Button_Click();
            end_confirm_quit = true;
        }
    }

    // confirmation popup
    else
    {
        Draw_Rectangle(CP_Color_Create(0, 0, 0, 220), 800, 450, 600, 300, 0);

        CP_Settings_Fill(CP_Color_Create(255, 255, 255, 255));
        CP_Settings_TextSize(45);
        CP_Font_DrawText("Are you sure you want to quit?", 800.0f, 370.0f);

        // yes and no buttons
        CP_Image_Draw(end_button, 680, 500, 250, 260, 255);
        CP_Image_Draw(end_button, 920, 500, 250, 260, 255);

        CP_Settings_TextSize(40);
        CP_Font_DrawText("Yes", 680.0f, 490.0f);
        CP_Font_DrawText("No", 920.0f, 490.0f);

        int yes_clicked = Is_Area_Clicked(680.0f, 500.0f, 200.0f, 70.0f, CP_Input_GetMouseX(), CP_Input_GetMouseY());

        int no_clicked = Is_Area_Clicked(920.0f, 500.0f, 200.0f, 70.0f, CP_Input_GetMouseX(), CP_Input_GetMouseY());

        // yes closes the application
        if (yes_clicked == 1)
        {
            Audio_Play_Button_Click();
            CP_Engine_Terminate();
        }

        // no closes popup and stays on win screen
        if (no_clicked == 1)
        {
            Audio_Play_Button_Click();
            end_confirm_quit = false;
        }
    }

    // fade in effect
    if (end_menu_fade > 0.0f)
    {
        float dt = CP_System_GetDt();

        end_menu_fade -= 510.0f * dt;

        if (end_menu_fade < 0.0f)
        {
            end_menu_fade = 0.0f;
        }

        CP_Settings_RectMode(CP_POSITION_CENTER);
        Draw_Rectangle(CP_Color_Create(0, 0, 0, (int)end_menu_fade), 800, 450, 1600, 900, 0);
    }
}

void End_Menu_Exit(void)
{

}