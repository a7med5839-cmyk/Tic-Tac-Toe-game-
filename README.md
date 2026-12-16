# Tic-Tac-Toe Game Using C++

## Project Description

A Tic-Tac-Toe (X-O) game that runs through the Console and supports:

- Player vs. Player mode.
- Player vs. Computer mode.
- Three difficulty levels: Easy, Medium, and Hard.
- Choosing X or O and selecting who starts first.
- Detecting wins and draws, and keeping track of scores.
- Restarting the current round or starting a new match with different settings.

## System Requirements

- A C++ compiler that supports C++17, such as g++, MinGW, or Visual Studio.

## How to Run the Project Using g++

Open the Terminal inside the project folder and execute the following commands:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o tic_tac_toe
./tic_tac_toe
```

### Running on Windows

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o tic_tac_toe.exe
tic_tac_toe.exe
```

## Object-Oriented Programming (OOP) Concepts

The project applies the following OOP concepts:

- **Encapsulation:** Board state and game scores are stored and managed inside classes.
- **Inheritance:** HumanPlayer and ComputerPlayer inherit from the Player base class.
- **Abstraction:** Player and Strategy are abstract interfaces.
- **Polymorphism:** Moves are selected through a common interface with different implementations for players and strategies.
- **Composition:** The Game class uses Board, Players, and Strategy objects.

## Project Classes

- **Board:** Manages the board cells, displays the game board, and checks for wins and draws.
- **Player:** An abstract base class for game players.
- **HumanPlayer:** Handles user input and player moves.
- **ComputerPlayer:** Handles computer moves.
- **Strategy:** An interface for computer-playing strategies.
- **RandomStrategy:** Selects random moves (Easy level).
- **TacticalStrategy:** Attempts to win or block the opponent from winning (Medium level).
- **MinimaxStrategy:** Searches for the best possible move using the Minimax algorithm (Hard level).
- **Game:** Manages game rounds, settings, and scores.

## Note

This is a Console-based version designed to make the project easy to understand and run in C++ without requiring external libraries.

The project can be extended in the future by adding a Graphical User Interface (GUI) using libraries such as Qt or SFML.
