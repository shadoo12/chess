#include <iostream>
#include <iomanip>
#include <string>
#include <cctype>
#include "raylib.h" 
const int MAXN = 8;
const int square = 100;

struct Chess {
    char board[MAXN][MAXN]; 
    int current; 
    int score1; int score2; int draws; 
    bool over; bool wK; bool wQ; bool bQ; bool bK;
};
bool readint(int *val) {
    using std::cin;
    if(cin >> *(val)) {
        return true;
    }
    cin.clear();
    cin.ignore(10000,'\n');
    return false;

}
void showMenu() {
    using std::cout; using std::setw; using std::endl;
    cout << "====" << std::right << setw(6) << "Chess"  <<setw(5) << "====" << endl
         << endl << " 1. New game\n 2. Save game\n 3. Load game\n 4. Show scores\n 5. Play versus Computer\n 6. Open GUI\n 0. Exit"
         << endl << endl << "Choice: ";
}
void newGame(Chess *g) {
    const char pieces[MAXN] = {'r','n','b','q','k','b','n','r'};
    (*g).current = 1;
    (*g).over = false;
    (*g).wK = true; (*g).wQ = true; (*g).bK = true; (*g).bQ = true;
    
    for (int r = 0; r < MAXN; r++) 
        for (int c = 0; c <  MAXN; c++) 
            (*g).board[r][c] = '.';
    for (int c = 0; c <  MAXN; c++) {
        (*g).board[0][c] = pieces[c];
        (*g).board[1][c] = 'p'; 
        (*g).board[6][c] = 'P';
        (*g).board[7][c] = std::toupper(pieces[c]); 
    }
       
}
void printBoard(const Chess *g) {
    using std::cout; using std::setw; using std::endl;
    bool flip = (*g).current == 2 ? true : false;

    for (int i = 0; i <  MAXN; i++) {
        int j = flip ? MAXN - 1 - i : i;
        cout << setw(3) << MAXN-j;

        for (int r= 0; r < MAXN; r++) { 
            int c = flip ? MAXN - 1 - r : r;
            cout << setw(3) << (*g).board[j][c];
        }
        cout << endl;
    }
    cout << setw(3) << "";
    for (int i = 0; i < MAXN; i++)  {
        char f = flip ? 'h' - i : 'a' + i; 
        cout << setw(3) << f;
    }
    cout << endl;
}

void showScores(const Chess *g) {
    using std::cout;
    cout << "Player 1 is at: " << (*g).score1 << " wins.\n";
    cout << "Player 2 is at: " << (*g).score2 << " wins.\n";
    cout << "Currently at " << (*g).draws << " amount of draws\n";
}

bool ParseMoves(const std::string &s, char *piece, int *targRow, int *targCol) {
    std::string t = s;
    char file, rank;
    if (t.size() == 2) {
        *piece = 'P';
        file = t[0];
        rank = t[1];
    }
    else if (t.size() == 3) {
        char p = std::toupper(t[0]);
        if (p != 'K' && p != 'Q' && p != 'N' && p != 'B' && p != 'R')
            return false;
        *piece = p;
        file = t[1];
        rank = t[2];
    }
    else if (t.size() == 4) {
        char p = std::toupper(t[0]);
        if (p != 'K' && p != 'Q' && p != 'N' && p != 'B' && p != 'R')
            return false;
        *piece = p;
        file = t[2];
        rank = t[3];
    }

    else return false;
    if (file < 'a' || file > 'h') return false;
    if (rank < '1' || rank > '8') return false;

    *targCol = file - 'a';
    *targRow = MAXN - (rank - '0');
    return true;

}


int findPiece(const Chess *g, char piece, int fromRow, int fromCol) {
    if ((*g).current == 1) {
        if ((*g).board[fromRow][fromCol] == '.')
        return 2;
    }
    return 0;

}
bool belongCurrent(const Chess *g, char p) {
    if ((*g).current == 1)
        return p >= 'A' && p <= 'Z';
    return p >= 'a' && p <= 'z';
}
bool canMove(const Chess *g, int targRow, int targCol, int fromRow, int fromCol ) {
    if (fromRow < 0 || fromRow >= MAXN || fromCol < 0 || fromCol >= MAXN)
        return false;
    if (targRow < 0 || targRow >= MAXN || targCol < 0 || targCol >= MAXN)
        return false;

    char p = (*g).board[fromRow][fromCol];
    if(!belongCurrent(g,p))
        return false;
    if (belongCurrent(g,(*g).board[targRow][targCol]))
        return false;
    switch(std::toupper(p)) {
        case 'R': {
            if(fromRow == targCol && fromCol == targCol)
                return false;
            if (targRow != fromRow && fromCol != targCol)
                return false;
            
        }; break;
    }

}


void Gui(Chess *g) {
    SetTraceLogLevel(LOG_WARNING);
    InitWindow(square * MAXN, square * MAXN, "Chess");
    SetTargetFPS(60);
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(DARKGRAY);
        for (int r = 0; r < MAXN; r++) {
            for (int c = 0; c < MAXN; c++) {
                bool light = (r+c) % 2 == 0;
                Color col = light ? Color{240,220, 180, 255} : Color{180,140,100,255};
                DrawRectangle(c*square, r * square, square, square, col);
                char p = (*g).board[r][c];
                if  (p != '.') {
                    char s[2] = {p,'\0'};
                    Color piece = (p >= 'A' && p <= 'Z') ? WHITE : BLACK;
                    DrawText(s, c * square + 35, r * square + 30, 50, piece);
                }
            }
        }
        EndDrawing();
    }
    CloseWindow();
}


int main() {
    using std::cout; using std::cin;
    Chess c = {};
    newGame(&c);
    int choice = 0;
   
    do {
        showMenu();
        while (!readint(&choice))
            cout << "Please enter a number\n";

        switch (choice) {
            case 1: newGame(&c); printBoard(&c); break;
            case 4: showScores(&c); break;
            case 6: Gui(&c); break;
            case 0: cout << "Exiting\n"; break;
            default: cout << "Invalid input, 0 to exit.\n";
        }
    } while (choice != 0);



    return 0;
}