
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

class Hangman {

private:

    // WORD LIST
    string words[10] = {
        "apple", "teacher", "computer",
        "school", "programming", "keyboard",
        "internet", "science", "football",
        "friend"
    };

    // GAME VARIABLES
    string secretWord;
    string hiddenWord;
    string guessedLetters;
    string incorrectGuesses;

    int maxAttempts;
    int attemptsLeft;

    // SELECT DIFFICULTY
    void selectDifficulty() {

        int difficulty;

        cout << "\nSELECT YOUR DIFFICULTY LEVEL" << endl;
        cout << "1. EASY   (10 attempts)" << endl;
        cout << "2. MEDIUM (6 attempts)" << endl;
        cout << "3. HARD   (4 attempts)" << endl;

        cout << "\nEnter your choice: ";
        cin >> difficulty;

        while (difficulty < 1 || difficulty > 3) {

            cout << "Invalid choice! Enter 1, 2, or 3: ";
            cin >> difficulty;
        }

        if (difficulty == 1) {
            maxAttempts = 10;
            cout << "\nYou selected EASY!" << endl;
        }
        else if (difficulty == 2) {
            maxAttempts = 6;
            cout << "\nYou selected MEDIUM!" << endl;
        }
        else {
            maxAttempts = 4;
            cout << "\nYou selected HARD!" << endl;
        }

        attemptsLeft = maxAttempts;
    }

    // SELECT A RANDOM WORD
    void selectWord() {

        int randomIndex = rand() % 10;

        secretWord = words[randomIndex];

        hiddenWord = "";

        for (int i = 0; i < secretWord.length(); i++) {
            hiddenWord += "_";
        }

        guessedLetters = "";
        incorrectGuesses = "";
    }

    // DISPLAY HANGMAN
    void displayHangman() {

        int wrongGuesses = maxAttempts - attemptsLeft;

        cout << "\n";
        cout << "  +---+" << endl;
        cout << "  |   |" << endl;

        if (wrongGuesses >= 1)
            cout << "  |   O" << endl;
        else
            cout << "  |" << endl;

        if (wrongGuesses >= 2)
            cout << "  |   |" << endl;
        else
            cout << "  |" << endl;

        if (wrongGuesses >= 3)
            cout << "  |  /|\\" << endl;
        else
            cout << "  |" << endl;

        if (wrongGuesses >= 4)
            cout << "  |  / \\" << endl;
        else
            cout << "  |" << endl;

        cout << "  |" << endl;
        cout << "__|__" << endl;
    }

    // DISPLAY CURRENT GAME INFORMATION
    void displayGame() {

        displayHangman();

        cout << "\nWord: ";

        for (int i = 0; i < hiddenWord.length(); i++) {
            cout << hiddenWord[i] << " ";
        }

        cout << "\nIncorrect guesses: "
             << incorrectGuesses << endl;

        cout << "Guesses left: "
             << attemptsLeft << endl;
    }

    // PROCESS PLAYER'S GUESS
    void makeGuess() {

        char guess;

        cout << "\nGuess a letter: ";
        cin >> guess;

        // CHECK IF INPUT IS A LETTER
        if (!((guess >= 'a' && guess <= 'z') ||
              (guess >= 'A' && guess <= 'Z'))) {

            cout << "Invalid input! Enter a letter." << endl;
            return;
        }

        // CONVERT UPPERCASE TO LOWERCASE
        if (guess >= 'A' && guess <= 'Z') {
            guess = guess + 32;
        }

        // CHECK FOR REPEATED GUESSES
        if (guessedLetters.find(guess) != string::npos) {

            cout << "You already guessed this letter!" << endl;
            return;
        }

        guessedLetters += guess;

        bool correct = false;

        // CHECK WHETHER LETTER EXISTS IN THE WORD
        for (int i = 0; i < secretWord.length(); i++) {

            if (secretWord[i] == guess) {

                hiddenWord[i] = guess;
                correct = true;
            }
        }

        // HANDLE CORRECT AND INCORRECT GUESSES
        if (correct) {

            cout << "Correct guess!" << endl;
        }
        else {

            cout << "Wrong guess!" << endl;

            incorrectGuesses += guess;
            incorrectGuesses += " ";

            attemptsLeft--;
        }
    }

    // DISPLAY FINAL RESULT
    void displayResult() {

        displayHangman();

        cout << "\n==============================" << endl;

        if (hiddenWord == secretWord) {

            cout << "CONGRATULATIONS! YOU WON!" << endl;
        }
        else {

            cout << "GAME OVER! YOU LOST!" << endl;
        }

        cout << "The correct word was: "
             << secretWord << endl;

        cout << "==============================" << endl;
    }

    // PLAY ONE ROUND
    void playRound() {

        selectDifficulty();

        selectWord();

        cout << "\nGame starting..." << endl;

        while (attemptsLeft > 0 && hiddenWord != secretWord) {

            displayGame();

            makeGuess();
        }

        displayResult();
    }

public:

    // CONSTRUCTOR
    Hangman() {

        srand(time(0));
    }

    // START AND MANAGE THE GAME
    void play() {

        char playAgain = 'y';

        cout << "==============================" << endl;
        cout << "       WELCOME TO HANGMAN     " << endl;
        cout << "==============================" << endl;

        while (playAgain == 'y' || playAgain == 'Y') {

            playRound();

            cout << "\nDo you want to play again? (y/n): ";
            cin >> playAgain;
        }

        cout << "\nThank you for playing Hangman!" << endl;
    }

};

// MAIN FUNCTION
int main() {

    Hangman game;

    game.play();

    return 0;
}


