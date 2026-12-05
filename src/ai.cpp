#include <iostream>
#include <vector>
#include "nn.hpp"

std::vector<float> i1 = {0, 0};
std::vector<float> i2 = {0, 1};
std::vector<float> i3 = {1, 0};
std::vector<float> i4 = {1, 1};

std::vector<float> t1 = {0};
std::vector<float> t2 = {1};
std::vector<float> t3 = {1};
std::vector<float> t4 = {0};

int main() {
    Network network({2, 4, 1});

    int epochs = 10000;
    for(int epoch = 0; epoch < epochs; epoch++) {
        network.Train(i1, t1, 0.01);
        network.Train(i2, t2, 0.01);
        network.Train(i3, t3, 0.01);
        network.Train(i4, t4, 0.01);
    }

    std::cout << "-- Outputs --" << std::endl;
    std::cout << "Inputs: 0, 0 -- " << network.Forward(i1).back()[0] << std::endl;
    std::cout << "Inputs: 0, 1 -- " << network.Forward(i2).back()[0] << std::endl;
    std::cout << "Inputs: 1, 0 -- " << network.Forward(i3).back()[0] << std::endl;
    std::cout << "Inputs: 1, 1 -- " << network.Forward(i4).back()[0] << std::endl;
}