#include <stdio.h>
#include <stdlib.h>

// Required constants

#define MIN_ROWS 12
#define MAX_ROWS 100
#define MIN_COLS 12
#define MAX_COLS 100
#define MIN_ROBOTS 1
#define MAX_ROBOTS 10
#define MIN_INIT_TYPE 1
#define MAX_INIT_TYPE 3
#define MIN_SEED 10
#define MAX_SEED 32767
#define MIN_ITERATIONS 5
#define MAX_ITERATIONS 2000

enum initTypeList { RANDOM_STRIPES = 1, CHECKERBOARD, ALL_MAGENTA };

struct Robot {
    int x;
    int y;
    int direction;
    int paintColour;
};

// Function to display error messages and exit the program
void ErrorTypes(const char *errorDisplay) {
    fprintf(stderr, "%s\n", errorDisplay);
    exit(EXIT_FAILURE);
}

// Function to initialise floor with all magenta tiles
void InitFloorAllMagenta(int **floor, int numRows, int numCols) {
    for (int i = 0; i < numRows; i++) {
        for (int j = 0; j < numCols; j++) {
            floor[i][j] = 5; // For Magenta
        }
    }
}

//Function to initialise floor with checkerboard pattern
void InitFloorChecker(int **floor, int numRows, int numCols) {
    for (int i = 0; i < numRows; i++) {
        for (int j = 0; j < numCols; j++) {
            if (((i / 4) % 2 == 0 && (j / 4) % 2 == 0) || ((i / 4) % 2 == 1 && (j / 4) % 2 == 1)) {
                floor[i][j] = 6; // For White
            } else {
                floor[i][j] = 5; // For Magenta
            }
        }
    }
}

// Function to initialise floor with random stripes
void InitFloorRandStripe(int **board, int numRows, int numCols, unsigned int seed )
{
	const int NUM_COLOURS_STRIPES = 6;
	srand(seed);
	int *row = NULL;
	row = (int *)malloc(numCols*sizeof(int));
	if(row == NULL)
	{
		return;
	}
	for(int K=0; K<numCols; K++)
	{
			row[K] = rand() % NUM_COLOURS_STRIPES + 1;
	}	
	for(int K=0; K<numRows; K++)
	{
		for(int J=0; J<numCols; J++)
		{
			board[K][J] = row[J]; }
	}
}

// Function to print the floor with coloured tiles
void PrintFloorColoured (FILE* stdStream, int **board, struct Robot *myRobots, int numRows, int numCols, int numRobots)
{
	#define YELLOW_PRINT    "\x1b[33m"
	#define CYAN_PRINT      "\x1b[36m"
	#define GREEN_PRINT   	"\x1b[32m"
	#define BLUE_PRINT	"\x1b[34m"
	#define MAGENTA_PRINT   "\x1b[35m"
	#define WHITE_PRINT  	"\x1b[37m"
	#define RESET_PRINT     "\x1b[0m"

	for(int K=0; K<numRows; K++)
	{
		for(int J=0; J<numCols; J++)
		{
			/* Is there a robot on the tile? */
		    int isRobot = 0;
			for (int P = 0; P < numRobots; P++)
			{
				if( myRobots[P].y != K) continue;
				if( myRobots[P].x != J) continue;
				isRobot = 1;
			}


			switch(board[K][J])
			{
				case 1:
				if(isRobot == 0)
				{
					fprintf(stdStream,YELLOW_PRINT"Y"RESET_PRINT);
				}
				else
				{
					fprintf(stdStream,YELLOW_PRINT"R"RESET_PRINT);
				}
				break;

				case 2:
				if(isRobot == 0)
				{
   					fprintf(stdStream, CYAN_PRINT"C"RESET_PRINT);
				}
				else
				{
					fprintf(stdStream, CYAN_PRINT"R"RESET_PRINT);
				}
				break;

				case 3:
				if(isRobot == 0)
				{
   					fprintf(stdStream, GREEN_PRINT"G"RESET_PRINT);
				}
				else
				{
					fprintf(stdStream, GREEN_PRINT"R"RESET_PRINT);
				}
				break;

				case 4:
				if(isRobot == 0)
				{
   					fprintf(stdStream, BLUE_PRINT"B"RESET_PRINT);
				}
				else
				{
					fprintf(stdStream, BLUE_PRINT"R"RESET_PRINT);
				}
				break;

				case 5:
				if(isRobot == 0)
				{
   					fprintf(stdStream, MAGENTA_PRINT"M"RESET_PRINT);
				}
				else
				{
					fprintf(stdStream, MAGENTA_PRINT"R"RESET_PRINT);
				}
				break;


				case 6:
				if(isRobot == 0)
				{
   					fprintf(stdStream, WHITE_PRINT"W"RESET_PRINT);
				}
				else
				{
					fprintf(stdStream, WHITE_PRINT"R"RESET_PRINT);
				}
				break;

				default:
				fprintf(stdStream, "O");
				break;			}
		}
		printf("\n");
	}
	printf("\n\n");
}

