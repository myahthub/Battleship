/*Program displays the boards for both the player and the enemy. The user 
selects the board they preferred and inputs coordinates for their turn.
Then indicates whether the shot was a hit or a miss for both the 
player and the enemy. If all the coordinates of the ships are hit, a message
will be displayed confirming that the ship has been sunk. When all of a 
player’s ships are sunk, the program announces a game-over statement and 
declares the winner.
* By A'Myah Temple and Teaundra Thompson 
*/
#include <iostream>
#include <cstdlib>
#include <string>
#include <chrono>
#include <iomanip>
#include <thread>
#include <climits>
using namespace std;

//Include custom headers
#include "./GameSpecs.hpp"
#include "./EnemyAI.hpp"

/**
* Displays random battleship coordinates in quick succession to make the
* illusion that the computer/enemy is thinking about which coordinate to shoot
* at.
*
* After the function returns the last random coordinate is still on the screen,
* but the cursor is back up so that it can be overwritten with something new.
*/
void randomCoordinatesAnimation();

//This function displays string output as if it is being typed
void displayAsIfTyped(const string& OUTPUT, int time = 1000, int pause = 500);

//This function initializes the boards
void wipeBoard(Tile board[BOARD_LENGTH][BOARD_LENGTH], Tile value = WATER);

//This function displays the opponens board with only hits, misses, and water.
//It also displays the players board with the ships locations, hits, and misses.
void displayBoards(const Tile enemyBoard[BOARD_LENGTH][BOARD_LENGTH],
	const Tile playerBoard[BOARD_LENGTH][BOARD_LENGTH], bool showAll = false);

/*Function ensures proper horizontal placement of ship on the borad.*/
bool placeShipHorizontally(Tile shipTile, const int shipSize, int row, 
	int leftCol, Tile board[BOARD_LENGTH][BOARD_LENGTH]);

/*Function ensures proper vertical placement of ship on the borad.*/
bool placeShipVertically(Tile shipTile, int shipSize, int topRow, int col, 
	Tile board[BOARD_LENGTH][BOARD_LENGTH]);

//Function places ships randomly on the board to start the game.
void placeShipsRandomly(Tile board[BOARD_LENGTH][BOARD_LENGTH]);

//Function place players ship on the board.
void placePlayersShips(Tile playerBoard[BOARD_LENGTH][BOARD_LENGTH]);

/*Function handles the player's turn, including input, updating the borad and 
tracking ships hits.*/
string playersTurn(Tile enemyBoard[][BOARD_LENGTH], int enemyShips[]);

/*Function checks if all elements in a 1D array are zero, which is used to 
determine if all ships of one size are sunk.*/
bool isAllZeros(int enemyShips[], int size);

int main()
{
	srand(static_cast<unsigned>(time(0)));

	// Create boards
	Tile playerBoard[BOARD_LENGTH][BOARD_LENGTH];
	Tile enemyBoard[BOARD_LENGTH][BOARD_LENGTH];

	//Initialize the boards
	wipeBoard(playerBoard);
	wipeBoard(enemyBoard);

	//Place ships on the enemy & players board
	placeShipsRandomly(enemyBoard);

	//Initial setup
	int playerShips[6] = {0, 5, 4, 3, 3, 2};

	//Initial setup
	int enemyShips[6] = {0, 5, 4, 3, 3, 2};

	//Place ships on player's board
	placePlayersShips(playerBoard);
	
	//Game loop
	do 
	{
		//Display both boards
		displayBoards(enemyBoard, playerBoard);

		//Process player's shot and display results
		const string RESULTS = playersTurn(enemyBoard, enemyShips);

		cout << "Your shot: ";
		displayAsIfTyped(RESULTS);
		cout << endl;

		//display if player sunk all enemy's ship
		if (!isAllZeros(enemyShips, 6))
		{
			//Enemy's shot and display results
			const string ENEMY_RESULT = EnemyAI::enemyTurn(playerBoard, 
				playerShips);

			cout << "Enemy's shot: ";
			
			//Animate enemy's coordinate choice
			randomCoordinatesAnimation();
			displayAsIfTyped(ENEMY_RESULT);

			cout << string(100, '\n'); //Clear screen

			//Output previous moves above 
			cout << "Your last shot: ";
			displayAsIfTyped(RESULTS);
			cout << "Enemy's last shot: ";
			displayAsIfTyped(ENEMY_RESULT);
		}
	}
	while(!isAllZeros(enemyShips, 6) && !isAllZeros(playerShips, 6));

	cout << string(100, '\n'); //Clear screen

	//Output game over statement according to the winner
	if (isAllZeros(enemyShips, 6))
	{
		cout << "Congratulations! You have sunk all the enemy's ships!\n";
	}
	else
	{
		cout << "Game over! The enemy has sunk all your ships!\n";
	}

	// Show the final board with all the ships
	displayBoards(enemyBoard, playerBoard, true);

	return 0;
}

