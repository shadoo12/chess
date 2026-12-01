#include <iostream>
#include <iomanip>
#include <string>
#include <cctype>
#include <raylib.h>
const int MAXN = 8;
const int square = 100;

struct Chess {
    char board[MAXN][MAXN]; 
    int current; 
    int score1, score2, draws; 
    bool over, wK, wQ, bQ, bK;
    int enpRow, enpCol;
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
         << endl << " 1. New game\n 2. Play a move\n 3. Save game\n 4. Load game\n 5. Show scores\n 6. Play versus Computer\n 7. Open GUI\n 0. Exit"
         << endl << endl << "Choice: ";
}
void newGame(Chess *g) {
    const char pieces[MAXN] = {'r','n','b','q','k','b','n','r'};
    (*g).current = 1;
    (*g).over = false;
    (*g).wK = true; (*g).wQ = true; (*g).bK = true; (*g).bQ = true;
    (*g).enpRow = -1; (*g).enpCol = -1;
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
    bool flip = (*g).current == 2;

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



bool belongsCurr(const Chess *g, char p) {
    if ((*g).current == 1)
        return (p >= 'A' && p <= 'Z');
    return (p >= 'a' && p <= 'z');
}

bool fivefunctionstoclearpath(const Chess *g, int fromRow, int fromCol, int targRow, int targCol) {
    int rowstep = 0;
    if (targRow > fromRow) 
        rowstep = 1;
    else if (targRow < fromRow)
        rowstep = -1;
    int colstep = 0;
    if (targCol > fromCol)
        colstep = 1;
    else if(targCol < fromCol)
        colstep = -1;
    int r = fromRow + rowstep;
    int c = fromCol + colstep;
    while (r != targRow || c != targCol) {
        if ((*g).board[r][c] != '.')
            return false;
        r += rowstep;
        c += colstep;
    }
    return true;
}

bool Movable(const Chess *g, int targRow, int targCol, int fromRow, int fromCol) {
    if (fromRow < 0 || fromRow >= MAXN || fromCol < 0 || fromCol >= MAXN)
        return false;
    if (targRow < 0 || targRow >= MAXN || targCol < 0 || targCol >= MAXN)
        return false;

    if(!belongsCurr(g,(*g).board[fromRow][fromCol]))
        return false;
    if (belongsCurr(g,(*g).board[targRow][targCol]))
        return false;
    int rowdist = targRow - fromRow;
    int coldist = targCol - fromCol;
    if (rowdist < 0) 
        rowdist = -rowdist;
    if(coldist < 0) 
        coldist = -coldist;
    bool straight = (rowdist == 0 || coldist == 0);
    bool diagonal = (rowdist == coldist);

    switch(std::toupper((*g).board[fromRow][fromCol])) {
        case 'R': return straight && fivefunctionstoclearpath(g,fromRow,fromCol,targRow,targCol); break;
        case 'B': return diagonal && fivefunctionstoclearpath(g,fromRow,fromCol,targRow,targCol);break;
        case 'Q': return (straight || diagonal) && fivefunctionstoclearpath(g,fromRow,fromCol,targRow,targCol);break;
        case 'N': return (rowdist == 1 && coldist == 2) || (rowdist == 2 && coldist == 1); break;
        case 'K': return (straight || diagonal) && rowdist <= 1 && coldist <= 1; break; 
        case 'P': {
            int direction = (*g).current == 1 ? -1 : 1;
            const int startRow = (*g).current == 1 ? 6 : 1;
            if (coldist == 0) {
                if(targRow == fromRow + direction && (*g).board[targRow][targCol] == '.')   
                    return true;
                if (fromRow == startRow && targRow == fromRow + direction * 2 && (*g).board[fromRow+direction][fromCol] == '.' && (*g).board[targRow][targCol] == '.')
                    return true;
            }
            if (coldist == 1 && targRow == fromRow + direction) {
                if ((*g).board[targRow][targCol] != '.')
                    return  true;
                if (targRow == (*g).enpRow && targCol == (*g).enpCol)
                    return true;
            }
        
        }; break;
        default: {std::cout << "error. exiting..\n"; return false;}
    }
    return false;
}
bool ParseMovesandFindPiece(const Chess *g, const std::string &s, char *piece,int *targRow, int *targCol, int *fromRow, int *fromCol) {
    std::string t = s;
    char file, rank, from;
    from = '.';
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
        char p = t[0];
        if(p >= 'a' && p <= 'h'){
            if(t[1] != 'x') 
                return false;
            *piece = 'P';
            from = p;
        }

        else {
            p = std::toupper(p);
            if (p != 'K' && p != 'Q' && p != 'N' && p != 'B' && p != 'R')
                return false;
            if((p == 'N' || p == 'R'|| p == 'B' || p == 'Q') && (t[1] >= 'a' && t[1] <= 'h')) {
                from = t[1];
            }
            else if (t[1] != 'x') {
                std::cout << "a 4 letter move must be a capture or have a file name e.g Nxf3, Nbd2.\n";
                return false;
            }
            *piece = p;
            
        }
        file = t[2];
        rank = t[3];
    }
    else 
        return false;

    if (file < 'a' || file > 'h')
        return false;
    if (rank < '1' || rank > '8') 
        return false;

    *targCol = file - 'a';
    *targRow = MAXN - (rank - '0');
    bool found = false;
    for (int r = 0; r < MAXN; r++) {
        for (int c = 0; c < MAXN; c++) {
            char p = (*g).board[r][c];
            if(!belongsCurr(g,p) || std::toupper(p) != *piece)
                continue;
            if (from != '.' && c != from - 'a')
                continue;
            if(Movable(g,*targRow,*targCol,r,c)) {
                *fromRow = r;
                *fromCol = c;
                found = true;
            }
        }
    }
    if (found == false)
        return false;
    return true;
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

void Move(Chess *g,int targRow, int targCol, int fromRow, int fromCol);
int main() {
    using std::cout; using std::cin;
    Chess c = {};
    newGame(&c);
    int choice = 0;
   
    do {
        showMenu();
        while(!readint(&choice))
            cout << "Please enter a number\n";

        switch (choice) {
            case 1: newGame(&c); printBoard(&c); break;
            case 2: ;break;
            case 5: showScores(&c); break;
            case 7: Gui(&c); break;
            case 0: cout << "Exiting\n"; break;
            default: cout << "Invalid input, 0 to exit.\n";
        }
    } while (choice != 0);
    return 0;
}