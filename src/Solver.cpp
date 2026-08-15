#include "../include/Solver.hpp"

#include <climits>

namespace sudoku {

	int Solver::countSolutions(Board& board, int limit) const {
		if (limit <= 0) {
			return 0;
		}

		return countSolutionsRecursive(board, limit, 0);
	}

	int Solver::countSolutionsRecursive(
		Board& board,
		int limit,
		int count
	) const {
		if (count >= limit) {
			return count;
		}

		int row = -1;
		int col = -1;
		int candidateMask = 0;

		if (!findBestCell(board, row, col, candidateMask)) {
			return count + 1;
		}

		while (candidateMask != 0) {
			const int bit =
				candidateMask & -candidateMask;

			candidateMask -= bit;

			int value = 0;

			while ((bit & (1 << value)) == 0) {
				++value;
			}

			board.set(row, col, value);

			count = countSolutionsRecursive(
				board,
				limit,
				count
			);

			board.clear(row, col);

			if (count >= limit) {
				return count;
			}
		}

		return count;
	}

	bool Solver::findBestCell(
		const Board& board,
		int& bestRow,
		int& bestCol,
		int& candidateMask
	) const {
		int bestCount = INT_MAX;

		bestRow = -1;
		bestCol = -1;
		candidateMask = 0;

		for (int row = 0; row < Board::Size; ++row) {
			for (int col = 0; col < Board::Size; ++col) {
				if (board.get(row, col) != Board::Empty) {
					continue;
				}

				const int mask =
					getCandidateMask(board, row, col);

				int count = 0;
				int temp = mask;

				while (temp != 0) {
					temp &= temp - 1;
					++count;
				}

				if (count == 0) {
					bestRow = row;
					bestCol = col;
					candidateMask = 0;
					return true;
				}

				if (count < bestCount) {
					bestCount = count;
					bestRow = row;
					bestCol = col;
					candidateMask = mask;

					if (count == 1) {
						return true;
					}
				}
			}
		}

		return bestRow != -1;
	}

	int Solver::getCandidateMask(
		const Board& board,
		int row,
		int col
	) const {
		int mask = 0;

		for (int value = 0; value < Board::Size; ++value) {
			if (board.canPlace(row, col, value)) {
				mask |= 1 << value;
			}
		}

		return mask;
	}

}