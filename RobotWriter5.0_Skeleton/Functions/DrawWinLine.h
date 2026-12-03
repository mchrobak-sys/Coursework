#ifndef DRAWWINLINE_H
#define DRAWWINLINE_H

void SendCommands(char *buffer); // This is defined in main, can send g code to the robot 

int drawWinLine(int startRow,int startCol,int endRow,int endCol,float gridSize); //draws the line through the winners shapes 

#endif