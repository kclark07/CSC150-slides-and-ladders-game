/** ***************************************************************************
 * @file
 *
 * @mainpage
 *
 * @section CSC_150 - MO1
 *
 * @author Kaeli Clark
 *
 * @date 12/08/2019
 *
 * @par Professor:
 *         Daniel M. de Castro
 *
 * @par Course:
 *         CSC 150
 *
 * @par Location:
 *         McLaury - Room 306
 *
 * @section program_section Program Information
 *
 * @details This program is a slides and ladders game. Using the command line
 * the user can choose the file he wants to create his board, as well as
 * choosing how he wants to play. Whether that be getting a random number,
 * choosing to do a seeded random number, or simply entering your moves as you
 * go. You will play until either you or the computer reaches the end, it will
 * then tell you who won.
 *
 * @section compile_section Compiling and Usage
 *
 * @par Compiling Instructions:
 *      Not a real program
 *
 * @par Usage:
   @verbatim
   c:\> d.exe
   d:\> c:\bin\d.exe
   @endverbatim
 *
 * @section todo_bugs_modification_section Todo, Bugs, and Modifications
 *
 * @bug none
 *
 *
 * @todo none
 *
 * @par Modifications and Development Timeline:
   @verbatim
   Date           Modification
   -------------  -------------------------------------------------------------
   Dec  1, 2019  Created prog 4 file, and added the include statements, and
   read the instructions for the program.
   Dec  3, 2019  Started writing the required function prototypes, and the
   main function.
   Dec  4, 2019  Opened the files using the command line in main, and finished
   the readBoard function and the printBoard function.
   Dec  6, 2019  Finished writing the other required functions.
   Dec  7, 2019  Started testing the program, and making sure the players
   moved on the board.
   Dec  8, 2019  Finished up the program, and finished adding comments.

   @endverbatim
 *
 *************************************************************************** */

#include <iostream>
#include <fstream>
#include <ctime>
#define _CRT_SECURE_NO_WARNINGS

using namespace std;

//Function prototypes

void readBoard(ifstream& infile, int boardArray[], int boardSize);
void printBoard(int boardArray[], int numRows, int numCols,
    int humanPlayerPlace, int computerPlayerPlace);
int rollDie(char userDecision, char whoeverPlaying[][81]);
int movePlayer(char whoeverPlaying[][81], int& placeOfPlayer,
    int boardArray[], int boardSize, char userDecision);

// The max size for a 10x10 board.
const int MAX_SIZE = 100;


/** ***************************************************************************
 * @author Kaeli Clark
 *
 * @par Description:
 * This is the starting point to the program. It will open the files from the
 * command line and read in the information from the files. It will then do
 * all the appropriate checks to make sure the files open, printing out an
 * error messaage if they don't open. Then it will call all the appropriate
 * functions to make the program run as it should.
 *
 * @param[in] argc - the number of arguments from the command prompt.
 * @param[in] argv - a 2d array of characters containing the arguments.
 *
 * @returns 0
 *
 *****************************************************************************/