bool placeShipHorizontally(Tile shipTile, const int thisShipSize, int row, 
	int leftCol, Tile board[BOARD_LENGTH][BOARD_LENGTH])
{
	//Check if placement is within the array's bounds
	if (leftCol < 0 || leftCol + thisShipSize > BOARD_LENGTH || row < 0 || 
		row >= BOARD_LENGTH) 
		return false;

	//check for overlap
	for (int col = leftCol; col < leftCol + thisShipSize; ++col)
	{
		if (board[row][col] != WATER) // '.' is water
			return false;
	}
		
	//place ship
	for(int col = leftCol; col < leftCol + thisShipSize; ++col)
	{
		board[row][col] = shipTile;
	}

	return true;
}

bool placeShipVertically(Tile shipTile, const int thisShipSize, int topRow, 
	int col, Tile board[BOARD_LENGTH][BOARD_LENGTH])
{

	//If the ship fits vertically 
	if (topRow < 0 || topRow + thisShipSize > BOARD_LENGTH || col < 0 || col >=
		BOARD_LENGTH) 
		return false;

	//Check to see if ship overlaps
	for (int row = topRow; row < topRow + thisShipSize; ++row)
	{
		if (board[row][col] != WATER) //'.' is water
			return false;
	}

	//Place ship
	for (int row = topRow; row < topRow + thisShipSize; ++row)
	{
		board[row][col] = shipTile;
	}
	return true;
}

void placeShipsRandomly(Tile board[BOARD_LENGTH][BOARD_LENGTH])
{
	//Clear board and set all tiles to water
	wipeBoard(board);

	//Loops through each ship type
	for (Tile ship = AIRCRAFT_CARRIER; ship <= PATROL_BOAT; ship = 
		static_cast<Tile>(ship + 1))
	{
		bool placed = false;

		do 
		{
			//Randomize the ship placement
			const int ROW = rand() % BOARD_LENGTH;
			const int COL = rand() % BOARD_LENGTH;
			const bool HORIZONTAL = rand() % 2 != 0;

			//If the ship can be placed HORIZONTALly, do so.
			if (HORIZONTAL)
			{
				placed = placeShipHorizontally(ship, SHIP_SIZE[ship],
					ROW, COL, board);
			}
			else //Place vertically if ship can't be placed horizontally
			{
				placed = placeShipVertically(ship, SHIP_SIZE[ship], 
					ROW, COL, board);
			}
		}
		while (!placed); // Repeat until user likes ship placement
	}
}

void wipeBoard(Tile board[BOARD_LENGTH][BOARD_LENGTH], Tile value)
{
	//Iterate over the rows of the board
	for (int index = 0; index < BOARD_LENGTH; index++)
	{
		//Iterate over the colums of the current row
		for (int index2 = 0; index2 < BOARD_LENGTH; index2++)
		{
			//set tiles to water
			board[index][index2] = value;
		}
	}
	
}

void placePlayersShips(Tile playerBoard[BOARD_LENGTH][BOARD_LENGTH])
{
	char response;
	
	//Ask user to input y or n if they like the board that is displayed
	do {
		cout << string(100, '\n');//Clear the screen
		
		placeShipsRandomly(playerBoard);//Place ships on player's board
		displayBoards(playerBoard, playerBoard); //display current layout

		//Prompt user for input
		cout << "Do you want to play with this board? (y/n): ";
		cin >> response;
		cout << endl;

		//If input is invalid continuously ask user for input until it is valid
		while (response != 'y' && response != 'Y' && response != 'n' && 
			response != 'N')
		{
			/*If the invalid response is more than one character, ignore 
			superfluous input until newline.*/
			cin.ignore(INT_MAX, '\n'); 

			cout << "Please enter 'y' or 'n': ";
			cin >> response;
			cout << endl;
		}
	}
	while (response != 'y' && response != 'Y');

	cout << string(100, '\n');// clear screen
}

