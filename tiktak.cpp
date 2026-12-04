
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <limits>
#include <windows.h>

using namespace std;

// Structure for storing game statistics
struct Statistics {
    int xWins = 0;
    int oWins = 0;
    int draws = 0;
    int totalGames = 0;
};

// Function to set console text color
void setColor(int color) {
    SetConsoleTextAttribute(
        GetStdHandle(STD_OUTPUT_HANDLE),
        color
    );
}

// Normal console color
const int NORMAL_COLOR =
    FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;

// Bright green
const int GREEN_COLOR =
    FOREGROUND_GREEN | FOREGROUND_INTENSITY;

// Bright yellow
const int YELLOW_COLOR =
    FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;

// Function to get valid numerical input
int getNumber(string message, int minimum, int maximum) {
    int number;

    while (true) {
        cout << message;

        if (cin >> number && number >= minimum && number <= maximum) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return number;
        }

        cout << "Invalid input! Please try again.\n";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Function to get player names
string getName(string message) {
    string name;

    while (true) {
        cout << message;
        getline(cin, name);

        if (!name.empty())
            return name;

        cout << "Name cannot be empty. Try again.\n";
    }
}

// Check whether a position is available
bool isAvailable(char board[], int position) {
    return board[position] != 'X' && board[position] != 'O';
}

// Check whether a player has won and identify winning positions
bool findWinningLine(char board[], char player, int line[]) {

    // Check rows
    for (int i = 0; i < 9; i += 3) {
        if (board[i] == player &&
            board[i + 1] == player &&
            board[i + 2] == player) {

            line[0] = i;
            line[1] = i + 1;
            line[2] = i + 2;

            return true;
        }
    }

    // Check columns
    for (int i = 0; i < 3; i++) {
        if (board[i] == player &&
            board[i + 3] == player &&
            board[i + 6] == player) {

            line[0] = i;
            line[1] = i + 3;
            line[2] = i + 6;

            return true;
        }
    }

    // Check first diagonal
    if (board[0] == player &&
        board[4] == player &&
        board[8] == player) {

        line[0] = 0;
        line[1] = 4;
        line[2] = 8;

        return true;
    }

    // Check second diagonal
    if (board[2] == player &&
        board[4] == player &&
        board[6] == player) {

        line[0] = 2;
        line[1] = 4;
        line[2] = 6;

        return true;
    }

    return false;
}

// Check whether a player has won
bool checkWinner(char board[], char player) {
    int line[3];
    return findWinningLine(board, player, line);
}

// Check whether the board is full
bool checkDraw(char board[]) {
    for (int i = 0; i < 9; i++) {
        if (isAvailable(board, i))
            return false;
    }

    return true;
}

// Display one board position
void displayCell(char board[], int position, int winningLine[]) {

    bool highlight = false;

    for (int i = 0; i < 3; i++) {
        if (winningLine[i] == position)
            highlight = true;
    }

    if (highlight) {

        // Highlight winning cell in bright green
        setColor(GREEN_COLOR);

        cout << "[" << board[position] << "]";

        // Restore normal color
        setColor(NORMAL_COLOR);
    }
    else {
        cout << " " << board[position] << " ";
    }
}

// Display the game board and highlight winning positions
void displayBoard(char board[], int winningLine[] = nullptr) {

    int emptyLine[3] = {-1, -1, -1};

    if (winningLine == nullptr)
        winningLine = emptyLine;

    cout << "\n";

    cout << "     |     |     \n";

    displayCell(board, 0, winningLine);
    cout << " | ";
    displayCell(board, 1, winningLine);
    cout << " | ";
    displayCell(board, 2, winningLine);
    cout << "\n";

    cout << "_____|_____|_____\n";

    cout << "     |     |     \n";

    displayCell(board, 3, winningLine);
    cout << " | ";
    displayCell(board, 4, winningLine);
    cout << " | ";
    displayCell(board, 5, winningLine);
    cout << "\n";

    cout << "_____|_____|_____\n";

    cout << "     |     |     \n";

    displayCell(board, 6, winningLine);
    cout << " | ";
    displayCell(board, 7, winningLine);
    cout << " | ";
    displayCell(board, 8, winningLine);
    cout << "\n";

    cout << "     |     |     \n\n";
}

// Generate a random available position
int randomMove(char board[]) {

    int available[9];
    int count = 0;

    for (int i = 0; i < 9; i++) {
        if (isAvailable(board, i)) {
            available[count] = i;
            count++;
        }
    }

    if (count == 0)
        return -1;

    return available[rand() % count];
}

// Medium difficulty computer strategy
int mediumMove(char board[]) {

    // Try to win
    for (int i = 0; i < 9; i++) {

        if (isAvailable(board, i)) {

            board[i] = 'O';

            if (checkWinner(board, 'O')) {
                board[i] = '1' + i;
                return i;
            }

            board[i] = '1' + i;
        }
    }

    // Block the player from winning
    for (int i = 0; i < 9; i++) {

        if (isAvailable(board, i)) {

            board[i] = 'X';

            if (checkWinner(board, 'X')) {
                board[i] = '1' + i;
                return i;
            }

            board[i] = '1' + i;
        }
    }

    // Take the center
    if (isAvailable(board, 4))
        return 4;

    // Take a corner
    int corners[] = {0, 2, 6, 8};

    for (int i = 0; i < 4; i++) {
        if (isAvailable(board, corners[i]))
            return corners[i];
    }

    return randomMove(board);
}

// Minimax algorithm for Hard difficulty
int minimax(char board[], bool computerTurn, int depth) {

    if (checkWinner(board, 'O'))
        return 10 - depth;

    if (checkWinner(board, 'X'))
        return depth - 10;

    if (checkDraw(board))
        return 0;

    if (computerTurn) {

        int bestScore = -1000;

        for (int i = 0; i < 9; i++) {

            if (isAvailable(board, i)) {

                board[i] = 'O';

                int score = minimax(board, false, depth + 1);

                board[i] = '1' + i;

                if (score > bestScore)
                    bestScore = score;
            }
        }

        return bestScore;
    }

    else {

        int bestScore = 1000;

        for (int i = 0; i < 9; i++) {

            if (isAvailable(board, i)) {

                board[i] = 'X';

                int score = minimax(board, true, depth + 1);

                board[i] = '1' + i;

                if (score < bestScore)
                    bestScore = score;
            }
        }

        return bestScore;
    }
}

// Find the best move for Hard difficulty
int hardMove(char board[]) {

    int bestScore = -1000;
    int bestMove = -1;

    for (int i = 0; i < 9; i++) {

        if (isAvailable(board, i)) {

            board[i] = 'O';

            int score = minimax(board, false, 0);

            board[i] = '1' + i;

            if (score > bestScore) {
                bestScore = score;
                bestMove = i;
            }
        }
    }

    return bestMove;
}

// Computer move depending on difficulty
void computerMove(char board[], int difficulty) {

    int move = -1;

    if (difficulty == 1) {

        // Easy: Random moves
        move = randomMove(board);

        cout << "\nComputer makes a random move.\n";
    }

    else if (difficulty == 2) {

        // Medium: 50% random and 50% strategic
        if (rand() % 100 < 50) {

            move = randomMove(board);

            cout << "\nComputer makes a random move.\n";
        }

        else {

            move = mediumMove(board);

            cout << "\nComputer makes a strategic move.\n";
        }
    }

    else {

        // Hard: Minimax algorithm
        move = hardMove(board);

        cout << "\nComputer makes its best move.\n";
    }

    if (move != -1) {
        board[move] = 'O';

        cout << "Computer chooses position " << move + 1 << ".\n";
    }
}

// Display scoreboard
void displayScoreboard(
    Statistics stats,
    string xName,
    string oName
) {

    cout << "\n========== SCOREBOARD ==========\n";

    cout << xName << " (X) wins: " << stats.xWins << endl;
    cout << oName << " (O) wins: " << stats.oWins << endl;
    cout << "Draws: " << stats.draws << endl;
    cout << "Total games: " << stats.totalGames << endl;

    cout << "================================\n";
}

// Display tournament results
void displayTournamentResults(
    Statistics tournament,
    string xName,
    string oName
) {

    cout << "\n========== TOURNAMENT RESULTS ==========\n";

    displayScoreboard(tournament, xName, oName);

    if (tournament.xWins > tournament.oWins) {
        cout << "\nTOURNAMENT CHAMPION: " << xName << "!\n";
    }

    else if (tournament.oWins > tournament.xWins) {
        cout << "\nTOURNAMENT CHAMPION: " << oName << "!\n";
    }

    else {
        cout << "\nTHE TOURNAMENT ENDED IN A TIE!\n";
    }

    cout << "========================================\n";
}

// Play one match
void playMatch(
    string xName,
    string oName,
    int mode,
    int difficulty,
    Statistics &overallStats,
    Statistics &competitionStats
) {

    char board[9] = {
        '1', '2', '3',
        '4', '5', '6',
        '7', '8', '9'
    };

    char player = 'X';

    int choice;
    int winningLine[3] = {-1, -1, -1};

    cout << "\n========== NEW MATCH ==========\n";

    cout << xName << " is X.\n";
    cout << oName << " is O.\n";

    displayBoard(board);

    while (true) {

        // Human player's turn
        if (player == 'X' || mode == 1) {

            string currentName =
                (player == 'X') ? xName : oName;

            cout << currentName << " (" << player << ")";
            cout << ", enter a position (1-9): ";

            if (!(cin >> choice)) {

                cout << "Invalid input! Enter a number.\n";

                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                continue;
            }

            if (choice < 1 || choice > 9) {

                cout << "Choose a position between 1 and 9.\n";

                continue;
            }

            if (!isAvailable(board, choice - 1)) {

                cout << "That position is already occupied!\n";

                continue;
            }

            board[choice - 1] = player;
        }

        // Computer's turn
        else {

            cout << "\nComputer is thinking...\n";

            computerMove(board, difficulty);
        }

        // Check for a winner
        if (findWinningLine(board, player, winningLine)) {

            displayBoard(board, winningLine);

            // Display congratulations message in bright green
            setColor(GREEN_COLOR);

            cout << "\n***********************************\n";
            cout << "       CONGRATULATIONS!\n";

            if (mode == 2 && player == 'O') {
                cout << "       COMPUTER WINS!";
            }
            else if (player == 'X') {
                cout << "       " << xName << " WINS!";
            }
            else {
                cout << "       " << oName << " WINS!";
            }

            cout << "\n***********************************\n";

            // Restore normal text color
            setColor(NORMAL_COLOR);

            if (player == 'X') {
                overallStats.xWins++;
                competitionStats.xWins++;
            }
            else {
                overallStats.oWins++;
                competitionStats.oWins++;
            }

            overallStats.totalGames++;
            competitionStats.totalGames++;

            break;
        }

        // Display updated board
        displayBoard(board);

        // Check for a draw
        if (checkDraw(board)) {

            cout << "\nTHE MATCH IS A DRAW!\n";

            overallStats.draws++;
            competitionStats.draws++;

            overallStats.totalGames++;
            competitionStats.totalGames++;

            break;
        }

        // Switch players
        if (player == 'X')
            player = 'O';
        else
            player = 'X';
    }

    // Display scoreboard after every match
    displayScoreboard(competitionStats, xName, oName);
}

// Main game function
void playGame(Statistics &overallStats) {

    int gameType;
    int mode;
    int difficulty = 1;

    string xName;
    string oName;

    // Display game title in bright yellow
    setColor(YELLOW_COLOR);

    cout << "\n========== TIC-TAC-TOE ==========\n";

    // Restore normal color
    setColor(NORMAL_COLOR);

    cout << "\nChoose game type:\n";
    cout << "1. Single Match\n";
    cout << "2. Tournament Mode\n";

    gameType = getNumber("Enter your choice: ", 1, 2);

    cout << "\nChoose game mode:\n";
    cout << "1. Player vs Player\n";
    cout << "2. Player vs Computer\n";

    mode = getNumber("Enter your choice: ", 1, 2);

    // Get player names
    xName = getName("\nEnter the name of Player X: ");

    if (mode == 1) {

        oName = getName("Enter the name of Player O: ");
    }

    else {

        oName = "Computer";

        cout << "\nChoose computer difficulty:\n";
        cout << "1. Easy\n";
        cout << "2. Medium\n";
        cout << "3. Hard\n";

        difficulty = getNumber("Enter your choice: ", 1, 3);
    }

    // Single match
    if (gameType == 1) {

        Statistics matchStats;

        playMatch(
            xName,
            oName,
            mode,
            difficulty,
            overallStats,
            matchStats
        );
    }

    // Tournament mode
    else {

        Statistics tournamentStats;

        int rounds = getNumber(
            "\nHow many matches do you want to play? (1-99): ",
            1,
            99
        );

        cout << "\n========== TOURNAMENT STARTS ==========\n";

        for (int round = 1; round <= rounds; round++) {

            cout << "\n******** ROUND " << round
                 << " OF " << rounds << " ********\n";

            playMatch(
                xName,
                oName,
                mode,
                difficulty,
                overallStats,
                tournamentStats
            );
        }

        displayTournamentResults(
            tournamentStats,
            xName,
            oName
        );
    }

    cout << "\n========== OVERALL GAME STATISTICS ==========\n";

    displayScoreboard(overallStats, xName, oName);
}

// Main function
int main() {

    srand(static_cast<unsigned int>(time(0)));

    char replay;

    Statistics overallStats;

    do {

        playGame(overallStats);

        cout << "\nDo you want to play again? (Y/N): ";
        cin >> replay;

    } while (replay == 'Y' || replay == 'y');

    cout << "\n========== FINAL STATISTICS ==========\n";

    cout << "Player X wins: " << overallStats.xWins << endl;
    cout << "Player O wins: " << overallStats.oWins << endl;
    cout << "Draws: " << overallStats.draws << endl;
    cout << "Total games played: " << overallStats.totalGames << endl;

    cout << "\nThank you for playing Tic-Tac-Toe!\n";

    return 0;
}