int main(int argc, char* argv[])
{
    int boardArray[MAX_SIZE] = { 0 };
    int boardSize = 0;
    int numRows = 0;
    int numCols = 0;
    int humanPlayerPlace = 0;
    int computerPlayerPlace = 0;
    char playerName[1][81];
    char computerPlayer[1][81] = { "COMPUTER" };
    char userDecision = ' ';
    int placeOfPlayer = 0;

    ifstream infile;

    /*chaeck to see if there is a file and decision in the command line,
    returns an error if there is not.*/
    if (argc != 3)
    {
        cout << "Error, command line argv[1] and argv[2]. Arguments missing"
            << endl;

        return 0;
    }

    /*Checks the last element of the command line and tests to see which
    one it is. Then changes the letter to an automatic lowercase letter.*/
    if (strcmp(argv[2], "-T") == 0 || strcmp(argv[2], "-t") == 0)
    {
        userDecision = 't';
    }
    else if (strcmp(argv[2], "-U") == 0 || strcmp(argv[2], "-u") == 0)
    {
        userDecision = 'u';
    }
    else if (strcmp(argv[2], "-D") == 0 || strcmp(argv[2], "-d") == 0)
    {
        userDecision = 'd';
    }
    //Prints and error message if it wasn't one of the options.
    else
    {
        cout << "Error, wrong user decision for argv[2], has to be "
            << " '-u', '-t', or '-d'." << endl;

        return 0;
    }

    //Checks if file is open.
    infile.open(argv[1]);

    //If the file is not open, print error message.
    if (!infile.is_open())
    {
        cout << "Error opening file, (argv[1])" << endl;

        return 0;
    }

    //Take in the first two numbers in the file for the board size.
    infile >> numRows;
    infile >> numCols;
    //Multiply the numbers together to get the overall size of the board.
    boardSize = numRows * numCols;

    /*Check to see if the board size is greater than the max board size,
    if it is, print an error message. Or if it's a negative board size.*/
    if (boardSize > MAX_SIZE)
    {
        cout << "Error, board size is too big. Max size is 10x10" << endl;

        return 0;
    }
    if (boardSize < 0)
    {
        cout << "Error, negative board size. Has to be positive numbers "
            << "and less than 10x10." << endl;
        return 0;
    }

    //Call the readBoard function to read in the rest of the file numbers.
    readBoard(infile, boardArray, boardSize);

    //Print opening message.
    cout << "Let's play Slides and Ladders!" << endl << endl;

    //Get the players name.
    cout << "Human player, enter your name: ";
    cin.getline(playerName[0], 81);

    if (userDecision == 'u')

    {
        cout << endl;

        int seed = 0;
        cout << "Enter seed: ";
        cin >> seed;

        srand(seed);

    }

    else
    {
        srand(int(time(0)));

    }

    //Print the starting board.
    printBoard(boardArray, numRows, numCols, humanPlayerPlace,
        computerPlayerPlace);

    //Loop to keep the game going until either the player or computer wins.
    while (humanPlayerPlace != boardSize - 1 || computerPlayerPlace !=
        boardSize - 1)
    {
        //Player move.
        movePlayer(playerName, humanPlayerPlace, boardArray, boardSize,
            userDecision);
        //Print new players spot.
        printBoard(boardArray, numRows, numCols, humanPlayerPlace,
            computerPlayerPlace);

        //Computer move.
        movePlayer(computerPlayer, computerPlayerPlace, boardArray, boardSize,
            userDecision);
        //Print new computers spot.
        printBoard(boardArray, numRows, numCols, humanPlayerPlace,
            computerPlayerPlace);

        //Player has to press enter to continue the game.
        cout << "Press ENTER to continue..." << endl;

        cin.get();
        cin.ignore();


        /*Checks to see if the player or computer reached the end, prints
        out the appropriate messgaes.*/
        if (humanPlayerPlace == boardSize - 1 && computerPlayerPlace ==
            boardSize - 1)
        {
            cout << "Game is over. It is a TIE!" << endl;

            return 0;
        }
        else if (humanPlayerPlace == boardSize - 1)
        {
            cout << "Game is over. Player " << playerName[0] << " won!"
                << endl;
            return 0;
        }
        else if (computerPlayerPlace == boardSize - 1)
        {
            cout << "Game is over. Player " << computerPlayer[0] << " won!"
                << endl;
            return 0;
        }


    }


    //Close files.
    infile.ignore();
    infile.close();

    return 0;

}

/** ***************************************************************************
 * @author Kaeli Clark
 *
 * @par Description:
 * This function takes in the file information as long as the file is open.
 *
 * @param[in] infile - takes in the file from command line
 * @param[in] boardSize - to make sure the board is the right size
 * @param[out] boardArray - empty array to store the numbers in
 *
 * @returns none
 *****************************************************************************/
void readBoard(ifstream& infile, int boardArray[], int boardSize)
{
    int i = 0;

    if (boardSize <= MAX_SIZE && boardSize > 0)
    {
        while (!infile.eof())
        {
            infile >> boardArray[i];
            i++;
        }
    }

}

/** ***************************************************************************
 * @author Kaeli Clark
 *
 * @par Description:
 * Takes in the information from the boardArray that was filled in the
 * readBoard function, and the rows and columns from main. Then it prints the
 * board and puts a 'P', 'C', 'S', or 'L' on the board depending on the
 * numbers from the file.
 *
 *
 * @param[in] boardArray - the array with the numbers for the board
 * @param[in] numRows - the number of rows in the board
 * @param[in] numCols - the number of colums in the board
 * @param[in] humanPlayerPlace - tracks the place of the player
 * @param[in] computerPlayerPlace - tracks the place of the computer
 *
 * @returns none
 *****************************************************************************/
