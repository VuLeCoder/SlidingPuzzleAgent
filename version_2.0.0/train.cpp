#include <iostream>
#include <vector>
#include <windows.h>

#include "PUZZLE_ENV.h"
#include "AGENT.h"
#include "TRAINER.h"

using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr); cout.tie(nullptr);
	
	SetConsoleOutputCP(CP_UTF8);
	
	vector<vector<int>> ans_board3 = {
		{ 1,  2,  3},
		{ 4,  5,  6},
		{ 7,  8,  0}
	};

	vector<vector<int>> start_board3 = {
		{ 2,  4,  7},
		{ 3,  5,  6},
		{ 1,  8,  0}
	};
	
	vector<vector<int>> ans_board2 = {
		{ 1,  2},
		{ 3,  0}
	};
	
	vector<vector<int>> start_board2 = {
		{ 0,  2},
		{ 1,  3}
	};
	
	Puzzle_env env(start_board3, ans_board3);
//	Random_agent rand_agent;
	QLearningAgent q_agent;
	
//	Puzzle_trainer trainer(env, rand_agent);
	Puzzle_trainer trainer(env, q_agent);
	trainer.train(5000, 10);
	
	return 0;
}
