#ifndef G1_CLASSES_H
#define G1_CLASSES_H

#include <string>
#include <vector>
#include "BoardGame_Classes.h"

using namespace std;

class G1_Board : public Board<char> {
private:
    char blank_symbol = '.';
    int count1 = 0, count2 = 0;
public:
    G1_Board();
    bool update_board(Move<char>* move);
    bool is_draw(Player<char>* player) override;
    bool is_win(Player<char>* player) override;
    bool is_lose(Player<char>*) override { return false; };
    bool game_is_over(Player<char>* player) override;

};

#endif