void displayBoards(const Tile enemyBoard[BOARD_LENGTH][BOARD_LENGTH],
	const Tile playerBoard[BOARD_LENGTH][BOARD_LENGTH], bool showAll)
{
	//Align and output the titles of the boards 
	cout << "  Enemy's Fleet           Your Fleet\n";
	cout << "  ";

	//Output the number coordinates for enemy's board
	for (int index = 0; index < BOARD_LENGTH; index++)
	{
		cout << setw(2) << index + 1; 
	}
	cout << "    ";

	//Output the number coordinates for the player's board
	for (int index = 0; index < BOARD_LENGTH; index++)
	{
		cout << setw(2) << index + 1; 
	}
	cout << '\n';

	//Output the alphabet coordinates for both boards
	for (int index = 0; index < BOARD_LENGTH; ++index)
	{
		cout << " " << static_cast<char>('A' + index);

		//Output the correct symbol on the enemy board base on the player's move
		for (int index2 = 0; index2 < BOARD_LENGTH; ++index2)
		{
			//Consider all possible options in oder to successfully change tile
			if (showAll)
			{
				cout << setw(2) << tileToSymbol(enemyBoard[index][index2]);
			}
			else if (enemyBoard[index][index2] > MISS)
			{	
				//if shot hit ship display an x 
				cout << setw(2) << 'X';
			}
			else if (enemyBoard[index][index2] == MISS)
			{
				//if shot miss the ship display ~
				cout << setw(2) << '~';
			}
			else
			{
				cout << setw(2) << '.';
			}
		}

		//Space between the two boards
		cout << "   ";

		//Oupt the current row label by converting the index to a character
		cout << static_cast<char>('A' + index);

		//Output the correct symbol on the player's board depending on ship type
		//and the enemy's move
		for (int index2 = 0; index2 < BOARD_LENGTH; ++index2)
		{
			cout << setw(2) << tileToSymbol(playerBoard[index][index2]);
		}
		cout << '\n';

	}
	
}

string playersTurn(Tile enemyBoard[][BOARD_LENGTH], 
	int enemyShips[])
{
	//Declare and initialize variables
	char rowChar;
	int row, col;
	string message;
	bool validShot = false;

	//Prompt user for coordinates, and prompt them continuously if coordinate 
	//chosen is not valid.
	do
	{
		//ask user to input coordinates
		cout << "Enter the coordinates for your shot (e.g. B2): ";
		cin >> rowChar >> col;

		//convert to uppercase
		rowChar = toupper(rowChar);

		//Deecrement index for the rows and columns
		row = rowChar - 'A';
		col--;

		//If users input is not valid output error statement
		if (!cin || row < 0 || row >= BOARD_LENGTH || col < 0 || col >= 
			BOARD_LENGTH)
		{
			//Ignore superfluous numerical input and clear the stream
			cin.ignore(INT_MAX, '\n');
			cin.clear();

			cout << "Invalid coordinates.\n";
			cout << "  Pick a row value between A and J  and a column value "
				<< "between 1 and 10" << endl;
		}
		else if (enemyBoard[row][col] >= MISS)
		{
			cout << "You have already shot at " << rowChar << col + 1 << endl;

			cout << "  Pick a new coordinate.\n";
		}
		else //If coordinate choice is valid exit the loop
		{
			validShot = true;
		}
	}
	while (!validShot);

	//Add the coordinate to the string statement
	message += rowChar;
	message += to_string(col + 1);

	//check target
	const Tile target = enemyBoard[row][col];
	if (target == WATER)
	{
		//missed target
		enemyBoard[row][col] = MISS;
		
		message += " Miss.\n";
	}
	else
	{
		//hit target
		enemyBoard[row][col] = static_cast<Tile>(target + MISS);

		message += " Hit!\n";

		//Decrements the remaining parts of the ship after each hit
		enemyShips[target]--;

		if (enemyShips[target] == 0)
		{
			message += "  You sunk the enemy's " + shipToString(target) + 
				"!\n";
		}
	}

	return message;
}

bool isAllZeros(int enemyShips[], int size)
{
	//Iterate over 1D array to determine the amount of shots remaining per ship
	for (int index = 0; index < size; ++index)
	{
		//If there are shots still remaining return false
		if(enemyShips[index] != 0)
		{
			return false;
		}
	}
	//Return true if ship(s) has been sunk
	return true;
}

void randomCoordinatesAnimation()
{
	// Variables to hold random coordinates to print
	int colNumber;
	char rowLetter;

	cout << left; // left align columns

	// Repeatedly output a random coordinate, then wait, then backup to overwrite
	// The pauses increase in time exponentially until it is >= 160 msecs
	for (int msecs = 10; msecs < 160; msecs = static_cast<int>(msecs * 1.1))
	{
		// Get random numbers
		rowLetter = rand() % BOARD_LENGTH + 'A';
		colNumber = rand() % (BOARD_LENGTH) + 1;

		// Output numbers
		cout << rowLetter << setw(2) << colNumber << flush;

		// Wait the alloted time
		this_thread::sleep_for(chrono::milliseconds(msecs));

		// Backup for next output.
		cout << "\b\b\b";
	}

	cout << right; // reset alignment back to the default
}

void displayAsIfTyped(const string& OUTPUT, int time, int pause)
{
	//Determines the dalay between each charcater by dividing the time by the
	//length of the string.
	const int TIME_PER_CHAR = time / OUTPUT.length();

	//Iterate over entire string and output each character with delay
	for (const char CH : OUTPUT)
	{
		cout << CH << flush;
		this_thread::sleep_for(chrono::milliseconds(TIME_PER_CHAR));
	}

	//Pause once string is outputted
	this_thread::sleep_for(chrono::milliseconds(pause));
}