// ============================================================================
//  AI GAME ARCADE  
//  Computer Programming - Semester Project
//
//  Games : 1) Tic-Tac-Toe   2) Connect-4   3) Maze Runner   4) Number Guessing
//  Extras: login / register, saved scores in players.txt, leaderboard
//
//  Topics used : if-else, loops, arrays, functions, structures, pointers,
//                file handling.
// ============================================================================
#include <iostream>   // cin, cout
#include <fstream>    // ifstream, ofstream (file handling)
#include <string>     // string
#include <cstdlib>    // rand, srand, system
#include <ctime>      // time (to make random numbers different every run)
using namespace std;

// ----------------------------------------------------------------------------
//  GLOBAL VARIABLES
// ----------------------------------------------------------------------------
const int MAX_PLAYERS = 100;        // we can store 100 players at most

// numbers for the game results
const int WIN = 1;
const int LOSS = 2;
const int DRAW = 3;

// numbers for the games (these are the index numbers in the stats arrays)
const int TTT = 0;      // Tic-Tac-Toe
const int C4 = 1;       // Connect-4
const int MAZE = 2;     // Maze Runner
const int GUESS = 3;    // Number Guessing

// A structure = one "card" that keeps all information of one player
struct Player {
    string name;
    string password;
    int wins[4];        // wins   of each game   [0]=TTT [1]=C4 [2]=Maze [3]=Guess
    int losses[4];      // losses of each game
    int draws[4];       // draws  of each game
    int bestMaze;       // best maze score (lower is better, 0 = not played yet)
};

Player players[MAX_PLAYERS];    // array of all players
int playerCount = 0;            // how many players we have now

// POINTER to the player who is logged in.
// It stores the address of one box of the array players.
// NULL means "guest" (nobody is logged in, so nothing is saved).
Player *me = NULL;

// the function savePlayers is written later, so we declare it here first
void savePlayers();

// ============================================================================
//  PART 1 : SMALL HELPER FUNCTIONS
// ============================================================================

// Clears the screen
void clearScreen() {
    system("cls");
}

// Waits until the user presses a key
void pauseScreen() {
    system("pause");
}

// Asks the user for a number between low and high.
// It keeps asking until the user types a correct number.
int getNumber(string message, int low, int high) {
    int number;
    while (true) {
        cout << message;
        cin >> number;
        if (cin.fail()) {                 // the user typed letters, not a number
            cin.clear();                  // remove the error
            cin.ignore(1000, '\n');       // throw away the wrong text
            cout << "  Please type a number.\n";
            continue;
        }
        cin.ignore(1000, '\n');           // throw away the Enter key
        if (number >= low && number <= high) {
            return number;                // correct number
        }
        cout << "  The number must be from " << low << " to " << high << ".\n";
    }
}

// Returns a random number from 0 to n-1
int randomNumber(int n) {
    return rand() % n;
}

// ============================================================================
//  PART 2 : PLAYERS, LOGIN AND FILE HANDLING
// ============================================================================

// Sets all numbers of one player to zero.
// p is a pointer, so we use  ->  to reach the members.
void resetStats(Player *p) {
    for (int g = 0; g < 4; g++) {
        p->wins[g] = 0;
        p->losses[g] = 0;
        p->draws[g] = 0;
    }
    p->bestMaze = 0;
}

// Reads all players from players.txt (runs once when the program starts)
void loadPlayers() {
    ifstream file("players.txt");
    if (!file) {
        return;                  // file is not there yet, so start with no players
    }
    while (playerCount < MAX_PLAYERS) {
        Player p;
        file >> p.name >> p.password;
        for (int g = 0; g < 4; g++) {
            file >> p.wins[g] >> p.losses[g] >> p.draws[g];
        }
        file >> p.bestMaze;
        if (!file) {
            break;               // no more players in the file
        }
        players[playerCount] = p;
        playerCount++;
    }
    file.close();
}

// Writes all players into players.txt (one line for each player)
void savePlayers() {
    ofstream file("players.txt");
    for (int i = 0; i < playerCount; i++) {
        file << players[i].name << " " << players[i].password;
        for (int g = 0; g < 4; g++) {
            file << " " << players[i].wins[g]
                 << " " << players[i].losses[g]
                 << " " << players[i].draws[g];
        }
        file << " " << players[i].bestMaze << "\n";
    }
    file.close();
}

