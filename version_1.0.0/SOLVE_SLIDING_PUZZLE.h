/*
Ý tưởng:
 - Các hàng đầu giải theo cách xếp từng số vào đúng vị trí
 - 2 hàng cuối cùng giải theo cột
*/
#ifndef SOLVE_SLIDING_PUZZLE
#define SOLVE_SLIDING_PUZZLE 1

#include "PUZZLE_BOARD.h"
#include <algorithm>
//#include <unordered_map>

enum Direction { 
	UP = 17, DOWN = 71, 
	RIGHT = 19, LEFT = 91
};

inline bool in_bounds(int x, int y, const Puzzle& p) {
    return x >= 0 && x < p.get_num_row() &&
           y >= 0 && y < p.get_num_col();
}

inline void log_text(std::string text) {
	return;
	std::cout << text << std::endl;
	std::cin.get();
}

inline void log_cell(std::string text, int x, int y) {
	return;
	std::cout << text << " " 
			<< x << " " << y 
			<< std::endl;
	std::cin.get();
}

inline void log_cell(std::string text, int x, int y, int val) {
	return;
	std::cout << text << " " 
			<< x << " " << y 
			<< " " << val 
			<< std::endl;
	std::cin.get();
}

const int order[4] = {0, 1, 2, 3};

class Solve_sliding_puzzle{
private:
	const Puzzle ans;
	const Puzzle start;
	Puzzle current;
	
	int step;
	std::vector<std::vector<bool>> is_solved;
	
//	std::unordered_map<Puzzle, int, Puzzle_hash> step_from_start;
//	std::unordered_map<Puzzle, Puzzle, Puzzle_hash> father;

// === === === === === === === === === === ===
// Helper function
// === === === === === === === === === === ===
	void init() {
		is_solved.clear();
		is_solved.resize(ans.get_num_row(), std::vector<bool>(ans.get_num_col(), false));
		
//		step_from_start.clear();
//		father.clear();
		step = 0;
		
//		step_from_start[start] = step;
		current = start;
	}
	
	void print() {
		return;
		current.print();
		std::cin.get();
	}

	void swap_empty_with(int x, int y) {
		if(x >= current.get_num_row() || y >= current.get_num_col()) {
			log_text("swap_empty - Ngoài bảng r :<");
			return;
		}
		
		if(is_solved[x][y]) {
			log_cell("swap_empty - Ô này đã giải", x, y);
			return;
		}
		
		current.swap_cell(
	        current.get_empty_x(),
	        current.get_empty_y(),
	        x, y
	    );
	    current.set_empty_pos(x, y);
	    
	    ++step;
	    
	    print();
	}

	bool can_move_cell_to(int target_x, int target_y) {
		if(!in_bounds(target_x, target_y, current)) {
			log_text("can_move - Không thể di chuyển ra ngoài bảng");
			return false;
		}
		
		if(is_solved[target_x][target_y]) {
			log_cell("can_move - Không thể đổi chỗ với ô đã giải:", target_x, target_y);
			return false;
		}
		
		log_cell("can_move - Có thể di chuyển đến ô ", target_x, target_y);
		return true;
	}

	std::pair<int, int> find_curr_pos(int start_row, int value) {
		for(int i=start_row; i<current.get_num_row(); ++i)
			for(int j=0; j<current.get_num_col(); ++j)
				if(current.get_board()[i][j] == value)
					return {i, j};
		
		return {-1, -1};
	}
	
	int empty_index_in_2x2(int r, int c) {
	    int ex = current.get_empty_x();
	    int ey = current.get_empty_y();
	
	    if(ex == r     && ey == c)     return 0;
	    if(ex == r     && ey == c + 1) return 1;
	    if(ex == r + 1 && ey == c + 1) return 2;
	    if(ex == r + 1 && ey == c)     return 3;
	
	    return -1;
	}



// === === === === === === === === === === ===
// Move empty cell function
// === === === === === === === === === === ===
	bool move_empty_to_row(int target_row) {
		if(target_row >= current.get_num_row()) {
			log_text("Hàng - Không thể đổi chỗ ra ngoài bảng");
			return false;
		}

		int x, y, nx, ny;
		bool move_right = false;
		
		while(current.get_empty_x() != target_row) {
			x = current.get_empty_x();
			y = current.get_empty_y();
			nx = x < target_row ? x + 1 : x - 1;
			
			if(can_move_cell_to(nx, y)) {
				swap_empty_with(nx, y);
				move_right = false;
				continue;
			}
			
			if(can_move_cell_to(x, y + 1)) {
				swap_empty_with(x, y + 1);
				move_right = true;
				continue;
			}
			
			if(!move_right && can_move_cell_to(x, y - 1)) {
				swap_empty_with(x, y - 1);
				continue;
			}
			
			move_right = false;
			nx = x < target_row ? x - 1 : x + 1;
			if(can_move_cell_to(nx, y)) {
				swap_empty_with(nx, y);
				
				if(can_move_cell_to(nx, y + 1)) {
					swap_empty_with(nx, y + 1);
					continue;
				}
			}
			
			log_cell("Không thể di chuyển", x, y);
			return false;
		}
		return true;
	}

