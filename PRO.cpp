#include <cstdio>
#include <cstdlib>
#include <cctype>
#include <cstring>


bool isWhite(char piece) {
    return std::isupper(piece) != 0;
}

bool pathClear(const char board[8][8], int r1, int c1, int r2, int c2) {
    int rowStep = (r2 > r1) - (r2 < r1);
    int colStep = (c2 > c1) - (c2 < c1);

    int row = r1 + rowStep;
    int col = c1 + colStep;
    while (row != r2 || col != c2) {
        if (board[row][col] != '.') {
            return false;
        }
        row += rowStep;
        col += colStep;
    }
    return true;
}

bool followsPieceRule(const char board[][SIZE], int r1, int c1, int r2, int c2) {
    char piece = board[r1][c1];
    char target = board[r2][c2];
    int dr = r2 - r1;
    int dc = c2 - c1;
    int rows = std::abs(dr);
    int cols = std::abs(dc);

    if (rows == 0 && cols == 0) {
        return false;
    }

    switch (std::tolower(piece)) {
        case 'p': {
            int direction = isWhite(piece) ? -1 : 1;
            int startRow = isWhite(piece) ? 6 : 1;
            if (cols == 1) {
                return dr == direction && target != '.';
            }
            if (dc != 0 || target != '.') {
                return false;
            }
            return dr == direction ||
                   (r1 == startRow && dr == 2 * direction &&
                    board[r1 + direction][c1] == '.');
        }
        case 'n':
            return (rows == 2 && cols == 1) || (rows == 1 && cols == 2);
        case 'b':
            return rows == cols && pathClear(board, r1, c1, r2, c2);
        case 'r':
            return (rows == 0 || cols == 0) && pathClear(board, r1, c1, r2, c2);
        case 'q':
            return (rows == cols || rows == 0 || cols == 0) &&
                   pathClear(board, r1, c1, r2, c2);
        case 'k':
            return rows <= 1 && cols <= 1;
        default:
            return false;
    }
}



bool validSquare(const char square[]) {
    return std::strlen(square) == 2 &&
           square[0] >= 'a' && square[0] <= 'h' &&
           square[1] >= '1' && square[1] <= '8';
}






int main() {
    char board[8][8] = {
        {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'},
        {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
        {'.', '.', '.', '.', '.', '.', '.', '.'},
        {'.', '.', '.', '.', '.', '.', '.', '.'},
        {'.', '.', '.', '.', '.', '.', '.', '.'},
        {'.', '.', '.', '.', '.', '.', '.', '.'},
        {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
        {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'}
    };
    bool whiteToMove = true;

    std::puts("Доска: position.txt. Введи ход, например e2 e4.");
    char line[128];
    while (true) {

        if (whiteToMove) {
            std::printf("White > ");
        } else {
            std::printf("Black > ");
        }

    char from[128], to[128], extra;
    int fields = std::sscanf(line, "%127s %127s %c", from, to, &extra);
    if (fields == 1 && std::strcmp(from, "quit") == 0) {
        break;
    }
    if (fields != 2 || !validSquare(from) || !validSquare(to)) {
        std::puts("Error: enter two squares, for example e2 e4.");
        continue;
    }

    
    int r1 = 8 - (from[1] - '0');
    int c1 = from[0] - 'a';
    int r2 = 8 - (to[1] - '0');
    int c2 = to[0] - 'a';




    }
}
    

