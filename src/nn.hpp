#ifndef NN_H
#define NN_H
#include <iostream>
#include <vector>
#include <random>

class Network {
    public:
        Network(std::vector<int> architecture) { // arch[0] = input, arch[n] = layers
            std::random_device rd;
            std::mt19937 gen(rd());
            std::uniform_real_distribution<float> dist(-1.0f, 1.0f);

            for(int i = 1; i < architecture.size(); i++) {
                weights.emplace_back();
                for(int n = 0; n < architecture[i]; n++) {
                    biases.push_back(dist(gen));
                }
                for(int j = 0; j < architecture[i] * architecture[i - 1]; j++) {
                    weights[i - 1].push_back(dist(gen));
                }
            }
        }
    
    private:
        std::vector<std::vector<float>> weights;
        std::vector<float> biases;
};

#endif