	bool move_empty_to_col(int target_col) {
		if(target_col >= current.get_num_col()) {
			log_text("Cột - Không thể đổi chỗ ra ngoài bảng");
			return false;
		}
		
		int x, y, nx, ny;
		
		while(current.get_empty_y() != target_col) {
			y = current.get_empty_y();
			x = current.get_empty_x();
			ny = y < target_col ? y + 1 : y - 1;
			
			if(can_move_cell_to(x, ny)) {
				swap_empty_with(x, ny);
				continue;
			}
			
			if(can_move_cell_to(x - 1, y)) {
				swap_empty_with(x - 1, y);
				continue;
			}
			
			if(can_move_cell_to(x + 1, y)) {
				swap_empty_with(x + 1, y);
				continue;
			}
		}
		return true;
	}

	bool move_empty_cell_to(int target_x, int target_y) {
		while(current.get_empty_x() != target_x ||
				current.get_empty_y() != target_y) {
			
			if(!move_empty_to_row(target_x)) return false;
			if(!move_empty_to_col(target_y)) return false;		
		}
		return true;
	}


// === === === === === === === === === === ===
// Move target cell function
// === === === === === === === === === === ===
	void move_cell(int x, int y, Direction dir) {
		is_solved[x][y] = true;
		
		switch(dir) {
			case LEFT:	move_empty_cell_to(x, y - 1); break;
			case RIGHT:	move_empty_cell_to(x, y + 1); break;
			case UP:	move_empty_cell_to(x - 1, y); break;
			case DOWN:	move_empty_cell_to(x + 1, y); break;
		}
		
		is_solved[x][y] = false;
		swap_empty_with(x, y);
	}

	void move_cell_to(int x, int y, int target_x, int target_y) {
		if(target_x >= current.get_num_row() 
			|| target_y >= current.get_num_col()
		) {
			log_cell("move_cell - Target nằm ngoài bảng", target_x, target_y);
		}
		
		while(y != target_y) {
			if(y < target_y) {
				log_text("move_cell - Sang phải");
				if(can_move_cell_to(x, y + 1)) {
					move_cell(x, y, RIGHT);
					++y;
					continue;
				}
				
				log_cell("move_cell - Không thể di chuyển ô sang phải", x, y);
				return;
			}
			
			log_text("move_cell - Sang trái");
			if(can_move_cell_to(x, y - 1)) {
				move_cell(x, y, LEFT);
				--y;
				continue;
			}
			
			log_cell("move_cell - Không thể di chuyển ô sang trái", x, y);
			return;
		}
	
		while(x != target_x) {
			if(x > target_x) {
				log_text("move_cell - Lên trên");
				if(can_move_cell_to(x - 1, y)) {
					move_cell(x, y, UP);
					--x;
					continue;
				}
				
				log_cell("move_cell - Không thể di chuyển ô lên trên", x, y);
				return;
			}
			
			log_text("move_cell - Xuống dưới");
			if(can_move_cell_to(x + 1, y)) {
				move_cell(x, y, DOWN);
				++x;
				continue;
			}
			
			log_cell("move_cell - Không thể di chuyển ô xuống dưới", x, y);
			return;
		}
	}


// === === === === === === === === === === ===
// First rows solver function
// === === === === === === === === === === ===
	void move_number_out(int num, 
		int x0, int y0, int x1, int y1, 
		int move_x, int move_y
	) {
		auto[x, y] = find_curr_pos(x0, num);
		
		if(x < std::min(x0, x1) || x > std::max(x0, x1)) return;
		if(y < std::min(y0, y1) || y > std::max(y0, y1)) return;
		
		move_cell_to(x, y, move_x, move_y);
	}