// Looks for a name in the array. Returns its index, or -1 if it is not found.
int findPlayer(string name) {
    for (int i = 0; i < playerCount; i++) {
        if (players[i].name == name) {
            return i;
        }
    }
    return -1;
}

// Makes a new account. Returns true if it was created.
bool registerPlayer() {
    if (playerCount >= MAX_PLAYERS) {
        cout << "Sorry, the player list is full.\n";
        return false;
    }
    string name, password;

    // ask for a name until it is good
    while (true) {
        cout << "Choose a name (3 to 15 letters, no spaces): ";
        cin >> name;
        if (name.length() < 3 || name.length() > 15) {
            cout << "  The name must have 3 to 15 characters.\n";
        } else if (findPlayer(name) != -1) {
            cout << "  This name is already taken.\n";
        } else {
            break;
        }
    }

    // ask for a password until it is good
    while (true) {
        cout << "Choose a password (3 to 15 characters, no spaces): ";
        cin >> password;
        if (password.length() >= 3 && password.length() <= 15) {
            break;
        }
        cout << "  The password must have 3 to 15 characters.\n";
    }
    cin.ignore(1000, '\n');

    players[playerCount].name = name;
    players[playerCount].password = password;
    resetStats(&players[playerCount]);     // &  gives the address of the box
    me = &players[playerCount];            // the pointer now points to this player
    playerCount++;
    savePlayers();
    cout << "Account created. Welcome, " << name << "!\n";
    return true;
}

// Login. The user has 3 tries. Returns true if the login is correct.
bool loginPlayer() {
    for (int tries = 1; tries <= 3; tries++) {
        string name, password;
        cout << "Name: ";
        cin >> name;
        cout << "Password: ";
        cin >> password;
        cin.ignore(1000, '\n');

        int index = findPlayer(name);
        if (index != -1 && players[index].password == password) {
            me = &players[index];          // the pointer now points to this player
            cout << "Login successful. Welcome back, " << name << "!\n";
            return true;
        }
        cout << "Wrong name or password. (" << 3 - tries << " tries left)\n";
    }
    return false;
}

// Adds one game result to the logged-in player and saves the file
void updateStats(int game, int result) {
    if (me == NULL) {
        return;                  // guest: nothing to save
    }
    if (result == WIN) {
        me->wins[game]++;
    } else if (result == LOSS) {
        me->losses[game]++;
    } else {
        me->draws[game]++;
    }
    savePlayers();
}

// ============================================================================
//  PART 3 : GAME 1 - TIC-TAC-TOE
// ============================================================================

// Puts a space in all 9 boxes (empty board)
void setupTTT(char b[3][3]) {
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            b[r][c] = ' ';
        }
    }
}

// Shows the board. An empty box shows its number (1 to 9).
void showTTT(char b[3][3]) {
    cout << "\n";
    for (int r = 0; r < 3; r++) {
        cout << "   ";
        for (int c = 0; c < 3; c++) {
            if (b[r][c] == ' ') {
                cout << " " << (r * 3 + c + 1) << " ";
            } else {
                cout << " " << b[r][c] << " ";
            }
            if (c < 2) {
                cout << "|";
            }
        }
        cout << "\n";
        if (r < 2) {
            cout << "   ---+---+---\n";
        }
    }
    cout << "\n";
}

// Returns 'X' or 'O' if someone has 3 in a line. Otherwise returns ' '.
char winnerTTT(char b[3][3]) {
    for (int i = 0; i < 3; i++) {
        // row i
        if (b[i][0] != ' ' && b[i][0] == b[i][1] && b[i][1] == b[i][2]) {
            return b[i][0];
        }
        // column i
        if (b[0][i] != ' ' && b[0][i] == b[1][i] && b[1][i] == b[2][i]) {
            return b[0][i];
        }
    }
    // two diagonals
    if (b[0][0] != ' ' && b[0][0] == b[1][1] && b[1][1] == b[2][2]) {
        return b[0][0];
    }
    if (b[0][2] != ' ' && b[0][2] == b[1][1] && b[1][1] == b[2][0]) {
        return b[0][2];
    }
    return ' ';
}

