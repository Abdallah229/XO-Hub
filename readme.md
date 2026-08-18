# 🎲 FCAI Board Games Collection

A collection of **8 exciting strategy board games** developed in **C++**.  
This project allows users to play various twists on classic games like **Tic-Tac-Toe** and **Connect 4**, either against another human or a random computer opponent.

---

## 📂 Project Overview

- **Course:** CS213 – Object Oriented Programming  
- **Institution:** Faculty of Computers and Artificial Intelligence, Cairo University (FCAI)  
- **Language:** C++ (Standard Template Library, OOP Principles)

---

## 🎮 Available Games

The application features a **main menu** where you can select from the following games:

### 1️⃣ Pyramid Tic-Tac-Toe

- **Board:** Pyramid shape (base of 5, middle of 3, top of 1).
- **Objective:** The first player to get **three-in-a-row** vertically, horizontally, or diagonally wins.

---

### 2️⃣ Connect 4

- **Board:** 7×6 grid (7 columns, 6 rows).
- **Gameplay:**  
  Players take turns dropping tokens (`X` or `O`) into columns.  
  Tokens fall to the lowest available cell.
- **Objective:** Form **four-in-a-row** horizontally, vertically, or diagonally.

---

### 3️⃣ 5×5 Tic-Tac-Toe

- **Board:** 5×5 grid.
- **Gameplay:**  
  The game continues until all squares except one are filled  
  (**24 turns total**).
- **Objective:**  
  Count the number of **three-in-a-row** sequences.  
  The player with the highest count wins.

---

### 4️⃣ Word Tic-Tac-Toe

- **Board:** Standard 3×3 grid.
- **Gameplay:**  
  Instead of `X` and `O`, players place letters to form valid words  
  using a dictionary file.
- **Objective:**  
  The first player to get **three-in-a-row** (forming a valid word context) wins.

---

### 5️⃣ Numerical Tic-Tac-Toe

- **Board:** Standard 3×3 grid.
- **Gameplay:**  
  - Player 1 uses **odd numbers**: `1, 3, 5, 7, 9`  
  - Player 2 uses **even numbers**: `2, 4, 6, 8`
- **Objective:**  
  Form a row, column, or diagonal where the **sum equals 15**.

---

### 6️⃣ Misère Tic-Tac-Toe

- **Board:** Standard 3×3 grid.
- **Objective:**  
  **Avoid** getting three marks in a row.  
  The player who forms **three-in-a-row loses** the game.

---

### 7️⃣ 4×4 Tic-Tac-Toe

- **Board:** 4×4 grid.
- **Gameplay:**  
  Players start with tokens in specific positions and move them  
  to **adjacent open squares** (no jumping or diagonal moves).
- **Objective:**  
  Align **three tokens in a row** horizontally, vertically, or diagonally.

---

### 8️⃣ Ultimate Tic-Tac-Toe

- **Board:**  
  A 3×3 grid where **each cell contains a smaller 3×3 Tic-Tac-Toe board**.
- **Gameplay:**  
  Players alternate turns on the smaller boards.  
  Winning a small board places that player's symbol on the main board.
- **Objective:**  
  Win **three small boards in a row** on the main grid.

---

## 🚀 Getting Started

### ✅ Prerequisites

- A C++ compiler (e.g., `g++`)

---

### 🏛️ Architecture & Refactoring

This project features a clean, polymorphic architecture that separates abstract game engine logic from distinct game implementations:
- **`core/`**: Contains the abstract `Board<T>`, `Player<T>`, and `GameManager<T>` templates, alongside shared I/O utilities.
- **`games/`**: Contains the specific rules, state management, and console rendering logic for each of the 8 game variants.

The design strictly enforces One Definition Rule (ODR) compliance by decoupling template declarations from execution code, and it properly encapsulates game session state to ensure robust sequential gameplays.

---

### 🛠️ Compilation

Navigate to the `Code` directory and run the following to compile the core engine and all 8 games:

```bash
g++ -std=c++17 main.cpp core/*.cpp games/*.cpp -o board_games # To compile the project 
```

```bash
./board_games # To execute the compiled code
```

## 🕹️ How to Play

### ▶️ Launch

Start the application to display the **main menu**.

---

### 🎮 Select Game

Enter the number corresponding to the game you want to play from the menu.

---

### ⚙️ Setup

- Enter names for **Player 1** and **Player 2**.
- Choose the player type for each:
  - **Human:** Manual input from the keyboard.
  - **Random Computer:** The computer makes random valid moves.

---

### 🎯 Play

Follow the on-screen instructions to enter your moves  
(typically by providing **row** and **column** indices).

---

## 👥 Credits

### Developed By

- Abdallah Mohamed
- Hossam Mohamed Ahmed  
- Loai Walid Hataba  

### Supervision

- **Dr. Mohammed El-Ramly**
