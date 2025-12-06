#include "Game1.h"
#include <iostream>

using namespace std;

G1_Board::G1_Board() : Board(3, 3) {

	for (auto& row : board)
		for (auto& cell : row)
			cell = blank_symbol;
}
bool G1_Board::update_board(Move<char>* move) {
	int x = move->get_x();
	int y = move->get_y();
	char mark = move->get_symbol();
	if (!(x < 0 || x >= rows || y < 0 || y >= columns) &&
		(board[x][y] == blank_symbol || mark == 0)) {
		if (mark == 0) {
			n_moves--;
			board[x][y] = blank_symbol;
		}
		else {
			n_moves++;
			board[x][y] = toupper(mark);
		}

		return true;
	}
	return false;
}

bool G1_Board::is_draw(Player<char>* player)
{
	return (n_moves == rows * columns && !is_win(player));
}

bool G1_Board::game_is_over(Player<char>* player)
{
	return is_win(player) || is_draw(player);
}

bool G1_Board::is_win(Player<char>* player)
{
	char sym = player->get_symbol();
	auto sus = [](char a, char b, char c) {
		return a == 'S' && b == 'U' && c == 'S';
		};

	if (toupper(sym) == 'X' || toupper(sym) == 'S') {
		for (int i = 0; i < rows; i++)
		{
			if (sus(board[i][0], board[i][1], board[i][2])) count1++;
			if (sus(board[0][i], board[1][i], board[2][i])) count1++;
		}
		if (sus(board[0][0], board[1][1], board[2][2])) count1++;
		if (sus(board[0][2], board[1][1], board[2][0])) count1++;
	}
	else {
		for (int i = 0; i < rows; i++)
		{
			if (sus(board[i][0], board[i][1], board[i][2])) count2++;
			if (sus(board[0][i], board[1][i], board[2][i])) count2++;
		}
		if (sus(board[0][0], board[1][1], board[2][2])) count2++;
		if (sus(board[0][2], board[1][1], board[2][0])) count2++;
	}
	return count1 > count2 && n_moves == 9;
}
