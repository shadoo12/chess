# Requirements
- A C++17 compiler 
- CMake 3.14 or newer
- Git 

## Build and run
```
cmake -B build -G Ninja
cmake --build build
./build/chess.exe
```

Console only (no raylib, no download):
```
cmake -B build -G Ninja -DWITH_GUI=OFF
cmake --build build
```


I reused some code from the tictactoe project, such as readint and newgame, printboard,showscores and slightly modified them to fit this program.
# Chess
Two player game with optional gui.
# Chess structure contains:
- board
- current player
- scores
- if game is over
- both king and queen side castling flags, (intialized to true);
- en passant position
# Move structure contains: 
- the move
- the target square
- the piece that moved
- what got captured
- en passant square before the move
- castling before move

parse and find piece function uses the move structure to fill pieces and the square we move to, then movable uses them to check if u can move there.
in the move function i thought that if i could create a structure for the move occuring then it would be easier to undo a move later on and so i made a move function and replaced most of the previous arguments with a Move variable
initially i thought maybe i could save the game after each move but that felt too odd.
the move function copies the en passant and castling flags from the game before the move into the Move variable 



 # function logic
uppercase letters were used for white and lowercase for black.
row 0 is the top of the board, rank 8 and row 7 is the bottom.
this has been very confusing.

belongsCurr returns true if the piece passed by value is either whites or blacks, it can be used to reject pieces that are not the current players own.

clearpath is a helper function to check if the path is clear for the rook bishop and queen.
it works out the steps for the row and columns assuming the moves are already straight or diagonals.
e.g. row +1, col 0 is down, row +1 col+1 is a diagonal.
this way all 8 directions are accounted for.

Movable is the function that contains the movement rules for the game. 
it takes in the initial position and target position, and returns true if the piece can indeed move from its current to the new position, it does not move them.
first, the bounds are checked to see if we're still in the chess board.
then it checks if the piece belongs to the current player, returning false if the square is empty.
then it checks if the target position already has the same players own piece.

rowdist and coldist are the number of rows and columns moved, we get them from subtracting the initial position with the target position.
if rowdist is negative then it turns positive as the direction doesnt matter.
for e.g. a knight in a 5x5 grid, moves from its initial position (3,3) to (1,2) it moves -2 rows and -1 column, and then if it moves to (1,4), it moves -2 rows and +1 column. it is +-(1,2) or +-(2,1).

straight is true when one of the distances is 0 so it moves in a straight line.
diagonal is true when both row and column are equal.

next we use a switch statement on the piece's letter(uppercase for easier use)
if rook then we check if straight is true and then we check if the path to the position is clear.

if bishop then we check if diagonal is true and if the path to the position is clear.
if queen then we check both straight or diagonal and if the path is clear.
if knight then we check like earlier stated if the rowdist and coldist are = 1 and 2 or 2 and 1, no need to check if the path is clear as the knight can jump

the king is movable with similar logic to the queen but only if the distance is less than or equal to 1 as the king can only move in a 3x3.

none of these pieces need to care if the piece is protected by a pawn as thats up to the player to figure out.
movable does not account for protected pieces.

in the beginning i kept reusing the code of rowdist and then i realized i could just put it outside the switch statement and it would work the same.

the pawn was the hardest to figure out, first we had to check who the current player was and then assign a direction related to that, White starts from row 6 so we decrement the rows, and increment for black.
then the startrow is taken as row 6 or row 1.
the next condition works only if the column distance is 0 so we are moving straight up
- if the targetrow is directly above the current position and is an empty square we can move, i.e it returns true.
- if current position is the starting row for pawn and if the target row is +2 above and both the squares are empty then we can go up two squares.
The next if condition is if the square above is blocked, we can move to either diagonal only if the diagonal is not empty.

the next condition is if the target position is directly after en passant. it doesnt change the actual position of en passant as that will be assigned in the move function.

ParseMovesandFindPiece is a function, initially it was just the parse moves function but later i combined the find piece function due to logic ill explain soon.
first i assumed that all inputs are to be in algebraic notation. Nf3, Nxf3, Qg3 etc. this is different from the e3 e4 requirement in the project manual because i thought that it would be easier to do and made more sense to me (it was not easy).

moving on to the parameters, it takes in the game variable, a string for the input by user, then it by reference through pointers assigns the piece related to the move, and the target position and initial position.
initial position because findpiece was merged into it.

if the size of the input string is 2 then piece is assigned the P character for pawn and the file and rank are assigned individual characters. file is assigned th first character, rank is assigned the 2nd.

if the string is size 3 then we read the first character with toupper for simplicity then check if it is one of the 5 chess pieces with algebraic notation, and then acts similar to the first case.

if string size is 4, first we check if the piece is a pawn, then we if the 2nd character in the input isn't a 'x' which is algebraic notation for taking a piece. then we return false else we assign the piece variable 'P' for pawn and have a from variable for the name of the file we are taking from e.g in exf4, we take from the e file and move to the f file.

if the piece isnt a pawn then first like case 2 we turn the character to uppercase, then check if the piece is indeed one of the 5 pieces.
next we check the 4 pieces that exist in pairs: knight, rook, bishop, and queen incase it was promoted.. along with whether or not the 2nd character is a file name, this is for ambiguity's sake as the program may move the wrong piece if say two Knights can move to f3 and you did Nf3, with checking for the file name like in algebraic notation , Nbd3 for example, the computer will know which knight to move.
if the condition is true then the from position is assigned the 2nd character.
otherwise if the position isnt taking smth then we just return false.

outside of the condition it acts similar to prev cases.

now moving on, if the file and rank are out of boudns we return false.

the target position is then given its values, subtracted by characters to translate from ascii values, and a for loop is initiated to search for the piece on the board.
this is where the merging of parsemoves and findpiece occurs.
we go through the rows and columns and get a variable for a character for each square, then we check if it does not belong to the current player or if the piece isn't the same piece, if both these are true then we move onto the next square.

next we check if the file is an empty square and if the column doesnt match the right one
then we check if the piece is movable by calling movable, g is the board, r,c are the from position.
and then we assign the piece's position from r and c and turn found = true, if found is false then we just return false
 

