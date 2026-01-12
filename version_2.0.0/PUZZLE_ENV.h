#ifndef PUZZLE_ENV
#define PUZZLE_ENV 1

#include "../version_1.0.0/SOLVE_SLIDING_PUZZLE.h"
#include <unordered_map>
#include <vector>

struct Puzzle_state {
	std::vector<std::vector<int>> board;
	int empty_x, empty_y;
	
	bool operator==(const Puzzle_state& other) const {
		return (board == other.board);
	}
};

struct Step_result {
	Puzzle_state next_state;
	
	double reward;
	bool done, truncated;
};

enum Action {MOVE_UP, MOVE_DOWN, MOVE_LEFT, MOVE_RIGHT};

class Puzzle_env{
private:
	int solver_step, max_step;
	int step_count;
	
	const Puzzle_state answer;
	const Puzzle_state start;
	Puzzle_state current;
	
	std::unordered_map<int, std::pair<int, int>> num_pos;
	int old_dist;
	
// === === === === === === === === === === ===
// Helper function
// === === === === === === === === === === ===
	void calc_solver_step(
		const std::vector<std::vector<int>>& start,
		const std::vector<std::vector<int>>& ans
	) {
		Puzzle s(start);
		Puzzle f(ans);
		
		Solve_sliding_puzzle sol(f, s);
		solver_step = sol.number_step_solve();
	}
	
	void set_num_pos() {
		num_pos.clear();
		for(int i=0; i<answer.board.size(); ++i) {
			for(int j=0; j<answer.board[0].size(); ++j) {
				num_pos[answer.board[i][j]] = {i, j};
			} 
		}
	}
	
	int calc_dist(const std::vector<std::vector<int>>& board) {
		int dist = 0;
		for(int i=0; i<board.size(); ++i) {
			for(int j=0; j<board[0].size(); ++j) {
				if(board[i][j] == EMPTY_CELL) continue;
				
				auto [x, y] = num_pos[board[i][j]];
				dist += abs(x - i) + abs(y - j);
			}
		}
		return dist;
	}
	
	void apply_action(Action a) {
		int x, y, nx, ny;
		nx = x = current.empty_x;
		ny = y = current.empty_y;
		
		switch(a) {
			case MOVE_UP:	 --nx; break;
			case MOVE_DOWN:  ++nx; break;	
			case MOVE_LEFT:	 --ny; break;
			case MOVE_RIGHT: ++ny; break;
		}
		
		std::swap(
			current.board[x][y], 
			current.board[nx][ny]
		);
		current.empty_x = nx;
		current.empty_y = ny;
	}
	
	void set_state() {
		int x = -1, y;
		for(int i=0; i<start.board.size(); ++i) {
			for(int j=0; j<start.board[0].size(); ++j) {
				if(start.board[i][j] == EMPTY_CELL) {
					x = i,
					y = j;
					break;
				}
			}
			
			if(x != -1) break;
		}
		
		current = start;
		current.empty_x = x;
		current.empty_y = y;
	}
	
	bool is_solved() {
		return current == answer;
	}
	
	double get_reward() {
		if(is_solved()) return 100.0;
	    if(step_count > max_step) return -100.0;
	
	    double reward = -1.0;
	    double dist = calc_dist(current.board);
	    reward += (old_dist - dist);
	    old_dist = dist;
	    
	    return reward;
	}
	
public:
	Puzzle_env(
		const std::vector<std::vector<int>>& start,
		const std::vector<std::vector<int>>& ans
	) : answer({ans, -1, -1}), start({start, -1, -1})
	{
		calc_solver_step(start, ans);
		max_step = solver_step * 5;
		
		set_num_pos();
		reset();
	}
	
// === === === === === === === === === === ===
// getter, setter
// === === === === === === === === === === ===
	Puzzle_state get_state() {
		return current;
	}
	

// === === === === === === === === === === ===
// Public function
// === === === === === === === === === === ===
	void reset() {
		step_count = 0;
		set_state();
		old_dist = calc_dist(start.board);
	}
	
	bool can_make_action(Action a) {
		int nx = current.empty_x;
		int ny = current.empty_y;
		
		switch(a) {
			case MOVE_UP:	 --nx; break;
			case MOVE_DOWN:  ++nx; break;	
			case MOVE_LEFT:	 --ny; break;
			case MOVE_RIGHT: ++ny; break;
		}
		
		if(nx < 0 || nx >= current.board.size()) return false;
		if(ny < 0 || ny >= current.board[0].size()) return false;
		return true;
	}
	
	Step_result step(Action a) {
		if(!can_make_action(a)) {
		    return { current, -5.0, false, false };
		}
		
		++step_count;
		apply_action(a);
		
		double reward = get_reward();
		bool is_done = is_solved();
		bool is_truncated = (step_count > max_step);
		
		return {current, reward, is_done, is_truncated};
	}
};

#endif