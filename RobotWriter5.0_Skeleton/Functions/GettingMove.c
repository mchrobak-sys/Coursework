#include <stdio.h>
#include "GettingMove.h"

//The function keeps asking the player for row and column until an empty cell is chosen 
//and inside the 3x3 grid.The cell is marked with the player number.
//The row and column are addresses of mains variables
int getMove(int positionTracker[3][3],int player,int *row, int *col)

{

    int correct = 0 ;//This will be running until the users enter in a suitable format 
    char noNum[50];//This will clear any inputs that are invalid making sure that invalid inputs cannot get through 

    while(correct ==0) // This is a loop which will continue asking the user the co-ordinated until they enter a 
        //valid value 
        {
            printf("Can player %d enter a co-ordinate",player); //Keeps asking unitl the player puts in the correct value 
            
        

            if(scanf("%d %d",row,col)!=2) // Checks 2 sperate numbers were typed. If the user wants 3,2 typing 32 will not work 
            {

                scanf("%s",noNum); // If their value is incorrect it will just get stored here so on the loop there will not be any confusion or remaining inputs 
                printf("Make sure the value you put in is seperate (3,2) will not work as 32\n");
            }
            else if(*row<1||*row>3||*col<1||*col>3) // Checks that the co-ordinates the user inputted are in the grid i.e in the range of 1-3 for rows and cells 
            {

                printf("The row and column selected must be between 1 and 3");

            }
            else if(positionTracker[*row-1][*col-1]!=0) //This makes sure that the cell the user wants to put the value into is empty. 
                                                      //0 means it is empty, 1 or 2 means a player has already chosen it 
                                                      //Since the matrix is originally set to {0}. By checking it against non zero 
                                                      //We can see that a player has placed a shape there 
            {

                printf("The other player has already taken this position\n");

            }
            else
            {
                positionTracker[*row-1][*col-1] = player; // If no errors occur duing the input the players chosen cell will be stored 
                correct =1; 
            }
        }

        return 0;

}