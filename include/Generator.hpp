#pragma once

#include "Board.hpp"
#include "Solver.hpp"

#include <random>

namespace sudoku {

	class Generator {
	public:
		Generator();
		explicit Generator(std::uint32_t seed);

		Board generate();

	private:
		std::mt19937 rng_;
		Solver solver_;

		Board generateSolvedBoard();

		void fillBoard(Board& board);

		bool fillCell(
			Board& board,
			int row,
			int col
		);
	};

}