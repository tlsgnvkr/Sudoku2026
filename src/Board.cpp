#include "../include/Board.hpp"

#include <algorithm>

namespace sudoku {

	Board::Board() {
		for (auto& row : cells_) {
			row.fill(Empty);
		}

		for (auto& row : states_) {
			row.fill(CellState::Empty);
		}
	}

	int Board::get(int row, int col) const {
		if (!isInside(row, col)) {
			return Empty;
		}

		return cells_[row][col];
	}

	Board::CellState Board::getState(int row, int col) const {
		if (!isInside(row, col)) {
			return CellState::Empty;
		}

		return states_[row][col];
	}

	bool Board::set(int row, int col, int value) {
		if (!isInside(row, col) || !isValidValue(value)) {
			return false;
		}

		if (states_[row][col] == CellState::Given) {
			return false;
		}

		cells_[row][col] = static_cast<int8_t>(value);
		states_[row][col] = CellState::User;

		return true;
	}

	bool Board::clear(int row, int col) {
		if (!isInside(row, col)) {
			return false;
		}

		if (states_[row][col] != CellState::User) {
			return false;
		}

		cells_[row][col] = Empty;
		states_[row][col] = CellState::Empty;

		return true;
	}

	bool Board::isEmpty(int row, int col) const {
		return isInside(row, col)
			&& cells_[row][col] == Empty;
	}

	bool Board::isGiven(int row, int col) const {
		return isInside(row, col)
			&& states_[row][col] == CellState::Given;
	}

	bool Board::isUserInput(int row, int col) const {
		return isInside(row, col)
			&& states_[row][col] == CellState::User;
	}

	bool Board::isValidMove(int row, int col, int value) const {
		if (!isInside(row, col) || !isValidValue(value)) {
			return false;
		}

		if (states_[row][col] == CellState::Given) {
			return false;
		}

		const uint16_t bit = static_cast<uint16_t>(1u << value);

		if (rowMask(row, col) & bit) {
			return false;
		}

		if (colMask(col, row) & bit) {
			return false;
		}

		if (boxMask(row, col, row, col) & bit) {
			return false;
		}

		return true;
	}

	bool Board::hasConflict(int row, int col) const {
		if (!isInside(row, col) || isEmpty(row, col)) {
			return false;
		}

		const int value = cells_[row][col];

		const uint16_t bit = static_cast<uint16_t>(1u << value);

		if (rowMask(row, col) & bit) {
			return true;
		}

		if (colMask(col, row) & bit) {
			return true;
		}

		if (boxMask(row, col, row, col) & bit) {
			return true;
		}

		return false;
	}

	bool Board::hasAnyConflict() const {
		for (int row = 0; row < Size; ++row) {
			for (int col = 0; col < Size; ++col) {
				if (hasConflict(row, col)) {
					return true;
				}
			}
		}

		return false;
	}

	bool Board::isComplete() const {
		for (int row = 0; row < Size; ++row) {
			for (int col = 0; col < Size; ++col) {
				if (cells_[row][col] == Empty) {
					return false;
				}
			}
		}

		return !hasAnyConflict();
	}

	int Board::countNumber(int value) const {
		if (!isValidValue(value)) {
			return 0;
		}

		int count = 0;

		for (const auto& row : cells_) {
			for (int cell : row) {
				if (cell == value) {
					++count;
				}
			}
		}

		return count;
	}

	bool Board::setGiven(int row, int col, int value) {
		if (!isInside(row, col) || !isValidValue(value)) {
			return false;
		}

		if (!isEmpty(row, col)) {
			return false;
		}

		cells_[row][col] = static_cast<int8_t>(value);
		states_[row][col] = CellState::Given;

		return true;
	}

	bool Board::removeGiven(int row, int col) {
		if (!isInside(row, col)) {
			return false;
		}

		if (states_[row][col] != CellState::Given) {
			return false;
		}

		cells_[row][col] = Empty;
		states_[row][col] = CellState::Empty;

		return true;
	}

	bool Board::canPlace(
		int row,
		int col,
		int value
	) const {
		if (!isInside(row, col) || !isValidValue(value)) {
			return false;
		}

		if (states_[row][col] == CellState::Given) {
			return false;
		}

		for (int c = 0; c < Size; ++c) {
			if (c != col && cells_[row][c] == value) {
				return false;
			}
		}

		for (int r = 0; r < Size; ++r) {
			if (r != row && cells_[r][col] == value) {
				return false;
			}
		}

		const int startRow = (row / 3) * 3;
		const int startCol = (col / 3) * 3;

		for (int r = startRow; r < startRow + 3; ++r) {
			for (int c = startCol; c < startCol + 3; ++c) {
				if (r == row && c == col) {
					continue;
				}

				if (cells_[r][c] == value) {
					return false;
				}
			}
		}

		return true;
	}

	bool Board::isInside(int row, int col) {
		return 0 <= row && row < Size
			&& 0 <= col && col < Size;
	}

	bool Board::isValidValue(int value) {
		return 0 <= value && value < Size;
	}

	uint16_t Board::rowMask(int row, int ignoreCol) const {
		uint16_t mask = 0;

		for (int col = 0; col < Size; ++col) {
			if (col == ignoreCol) {
				continue;
			}

			const int value = cells_[row][col];

			if (value != Empty) {
				mask |= static_cast<uint16_t>(1u << value);
			}
		}

		return mask;
	}

	uint16_t Board::colMask(int col, int ignoreRow) const {
		uint16_t mask = 0;

		for (int row = 0; row < Size; ++row) {
			if (row == ignoreRow) {
				continue;
			}

			const int value = cells_[row][col];

			if (value != Empty) {
				mask |= static_cast<uint16_t>(1u << value);
			}
		}

		return mask;
	}

	uint16_t Board::boxMask(
		int row,
		int col,
		int ignoreRow,
		int ignoreCol
	) const {
		uint16_t mask = 0;

		const int startRow = (row / BoxSize) * BoxSize;
		const int startCol = (col / BoxSize) * BoxSize;

		for (int r = startRow; r < startRow + BoxSize; ++r) {
			for (int c = startCol; c < startCol + BoxSize; ++c) {
				if (r == ignoreRow && c == ignoreCol) {
					continue;
				}

				const int value = cells_[r][c];

				if (value != Empty) {
					mask |= static_cast<uint16_t>(1u << value);
				}
			}
		}

		return mask;
	}
}