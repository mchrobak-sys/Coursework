#include <stdio.h>
#include "ChoosingShapes.h" //Prototype for chooseShapes and struct Shapes

//This function will display the shapes to the user which are read from the shapes file 
//Each players shape is going to be stored in playerShape 

int chooseShapes(struct Shapes *allShapes,int playerShape[2])
{
    int player; //Stores which players turn it is 
    int i;  // This is a loop counter used to go through the shapes list 
    int shapeChoice; // This will hold the number the player types in based on the shapes shown  
    int correct;//This will be running until the users enter in a suitable format 
    char noNum[50];//This will clear any inputs that are invalid making sure that invalid inputs cannot get through 

        printf("Pick a shape from this selection\n");
    for (i = 0;i<allShapes->shapeNumber;i++) //This will display all of the shapes which were read from the shapes file and add a number next to it which can be selected 
    {

        printf("%d:%s\n",i+1,allShapes->shapesList[i].shapeName);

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
            else if (shapeChoice<1 || shapeChoice>allShapes->shapeNumber)// This checks if the number inputted matches the shapes shown 
            {

                printf("Pick a number between 1 and %d\n",allShapes->shapeNumber);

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
    return 0;

}