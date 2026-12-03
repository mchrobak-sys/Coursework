#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
#include "rs232.h"
#include "serial.h"
#include "Functions/ConvertingToGcode/ConvertingToGcode.h"//Converts the shape into g-code 
#include "Functions/CreatingGridSize/CreatingGridSize.h" //asks the user for grid input 
#include "Functions/CreatingGridSize/drawGrid.h"//draws the 2 vertical and 2 horizontal lines 
#include "Functions/CheckingWinner/CheckingWinner.h"//checks for 3 shaapes in a row 
#include "Functions/ChoosingShapes.h"// Allows the player to chose a shape 
#include "Functions/GettingMove.h"// gets the users co ordinates and checks if its empty
#include "Functions/drawWinLine.h" //draws a line through the winning shapes, starting from the centre of the shape 

#define bdrate 115200               /* 115200 baud */

void SendCommands (char *buffer );


//Failures 
// -1 = The shape file could not be opened 
// -2 = The first line could not be read 
// -3 = The name of the shape and the number of points could not be read 
// -4 = The x,y,z points could not be read 
// -5 = There is not enough memory allocated for the shapesList 
// -6 = There is not enough memory allocated for pointsList 
// -9 = The user inputted a value outside the 1-3 range or grid size outside of the 30<=x<=100

int main()
{
  
    char buffer[100];
    struct Shapes allShapes; // holds every shapoe read from the shapes file where its stored in the dynamic memeory 
    int result;// Holds the error code from the shapes file 
    int player; // This will keep track of which players turn it is  
    int playerShape[2]; // This will hold and keep the number each player has chosen 
    int positionTracker[3][3] = {0}; //This will keep track of what positions have been played an innitially all cells will be set to zero 
    int turn;// This will count the turns up to 9  
    int row, col; //These are the rows and columns of the grid which specify the cells 
    float gridHeight,gridWidth; // This is the height and width of the grid 
    int winner = 0; // At the start there is no winner hence 0 
    int winStartRow, winStartCol;// The first cell of the winning line 
    int winEndRow, winEndCol;// The last cell of the winning line 

    // If we cannot open the port then give up immediatly
    if ( CanRS232PortBeOpened() == -1 )
    {
        printf ("\nUnable to open the COM port (specified in serial.h) ");
        exit (0);
    }

    // Time to wake up the robot
    printf ("\nAbout to wake up the robot\n");

    // We do this by sending a new-line
    sprintf (buffer, "\n");
    // printf ("Buffer to send: %s", buffer); // For diagnostic purposes only, normally comment out
    PrintBuffer (&buffer[0]);
    Sleep(100);

    // This is a special case - we wait  until we see a dollar ($)
    WaitForDollar();

    printf ("\nThe robot is now ready to draw\n");

    //These commands get the robot into 'ready to draw mode' and need to be sent before any writing commands
    sprintf (buffer, "G1 X0 Y0 F1000\n");
    SendCommands(buffer);
    sprintf (buffer, "M3\n");
    SendCommands(buffer);
    sprintf (buffer, "S0\n");
    SendCommands(buffer);

    
    
    result = readShapesFile(&allShapes); //reading the shapes file to dynamic memory 

    if (result != 0) //Checks if the shapes file was read correctly 
        {
            printf("The shapes were not read %d\n",result);
            CloseRS232Port();  // closes COM port if there is an error with the reading the shapes file 
            return result; // catches the error code and shows it 

        }

    chooseShapes(&allShapes,playerShape);// Displays the shapes and lets the players chose
   
    getCreatingGridSize(&gridHeight,&gridWidth); // Gets the grid size from the user 

    drawGrid(gridWidth); // draws the 2 vertical and 2 horizontal lines 

    player =1; // The starting player. Who ever is player 1 will always start 


    //In this section of code the game is played. Where the player inputs the co-ordinates of 
    //their chosen cells. Then the other player is asked. There are checks in place to make sure 
    //the co-orindates are 'real' and each player chooses an empty cell. If these errors occur 
    //The users will be asked again to input a correct value.This will continue until 9 moves have been made.
    for (turn =1;turn<=9 && winner == 0 ;turn++) //max of 9 turns as there is only 9 cells 
    {
       getMove(positionTracker,player,&row,&col); //Asks the current player to pick a cell 


        //This part of code is still in the for loop, so it will also be excecuted with the code above 
        //In this section drawing the shape in the chosen shape and then switching the player occurs 
        drawShape(&allShapes.shapesList[playerShape[player-1]-1],row,col,gridWidth); // draws the chosen shae

        //Checks if the move makes 3 in a row, if it is the first and last cell of the line is filled in 
        winner =checkWinner(positionTracker,&winStartRow,&winStartCol,&winEndRow,&winEndCol); // check winner will fill in the last and first cells 

        if(winner!=0)
        {
            //A player won so a line is drawn through the 3 shapes and the result is printed to the screen
            drawWinLine(winStartRow,winStartCol,winEndRow,winEndCol,gridWidth);
            printf("\nPlayer %d has won!\n",winner);
        }
        if(player ==1) // Switches the player. If its player 1's turn
        {
            player =2;
        }
        else
        {
            player = 1;
        }
    }
        if(winner == 0) //Checks is a winner has been found, if not, its a draw 
        {
            printf("\nThe game is a draw\n"); 
        }

    sprintf(buffer, "S0\n"); // Once the game if finshed the pen will be lifted up 
    SendCommands(buffer); // That command is sent to the robot 
    sprintf (buffer, "G0 X0 Y0\n");// The robot is set to return to the origin (0,0) of the grid  
    SendCommands(buffer); // The command to actually move to the origin is sent 
    

    // Before we exit the program we need to close the COM port
    freeShapes(&allShapes); // frees the dynamic memory before programme is closed 
    CloseRS232Port(); //Closes the port stopping communication 
    printf("Com port now closed\n");

    return (0);
}

// Send the data to the robot - note in 'PC' mode you need to hit space twice
// as the dummy 'WaitForReply' has a getch() within the function.
void SendCommands (char *buffer )
{
    // printf ("Buffer to send: %s", buffer); // For diagnostic purposes only, normally comment out
    PrintBuffer (&buffer[0]);
    WaitForReply();
    Sleep(100); // Can omit this when using the writing robot but has minimal effect
    // getch(); // Omit this once basic testing with emulator has taken place
}

