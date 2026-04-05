// Include necessary header files
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <windows.h>

// Function for calling cards
int drawCard()
{
    // Seed the random number generator with the current time to allow for more varied numbers
    srand(time(NULL));
    // Draws a card between 1 and 11 and returns it
    return rand() % 11 + 1; 
}

// Function for validating user input
int readinput()
{
    bool valid = false;
    int input;
    scanf("%d", &input);
    // Loop until valid input is received
    while (!valid)
    {
        // Check if the input is between 1 and 3
        if (input >= 1 && input <= 3)
        {
            // Break the loop if the input is valid
            valid = true;
        }
        else
        {
            // Prompt the user for valid input and read it again
            printf("Invalid input. Please enter a number between 1 and 3: ");
            scanf("%d", &input);
        }
    }
    // Return the valid input
    return input;

}

// Function for solo game mode
int SoloGameMode()
{
    // Card total for the player
    int total = 0;
    bool gameOver = false;

    printf("Starting Solo mode...\n");

    // Main game loop
    while (!gameOver)
    {
        // Draw a card and add it to the total
        int card = drawCard();
        total += card;
        printf("You draw %d, total = %d\n", card, total);

        // Check for bust
        if (total > 21)
        {
            printf("Busted! Game over.\n");
            Sleep(3000); // Wait for 3 seconds 
            gameOver = true;
        }

        // Check for blackjack
        if (total == 21)
        {
            printf("Blackjack! You win.\n");
            Sleep(3000); // Wait for 3 seconds 
            gameOver = true;
        }

        // Ask the player if they want to draw again
        printf("Draw again? Yes(1) No(2): \n");
        int input = readinput();
        // If the player chooses to stand, break the loop
        if (input == 2)
        {
            printf("You stand at %d.\n", total);
            gameOver = true;
        }
    }

    // Show final total and ask if the player wants to play again
    printf("Game complete. Final total: %d\n", total);
    Sleep(2000);
    printf("Would you like to play again? Yes(1) No(2): ");
    // Read the player's choice and either start a new game or exit
    int replayinput = readinput();
    if (replayinput == 1)
    {
        SoloGameMode();
    }
    else
    {
        return 0;
    }
}

// Function for CPU game mode
int CPUGameMode()
{
    // Initialise totals for the player and CPU
    int total = 0;
    int cpuTotal = 0;

    // CPU draws cards until it reaches a total of 17 or higher
    while (cpuTotal < 17)
    {
        int card = drawCard();
        cpuTotal += card;
    }

    printf("Starting CPU mode...\n");

    // Main game loop
    bool playerTurn = true;
    while (playerTurn)
    {
        // Draw a card and add it to the player's total
        int card = drawCard();
        total += card;
        printf("You draw %d, total = %d\n", card, total);

        // Check for bust or blackjack
        if (total > 21)
        {
            printf("Busted! Game over.\n");
            // Sleep for 3 seconds before exiting to allow the player to see the result
            Sleep(3000);
            return 0;
        }

        if (total == 21)
        {
            printf("Blackjack! You win.\n");
            // Sleep for 3 seconds before exiting to allow the player to see the result
            Sleep(3000);
            return 0;
        }

        // Ask the player if they want to draw again
        printf("Draw again? Yes(1) No(2): \n");
        int CPUModechoice = readinput();
        // If the player chooses to stand, break the loop
        if (CPUModechoice == 2)
        {
            printf("You stand at %d.\n", total);
            playerTurn = false;
        }
    }
    // Compare the player's total with the CPU's total and determine the winner
    // If Players total is greater than CPU's total, player wins.
    if (total > cpuTotal)
    {
        printf("You win! CPU total was %d.\n", cpuTotal);
        printf("Your total was %d.\n", total);
    }
    // If CPU's total is greater than player's total, CPU wins.
    else if (total < cpuTotal)
    {
        printf("CPU wins! CPU total was %d.\n", cpuTotal);
        printf("Your total was %d.\n", total);
    }
    // If Players total is equal to CPU's total, it's a tie.
    else
    {
        printf("It's a tie! CPU total was %d.\n", cpuTotal);
        printf("Your total was %d.\n", total);
    }

    // Show the game is complete and ask if the player wants to play again
    printf("Game complete. \n");
    // Wait for 2 seconds before showing replay option
    Sleep(2000); 
    printf("Would you like to play again? Yes(1) No(2): ");
    // Read the player's choice and either start a new game or exit
    int choice = readinput();
    if (choice == 1)
    {
        CPUGameMode();
    }
    else if (choice == 2)
    {
        return 0;
    }
}

// Main function
int main()
{

    printf("Welcome to Blackjack!\n");

    //Main menu loop
    while (true)
    {
        // Ask the player to choose a game mode or quit
        printf("Press 1 to play solo, or 2 to play against the cpu, or 3 to quit: ");
        // Read the player's choice and call the appropriate function
        int Menuinput = readinput();
        if (Menuinput == 1)
        {
            // Call the solo game mode function
            SoloGameMode();
        }
        else if (Menuinput == 2)
        {
            // Call the CPU game mode function
            CPUGameMode();
        }
        else if (Menuinput == 3)
        {
            // Exit the game
            printf("Thanks for playing!\n");
            Sleep(2000);
            return 0;
        }

        printf("\n--- New Game ---\n\n");
    }

    return 0;
}

