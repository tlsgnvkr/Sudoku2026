#include "../include/Generator.hpp"

#include <algorithm>
#include <array>
#include <numeric>

namespace sudoku {

	Generator::Generator()
		: rng_(std::random_device{}()) {}

	Generator::Generator(std::uint32_t seed)
		: rng_(seed) {}

	Board Generator::generate() {
		Board board = generateSolvedBoard();

		std::vector<int> positions(
			Board::Size * Board::Size
		);

		std::iota(
			positions.begin(),
			positions.end(),
			0
		);

		std::shuffle(
			positions.begin(),
			positions.end(),
			rng_
		);

		for (const int position : positions) {
			const int row =
				position / Board::Size;

			const int col =
				position % Board::Size;

			const int value =
				board.get(row, col);

			if (value == Board::Empty) {
				continue;
			}

			board.removeGiven(row, col);

			const int solutions =
				solver_.countSolutions(board, 2);

			if (solutions != 1) {
				board.setGiven(row, col, value);
			}
		}

		return board;
	}

	Board Generator::generateSolvedBoard() {
		Board board;

		fillBoard(board);

		return board;
	}

	void Generator::fillBoard(Board& board) {
		fillCell(board, 0, 0);
	}

	bool Generator::fillCell(
		Board& board,
		int row,
		int col
	) {
		if (row == Board::Size) {
			return true;
		}

		int nextRow = row;
		int nextCol = col + 1;

		if (nextCol == Board::Size) {
			nextCol = 0;
			++nextRow;
		}

		std::array<int, Board::Size> values{};

		std::iota(
			values.begin(),
			values.end(),
			0
		);

		std::shuffle(
			values.begin(),
			values.end(),
			rng_
		);

		for (const int value : values) {
			if (!board.isValidMove(row, col, value)) {
				continue;
			}

			board.setGiven(row, col, value);

			if (fillCell(
				board,
				nextRow,
				nextCol)) {
				return true;
			}

			board.removeGiven(row, col);
		}

		return false;
	}

}