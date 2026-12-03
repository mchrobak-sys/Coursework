#include <stdio.h>
#include "DrawWinLine.h" //prototype 

//This function draws the winning line from the centre of the first winning cell 
//It will pass through all 3 shapes 

int drawWinLine(int startRow, int startCol, int endRow, int endCol,float gridSize)

{
    float cellSize; //width and height of a cell 
    float startX, startY; //centre of the first winnning cell 
    float endX, endY; // centre of last winning cell 
    char gCodeHolder[50];// holds the line of g code before its sent to the robot 

//This is th same calculation as in newOriginX and Y in drawShape, half a cell is added to reach the centre of the cell 

    cellSize= gridSize/3;

    startX = (float)(startCol-1)*cellSize +cellSize/2; //Centre of the first winning cell X

    startY = -gridSize + (float)(startRow-1)*cellSize +cellSize/2; //centre of the first winning cell Y

    endX = (float)(endCol-1)*cellSize +cellSize/2; //Centre of last winning cell X 

    endY = -gridSize +(float)(endRow-1)*cellSize +cellSize/2; //Centre of last winning cell Y

    sprintf(gCodeHolder, "G0 X%f Y%f\n",startX,startY); // moves to the centre of the first winning cell
    SendCommands(gCodeHolder);

    sprintf(gCodeHolder,"S1000\n");
    SendCommands(gCodeHolder);

    sprintf(gCodeHolder,"G1 X%f Y%f\n",endX,endY); //These 2 lines combine to draw a staright line between last and first winning shape 
    SendCommands(gCodeHolder);

    sprintf(gCodeHolder,"S0\n");
    SendCommands(gCodeHolder);

    return 0;
}