// Returns true if all boxes are used
bool fullTTT(char b[3][3]) {
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            if (b[r][c] == ' ') {
                return false;
            }
        }
    }
    return true;
}

// EASY computer: chooses any empty box (returns 0 to 8)
int randomMoveTTT(char b[3][3]) {
    int r, c;
    do {
        r = randomNumber(3);
        c = randomNumber(3);
    } while (b[r][c] != ' ');         // repeat until the box is empty
    return r * 3 + c;
}

// Checks if 'mark' can win with ONE move.
// Returns that box (0 to 8), or -1 if there is no winning move.
int winningBoxTTT(char b[3][3], char mark) {
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            if (b[r][c] == ' ') {
                b[r][c] = mark;                          // try the move
                bool wins = (winnerTTT(b) == mark);      // does it win?
                b[r][c] = ' ';                           // take the move back
                if (wins) {
                    return r * 3 + c;
                }
            }
        }
    }
    return -1;
}

// SMART computer. It follows these rules, one after another:
//   1. If I can win now, do it.
//   2. If the human can win next move, block him.
//   3. Take the centre box.
//   4. Take a corner box.
//   5. Take any empty box.
int smartMoveTTT(char b[3][3], char comp, char human) {
    int box = winningBoxTTT(b, comp);        // rule 1
    if (box != -1) {
        return box;
    }
    box = winningBoxTTT(b, human);           // rule 2
    if (box != -1) {
        return box;
    }
    if (b[1][1] == ' ') {                    // rule 3
        return 4;
    }
    int corners[4] = { 0, 2, 6, 8 };         // rule 4
    for (int i = 0; i < 4; i++) {
        if (b[corners[i] / 3][corners[i] % 3] == ' ') {
            return corners[i];
        }
    }
    return randomMoveTTT(b);                 // rule 5
}

// Plays one full game of Tic-Tac-Toe
void playTTT() {
    clearScreen();
    cout << "===== TIC-TAC-TOE =====\n";
    cout << "1. Play against the computer\n";
    cout << "2. Two players (same keyboard)\n";
    cout << "3. Back\n";
    int mode = getNumber("Choose: ", 1, 3);
    if (mode == 3) {
        return;
    }

    int level = 1;
    char human = 'X', comp = 'O';
    if (mode == 1) {
        cout << "\nLevel:  1. Easy   2. Smart\n";
        level = getNumber("Choose level: ", 1, 2);
        cout << "\n1. I play first (X)   2. Computer plays first (X)\n";
        int first = getNumber("Choose: ", 1, 2);
        if (first == 2) {
            human = 'O';
            comp = 'X';
        }
    }

    char board[3][3];
    setupTTT(board);
    char turn = 'X';              // X always starts
    char winner = ' ';
    int lastBox = 0;              // the box the computer played last (0 = none)

    while (true) {
        clearScreen();
        cout << "===== TIC-TAC-TOE =====\n";
        if (mode == 1) {
            cout << "You = " << human << "    Computer = " << comp << "\n";
        }
        showTTT(board);
        if (lastBox != 0) {
            cout << "Computer played box " << lastBox << ".\n";
            lastBox = 0;
        }

        int box;
        if (mode == 2 || turn == human) {
            // human turn: ask until the box is 1 to 9 and empty
            cout << "Player " << turn << "'s turn.\n";
            while (true) {
                box = getNumber("Choose a box (1-9): ", 1, 9) - 1;
                if (board[box / 3][box % 3] == ' ') {
                    break;
                }
                cout << "  That box is already used.\n";
            }
        } else {
            // computer turn
            if (level == 1) {
                box = randomMoveTTT(board);
            } else {
                box = smartMoveTTT(board, comp, human);
            }
            lastBox = box + 1;
        }

        board[box / 3][box % 3] = turn;       // put the mark on the board
        winner = winnerTTT(board);
        if (winner != ' ' || fullTTT(board)) {
            break;                            // game is over
        }
        if (turn == 'X') {                    // change the turn
            turn = 'O';
        } else {
            turn = 'X';
        }
    }

    // show the result
    clearScreen();
    cout << "===== TIC-TAC-TOE =====\n";
    showTTT(board);
    if (winner == ' ') {
        cout << "It is a DRAW!\n";
        if (mode == 1) {
            updateStats(TTT, DRAW);
        }
    } else if (mode == 2) {
        cout << "Player " << winner << " WINS!\n";
    } else if (winner == human) {
        cout << "Congratulations, YOU WIN!\n";
        updateStats(TTT, WIN);
    } else {
        cout << "The computer wins. Better luck next time!\n";
        updateStats(TTT, LOSS);
    }
    pauseScreen();
}

