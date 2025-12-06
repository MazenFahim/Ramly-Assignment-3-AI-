#pragma once
#include <fstream>
#include <string>
#include <unordered_set>
#include <iostream>

#include "BoardGame_Classes.h"

using namespace std;

class G4_Board : public Board<char> {
private:
    char emptyCell = '.';
    unordered_set<string> dict;
    unordered_set<string> loadDictionary();
    bool is_valid_word(const string& word);

public:
	G4_Board();

    bool update_board(Move<char>* move);
    bool is_draw(Player<char>* player) override;
    bool is_win(Player<char>* player) override;
    bool is_lose(Player<char>*) override { return false; };
    bool game_is_over(Player<char>* player) override;

};

class G4_UI : public UI<char> {
public:
    G4_UI();
    ~G4_UI() {};

    Player<char>* create_player(string& name, char symbol, PlayerType type);
    virtual Move<char>* get_move(Player<char>* player);
};
