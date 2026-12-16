# 🎯 HANGMAN — C++ Game Project

A feature-rich **Hangman Word Guessing Game** developed in **C++**, featuring multiple game modes, file-based word categories, persistent score tracking, a hint system, and an intelligent frequency-based **Computer Guesser (AI)**—available in both **Windows Console** and **Raylib GUI** editions.

---

## 👥 Group Members

* **Aksam**
* **Hijab**

---

## ✨ Key Features

1. **5 Interactive Game Modes**
   * **Random Category Mode:** Automatically selects one of the 5 categories and picks a random word.
   * **Choose a Category Mode:** Lets the player pick from *Food, Animals, Transportation, Colors,* or *Plants*.
   * **Play With a Friend (2-Player Mode):** Player 1 enters a hidden secret word (masked with `*`), and Player 2 tries to guess it.
   * **Stats & Top-5 Scoreboard:** Tracks total games played, games won, winning streak, and top 5 high scores saved locally in `saveFile.txt`.
   * **Computer Guesser (AI Mode):** An algorithmic solver that filters candidate words by length and predicts the highest-frequency letters step by step.

2. **Two Guessing Styles**
   * **Letter-by-Letter Guessing:** Guess one alphabet at a time with instant visual feedback and a built-in hint option.
   * **Whole-Word Guessing:** Attempt to guess the entire word at once (`-2` lives penalty on an incorrect guess).

3. **Smart Hint System (`?`)**
   * Typing `?` (or clicking **Get Hint** in GUI mode) reveals a random unguessed letter at the cost of `1` wrong attempt (disabled when `5` wrong guesses are reached or only `1` blank remains).

4. **Progressive Visual Feedback**
   * **Console Edition:** Color-coded ASCII Hangman stages using Windows Console API (`SetConsoleTextAttribute`).
   * **GUI Edition (Raylib):** Fresh Mint & Sunny Orange visual theme with *Patrick Hand* typography, interactive on-screen keyboard, and animated character expressions.

---

## 🧩 Core Functions & Architecture

| Function | Purpose / Responsibility |
| :--- | :--- |
| `read_catagory(int c)` | Reads and validates uppercase alphabetic words from the selected `.txt` category file into `read_arr[]`. |
| `random_cat(int c)` | Displays the randomly chosen category name to the player. |
| `letter_guess()` | Handles single-player gameplay loop (letter-by-letter & whole-word guessing, win/loss detection, and score updates). |
| `SecretWord()` | Captures Player 1's secret word securely using masked (`*`) input via `_getch()` / keyboard buffer. |
| `SecretWordGuess(string raw)` | Runs the 2-player guessing loop against the friend's secret word. |
| `hintGame(...)` / `useHint()` | Finds remaining `_` positions and reveals one random character of the secret word. |
| `computer_guess(string raw)` | AI solver that eliminates impossible words and picks the most frequent remaining letter each turn. |
| `saveGame()` | Saves `played`, `win`, `streak`, and sorted `score[]` data to `saveFile.txt`. |
| `ShowStats()` / `loadStats()` | Loads saved player statistics and renders the sorted Top-5 Scoreboard. |
| `PrintHangman(int wrong)` | Renders the 7 progressive Hangman stages (`0` to `6` wrong guesses). |
| `readInt(int* value)` | Validates numeric menu inputs and clears invalid stream buffers safely. |

---

## 🏆 Scoring Formula

When a player wins a round, their score is calculated using:

$$\text{Score} = (10 \times \text{Word Length}) + (20 \times (6 - \text{Wrong Guesses}))$$

---

## 📂 Project File Structure

```text
Hangman-Project/
├── main.cpp                  # Complete C++ source code
├── catagory_food.txt         # Word bank: Food
├── catagory_animal.txt       # Word bank: Animals
├── catagory_tran.txt         # Word bank: Transportation
├── catagory_color.txt        # Word bank: Colors
├── catagory_plants.txt       # Word bank: Plants
├── saveFile.txt              # Auto-generated file storing player stats & high scores
├── PatrickHand-Regular.ttf   # Handwriting font file (for Raylib GUI edition)
└── README.md                 # Project documentation