// ============================================================================
//  PART 4 : GAME 2 - CONNECT-4
// ============================================================================
const int ROWS = 6;     // the board has 6 rows
const int COLS = 7;     // and 7 columns

// Puts '.' in all places (empty board)
void setupC4(char g[ROWS][COLS]) {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            g[r][c] = '.';
        }
    }
}

// Shows the board with the column numbers
void showC4(char g[ROWS][COLS]) {
    cout << "\n";
    for (int c = 0; c < COLS; c++) {
        cout << "  " << c + 1 << " ";
    }
    cout << "\n";
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            cout << "  " << g[r][c] << " ";
        }
        cout << "\n";
    }
    cout << "\n";
}

// Drops a disc in a column. It falls down to the lowest empty place.
// Returns the row where it stopped, or -1 if the column is full.
int dropDisc(char g[ROWS][COLS], int col, char mark) {
    for (int r = ROWS - 1; r >= 0; r--) {      // start at the bottom row
        if (g[r][col] == '.') {
            g[r][col] = mark;
            return r;
        }
    }
    return -1;
}

// Returns true if the whole board is full
bool fullC4(char g[ROWS][COLS]) {
    for (int c = 0; c < COLS; c++) {
        if (g[0][c] == '.') {          // the top row still has an empty place
            return false;
        }
    }
    return true;
}

// Returns true if 'mark' has 4 discs in a line (4 kinds of lines to check)
bool fourInRow(char g[ROWS][COLS], char mark) {
    // 1) horizontal  ( - )
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c <= COLS - 4; c++) {
            if (g[r][c] == mark && g[r][c + 1] == mark &&
                g[r][c + 2] == mark && g[r][c + 3] == mark) {
                return true;
            }
        }
    }
    // 2) vertical  ( | )
    for (int r = 0; r <= ROWS - 4; r++) {
        for (int c = 0; c < COLS; c++) {
            if (g[r][c] == mark && g[r + 1][c] == mark &&
                g[r + 2][c] == mark && g[r + 3][c] == mark) {
                return true;
            }
        }
    }
    // 3) diagonal going down to the right  ( \ )
    for (int r = 0; r <= ROWS - 4; r++) {
        for (int c = 0; c <= COLS - 4; c++) {
            if (g[r][c] == mark && g[r + 1][c + 1] == mark &&
                g[r + 2][c + 2] == mark && g[r + 3][c + 3] == mark) {
                return true;
            }
        }
    }
    // 4) diagonal going down to the left  ( / )
    for (int r = 0; r <= ROWS - 4; r++) {
        for (int c = 3; c < COLS; c++) {
            if (g[r][c] == mark && g[r + 1][c - 1] == mark &&
                g[r + 2][c - 2] == mark && g[r + 3][c - 3] == mark) {
                return true;
            }
        }
    }
    return false;
}

// Checks if 'mark' can win with ONE disc.
// Returns that column (0 to 6), or -1 if there is no winning column.
int winningColumnC4(char g[ROWS][COLS], char mark) {
    for (int col = 0; col < COLS; col++) {
        int row = dropDisc(g, col, mark);        // try the move
        if (row != -1) {
            bool wins = fourInRow(g, mark);
            g[row][col] = '.';                   // take the move back
            if (wins) {
                return col;
            }
        }
    }
    return -1;
}

// EASY computer: any column that is not full
int randomColumnC4(char g[ROWS][COLS]) {
    int col;
    do {
        col = randomNumber(COLS);
    } while (g[0][col] != '.');
    return col;
}

