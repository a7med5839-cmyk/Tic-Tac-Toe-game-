#include <iostream>
#include <vector>
#include <memory>
#include <limits>
#include <random>
#include <algorithm>
#include <string>

using namespace std;

// -------------------- Board --------------------
class Board {
private:
    vector<char> cells;

public:
    Board() : cells(9, ' ') {}

    void reset() { fill(cells.begin(), cells.end(), ' '); }

    bool isValidMove(int position) const {
        return position >= 1 && position <= 9 && cells[position - 1] == ' ';
    }

    bool placeMark(int position, char mark) {
        if (!isValidMove(position)) return false;
        cells[position - 1] = mark;
        return true;
    }

    char at(int index) const { return cells[index]; }

    bool isFull() const {
        return all_of(cells.begin(), cells.end(), [](char c) { return c != ' '; });
    }

    char winner() const {
        const int lines[8][3] = {
            {0,1,2}, {3,4,5}, {6,7,8},
            {0,3,6}, {1,4,7}, {2,5,8},
            {0,4,8}, {2,4,6}
        };

        for (const auto& line : lines) {
            char first = cells[line[0]];
            if (first != ' ' && first == cells[line[1]] && first == cells[line[2]])
                return first;
        }
        return ' ';
    }

    vector<int> availableMoves() const {
        vector<int> moves;
        for (int i = 0; i < 9; ++i)
            if (cells[i] == ' ') moves.push_back(i);
        return moves;
    }

    void display() const {
        cout << "\n";
        for (int r = 0; r < 3; ++r) {
            cout << "       ";
            for (int c = 0; c < 3; ++c) {
                int i = r * 3 + c;
                if (cells[i] == ' ')
                    cout << (i + 1);
                else
                    cout << cells[i];

                if (c < 2) cout << "  |  ";
            }
            cout << "\n";
            if (r < 2) cout << "      ---+-----+---\n";
        }
        cout << "\n";
    }
};

// -------------------- Strategy interface --------------------
class Strategy {
public:
    virtual int chooseMove(const Board& board, char computerMark) = 0;
    virtual string name() const = 0;
    virtual ~Strategy() = default;
};

class RandomStrategy : public Strategy {
public:
    int chooseMove(const Board& board, char) override {
        auto moves = board.availableMoves();
        if (moves.empty()) return -1;
        static random_device rd;
        static mt19937 gen(rd());
        uniform_int_distribution<> dist(0, static_cast<int>(moves.size()) - 1);
        return moves[dist(gen)] + 1;
    }
    string name() const override { return "Easy - Random"; }
};

class TacticalStrategy : public Strategy {
private:
    int findWinningMove(const Board& board, char mark) const {
        for (int move : board.availableMoves()) {
            Board test = board;
            test.placeMark(move + 1, mark);
            if (test.winner() == mark) return move + 1;
        }
        return -1;
    }

public:
    int chooseMove(const Board& board, char computerMark) override {
        char humanMark = (computerMark == 'X') ? 'O' : 'X';

        int move = findWinningMove(board, computerMark); // Win if possible
        if (move != -1) return move;

        move = findWinningMove(board, humanMark); // Block the opponent
        if (move != -1) return move;

        if (board.isValidMove(5)) return 5;
        if (board.isValidMove(1)) return 1;

        RandomStrategy random;
        return random.chooseMove(board, computerMark);
    }
    string name() const override { return "Medium - Tactical"; }
};

// -------------------- Hard strategy: Minimax --------------------
class MinimaxStrategy : public Strategy {
private:
    int minimax(Board board, char current, char computer, char human, int depth) {
        char result = board.winner();
        if (result == computer) return 10 - depth;
        if (result == human) return depth - 10;
        if (board.isFull()) return 0;

        bool maximizing = (current == computer);
        int best = maximizing ? numeric_limits<int>::min()
                              : numeric_limits<int>::max();

        for (int move : board.availableMoves()) {
            Board next = board;
            next.placeMark(move + 1, current);
            int score = minimax(next, current == 'X' ? 'O' : 'X',
                                computer, human, depth + 1);
            if (maximizing) best = max(best, score);
            else best = min(best, score);
        }
        return best;
    }

public:
    int chooseMove(const Board& board, char computerMark) override {
        char humanMark = computerMark == 'X' ? 'O' : 'X';
        int bestScore = numeric_limits<int>::min();
        int bestMove = -1;

        for (int move : board.availableMoves()) {
            Board next = board;
            next.placeMark(move + 1, computerMark);
            int score = minimax(next, humanMark, computerMark, humanMark, 1);
            if (score > bestScore) {
                bestScore = score;
                bestMove = move + 1;
            }
        }
        return bestMove;
    }
    string name() const override { return "Hard - Minimax"; }
};

// -------------------- Players --------------------
class Player {
protected:
    string playerName;
    char mark;

public:
    Player(string name, char symbol) : playerName(std::move(name)), mark(symbol) {}
    virtual int chooseMove(const Board& board) = 0;
    char getMark() const { return mark; }
    string getName() const { return playerName; }
    virtual ~Player() = default;
};

