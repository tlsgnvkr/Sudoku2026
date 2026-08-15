#include "../include/Game.hpp"

#include <utility>

namespace sudoku {

	Game::Game(Board board)
		: board_(std::move(board)) {}

	bool Game::input(int row, int col, int value) {
		return board_.set(row, col, value);
	}

	bool Game::erase(int row, int col) {
		return board_.clear(row, col);
	}

	bool Game::isFinished() const {
		return board_.isComplete();
	}

	bool Game::hasConflict(int row, int col) const {
		return board_.hasConflict(row, col);
	}

	const Board& Game::board() const {
		return board_;
	}

}