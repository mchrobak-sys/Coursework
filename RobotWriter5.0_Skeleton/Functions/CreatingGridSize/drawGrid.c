#include <stdio.h>
#include "drawGrid.h"

//This function will draw the 2 horizontal lines and 2 vertical lines when the game is starting 
int drawGrid(float gridSize)

{
    float cellSize; //The size of the cell
    int i; // Simple loop counter,used for drawing the stright lines 
    char gCodeHolder[50];// hold a line of gcode before it is sent 

    cellSize = gridSize/3; // Calculates the cell size 


    for (i=1;i<=2;i++) //Runs the loop twice as there are 2 vertical and 2 horizontal lines 
    {
        //This piece of the loop will draw the vertical lines for the grid 
        //moving to the top of the grid putting the pen down and drawing to the bottom 
        //Where once at the bottom the pen will be picked up 

        sprintf(gCodeHolder,"G0 X%f Y0\n",(float)i*cellSize); 
        SendCommands(gCodeHolder);

        sprintf(gCodeHolder,"S1000\n");
        SendCommands(gCodeHolder);

        sprintf(gCodeHolder,"G1 X%f Y%f\n",(float)i*cellSize,-gridSize);
        SendCommands(gCodeHolder);

        sprintf(gCodeHolder,"S0\n"); // picks up the pen once the line is drawn 
        SendCommands(gCodeHolder);

        //This part will draw the horizontal lines in the same manner as the vertical lines 
        sprintf(gCodeHolder,"G0 X0 Y%f\n",-(float)i*cellSize);
        SendCommands(gCodeHolder);

        sprintf(gCodeHolder,"S1000\n");
        SendCommands(gCodeHolder);

        sprintf(gCodeHolder,"G1 X%f Y%f\n",gridSize,-((float)i*cellSize));
        SendCommands(gCodeHolder);

        sprintf(gCodeHolder,"S0\n"); //Picks up the pen once the line is drawn 
        SendCommands(gCodeHolder);

    }
    return 0; // The whole grid has been drawn without a problem 





}