// SMART computer. Rules, one after another:
//   1. If I can win now, do it.
//   2. If the human can win next move, block him.
//   3. Prefer the middle columns (they are more useful).
int smartColumnC4(char g[ROWS][COLS], char comp, char human) {
    int col = winningColumnC4(g, comp);      // rule 1
    if (col != -1) {
        return col;
    }
    col = winningColumnC4(g, human);         // rule 2
    if (col != -1) {
        return col;
    }
    int order[7] = { 3, 2, 4, 1, 5, 0, 6 };  // rule 3: middle first
    for (int i = 0; i < COLS; i++) {
        if (g[0][order[i]] == '.') {
            return order[i];
        }
    }
    return randomColumnC4(g);
}

// Plays one full game of Connect-4
void playC4() {
    clearScreen();
    cout << "===== CONNECT-4 =====\n";
    cout << "1. Play against the computer\n";
    cout << "2. Two players (same keyboard)\n";
    cout << "3. Back\n";
    int mode = getNumber("Choose: ", 1, 3);
    if (mode == 3) {
        return;
    }

    int level = 1;
    char human = 'R', comp = 'Y';          // R = Red, Y = Yellow
    if (mode == 1) {
        cout << "\nLevel:  1. Easy   2. Smart\n";
        level = getNumber("Choose level: ", 1, 2);
        cout << "\n1. I play first (R)   2. Computer plays first (R)\n";
        int first = getNumber("Choose: ", 1, 2);
        if (first == 2) {
            human = 'Y';
            comp = 'R';
        }
    }

    char g[ROWS][COLS];
    setupC4(g);
    char turn = 'R';                       // Red always starts
    char winner = ' ';
    bool gameOver = false;
    int lastCol = 0;                       // column the computer played last (0 = none)

    while (gameOver == false) {
        clearScreen();
        cout << "===== CONNECT-4 =====\n";
        if (mode == 1) {
            cout << "You = " << human << "    Computer = " << comp << "\n";
        }
        showC4(g);
        if (lastCol != 0) {
            cout << "Computer played column " << lastCol << ".\n";
            lastCol = 0;
        }

        int col;
        if (mode == 2 || turn == human) {
            // human turn
            cout << "Player " << turn << "'s turn.\n";
            while (true) {
                col = getNumber("Choose a column (1-7): ", 1, 7) - 1;
                if (g[0][col] == '.') {
                    break;
                }
                cout << "  That column is full.\n";
            }
        } else {
            // computer turn
            if (level == 1) {
                col = randomColumnC4(g);
            } else {
                col = smartColumnC4(g, comp, human);
            }
            lastCol = col + 1;
        }

        dropDisc(g, col, turn);
        if (fourInRow(g, turn)) {
            winner = turn;
            gameOver = true;
        } else if (fullC4(g)) {
            gameOver = true;
        }
        if (turn == 'R') {                 // change the turn
            turn = 'Y';
        } else {
            turn = 'R';
        }
    }

    // show the result
    clearScreen();
    cout << "===== CONNECT-4 =====\n";
    showC4(g);
    if (winner == ' ') {
        cout << "It is a DRAW!\n";
        if (mode == 1) {
            updateStats(C4, DRAW);
        }
    } else if (mode == 2) {
        cout << "Player " << winner << " WINS!\n";
    } else if (winner == human) {
        cout << "Congratulations, YOU WIN!\n";
        updateStats(C4, WIN);
    } else {
        cout << "The computer wins. Better luck next time!\n";
        updateStats(C4, LOSS);
    }
    pauseScreen();
}

// ============================================================================
//  PART 5 : GAME 3 - MAZE RUNNER
// ============================================================================
// '#' = wall    ' ' = free path    'E' = exit
// The player starts at row 1, column 1.

string maze1[9] = {
    "###############",
    "#   #       # #",
    "### # ##### # #",
    "# # #     # # #",
    "# # # ### # # #",
    "#   #   # #   #",
    "# ####### ### #",
    "#         #  E#",
    "###############"
};

string maze2[11] = {
    "#####################",
    "#   #     #   #     #",
    "### ##### # # # ### #",
    "# # #   #   # #   # #",
    "# # # # ##### ### # #",
    "# #   #   #   #   # #",
    "# ####### # ### ### #",
    "#       # #       # #",
    "# ##### # ######### #",
    "#     #            E#",
    "#####################"
};

