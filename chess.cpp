#include <iostream>
#include <iomanip>
#include <string>
#include <cctype>
#ifndef NO_GUI
#include <raylib.h>
#endif
const int MAXN = 8;
const int square = 100;
struct Move {
    int fromRow, fromCol, targRow, targCol;
    int enpRow, enpCol;
    char piece, captured;
    bool wK, wQ, bK, bQ;
    
};
struct Chess {
    char board[MAXN][MAXN]; 
    int current; 
    int enpRow, enpCol;
    int score1, score2, draws; 
    bool over, wK, wQ, bQ, bK;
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

bool clearpath(const Chess *g, const Move *m,int fromRow, int fromCol) {
    int rowstep = 0;
    if ((*m).targRow > fromRow) 
        rowstep = 1;
    else if ((*m).targRow < (fromRow))
        rowstep = -1;
    int colstep = 0;
    if ((*m).targCol > fromCol)
        colstep = 1;
    else if((*m).targCol <  fromCol)
        colstep = -1;
    int r = fromRow + rowstep;
    int c = fromCol + colstep;
    while (r != (*m).targRow || c != (*m).targCol) {
        if ((*g).board[r][c] != '.')
            return false;
        r += rowstep;
        c += colstep;
    }
    return true;
}

bool Movable(const Chess *g, const Move *m, int fromRow, int fromCol) {
    if (fromRow < 0 || fromRow >= MAXN || fromCol < 0 || fromCol >= MAXN)
        return false;
    if ((*m).targRow< 0 || (*m).targRow >= MAXN || (*m).targCol < 0 || (*m).targCol >= MAXN)
        return false;

    if(!belongsCurr(g,(*g).board[fromRow][fromCol]))
        return false;
    if (belongsCurr(g,(*g).board[(*m).targRow][(*m).targCol]))
        return false;
    int rowdist = (*m).targRow - fromRow;
    int coldist = (*m).targCol - fromCol;
    if (rowdist < 0) 
        rowdist = -rowdist;
    if(coldist < 0) 
        coldist = -coldist;
    bool straight = (rowdist == 0 || coldist == 0);
    bool diagonal = (rowdist == coldist);

    switch(std::toupper((*g).board[fromRow][fromCol])) {
        case 'R': return straight && clearpath(g,m,fromRow,fromCol); break;
        case 'B': return diagonal && clearpath(g,m,fromRow,fromCol);break;
        case 'Q': return (straight || diagonal) && clearpath(g,m,fromRow,fromCol);break;
        case 'N': return (rowdist == 1 && coldist == 2) || (rowdist == 2 && coldist == 1); break;
        case 'K': return (straight || diagonal) && rowdist <= 1 && coldist <= 1; break; 
        case 'P': {
            int direction = (*g).current == 1 ? -1 : 1;
            const int startRow = (*g).current == 1 ? 6 : 1;
            if (coldist == 0) {
                if((*m).targRow == fromRow + direction && (*g).board[(*m).targRow][(*m).targCol] == '.')   
                    return true;
                if (fromRow == startRow && (*m).targRow == fromRow + direction * 2 && (*g).board[fromRow+direction][fromCol] == '.' && (*g).board[(*m).targRow][(*m).targCol] == '.')
                    return true;
            }
            if (coldist == 1 && (*m).targRow == fromRow + direction) {
                if ((*g).board[(*m).targRow][(*m).targCol] != '.')
                    return  true;
                if ((*m).targRow == (*g).enpRow && (*m).targCol == (*g).enpCol)
                    return true;
            }
        
        }; break;
        default: {std::cout << "error. exiting..\n"; return false;}
    }
    return false;
}
bool ParseMovesandFindPiece(const Chess *g, const std::string &s, Move *m) {
    std::string t = s;
    char file, rank, from;
    from = '.';
    if (t.size() == 2) {
        (*m).piece = 'P';
        file = t[0];
        rank = t[1];
    }

    else if (t.size() == 3) {
        char p = std::toupper(t[0]);
        if (p != 'K' && p != 'Q' && p != 'N' && p != 'B' && p != 'R')
            return false;
        (*m).piece = p;
        file = t[1];
        rank = t[2];

    }

    else if (t.size() == 4) {
        char p = t[0];
        if(p >= 'a' && p <= 'h'){
            if(t[1] != 'x') 
                return false;
            (*m).piece = 'P';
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
            (*m).piece = p;
            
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

    (*m).targCol = file - 'a';
    (*m).targRow = MAXN - (rank - '0');
    bool found = false;
    for (int r = 0; r < MAXN; r++) {
        for (int c = 0; c < MAXN; c++) {
            char p = (*g).board[r][c];
            if(!belongsCurr(g,p) || std::toupper(p) != (*m).piece)
                continue;
            if (from != '.' && c != from - 'a')
                continue;
            if(Movable(g,m,r,c)) {
                (*m).fromRow = r;
                (*m).fromCol = c;
                found = true;
            }
        }
    }
    return found;
}
bool isAttacked(const Chess *g ,int row, int col, bool byWhite){
    for (int r = 0; r < MAXN; r++) {
        for (int c = 0; c < MAXN; c++) {
            char p = (*g).board[r][c];
            if (p == '.')
                continue;
            bool isWhite = (p >= 'A'  && p <= 'Z');
            if(isWhite != byWhite)
                continue;

            int rowdist = row - r;
            int coldist = col - c;
            if (rowdist == 0 && coldist == 0) 
                continue;
            if (rowdist < 0) 
                rowdist = -rowdist;
            if(coldist < 0) 
                coldist = -coldist;
            bool straight = (rowdist == 0 || coldist == 0);
            bool diagonal = (rowdist == coldist);
            Move m;
            m.targRow = row;
            m.targCol = col;
            switch(std::toupper(p)) {
                case 'R': if(straight && clearpath(g,&m,r,c)) return true;; break;
                case 'B': if(diagonal && clearpath(g,&m,r,c))return true;break;
                case 'Q': if((straight || diagonal) && clearpath(g,&m,r,c))return true;break;
                case 'N': if((rowdist == 1 && coldist == 2) || (rowdist == 2 && coldist == 1)) return true; break;
                case 'K': if((straight || diagonal) && rowdist <= 1 && coldist <= 1) return true; break; 
                case 'P': {
                    int direction = byWhite ? -1 : 1;
                    if (coldist == 1 && row == r + direction)
                        return true;

                }; break;
            }
     
        }
    }
    return false;
}
bool inCheck(const Chess *g, bool byWhite) {
    char king = byWhite ? 'k' : 'K';
    for (int r = 0; r < MAXN; r++) {
        for (int c = 0; c < MAXN; c++) {
            if((*g).board[r][c] == king)
                return isAttacked(g,r,c,byWhite);
        }
    }
    return false;
}
#ifndef NO_GUI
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
#endif
void makeMove(Chess *g, Move *m) {
    int fromRow = (*m).fromRow, fromCol = (*m).fromCol;
    int targRow = (*m).targRow, targCol = (*m).targCol;
    char piece = (*g).board[fromRow][fromCol];

    (*m).enpRow = (*g).enpRow; (*m).enpCol = (*g).enpCol;
    (*m).piece = piece;
    (*m).wK = (*g).wK; (*m).wQ = (*g).wQ;
    (*m).bK = (*g).bK; (*m).bQ = (*g).bQ;
    // en pasant and castling later.

    (*g).board[targRow][targCol] = piece;
    (*g).board[fromRow][fromCol] = '.';
    (*g).current = ((*g).current == 1) ? 2 : 1;
}
bool legalMove(const Chess *g);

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
            case 2: {
                while(c.over == false) {
                    printBoard(&c);
                    std::cout << (((c).current == 1) ? "White " : "Black ") << "To Move:\n";
                    Move m;
                    std::string move;
                    do {
                        std::cin >> move;
                    }while(move.size() > 4);
                    if(!ParseMovesandFindPiece(&c, move, &m))
                        std::cout << "Illegal Move.\n";
                    else
                        {
                            Chess backup = c;
                            bool current = (c.current==1);
                            makeMove(&c,&m);
                            if(inCheck(&c, !current)) {
                                c = backup;
                                std::cout << "Illegal Move. King In Check!\n";
                            }  
                            else  {
                                std::cout << "Done\n";
                                if(inCheck(&c, current))
                                    std::cout << "Check!\n";
                            }
                        }
                   
                }
            };break;
            case 5: showScores(&c); break;
            case 7:  {
                #ifndef NO_GUI
                    Gui(&c);
                #else
                    std::cout << "No gui available.\n";
                #endif  
            }; break;
            case 0: cout << "Exiting\n"; break;
            default: cout << "Invalid input, 0 to exit.\n";
        }
    } while (choice != 0);
    return 0;
}
