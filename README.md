# Slides and Ladders Game

A C++ command-line implementation of the classic Slides and Ladders board game. Players compete against a computer-controlled opponent by rolling dice and navigating a configurable game board loaded from external files.

## Features

* Human vs. Computer gameplay
* File-based board configuration
* Dynamic board rendering in the terminal
* Random dice rolling
* Seeded random number generation for repeatable games
* Debug mode for manual dice entry and testing
* Slides and ladders mechanics
* Input validation and error handling

## Technologies

* C++
* File I/O
* Command-Line Arguments
* Arrays
* Functions
* Random Number Generation
* Console-Based User Interface

## Skills Demonstrated

* Modular Programming
* Game Logic Development
* State Management
* File Processing
* Input Validation
* Debugging and Testing
* Procedural Programming

## Board Files

The game board is loaded from an external text file.

### Included Boards

| File    | Description                      |
| ------- | -------------------------------- |
| SL1.txt | Small 2x2 board used for testing |
| SL2.txt | Standard 4x6 gameplay board      |

Board file format:

```text
Rows
Columns
Board Space 1
Board Space 2
Board Space 3
...
```

Board values:

* Positive numbers = Ladder
* Negative numbers = Slide
* Zero = Normal square

## Building and Running

### Prerequisites

* Visual Studio Code
* Microsoft C/C++ Extension
* GCC/G++ Compiler (MinGW-w64 on Windows)

Verify installation:

```bash
g++ --version
```

### Compile

```bash
g++ prog4.cpp -o slides_and_ladders
```

### Run

Random gameplay:

```bash
.\slides_and_ladders SL2.txt -t
```

Seeded random gameplay:

```bash
.\slides_and_ladders SL2.txt -u
```

Debug mode (manual dice rolls):

```bash
.\slides_and_ladders SL2.txt -d
```

### Command Line Options

| Option | Description                                 |
| ------ | ------------------------------------------- |
| -t     | Random dice rolls using current system time |
| -u     | User-provided random seed                   |
| -d     | Debug mode with manual dice input           |

## Example Gameplay

```text
Let's play Slides and Ladders!

Human player, enter your name: Kaeli

Player Kaeli rolled a 4
Kaeli moved to square 5

Player COMPUTER rolled a 2
COMPUTER moved to square 3
```

## Future Enhancements

* Multiple human players
* Custom board editor
* Save and load functionality
* Statistics tracking
* Graphical user interface (GUI)
* Additional board layouts

```
```
