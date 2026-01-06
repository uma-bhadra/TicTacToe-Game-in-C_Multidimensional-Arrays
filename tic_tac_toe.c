#include <stdio.h>
#include <stdbool.h> //needed to use booleans 

#define ROW_COUNT 3 //compiler directives so these values never change 
#define COL_COUNT 3

//player 1 is X
//player 2 is O

//global matrix for the board (multi-dimensional array)
char board[ROW_COUNT][COL_COUNT];

int init_board()
{
    int i, j; //these are indexes so they are integers 

    for (i = 0; i < ROW_COUNT; i++)
    {
        for(j = 0; j < COL_COUNT; j++)
        {
            board[i][j] = ' ';
        }
    }
    printf("Board initialized to empty\n");
}

void print_board() //note i and j are local variables 
{
    int i, j; //these are indexes so they are integers 
    printf("-------------\n");

    for (i = 0; i < ROW_COUNT; i++)
    {
        printf("|");
        for(j = 0; j < COL_COUNT; j++)
        {
            printf(" %c |" , board[i][j]);
        }
        printf("\n-------------\n");
    }
}

bool check_validity (int input_row, int input_col)
{
    return (
        ((input_row >= 0) && (input_row < ROW_COUNT))
        && ((input_col >= 0) && (input_col < COL_COUNT))
        ); 
        //returns true if true (valid move) and false if false (not valid move)
}

bool check_row (int x, int y, char player)
{
    //x stays constant and y is varied
    int k; // board[x][k (varying)]

    for(k = 0; k < COL_COUNT; k++)
    {
        if (board[x][k] != player)
        {
            return false; 
        }
    }
    return true;
}

bool check_column (int x, int y, char player)
{
    //y stays the same and x is varied 
    int k; // board[k (varying)][y]

    for(k = 0; k < ROW_COUNT; k++)
    {
        if (board[k][y] != player)
        {
            return false; 
        }
    }
    return true;
}

bool check_diagonal (char player) 
// hardcoded (easiest way): if array dimensions are changed this will need to be changed
{
    if ((board[0][0] == player) && (board[1][1] == player) && (board[2][2] == player))
    {
        return true;
    }

    else if ((board[2][0] == player) && (board[1][1] == player) && (board[0][2] == player))
    {
        return true;
    }

    else
    {
        return false; 
    }
}

//player 1 is X
//player 2 is O
int check_winner (int x, int y, char player)
{
    return (
            (check_row (x, y, player))
            || (check_column (x, y, player))
            || (check_diagonal (player))
            );
}

//-----------------------------------------------------------------------------------------------

int main()
{
    bool player1 = true; //false means player2
    int row;
    int column;
    bool valid_input;
    int count_valid_input = 0;
    bool result; 

    init_board();

    while (count_valid_input < (ROW_COUNT*COL_COUNT)) // run until board is full 
    {
        print_board();
        
        if (player1)
        {
            printf("\nPlayer 1, input the ROW of your move: ");
            scanf(" %d" , &row);

            printf("\nPlayer 1, input the COLUMN of your move: ");
            scanf(" %d" , &column);
        }

        else
        {
            printf("\nPlayer 2, input the ROW of your move: ");
            scanf(" %d" , &row);

            printf("\nPlayer 2, input the COLUMN of your move: ");
            scanf(" %d" , &column);
        }

        valid_input = check_validity(row, column);
        if ((!valid_input) || (' ' != board[row][column])) 
        // if valid_input bool OR the input location already has a previous entry, then move is not valid 
        {
            printf("\nNot a valid move.\n");
            continue; //goes to the end of the while loop to the next iteration 
        }

        else
        {
            count_valid_input++; 

            if(player1)
            {
                board[row][column] = 'X'; // player 1 is X
            }
            else
            {
                board[row][column] = 'O'; // player 2 is O
            }
        }

        if (player1)
        {
            result = check_winner(row, column, 'X');
            if(result)
            {
                print_board();
                printf("\nPlayer 1 is the winner!\n");
                return 1; // exiting out of main and indicates Player 1 won 
            }
        }
        else 
        {
            result = check_winner(row, column, 'O');
            if(result)
            {
                print_board();
                printf("\nPlayer 2 is the winner!\n");
                return 2; // exiting out of main and indicates Player 2 won 
            }
        }

        player1 = !player1; // flipping the players
    }

    print_board();
    printf("\nThere are no winners.\n");
    return -1; //indicates no winner found 
}