#define bool char
#define true 1
#define false 0

#include <stdio.h>
#include <unistd.h>

bool explore(char** board, int rowCount, int colCount, char* word, int row, int col, int index, bool explored[6][6]) {
    char current = word[index];
    if(current == 0) return true;


    explored[row][col] = true;
    // explore in all four directions
    if(row > 0 && !explored[row - 1][col] && current == board[row - 1][col] && explore(board, rowCount, colCount, word, row - 1, col, index + 1, explored)) return true;            // up
    if(row + 1 < rowCount && !explored[row + 1][col] && current == board[row + 1][col] && explore(board, rowCount, colCount, word, row + 1, col, index + 1, explored)) return true; // down
    if(col > 0 && !explored[row][col - 1] && current == board[row][col - 1] && explore(board, rowCount, colCount, word, row, col - 1, index + 1, explored)) return true;            // left
    if(col + 1 < colCount && !explored[row][col + 1] && current == board[row][col + 1] && explore(board, rowCount, colCount, word, row, col + 1, index + 1, explored)) return true; // right
    explored[row][col] = false;

    return false;
}

bool exist(char** board, int boardSize, int* boardColSize, char* word) {
    bool explored[6][6];
    for(int i = 0; i < 36; ++i) explored[i/6][i%6] = false;

    int colSize = boardColSize[0];
    for(int row = 0; row < boardSize; ++row) {
        for(int col = 0; col < colSize; ++col) {
            if(board[row][col] == word[0] && explore(board, boardSize, colSize, word, row, col, 1, explored)) {
                return true;
            }
        }
    }

    return false;
}

int main() {
    char* word = "ABCB", *word1 = "ABCE", *word2 = "SFCS", *word3 = "ADEE";
    char* board[3] = {word1, word2, word3};
    int boardColSize[1] = {4};
    printf("Result: %d\n", exist((char**)board, 3, (int*)boardColSize, word));

    return 0;
}