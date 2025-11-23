#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>
#include <windows.h>

#define MAXLETTERS 100
#define MAXMISTAKES 6

const char *hangmanPics[] = {
    "  +---+\n"
    "  |   |\n"
    "      |\n"
    "      |\n"
    "      |\n"
    "      |\n"
    "=========\n",
    "  +---+\n"
    "  |   |\n"
    "  O   |\n"
    "      |\n"
    "      |\n"
    "      |\n"
    "=========\n",
    "  +---+\n"
    "  |   |\n"
    "  O   |\n"
    "  |   |\n"
    "      |\n"
    "      |\n"
    "=========\n",
    "  +---+\n"
    "  |   |\n"
    "  O   |\n"
    " /|   |\n"
    "      |\n"
    "      |\n"
    "=========\n",
    "  +---+\n"
    "  |   |\n"
    "  O   |\n"
    " /|\\  |\n"
    "      |\n"
    "      |\n"
    "=========\n",
    "  +---+\n"
    "  |   |\n"
    "  O   |\n"
    " /|\\  |\n"
    " /    |\n"
    "      |\n"
    "=========\n",
    "  +---+\n"
    "  |   |\n"
    "  O   |\n"
    " /|\\  |\n"
    " / \\  |\n"
    "      |\n"
    "=========\n"
};

const char *easyWords[] = {
    "cat", "dog", "sun", "hat"
};
const char *easyMeanings[] = {
    "A small domesticated feline.",
    "A domesticated carnivorous mammal.",
    "The star at the center of our solar system.",
    "A head covering, usually having a brim."
};
const char *easyExamples[] = {
    "The cat chased the mouse.",
    "The dog barked loudly.",
    "The sun rises in the east.",
    "He wore a red hat."
};

const char *mediumWords[] = {
    "apple", "river", "train", "table"
};
const char *mediumMeanings[] = {
    "A round fruit with red, green, or yellow skin.",
    "A large stream of water flowing to the sea.",
    "A series of connected railroad cars.",
    "A piece of furniture with a flat top."
};
const char *mediumExamples[] = {
    "She ate an apple for lunch.",
    "The river flows through the valley.",
    "The train arrived late.",
    "Please set the table for dinner."
};

const char *hardWords[] = {
    "awkward", "zephyr", "crypt", "jazz"
};
const char *hardMeanings[] = {
    "Lacking grace or ease in movement.",
    "A gentle, mild breeze.",
    "An underground room or vault.",
    "A type of music with strong rhythms and improvisation."
};
const char *hardExamples[] = {
    "He felt awkward at the party.",
    "A cool zephyr cooled the afternoon.",
    "The treasure was hidden in a crypt.",
    "She enjoys listening to jazz."
};

void clearConsole() {
    system("cls");
}

void animatedPrint(const char *text) {
    for (size_t i = 0; i < strlen(text); i++) {
        printf("%c", text[i]);
        fflush(stdout);
        Sleep(30);
    }
    Sleep(500);
}

void showGameState(int mistakeCount, char *hiddenWord, int wordLen, int usedLetters[26]) {
    clearConsole();
    printf("%s\n", hangmanPics[mistakeCount]);
    printf("Word: ");
    for (int i = 0; i < wordLen; i++)
        printf("%c ", hiddenWord[i]);
    printf("\n");

    printf("Wrong guesses: %d/%d\n", mistakeCount, MAXMISTAKES);

    printf("Guessed letters: ");
    for (int i = 0; i < 26; i++)
        if (usedLetters[i]) printf("%c ", i + 'A');
    printf("\n");
}

int main() {
    srand((unsigned int)time(NULL));
    while (1) {
        int difficulty = 0, chosenIndex = 0;
        const char **wordList = NULL, **meaningList = NULL, **exampleList = NULL;
        int wordCount = 0;

        clearConsole();
        animatedPrint("=== HANGMAN GAME ===\n");
        animatedPrint("Select difficulty:\n");
        animatedPrint("1. Easy\n2. Medium\n3. Hard\n\nEnter choice (1-3): ");

        while (1) {
            if (scanf("%d", &difficulty) != 1 || difficulty < 1 || difficulty > 3) {
                printf("Invalid! Enter 1 (Easy), 2 (Medium), or 3 (Hard): ");
                while (getchar() != '\n');
            } else break;
        }

        if (difficulty == 1) {
            wordList = easyWords;
            meaningList = easyMeanings;
            exampleList = easyExamples;
            wordCount = sizeof(easyWords) / sizeof(easyWords[0]);
        } else if (difficulty == 2) {
            wordList = mediumWords;
            meaningList = mediumMeanings;
            exampleList = mediumExamples;
            wordCount = sizeof(mediumWords) / sizeof(mediumWords[0]);
        } else {
            wordList = hardWords;
            meaningList = hardMeanings;
            exampleList = hardExamples;
            wordCount = sizeof(hardWords) / sizeof(hardWords[0]);
        }

        char answerWord[MAXLETTERS];
        chosenIndex = rand() % wordCount;
        strcpy(answerWord, wordList[chosenIndex]);
        int answerLen = strlen(answerWord);
        char guessedWord[MAXLETTERS];
        int guessedLetters[26] = {0};
        int mistakes = 0;

        for (int i = 0; i < answerLen; i++)
            guessedWord[i] = '_';
        guessedWord[answerLen] = '\0';

        clearConsole();
        animatedPrint("Loading your word...\n\n");
        Sleep(600);

        int finished = 0;
        while (!finished) {
            showGameState(mistakes, guessedWord, answerLen, guessedLetters);

            printf("\nEnter a letter: ");
            char userChar;
            scanf(" %c", &userChar);
            userChar = tolower(userChar);

            if (!isalpha(userChar)) {
                printf("Invalid input! Type A-Z.\n");
                Sleep(800);
                continue;
            }

            int letterIndex = userChar - 'a';
            if (guessedLetters[letterIndex]) {
                printf("You already picked '%c'. Try another.\n", userChar);
                Sleep(800);
                continue;
            }

            guessedLetters[letterIndex] = 1;

            int found = 0;
            for (int i = 0; i < answerLen; i++) {
                if (answerWord[i] == userChar) {
                    guessedWord[i] = userChar;
                    found = 1;
                }
            }
            if (!found) mistakes++;

            if (strcmp(answerWord, guessedWord) == 0) {
                showGameState(mistakes, guessedWord, answerLen, guessedLetters);
                printf("\n YOU WIN! \n");
                finished = 1;
            } else if (mistakes == MAXMISTAKES) {
                showGameState(mistakes, guessedWord, answerLen, guessedLetters);
                printf("The word was: %s\n", answerWord);
                printf("\n YOU LOST! \n");
                finished = 1;
            }
        }

        
        printf("\nWORD INFO: %s\n", answerWord);
        printf("Meaning: %s\n", meaningList[chosenIndex]);
        printf("Example: %s\n", exampleList[chosenIndex]);

        printf("\nPlay again? (y/n): ");
        char playAgain;
        scanf(" %c", &playAgain);
        if (tolower(playAgain) != 'y') {
            printf("\nThanks for playing Hangman!\n");
            break;
        }
    }
    return 0;
}
