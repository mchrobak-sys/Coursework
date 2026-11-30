#include "CheckingWinner.h" 


// In this function every row and column is checked in the for loop. The diagonals are checked outside
//as there are only 2 possible diagonals. It checks is the player number is in a line either 1 or 2 
int checkWinner(int grid[3][3])
{

int i; //loop counter 

    for (i=0;i<3;i++)
    {   //This checks all of the rows one by one seeing if 1 or 2 appears in all 2 cells in the grid
        if(grid[i][0]!=0 && grid[i][0] == grid[i][1] && grid[i][1] ==grid[i][2])
        {

            return grid[i][0]; // This returns the number of the player who won the game 

        }
        //This checks all of the columns one by one the same as the line of code above 
        if(grid[0][i]!= 0 && grid[0][i]==grid[1][i] && grid[1][i]==grid[2][i])
        {

            return grid[0][i];

        }

    }
    // This checks the diagonal win condition, This is from top left to bottmom right 
    if(grid[0][0]!=0 && grid[0][0]==grid[1][1] && grid[1][1]==grid[2][2])
    {

        return grid[0][0];

    }
    // Diagonal win condition check from top right to bottom left 
    if(grid [0][2]!=0 && grid[0][2] == grid[1][1] && grid[1][1] ==grid[2][0])
    {

        return grid[0][2];

    }

return 0; 

}
