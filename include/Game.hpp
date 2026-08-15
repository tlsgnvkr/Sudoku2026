#pragma once

#include "Board.hpp"

namespace sudoku {

	class Game {
	public:
		explicit Game(Board board);

		bool input(int row, int col, int value);
		bool erase(int row, int col);

		bool isFinished() const;
		bool hasConflict(int row, int col) const;

		const Board& board() const;

	private:
		Board board_;
	};

}