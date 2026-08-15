#pragma once

#include "Board.hpp"

namespace sudoku {

	class Solver {
	public:
		int countSolutions(Board& board, int limit = 2) const;

	private:
		int countSolutionsRecursive(
			Board& board,
			int limit,
			int count
		) const;

		bool findBestCell(
			const Board& board,
			int& bestRow,
			int& bestCol,
			int& candidateMask
		) const;

		int getCandidateMask(
			const Board& board,
			int row,
			int col
		) const;
	};

}