class HumanPlayer : public Player {
public:
    using Player::Player;

    int chooseMove(const Board&) override {
        int position;
        cout << playerName << " (" << mark << "), choose a square (1-9): ";
        while (!(cin >> position) || position < 1 || position > 9) {
            cout << "Invalid input. Enter a number from 1 to 9: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        return position;
    }
};

class ComputerPlayer : public Player {
private:
    unique_ptr<Strategy> strategy;

public:
    ComputerPlayer(string name, char symbol, unique_ptr<Strategy> selected)
        : Player(std::move(name), symbol), strategy(std::move(selected)) {}

    int chooseMove(const Board& board) override {
        int move = strategy->chooseMove(board, mark);
        cout << playerName << " is thinking (" << strategy->name() << ")...\n";
        return move;
    }
};

// -------------------- Game --------------------
class Game {
private:
    Board board;
    int humanScore = 0;
    int computerScore = 0;
    int draws = 0;

    unique_ptr<Player> first;
    unique_ptr<Player> second;

    void showScore() const {
        cout << "\n========== SCORE ==========\n";
        cout << "Player 1: " << humanScore
             << "   Player 2/Computer: " << computerScore
             << "   Draws: " << draws << "\n";
        cout << "===========================\n";
    }

    bool playRound() {
        board.reset();
        Player* current = first.get();

        while (board.winner() == ' ' && !board.isFull()) {
            board.display();
            int move = current->chooseMove(board);

            while (!board.placeMark(move, current->getMark())) {
                cout << "That square is unavailable. Try again.\n";
                if (dynamic_cast<HumanPlayer*>(current))
                    move = current->chooseMove(board);
                else
                    move = current->chooseMove(board);
            }

            if (board.winner() != ' ' || board.isFull()) break;
            current = (current == first.get()) ? second.get() : first.get();
        }

        board.display();
        char result = board.winner();

        if (result == ' ') {
            cout << "It's a draw!\n";
            ++draws;
        } else {
            Player* winner = (first->getMark() == result) ? first.get() : second.get();
            cout << winner->getName() << " wins!\n";
            if (winner == first.get()) ++humanScore;
            else ++computerScore;
        }
        showScore();
        return true;
    }

    unique_ptr<Strategy> makeStrategy(int difficulty) {
        if (difficulty == 1) return make_unique<RandomStrategy>();
        if (difficulty == 2) return make_unique<TacticalStrategy>();
        return make_unique<MinimaxStrategy>();
    }

    void configurePlayers() {
        int mode = 0;
        cout << "\nChoose game mode:\n1. Player vs Player\n2. Player vs Computer\nChoice: ";
        while (!(cin >> mode) || (mode != 1 && mode != 2)) {
            cout << "Enter 1 or 2: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        char firstMark = 'X';
        cout << "Choose your mark (X/O): ";
        char choice;
        cin >> choice;
        choice = static_cast<char>(toupper(choice));
        while (choice != 'X' && choice != 'O') {
            cout << "Please enter X or O: ";
            cin >> choice;
            choice = static_cast<char>(toupper(choice));
        }
        firstMark = choice;

        int starter = 1;
        cout << "Who plays first? 1. Player 1/You  2. Player 2/Computer: ";
        while (!(cin >> starter) || (starter != 1 && starter != 2)) {
            cout << "Enter 1 or 2: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        char secondMark = firstMark == 'X' ? 'O' : 'X';

        if (mode == 1) {
            first = make_unique<HumanPlayer>("Player 1", firstMark);
            second = make_unique<HumanPlayer>("Player 2", secondMark);
        } else {
            int difficulty = 1;
            cout << "Choose difficulty: 1. Easy  2. Medium  3. Hard: ";
            while (!(cin >> difficulty) || difficulty < 1 || difficulty > 3) {
                cout << "Enter 1, 2, or 3: ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            first = make_unique<HumanPlayer>("You", firstMark);
            second = make_unique<ComputerPlayer>("Computer", secondMark, makeStrategy(difficulty));
        }

        if (starter == 2) swap(first, second);
    }

public:
    void run() {
        cout << "=====================================\n";
        cout << "          TIC-TAC-TOE in C++         \n";
        cout << "=====================================\n";

        bool keepPlaying = true;
        while (keepPlaying) {
            humanScore = computerScore = draws = 0;
            configurePlayers();

            char again = 'Y';
            while (toupper(again) == 'Y') {
                playRound();
                cout << "Play another round? (Y/N): ";
                cin >> again;
            }

            cout << "Start a new match with different settings? (Y/N): ";
            char newMatch;
            cin >> newMatch;
            keepPlaying = (toupper(newMatch) == 'Y');
        }

        cout << "\nThanks for playing!\n";
    }
};

int main() {
    Game game;
    game.run();
    return 0;
}
