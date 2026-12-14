# GUESS-WHAT-DSA-Project
# GUESS WHAT -- Clue Based Guessing Game

A multiplayer, clue-based guessing game developed in C++ for the Data
Structures and Algorithms (DSA) final project at the Institute of Space
Technology, Islamabad (Fall 2026).

Players take turns guessing answers from up to five clues. Fewer clues
and fewer wrong attempts result in higher scores, with the selected
difficulty level acting as a score multiplier.

## Project Features

-   Multiplayer player lobby with unique, case-insensitive usernames.
-   Question bank with four categories: Countries, Animals, Movies, and
    Sports.
-   Three difficulty levels: Easy, Medium, and Hard.
-   Five clues for each question.
-   Turn rotation so players take turns fairly.
-   Commands to request a hint, view previous questions, skip a
    question, or leave the game.
-   Score calculation based on clues shown, wrong guesses, and
    difficulty.
-   Leaderboard ranking using Bubble Sort, Selection Sort, or Insertion
    Sort.
-   Score analysis using a Binary Search Tree (BST).
-   Persistent all-time leaderboard using `leaderboard.csv`.
-   Question management options to list, add, delete, and search
    questions.

## Data Structures and Algorithms

  -----------------------------------------------------------------------
  Data Structure / Algorithm          Use in the Project
  ----------------------------------- -----------------------------------
  Singly Linked List                  Stores and manages the question
                                      bank.

  Stack                               Stores game history and supports
                                      viewing previous questions.

  Queue                               Manages the player lobby in
                                      first-in, first-out order.

  Circular Linked List                Rotates turns between players.

  Binary Search Tree (BST)            Supports score searching,
                                      highest/lowest score, and tree
                                      traversals.

  Bubble Sort                         Sorts leaderboard records by score.

  Selection Sort                      Provides an alternative leaderboard
                                      sorting method.

  Insertion Sort                      Provides another leaderboard
                                      sorting method.

  File Handling                       Saves and updates the all-time
                                      leaderboard in `leaderboard.csv`.
  -----------------------------------------------------------------------

The data structures are implemented manually without STL containers, as
described in the project report.

## How to Play

1.  Register players with unique usernames.
2.  Select a question category and difficulty.
3.  Set the number of questions per player and start the game.
4.  Players take turns guessing the answer using the clues.
5.  Use the available commands during a turn:
    -   `/hint` -- Show the next clue.
    -   `/prev` -- View previous question history.
    -   `/skip` -- Skip the current question.
    -   `/quit` -- Leave the game.
6.  At the end, choose a sorting algorithm to view the ranking.
7.  Use the leaderboard and BST score-analysis options to review scores.

## Scoring

The score is calculated using the number of clues shown, wrong guesses,
and difficulty level:

``` text
Points = (100 - 15 × (clues shown - 1) - 10 × wrong guesses) × difficulty level
```

The fewer clues and wrong guesses a player needs, the higher the score.

## Running the Project

The project report describes a C++ implementation. To compile and run
it, use a C++ compiler such as `g++`.

Replace `<source-file.cpp>` with the actual name of the project's C++
source file:

``` bash
g++ <source-file.cpp> -o GuessWhat
./GuessWhat
```

On Windows, run the generated executable:

``` powershell
.\GuessWhat.exe
```

Make sure the source file and any required project files are in the
correct folder before compiling.

## Project Team

  Team Member            Student ID
  ---------------------- ------------
  Urneeb Zahra           251301002
  Muhammad Saad Asghar   251301049
  Ahmed Bin Kashif       251301047

## Project Information

-   **Project:** GUESS WHAT -- Clue Based Guessing Game
-   **Course:** Data Structures and Algorithms (DSA)
-   **Institute:** Institute of Space Technology, Islamabad, Pakistan
-   **Semester:** Fall 2026
-   **Submitted to:** Ma'am Ifrah
