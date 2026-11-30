#include <cstdio>
#include <cstdlib>
#include <cctype>
#include <cstring>


bool isWhite(char piece) {
    return std::isupper(piece) != 0;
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
    