string maze3[13] = {
    "#########################",
    "# #   #   #             #",
    "# # ### # # ####### ### #",
    "# #     #   #     #   # #",
    "# ##### ##### # ##### # #",
    "#     #   #   # #   # # #",
    "##### ### # ##### # # ###",
    "#   #   # #   #   # #   #",
    "# # ### # ### # ### # # #",
    "# #   # #     #   # # # #",
    "# ### # ######### # ### #",
    "#   #             #    E#",
    "#########################"
};

string maze[13];        // the maze we are playing now
int mazeRows;           // number of rows of this maze
int mazeCols;           // number of columns of this maze

// Copies the chosen maze (1, 2 or 3) into the array maze
void loadMaze(int choice) {
    if (choice == 1) {
        mazeRows = 9;
        mazeCols = 15;
        for (int r = 0; r < mazeRows; r++) {
            maze[r] = maze1[r];
        }
    } else if (choice == 2) {
        mazeRows = 11;
        mazeCols = 21;
        for (int r = 0; r < mazeRows; r++) {
            maze[r] = maze2[r];
        }
    } else {
        mazeRows = 13;
        mazeCols = 25;
        for (int r = 0; r < mazeRows; r++) {
            maze[r] = maze3[r];
        }
    }
}

// Shows the maze. '@' is the player.
void showMaze(int pr, int pc) {
    cout << "\n";
    for (int r = 0; r < mazeRows; r++) {
        cout << "  ";
        for (int c = 0; c < mazeCols; c++) {
            if (r == pr && c == pc) {
                cout << "@ ";
            } else {
                cout << maze[r][c] << " ";
            }
        }
        cout << "\n";
    }
    cout << "\n";
}

// The hint tells in which direction the exit is.
// The exit is always at the bottom-right corner of the maze.
void showHint(int pr, int pc) {
    int exitRow = mazeRows - 2;
    int exitCol = mazeCols - 2;
    cout << "HINT: the exit is";
    if (exitRow > pr) cout << " DOWN";
    if (exitRow < pr) cout << " UP";
    if (exitCol > pc) cout << " RIGHT";
    if (exitCol < pc) cout << " LEFT";
    cout << " from you.\n";
}

// Plays one maze
void playMaze() {
    clearScreen();
    cout << "===== MAZE RUNNER =====\n";
    cout << "Reach the exit E.\n";
    cout << "Keys: W = up   A = left   S = down   D = right   H = hint   Q = quit\n";
    cout << "Score = moves + 5 for every hint (lower is better).\n\n";
    cout << "Choose a maze:  1. Small   2. Medium   3. Large   4. Back\n";
    int choice = getNumber("Choose: ", 1, 4);
    if (choice == 4) {
        return;
    }
    loadMaze(choice);

    int pr = 1, pc = 1;             // player row and column
    int moves = 0, hints = 0;
    bool wantHint = false;
    string message = "";

    while (maze[pr][pc] != 'E') {
        clearScreen();
        cout << "===== MAZE RUNNER =====   Moves: " << moves
             << "   Hints used: " << hints << "\n";
        showMaze(pr, pc);
        if (wantHint == true) {
            showHint(pr, pc);
            wantHint = false;
        }
        if (message != "") {
            cout << message << "\n";
            message = "";
        }

        char key;
        cout << "Move (W/A/S/D, H = hint, Q = quit): ";
        cin >> key;
        cin.ignore(1000, '\n');

        int nr = pr, nc = pc;       // the new position we want to go to
        if (key == 'w' || key == 'W') {
            nr--;
        } else if (key == 's' || key == 'S') {
            nr++;
        } else if (key == 'a' || key == 'A') {
            nc--;
        } else if (key == 'd' || key == 'D') {
            nc++;
        } else if (key == 'h' || key == 'H') {
            wantHint = true;
            hints++;
            continue;               // go back to the start of the loop
        } else if (key == 'q' || key == 'Q') {
            cout << "You gave up.\n";
            updateStats(MAZE, LOSS);
            pauseScreen();
            return;
        } else {
            message = "Please use W, A, S, D, H or Q.";
            continue;
        }

        if (maze[nr][nc] == '#') {
            message = "That is a wall!";
        } else {
            pr = nr;                // move the player
            pc = nc;
            moves++;
        }
    }

    // the player reached the exit
    int score = moves + 5 * hints;
    clearScreen();
    cout << "===== MAZE RUNNER =====\n";
    cout << "\nCONGRATULATIONS! You found the exit!\n";
    cout << "Moves: " << moves << "   Hints: " << hints << "   Score: " << score << "\n";
    updateStats(MAZE, WIN);
    if (me != NULL) {
        if (me->bestMaze == 0 || score < me->bestMaze) {
            me->bestMaze = score;
            savePlayers();
            cout << "NEW PERSONAL BEST!\n";
        }
    }
    pauseScreen();
}