void printBoard(int boardArray[], int numRows, int numCols,
    int humanPlayerPlace, int computerPlayerPlace)
{
    int i = 0;
    int j = 0;
    int place_count = 0;

    cout << "" << endl;
    cout << "+";

    for (i = 0; i < numCols; i++)
    {
        cout << "---+";
    }
    for (i = 0; i < numRows; i++)
    {
        cout << "" << endl;
        cout << "|";
        for (j = 0; j < numCols; j++)
        {
            if (humanPlayerPlace == place_count)
            {

                cout << "P";

            }
            else
            {
                cout << " ";
            }
            if (boardArray[place_count] == 0)
            {
                cout << " ";
            }
            else if (boardArray[place_count] < 0)
            {
                cout << "S";
            }
            else
            {
                cout << "L";
            }
            if (computerPlayerPlace == place_count)
            {

                cout << "C|";
            }
            else
            {
                cout << " |";
            }
            place_count++;
        }

        cout << "" << endl;

        cout << "+";
        for (j = 0; j < numCols; j++)
        {
            cout << "---+";
        }
    }
    cout << "" << endl;

}

/** ***************************************************************************
 * @author Kaeli Clark
 *
 * @par Description:
 * This function rolls the dice based on what the user chose on the command
 * line.
 *
 *
 * @param[in] userDecision - the users choice of how they want to roll the die
 * @param[in] whoeverPlaying - a basic array used in this function so that
 * when you call the function in main, you replace it with either playerName[]
 * or computerName[]
 *
 * @returns dice_roll
 *****************************************************************************/
int rollDie(char userDecision, char whoeverPlaying[][81])
{
    int dice_roll = 0;

    if (userDecision == 'd')
    {
        cout << "[debug] Enter a number (1-6): ";
        cin >> dice_roll;

        while (dice_roll <= 0 || dice_roll > 6)
        {
            cout << "Try again, must be in the range (1-6)" << endl;
            cout << "[debug] Enter a number (1-6): ";
            cin >> dice_roll;

        }

        cout << "Player " << whoeverPlaying[0] << " rolled a " << dice_roll
            << endl;

        return dice_roll;
    }
    else
    {
        dice_roll = (rand() % 6) + 1;
        cout << "Player " << whoeverPlaying[0] << " rolled a " <<
            dice_roll << endl;


        return dice_roll;
    }

}

/** ***************************************************************************
 * @author Kaeli Clark
 *
 * @par Description:
 * This function is the one that moves the player to it's new spot on the
 * board. It calls the rollDie function and adds it to the players spot so
 * that it changes the players place.
 *
 *
 * @param[in]  whoeverPlaying - a basic array used in this function so that
 * when you call the function in main, you replace it with either playerName[]
 * @param[in, out] placeOfPlayer - stores the place of the players after
 * every turn.
 * @param[in] boardArray - the array with the numbers for the board
 * @param[in] boardSize - to make sure the board is the right size
 * @param[in] userDecision - the users choice of how they want to roll the die
 *
 * @returns none
 *****************************************************************************/
int movePlayer(char whoeverPlaying[][81], int& placeOfPlayer,
    int boardArray[], int boardSize, char userDecision)
{
    placeOfPlayer = placeOfPlayer + rollDie(userDecision, whoeverPlaying);

    if (placeOfPlayer > boardSize - 1)
    {
        placeOfPlayer = boardSize - 1;
    }
    if (boardArray[placeOfPlayer] > 0)
    {
        placeOfPlayer = placeOfPlayer + boardArray[placeOfPlayer];
        cout << "GREAT! Player " << whoeverPlaying[0] << " reached a ladder, ";
        cout << "moving up to " << placeOfPlayer + 1 << endl;

    }
    else if (boardArray[placeOfPlayer] < 0)
    {
        placeOfPlayer = placeOfPlayer + boardArray[placeOfPlayer];
        cout << "OH NO! Player " << whoeverPlaying[0]
            << " is sliding back to square " << placeOfPlayer + 1 << endl;
    }
    else
    {
        cout << whoeverPlaying[0] << " moved to square "
            << placeOfPlayer + 1 << endl;
    }



    return placeOfPlayer;
}
