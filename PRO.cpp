#include <iostream>
#include <string>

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

    if (!savePosition(board, whiteToMove)) {
        std::fprintf(stderr, "Error: could not write position.txt.\n");
        return 1;
    }
    std::puts("Board: position.txt. Enter a move like e2 e4, or quit.");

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

        
        const char *error = moveError(board, whiteToMove, r1, c1, r2, c2);
        if (error != nullptr) {
            std::printf("Error: %s\n", error);
            continue;
        }

        char piece = board[r1][c1];
        if ((piece == 'P' && r2 == 0) || (piece == 'p' && r2 == 7)) {
            piece = whiteToMove ? 'Q' : 'q';
        }
        board[r2][c2] = piece;
        board[r1][c1] = '.';
        whiteToMove = !whiteToMove;

        if (!savePosition(board, whiteToMove)) {
            std::fprintf(stderr, "Error: could not write position.txt.\n");
            return 1;
        }
        std::puts("Move accepted. position.txt updated.");
        if (inCheck(board, whiteToMove)) {
            std::puts("Check!");
        }
    }
}

