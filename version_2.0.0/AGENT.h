#ifndef AGENT
#define AGENT 1

/*
* GPT =))
*/

#include "PUZZLE_ENV.h"

#include <unordered_map>
#include <array>
#include <random>
#include <algorithm>

/*
* enum Action {
*	MOVE_UP, MOVE_DOWN, 
*	MOVE_LEFT, MOVE_RIGHT
* };
*/

class Agent{
public:
	virtual ~Agent() = default;
	
	virtual Action choose_action(Puzzle_env& env) = 0;
	
	virtual void learn(
		const Puzzle_state&,
		Action,
		double,
		const Puzzle_state&
	) {}
	
	virtual void on_episode_end() {}
};

inline std::string encode_state(const Puzzle_state& s) {
    std::string key;
    key.reserve(16);

    for(const auto& row : s.board)
        for(int v : row)
            key.push_back(char(v + 'A'));

    return key;
}


// === === === === === === === === === === ===
// Random
// === === === === === === === === === === ===
class Random_agent : public Agent {
private:
	constexpr static Action actions[4] = {
		MOVE_UP, MOVE_DOWN, 
		MOVE_LEFT, MOVE_RIGHT
	};
	
	std::mt19937 rng{ std::random_device{}() };
	
public:
	Action choose_action(Puzzle_env& env) override {
		std::vector<Action> valid;
		for(Action a : actions) {
			if(env.can_make_action(a)) {
				valid.push_back(a);
			}
		}
		
		std::uniform_int_distribution<int> pick(0, valid.size() - 1);
        return valid[pick(rng)];
	}
};


// === === === === === === === === === === ===
// Q-learning (GPT)
// === === === === === === === === === === ===
class QLearningAgent : public Agent {
private:
    std::unordered_map<std::string, std::array<double, 4>> Q;

    double alpha = 0.3;    // learning rate
    double gamma = 0.95;   // discount factor
    double epsilon = 1.0;
    double epsilon_min = 0.05;
    double epsilon_decay = 0.995;

    std::mt19937 rng{ std::random_device{}() };

public:
    Action choose_action(Puzzle_env& env) override {
        auto state = encode_state(env.get_state());
        auto& q = Q[state]; // auto init = {0,0,0,0}

        std::uniform_real_distribution<double> prob(0.0, 1.0);
        if(prob(rng) < epsilon) {
            return random_valid_action(env);
        }

        return greedy_action(env, q);
    }

    void learn(
        const Puzzle_state& s,
        Action a,
        double reward,
        const Puzzle_state& s_next
    ) override {
        auto key = encode_state(s);
        auto next_key = encode_state(s_next);

        auto& q = Q[key];
        auto& q_next = Q[next_key];

        double max_next = *std::max_element(q_next.begin(), q_next.end());

        q[a] += alpha * (reward + gamma * max_next - q[a]);
    }

    void on_episode_end() override {
        epsilon = std::max(epsilon * epsilon_decay, epsilon_min);
    }
    
    double get_epsilon() const { return epsilon; }

private:
    Action greedy_action(Puzzle_env& env, const std::array<double,4>& q) {
        double best = -1e9;
        Action best_action = MOVE_UP;

        for(int a = 0; a < 4; ++a) {
            if(!env.can_make_action((Action)a)) continue;
            if(q[a] > best) {
                best = q[a];
                best_action = (Action)a;
            }
        }
        return best_action;
    }

    Action random_valid_action(Puzzle_env& env) {
        std::vector<Action> acts;
        for(int a = 0; a < 4; ++a)
            if(env.can_make_action((Action)a))
                acts.push_back((Action)a);

        std::uniform_int_distribution<int> pick(0, acts.size() - 1);
        return acts[pick(rng)];
    }
};

#endif