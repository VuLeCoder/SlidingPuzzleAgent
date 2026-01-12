#ifndef TRAINER
#define TRAINER

#include "PUZZLE_ENV.h"
#include "AGENT.h"

#include <iostream>

//template <typename Agent>
class Puzzle_trainer {
private:
    Puzzle_env& env;
    Agent& agent;

public:
    Puzzle_trainer(Puzzle_env& env, Agent& agent)
        : env(env), agent(agent) {}

    void train(int episodes, int num) {
        for(int ep=1; ep<=episodes; ++ep) {
            env.reset();
            Puzzle_state state = env.get_state();
            
            double total_reward = 0;
            bool is_solved = false;

            while (true) {
                Action action = agent.choose_action(env);
                Step_result res = env.step(action);
                
                agent.learn(state, action, res.reward, res.next_state);
                state = res.next_state;
                
                total_reward += res.reward;
                is_solved = res.done;
                if(res.done || res.truncated) break;
            }
            
            agent.on_episode_end();

	        if(ep % num == 0)
	            std::cout << "Episode " << ep
	                      << " reward=" << total_reward
						  << " solved=" << is_solved << "\n";
        }
    }
};

#endif