// ============================================================================
//  PART 6 : GAME 4 - NUMBER GUESSING
// ============================================================================

// Mode 1: YOU guess the computer's number
void youGuess() {
    int secret = randomNumber(100) + 1;      // a number from 1 to 100
    int maxTries = 7;
    cout << "\nI am thinking of a number from 1 to 100.\n";
    cout << "You have " << maxTries << " tries.\n\n";

    for (int tries = 1; tries <= maxTries; tries++) {
        cout << "Try " << tries << " of " << maxTries << "\n";
        int guess = getNumber("Your guess: ", 1, 100);
        if (guess == secret) {
            cout << "\nCorrect! You found it in " << tries << " tries.\n";
            updateStats(GUESS, WIN);
            return;
        } else if (guess < secret) {
            cout << "  Too low. Try a bigger number.\n";
        } else {
            cout << "  Too high. Try a smaller number.\n";
        }
    }
    cout << "\nYou lost. My number was " << secret << ".\n";
    updateStats(GUESS, LOSS);
}

// Mode 2: the COMPUTER guesses YOUR number.
// It always guesses the middle of the possible numbers, so every answer
// removes half of the numbers. (This idea is called "binary search".)
void computerGuesses() {
    cout << "\nThink of a number from 1 to 100 and keep it in your mind.\n";
    cout << "I will try to guess it!\n\n";
    int low = 1, high = 100;
    int tries = 0;
    while (low <= high) {
        int guess = (low + high) / 2;        // the middle number
        tries++;
        cout << "My guess is " << guess << "\n";
        cout << "1. Correct   2. My number is higher   3. My number is lower\n";
        int answer = getNumber("Your answer: ", 1, 3);
        if (answer == 1) {
            cout << "\nI found your number in " << tries << " guesses!\n";
            return;
        } else if (answer == 2) {
            low = guess + 1;                 // throw away the lower half
        } else {
            high = guess - 1;                // throw away the upper half
        }
    }
    cout << "\nYour answers do not match. Did you change your number?\n";
}

void playGuess() {
    clearScreen();
    cout << "===== NUMBER GUESSING =====\n";
    cout << "1. I guess the computer's number\n";
    cout << "2. The computer guesses my number\n";
    cout << "3. Back\n";
    int mode = getNumber("Choose: ", 1, 3);
    if (mode == 1) {
        youGuess();
        pauseScreen();
    } else if (mode == 2) {
        computerGuesses();
        pauseScreen();
    }
}

// ============================================================================
//  PART 7 : LEADERBOARD
// ============================================================================

// Total wins / losses / draws of one player (all games together)
int totalWins(Player *p) {
    return p->wins[0] + p->wins[1] + p->wins[2] + p->wins[3];
}
int totalLosses(Player *p) {
    return p->losses[0] + p->losses[1] + p->losses[2] + p->losses[3];
}
int totalDraws(Player *p) {
    return p->draws[0] + p->draws[1] + p->draws[2] + p->draws[3];
}

