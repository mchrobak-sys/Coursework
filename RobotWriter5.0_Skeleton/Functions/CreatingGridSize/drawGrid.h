#ifndef DRAWGRID_H // Guards the compiler 
#define DRAWGRID_H

void SendCommands(char *buffer); // This is defined in main, it is also declared in this function so that drawGrid can send g code to the robot 
int drawGrid (float gridSize); // This will draw the grid itself 

#endif