#ifndef PUZZLE_BOARD
#define PUZZLE_BOARD 1

#include <iostream>
#include <iomanip>
#include <vector>

const int WIDTH = 3;
const int EMPTY_CELL = 0;

class Puzzle{
private:
	int num_row, num_col;
	
	std::vector<std::vector<int>> board;
	int empty_x, empty_y;
	
public:
	Puzzle() {};
	
	Puzzle(const std::vector<std::vector<int>>& board) 
		: num_row(board.size()), 
		num_col(board[0].size()), 
		board(board) 
	{
		empty_x = -1;
		for(int i=0; i<num_row; ++i) {
			for(int j=0; j<num_col; ++j) {
				if(board[i][j] == EMPTY_CELL) {
					empty_x = i;
					empty_y = j;
					break;
				}
			}
			
			if(empty_x != -1) break;
		}
	}

// ======= get, set ======	
	const std::vector<std::vector<int>>& get_board() const {
		return board;
	}
	
	std::vector<std::vector<int>>& get_board() {
		return board;
	}
	
	void set_empty_pos(int x, int y) {
		empty_x = x;
		empty_y = y;
	}
	
	int get_empty_x() const {
		return empty_x;
	}
	
	int get_empty_y() const {
		return empty_y;
	}

	int get_num_row() const {
		return num_row;
	}
	
	int get_num_col() const {
		return num_col;
	}

// ======= public function ======	
	void print() const {
		std::cout << "=== === === === === === === === === === ===\n";
	
		for(int i=0; i<num_row; ++i) {
			std::cout << "   ";
			
			for(int j=0; j<num_col; ++j) {
				std::cout << std::setw(WIDTH) << board[i][j] << " ";
			}
			std::cout << "\n";
		}
		
		std::cout << "=== === === === === === === === === === ===\n";
		std::cout << std::endl;
	}

	bool operator==(const Puzzle& other) const {
		if(num_row != other.num_row || num_col != other.num_col)
        	return false;
		
		for(int i=0; i<num_row; ++i) {
			for(int j=0; j<num_col; ++j) {
				if(board[i][j] == EMPTY_CELL || other.board[i][j] == EMPTY_CELL) {
					continue;
				}
				
				if(board[i][j] != other.board[i][j]) {
					return false;
				}
			} 
		}
		return true;
	}
	
	void swap_cell(int x, int y, int sx, int sy) {
		std::swap(board[x][y], board[sx][sy]);
	}
};

struct Puzzle_hash {
    size_t operator()(const Puzzle& p) const {
        const size_t base1 = 91138233;
        const size_t base2 = 97266353;

		std::vector<std::vector<int>> board = p.get_board();

        size_t h = 0;
        for (const auto& row : board) {
            size_t rowHash = 0;
            for (int x : row) {
            	if(x == EMPTY_CELL) continue;
                rowHash = rowHash * base1 + std::hash<int>()(x);
            }
            h = h * base2 + rowHash;
        }
        return h;
    }
};

#endif