// Shows all players, the one with most wins first (bubble sort)
void showLeaderboard() {
    clearScreen();
    cout << "============ LEADERBOARD ============\n";
    if (playerCount == 0) {
        cout << "No players yet.\n";
        pauseScreen();
        return;
    }

    // We sort a COPY of the array, so the original array (and the pointer me)
    // stay unchanged.
    Player sorted[MAX_PLAYERS];
    for (int i = 0; i < playerCount; i++) {
        sorted[i] = players[i];
    }

    // bubble sort: compare two neighbours and swap them if they are in the wrong order
    for (int i = 0; i < playerCount - 1; i++) {
        for (int j = 0; j < playerCount - 1 - i; j++) {
            if (totalWins(&sorted[j]) < totalWins(&sorted[j + 1])) {
                Player temp = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = temp;
            }
        }
    }

    cout << "Rank\tName\t\tWins\tLosses\tDraws\tBestMaze\n";
    cout << "-----------------------------------------------------------\n";
    for (int i = 0; i < playerCount; i++) {
        cout << i + 1 << "\t" << sorted[i].name << "\t\t"
             << totalWins(&sorted[i]) << "\t"
             << totalLosses(&sorted[i]) << "\t"
             << totalDraws(&sorted[i]) << "\t";
        if (sorted[i].bestMaze == 0) {
            cout << "-";
        } else {
            cout << sorted[i].bestMaze;
        }
        cout << "\n";
    }

    // the stats of the logged-in player
    if (me != NULL) {
        cout << "\nYour stats (" << me->name << ")\n";
        cout << "  Tic-Tac-Toe     : " << me->wins[TTT] << " W / "
             << me->losses[TTT] << " L / " << me->draws[TTT] << " D\n";
        cout << "  Connect-4       : " << me->wins[C4] << " W / "
             << me->losses[C4] << " L / " << me->draws[C4] << " D\n";
        cout << "  Maze Runner     : " << me->wins[MAZE] << " finished / "
             << me->losses[MAZE] << " gave up\n";
        cout << "  Number Guessing : " << me->wins[GUESS] << " W / "
             << me->losses[GUESS] << " L\n";
    } else {
        cout << "\n(You are a guest. Register to save your scores.)\n";
    }
    pauseScreen();
}

// ============================================================================
//  PART 8 : MENUS AND MAIN
// ============================================================================

// First screen: login, register or guest. Returns false if the user wants to exit.
bool startScreen() {
    while (true) {
        clearScreen();
        cout << "==============================\n";
        cout << "       AI GAME ARCADE\n";
        cout << "==============================\n";
        cout << "1. Login\n";
        cout << "2. Register (new account)\n";
        cout << "3. Play as guest (scores are not saved)\n";
        cout << "4. Exit\n";
        int choice = getNumber("Choose: ", 1, 4);

        if (choice == 1) {
            if (loginPlayer()) {
                pauseScreen();
                return true;
            }
            cout << "Too many wrong tries.\n";
            pauseScreen();
        } else if (choice == 2) {
            if (registerPlayer()) {
                pauseScreen();
                return true;
            }
            pauseScreen();
        } else if (choice == 3) {
            me = NULL;
            return true;
        } else {
            return false;
        }
    }
}

// The main menu. It repeats until the player chooses Exit.
void mainMenu() {
    int choice;
    do {
        clearScreen();
        cout << "==============================\n";
        cout << "       AI GAME ARCADE\n";
        cout << "==============================\n";
        if (me != NULL) {
            cout << "Player: " << me->name << "\n\n";
        } else {
            cout << "Player: guest\n\n";
        }
        cout << "1. Tic-Tac-Toe\n";
        cout << "2. Connect-4\n";
        cout << "3. Maze Runner\n";
        cout << "4. Number Guessing\n";
        cout << "5. Leaderboard\n";
        cout << "6. Exit\n";
        choice = getNumber("Choose: ", 1, 6);

        if (choice == 1) {
            playTTT();
        } else if (choice == 2) {
            playC4();
        } else if (choice == 3) {
            playMaze();
        } else if (choice == 4) {
            playGuess();
        } else if (choice == 5) {
            showLeaderboard();
        } else {
            cout << "\nThanks for playing. Goodbye!\n";
        }
    } while (choice != 6);
}

int main() {
    srand((unsigned)time(0));   // different random numbers every time we run
    loadPlayers();          // read the saved players from the file
    if (startScreen()) {    // login / register / guest
        mainMenu();         // show the main menu
    }
    savePlayers();          // save everything before closing
    return 0;
}
