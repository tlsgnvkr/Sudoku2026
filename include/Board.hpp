#pragma once

#include <array>
#include <cstdint>

namespace sudoku {

	class Board {
	public:
		static constexpr int Size = 9;
		static constexpr int BoxSize = 3;
		static constexpr int Empty = -1;

		enum class CellState {
			Empty,
			Given,
			User
		};

		Board();

		// Board access
		int get(int row, int col) const;
		CellState getState(int row, int col) const;

		// Board modification
		bool set(int row, int col, int value);
		bool clear(int row, int col);

		// Cell information
		bool isEmpty(int row, int col) const;
		bool isGiven(int row, int col) const;
		bool isUserInput(int row, int col) const;

		// Validation
		bool isValidMove(int row, int col, int value) const;
		bool hasConflict(int row, int col) const;
		bool hasAnyConflict() const;

		// Game state
		bool isComplete() const;

		// Utility
		int countNumber(int value) const;

		bool setGiven(int row, int col, int value);
		bool removeGiven(int row, int col);

		bool canPlace(int row, int col, int value) const;

	private:
		using Grid = std::array<std::array<int8_t, Size>, Size>;
		using StateGrid =
			std::array<std::array<CellState, Size>, Size>;

		Grid cells_;
		StateGrid states_;

		static bool isInside(int row, int col);
		static bool isValidValue(int value);

		uint16_t rowMask(int row, int ignoreCol = -1) const;
		uint16_t colMask(int col, int ignoreRow = -1) const;
		uint16_t boxMask(int row, int col,
			int ignoreRow = -1,
			int ignoreCol = -1) const;
	};

}