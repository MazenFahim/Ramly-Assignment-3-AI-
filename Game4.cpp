#include <fstream>
#include <string>
#include <unordered_set>
#include <random>
#include <iostream>

#include "Game4.h"

using namespace std;

// Random char generator function for the Computer
char randomChar() {
    static mt19937 rng(random_device{}());
    static uniform_int_distribution<int> dist('A', 'Z');
    return static_cast<char>(dist(rng));
}

// loading the names file
unordered_set<string> G4_Board::loadDictionary() {
    ifstream file("dic.txt"); // Please make sure you enter the right path of the file

    if (!file.is_open())
        return dict;

    string word;
    while (file >> word) {
        if (word.size() == 3)
            dict.insert(word);
    }

    return dict;
}


G4_Board::G4_Board() : Board<char>(3, 3){
    // Load the dictionary
    loadDictionary();

    // Initialize the board with empty cells
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            board[i][j] = emptyCell;
}

bool G4_Board::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    char symbol = move->get_symbol();

    // Check if the move is within bounds and the cell is empty
    if (x >= 0 && x < columns && y >= 0 && y < rows && board[x][y] == emptyCell) {
        board[x][y] = toupper(symbol);
        n_moves++;
        return true;
    }
    return false;
}

bool G4_Board::is_win(Player<char>* player) {

    // Check rows
    for (int i = 0; i < rows; ++i) {
        string row = "";
        row.push_back(board[i][0]);
        row.push_back(board[i][1]);
        row.push_back(board[i][2]);
        if (is_valid_word(row)) return true;
    }

    // Check columns
    for (int i = 0; i < columns; i++)
    {
        string col = "";
        col.push_back(board[0][i]);
        col.push_back(board[1][i]);
        col.push_back(board[2][i]);
        if (is_valid_word(col)) return true;
    }

    // Check Diagonal
    string diag = "";
    diag.push_back(board[0][0]);
    diag.push_back(board[1][1]);
    diag.push_back(board[2][2]);
    if (is_valid_word(diag)) return true;

    // Check anti Diagonal
    string anti_diag = "";
    anti_diag.push_back(board[0][2]);
    anti_diag.push_back(board[1][1]);
    anti_diag.push_back(board[2][0]);
    if (is_valid_word(anti_diag)) return true;

    return false;
}

bool G4_Board::is_valid_word(const string& word)
{
    if (dict.count(word) > 0) return true;
    else return false;
}

bool G4_Board::is_draw(Player<char>* player) {
    return (n_moves == rows * columns && !is_win(player));
}

bool G4_Board::game_is_over(Player<char>* player) {
    return is_win(player) || is_draw(player);
}

G4_UI::G4_UI() : UI("Welcome to Word Tic-tac-toe by C- Bosses", 4) {}

Player<char>* G4_UI::create_player(string& name, char symbol, PlayerType type) {
    cout << "Creating " << (type == PlayerType::HUMAN ? "human" : "computer")
        << " player: " << name << " (" << symbol << ")\n";

    return new Player<char>(name, symbol, type);
}

Move<char>* G4_UI::get_move(Player<char>* player) {
    int x, y;
    char c;

    if (player->get_type() == PlayerType::HUMAN) {
        cout << "\nPlease enter your move x and y (0 to 2): " << player->get_name() << " ";
        cin >> x >> y;
        cout << "\nPlease enter you character: " << player->get_name() << " ";
        cin >> c;
    }
    else if (player->get_type() == PlayerType::COMPUTER) {
        x = rand() % player->get_board_ptr()->get_rows();
        y = rand() % player->get_board_ptr()->get_columns();
        c = randomChar();
    }

    return new Move<char>(x, y, c);
}