// Function to print the floor to the output file
void PrintFloorToFile(FILE *outputFile, int **floor, int numRows, int numCols, int iteration) {
    if (iteration == 0) {
        fprintf(outputFile, "Iteration 0:  robots on floor with initial tile pattern\n");
    } else {
        fprintf(outputFile, "\nIteration %d\n", iteration);
    } // Checking iteration number

    for (int i = 0; i < numRows; i++) {
        for (int j = 0; j < numCols; j++) {
            fprintf(outputFile, "%d", floor[i][j]);
        }
        fprintf(outputFile, "\n");
    } // Printing the floor to the output file

    fprintf(outputFile, "\n");
}

// Function to move the robot and paint the tile
void moveRobot(struct Robot *robot, int **floor, int numRows, int numCols) {
    for (int i = 0; i < 4; i++) {
        if (robot->direction == 0) { // North
            robot->y = (robot->y - 1 + numRows) % numRows;
        } else if (robot->direction == 1) { // East
            robot->x = (robot->x + 1) % numCols;
        } else if (robot->direction == 2) { // South
            robot->y = (robot->y + 1) % numRows;
        } else if (robot->direction == 3) { // West
            robot->x = (robot->x - 1 + numCols) % numCols;
        }
        if (i < 3) {
            floor[robot->y][robot->x] = robot->paintColour;
        }
    }

    // Rotate based on the colour of the tile
    if (floor[robot->y][robot->x] == 1) { // Yellow
        robot->direction = (robot->direction + 1) % 4;
    } else if (floor[robot->y][robot->x] == 2) { // Cyan
        robot->direction = (robot->direction + 2) % 4;
    } else if (floor[robot->y][robot->x] == 3) { // Green
        robot->direction = (robot->direction + 3) % 4;
    } else if (floor[robot->y][robot->x] == 4) { // Blue
        robot->direction = robot->direction;
    } else if (floor[robot->y][robot->x] == 5) { // Magenta
        robot->direction = (robot->direction + 1) % 4;
    } else if (floor[robot->y][robot->x] == 6) { // White
        robot->direction = (robot->direction + 2) % 4;
    }

    // Paint the tile the robot is standing on
    floor[robot->y][robot->x] = robot->paintColour;
}

