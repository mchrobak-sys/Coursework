#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
#include "rs232.h"
#include "serial.h"
#include "Functions/ConvertingToGcode/ConvertingToGcode.h"
#include "Functions/CreatingGridSize/CreatingGridSize.h"
#include "Functions/CreatingGridSize/drawGrid.h"
#include "Functions/CheckingWinner/CheckingWinner.h"

#define bdrate 115200               /* 115200 baud */

void SendCommands (char *buffer );


//Failures 
// -1 = The shape file could not be opened 
// -2 = The first line could not be read 
// -3 = The name of the shape and the number of points could not be read 
// -4 = The x,y,z points could not be read 
// -5 = There is not enough memory allocated for the shapesList 
// -6 = There is not enough memory allocated for pointsList 
// -9 = The user inputted the wrong value for either the size of the grid or the co-ordinate inputted is outside of the 1-3 range 

int main()
{
  
    char buffer[100];
    struct Shapes allShapes;
    int result;
    int i;  // This is a loop counter used to go through the shapes list 
    int player; // This will keep track of which players turn it is  
    int shapeChoice; // This will hold the number the player types in based on the shapes shown  
    int playerShape[2]; // This will hold and keep the number each player has chosen 
    int positionTracker[3][3] = {0}; //This will keep track of what positions have been played an innitially all cells will be set to zero 
    int turn;// This will count the turns up to 9  
    int row, col; //These are the rows and columns of the grid which specify the cells 
    int correct;//This will be running until the users enter in a suitable format 
    char noNum[50];//This will clear any inputs that are invalid making sure that invalid inputs cannot get through 
    float gridHeight,gridWidth; // This is the height and width of the grid 
    int winner = 0; 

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

    printf("Pick a shape from this selection\n");
    for (i = 0;i<allShapes.shapeNumber;i++) //This will display all of the shapes which were read from the shapes file and add a number next to it which can be selected 
    {

        printf("%d:%s\n",i+1,allShapes.shapesList[i].shapeName);

    }

    //This section allows the players to pick a shape, checking if they have chosen a number,
    //a number that is available. If they have not it will allow them to pick again 
    for (player =1 ; player<=2;player ++)
    {
        correct = 0; // This resets the loop to the question these questions will be asked 
        while (correct == 0)
        {
            printf("Can player %d enter a number corresponding with the shape",player);

            if(scanf("%d",&shapeChoice)!=1) // makes sure that the value inputted is a number not a letter or a symbol 
            {
                printf("That is not a number please try again\n");
                scanf("%s",noNum); // this will remove any input which is incorrect so on the next loop it will not be read again 

            } 
            else if (shapeChoice<1 || shapeChoice>allShapes.shapeNumber)// This checks if the number inputted matches the shapes shown 
            {

                printf("Pick a number between 1 and %d\n",allShapes.shapeNumber);

            }
            else if (player ==2&&shapeChoice==playerShape[0]) //This makes sure that player 2 cannot pick the same shape as player 1 
            {

                printf("Player 1 has already chosen that shape, please pick a different shape\n");

            }
            else // If the user enters a valid input, the value they inputted will be stored 
            {

                playerShape[player-1] = shapeChoice; // I have used player -1 as the array starts at 0 
                correct = 1; // Loop will end as a valid input has been reached 

            }

        }

    }

    getCreatingGridSize(&gridHeight,&gridWidth); // Gets the grid size from the user 

    drawGrid(gridWidth); // draws the 2 vertical and 2 horizontal lines 

    player =1; // The starting player. Who ever is player 1 will always start 


    //In this section of code the game is played. Where the player inputs the co-ordinates of 
    //their chosen cells. Then the other player is asked. There are checks in place to make sure 
    //the co-orindates are 'real' and each player chooses an empty cell. If these errors occur 
    //The users will be asked again to input a correct value.This will continue until 9 moves have been made.
    for (turn =1;turn<=9 && winner == 0 ;turn++) //max of 9 turns as there is only 9 cells 
    {
        correct = 0; //Set to zero so the questions are asked 

        while(correct ==0) // This is a loop which will continue asking the user the co-ordinated until they enter a 
        //valid value 
        {
            printf("Can player %d enter a co-ordinate",player); 
            
        

            if(scanf("%d %d",&row,&col)!=2) // Checks 2 sperate numbers were typed. If the user wants 3,2 typing 32 will not work 
            {

                scanf("%s",noNum); // If their value is incorrect it will just get stored here so on the loop there will not be any confusion or remaining inputs 
                printf("Make sure the value you put in is seperate (3,2) will not work as 32\n");
            }
            else if(row<1||row>3||col<1||col>3) // Checks that the co-ordinates the user inputted are in the grid i.e in the range of 1-3 for rows and cells 
            {

                printf("The row and column selected must be between 1 and 3");

            }
            else if(positionTracker[row-1][col-1]!=0) //This makes sure that the cell the user wants to put the value into is empty. 
                                                      //0 means it is empty, 1 or 2 means a player has already chosen it 
                                                      //Since the matrix is originally set to {0}. By checking it against non zero 
                                                      //We can see that a player has placed a shape there 
            {

                printf("The other player has already taken this position\n");

            }
            else
            {
                positionTracker[row-1][col-1] = player; // If no errors occur duing the input the players chosen cell will be stored 
                correct =1; 
            }
        }


        //This part of code is still in the for loop, so it will also be excecuted with the code above 
        //In this section drawing the shape in the chosen shape and then switching the player occurs 
        drawShape(&allShapes.shapesList[playerShape[player-1]-1],row,col,gridWidth); // draws the chosen shae

        winner =checkWinner(positionTracker);

        if(winner!=0)
        {

            printf("\nPlayer %d has won the game!\n",winner);

        }

        if(player ==1) //Since player 1 starts first, by checking if its the first players turn at this point 
                       //allows us to switch it to player 2. As if the code excecutes to this point it is currently player 1's turn 
        {

            player =2;

        }
        else          //If player 1 isnt the current player, then there will be a switch to player 1 
        {

            player = 1;

        }
    }
    if(winner == 0) //Checks is a winner has been found 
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

//create a pointer (in main) and pass it to the function to create a dynamic array 
//in the function create a struct within a struct 
//
