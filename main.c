#include <stdio.h>
#include <stdbool.h>

#define ROW 3
#define COL 3

// Function prototypes
void DrawBoard(void);
bool CheckSpacer(void);
void PlayerMove(int, int, int *);
char CheckWinner(void);

// Global variable declaration
const char PLAYER_1 = 'X';
const char PLAYER_2 = 'O';

// Setting the initial board
char board[ROW][COL] = {{' ', ' ', ' '},
                        {' ', ' ', ' '},
                        {' ', ' ', ' '}};

int main(int argc, const char *argv[])
{
    int row, col;
    int alternate = 1;
    char win;

    printf("\n\t\t\tWELCOME TO TIC-TAC-TOE\n\n");
    DrawBoard();

    do
    {
        // Checking invalid moves
        do
        {
            printf("ROW(0 - 2): ");
            scanf("%d", &row);
            printf("COLUMN(0 - 2): ");
            scanf("%d", &col);
            if(row > 2 || col > 2 || row < 0 || col < 0){printf("\nInvalid mover played\n");}
            printf("\n----------------\n");
            
            
        } while(board[row][col] == PLAYER_1 || board[row][col] == PLAYER_2 || row > 2 || col > 2 || row < 0 || col < 0);
        
        PlayerMove(row, col, &alternate);

        // Checking for a winner
        win = CheckWinner();
        if(win == PLAYER_1)
        {
            printf("\n\t\tPlayer(X) wins");
            break;
        }
        else if(win == PLAYER_2)
        {
            printf("\n\t\tPlayer(O) wins");
            break;
        }

        //system("cls");
        DrawBoard();

    } while(CheckSpacer() || CheckWinner() != 'n');
    
    if(!CheckSpacer() && CheckWinner() == 'n') { printf("It's a DRAW");}


    return 0;
}

void DrawBoard(void)
{
	
    // Function that draws the game board and its elements
    printf("\n\t\t\t    0   1   2\n");
    printf("\t\t\t  +---+---+---+");
    printf("\n\t\t\t0 | %c | %c | %c |", board[0][0], board[0][1], board[0][2]);
    printf("\n\t\t\t  +---+---+---+");
    printf("\n\t\t\t1 | %c | %c | %c |", board[1][0], board[1][1], board[1][2]);
    printf("\n\t\t\t  +---+---+---+");
    printf("\n\t\t\t2 | %c | %c | %c |", board[2][0], board[2][1], board[2][2]);
    printf("\n\t\t\t  +---+---+---+\n\n");

}

bool CheckSpacer(void)
{
    for(int i = 0; i < ROW; i++)
    {
        for(int j = 0; j < COL; j++)
        {
            if(board[i][j] == ' ')
                return true;
        }
    }

    return false;
}

void PlayerMove(int x, int y, int *alternate)
{
    // Alternate is 1 for player 1 and 0 for player 2
    if(*alternate == 1)
    {
        board[x][y] = PLAYER_1;
        *alternate = 0;
    }
    else if(*alternate == 0)
    {
        board[x][y] = PLAYER_2;
        *alternate = 1;
    }
}

char CheckWinner(void)
{
    // Checking winner horizontally
    if(board[0][0] != ' ')
        if(board[0][0] == board[0][1] && board[0][0] == board[0][2])
            return board[0][0];
     if(board[1][0] != ' ')
        if(board[1][0] == board[1][1] && board[1][0] == board[1][2])
            return board[1][0];
     if(board[2][0] != ' ')
        if(board[2][0] == board[2][1] && board[2][0] == board[2][2])
            return board[2][0];

    // Checking winner vertically
    if(board[0][0] != ' ')
        if(board[0][0] == board[1][0] && board[0][0] == board[2][0])
            return board[0][0];
     if(board[0][1] != ' ')
        if(board[0][1] == board[1][1] && board[0][1] == board[2][1])
            return board[0][1];
     if(board[0][2] != ' ')
        if(board[0][2] == board[1][2] && board[0][2] == board[2][2])
            return board[0][2];

    // Checking winner diagonally
    if(board[0][0] != ' ')
        if(board[0][0] == board[1][1] && board[0][0] == board[2][2])
            return board[0][0];
    if(board[0][2] != ' ')
        if(board[0][2] == board[1][1] && board[0][2] == board[2][0])
        return board[0][0];

    return 'n';
}