int main() {
    FILE *inputFile;
    char filename[100];
    char outputFilename[100];
    int numRows, numCols, numRobots, initType, initSeed, numIterations, interval;
    int attempts = 0;

    // Opening the input file
    while (attempts < 5) {
        printf("Enter the name of the input file: ");
        scanf("%s", filename);

        inputFile = fopen(filename, "r");
        if (inputFile != NULL) {
            break;
        }

        printf("ERROR: input file not opened correctly\n");
        attempts++;
    }

    // Check if the input file could be opened
    if (inputFile == NULL) {
        printf("ERROR: Failed to open the input file 5 times,\n");
        printf("       terminating the program\n");
    }

    // Verifying the number of rows
    if (fscanf(inputFile, "%d", &numRows) != 1)
    {
        if (feof(inputFile)) {
            ErrorTypes("ERROR: The number of rows was not in the input file (reached eof)");
        } else {
            ErrorTypes("ERROR: The number of rows could not be read due to corrupt data in the file");
        }
} 
    if (numRows < MIN_ROWS || numRows > MAX_ROWS) {
        ErrorTypes("ERROR: The number of rows was outside the specified range (12 to 100 inclusive)");
    }

    // Verifying the number of columns
    if (fscanf(inputFile, "%d", &numCols) != 1) {

    if (feof(inputFile)) {
        ErrorTypes("ERROR: The number of columns was not in the input file (reached eof)");
        } else {
            ErrorTypes("ERROR: The number of columns could not be read due to corrupt data in the file");
        }
    }   
    if (numCols < MIN_COLS || numCols > MAX_COLS) {
        ErrorTypes("ERROR: The number of columns was outside the specified range (12 to 100 inclusive)");
    }

    // Verifying the number of robots
    if (fscanf(inputFile, "%d", &numRobots) != 1) {
        if (feof(inputFile)) {
            ErrorTypes("ERROR: The number of robots was not in the input file (reached eof)");
        } else {
            ErrorTypes("ERROR: The number of robots could not be read due to corrupt data in the file");
        }
    }
    if (numRobots < MIN_ROBOTS || numRobots > MAX_ROBOTS) {
        ErrorTypes("ERROR: The number of robots was outside the specified range (1 to 10 inclusive)");
    }

    // Verifying the initialization type
    if (fscanf(inputFile, "%d", &initType) != 1) {
        if (feof(inputFile)) {
            ErrorTypes("ERROR: The initialization type was not in the input file (reached eof)");
        } else {
            ErrorTypes("ERROR: The initialization type could not be read due to corrupt data in the file");
        }
    } 
    if (initType < MIN_INIT_TYPE || initType > MAX_INIT_TYPE) {
        ErrorTypes("ERROR: The initialization type was outside the specified range (1 to 3 inclusive)");
    }

    // Verifying the initialization seed
    if (fscanf(inputFile, "%d", &initSeed) != 1) {
        if (feof(inputFile)) {
            ErrorTypes("ERROR: The initialization seed was not in the input file (reached eof)");
        } else {
            ErrorTypes("ERROR: The initialization seed could not be read due to corrupt data in the file");
        }
    } 
    if (initSeed < MIN_SEED || initSeed > MAX_SEED) {
        ErrorTypes("ERROR: The initialization seed was outside the specified range (10 to 32767 inclusive)");
    }

    // Verifying the number of iterations
    if (fscanf(inputFile, "%d", &numIterations) != 1) {
        if (feof(inputFile)) {
            ErrorTypes("ERROR: The number of iterations was not in the input file (reached eof)");
        } else {
            ErrorTypes("ERROR: The number of iterations could not be read due to corrupt data in the file");
        }
    } 
    if (numIterations < MIN_ITERATIONS || numIterations > MAX_ITERATIONS) {
        ErrorTypes("ERROR: The number of iterations was outside the specified range (5 to 2000 inclusive)");
    }

    // Verifying the print interval
    if (fscanf(inputFile, "%d", &interval) != 1) {
        if (feof(inputFile)) {
            ErrorTypes("ERROR: The print interval was not in the input file (reached eof)");
        } else {
            ErrorTypes("ERROR: The print interval could not be read due to corrupt data in the file");
        }
    }
    if (interval < 1 || interval > numIterations) {
        ErrorTypes("ERROR: The print interval was outside the specified range (1 to number of iterations inclusive)");
    }

    // Reading the output file name
    if (fscanf(inputFile, "%s", outputFilename) != 1) {
        ErrorTypes("ERROR: The output file name could not be read due to corrupt data in the file");
    }

    fclose(inputFile);

    // Memmory allocation for the robots
    struct Robot *robots = (struct Robot *)malloc(numRobots * sizeof(struct Robot));
    if (robots == NULL) {
       ErrorTypes("ERROR: Array of robots could not be allocated");
    }

    int **floor = (int **)malloc(numRows * sizeof(int *));
    if (floor == NULL) {
        ErrorTypes("ERROR: Array of pointers for 2-D array could not be allocated");
    }
    for (int i = 0; i < numRows; i++) {
        floor[i] = (int *)malloc(numCols * sizeof(int));
        if (floor[i] == NULL) {
            ErrorTypes("ERROR: Array storage for the 2-D array could not be allocated");
        }
    }

    // Initialize the floor
    switch (initType) {
        case RANDOM_STRIPES:
            InitFloorRandStripe(floor, numRows, numCols, initSeed);
            break;
        case CHECKERBOARD:
            InitFloorChecker(floor, numRows, numCols);
            break;
        case ALL_MAGENTA:
            InitFloorAllMagenta(floor, numRows, numCols);
            break;
        default:
            ErrorTypes("ERROR: Invalid initialization type");
    }

    // Initialize the robots
    srand(initSeed);
    for (int i = 0; i < numRobots; i++) {
        robots[i].x = rand() % numCols;
        robots[i].y = rand() % numRows;
        robots[i].direction = rand() % 4;
        robots[i].paintColour = (rand() % 4) + 1;
        floor[robots[i].y][robots[i].x] = robots[i].paintColour;
    }

    // Opening the output file
    FILE *outputFile = fopen(outputFilename, "w");
    if (outputFile == NULL) {
        ErrorTypes("ERROR: Could not open output file");
    }

    // Print the floor with initial tile pattern
    printf("Iteration 0:  robots on floor with initial tile pattern\n");
    PrintFloorToFile(outputFile, floor, numRows, numCols, 0);
    PrintFloorColoured(stdout, floor, robots, numRows, numCols, numRobots);

    for (int iter = 1; iter <= numIterations; iter++) {
        for (int i = 0; i < numRobots; i++) {
            moveRobot(&robots[i], floor, numRows, numCols);
        }

        PrintFloorToFile(outputFile, floor, numRows, numCols, iter);

        if (iter % interval == 0) {
            printf("Iteration %d\n", iter);
            PrintFloorColoured(stdout, floor, robots, numRows, numCols, numRobots);
        }

        if (iter == numIterations) {
            printf("\n");
            fprintf(outputFile, "\n");
        }
    }

    // Close the output file
    fclose(outputFile);

    // Free allocated memory
    for (int i = 0; i < numRows; i++) {
        free(floor[i]);
    }
    free(floor);
    free(robots);

    return 0;
}