	void rotate_2x2_counterclockwise(int top_row, int left_col, int rotation) {
		int pos = empty_index_in_2x2(top_row, left_col);
		if(pos == -1) {
			log_text("rotate - Không có ô trống");
			return;
		}

		is_solved[top_row][left_col] = false;
		is_solved[top_row][left_col + 1] = false;
		is_solved[top_row + 1][left_col] = false;
		is_solved[top_row + 1][left_col + 1] = false;
		
		int next, nx, ny;
	    for(int i=0; i<rotation; ++i) {
	        next = order[(pos + 1) % 4];
	        switch(next) {
	        	case 0: nx = top_row, ny = left_col; break;
	        	case 1: nx = top_row, ny = left_col + 1; break;
	        	case 2: nx = top_row + 1, ny = left_col + 1; break;
	        	case 3: nx = top_row + 1, ny = left_col; break;
			}
	
	        swap_empty_with(nx, ny);
	        pos = next;
	    }
	}

	void solve_last_two_cells(int row, int num) {
		const int last_col = current.get_num_col() - 1;
		const int second_last = last_col - 1;
		
		move_number_out(
			num + 1, 
			row, second_last, row + 1, last_col,
			row + 1, second_last - 1
		);
		
		auto [x1, y1] = find_curr_pos(row, num);
		move_cell_to(x1, y1, row, last_col);
		is_solved[row][last_col] = true;
		
		auto [x2, y2] = find_curr_pos(row + 1, num + 1);
		move_cell_to(x2, y2, row + 1, last_col);
		is_solved[row + 1][last_col] = true;
		
		move_empty_cell_to(row + 1, second_last);
		
		rotate_2x2_counterclockwise(row, second_last, 3);
		
		is_solved[row][second_last] = true;
		is_solved[row][last_col] = true;
	}

	void solve_row_puzzle(int row) {
		std::pair<int, int> pos;
		for(int col=0; col<ans.get_num_col()-2; ++col) {
			pos = find_curr_pos(row, ans.get_board()[row][col]);		
			move_cell_to(pos.first, pos.second, row, col);
			is_solved[row][col] = true;
		}
		
		solve_last_two_cells(
			row,
			ans.get_board()[row][ans.get_num_col() - 2]
		);
	}

	void solve_first_rows(int n) {
		for(int i=0; i<n; ++i) {
			solve_row_puzzle(i);
		}
	}


// === === === === === === === === === === ===
// Last rows solver function
// === === === === === === === === === === ===
	void solve_col_of_last_rows(int row, int col) {
		int num1 = ans.get_board()[row][col];
		int num2 = ans.get_board()[row + 1][col];
		
		move_number_out(
			num1,
			row, col, row + 1, col + 1,
			row, col + 2
		);
		
		auto [x1, y1] = find_curr_pos(row, num2);
		move_cell_to(x1, y1, row, col);
		is_solved[row][col] = true;
		
		auto [x2, y2] = find_curr_pos(row, num1);
		move_cell_to(x2, y2, row, col + 1);
		is_solved[row][col + 1] = true;
		
		move_empty_cell_to(row + 1, col + 1);
		
		rotate_2x2_counterclockwise(row, col, 3);
		
		is_solved[row][col] = true;
		is_solved[row + 1][col] = true;
	}

	void solve_last_cells(int row, int col) {
		while(current.get_board()[row][col] != ans.get_board()[row][col] || 
			current.get_board()[row + 1][col + 1] != ans.get_board()[row + 1][col + 1]) {

			rotate_2x2_counterclockwise(row, col, 1);
		}
	}

	void solve_last_rows() {
		const int second_last = current.get_num_row() - 2;
		const int last_col = current.get_num_row() - 1;
		const int num_col = current.get_num_col();
		
		for(int col=0; col<num_col-2; ++col) {
			solve_col_of_last_rows(second_last, col);
		}
		
		solve_last_cells(second_last, num_col - 2);
	}


// === === === === === === === === === === ===
// Solver full board
// === === === === === === === === === === ===
	void solve_puzzle() {
		init();
		print();
		solve_first_rows(current.get_num_row() - 2);
		solve_last_rows();
		print();
	}	
	
public:
	Solve_sliding_puzzle(const Puzzle& ans, const Puzzle& start)
		: ans(ans), start(start)
	{}
	
	int number_step_solve() {
		solve_puzzle();
		
		if(current == ans) {
			return step;
		}
		return -1;
	}
};

#endif