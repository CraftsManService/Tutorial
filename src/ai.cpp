#include <iostream>
#include <vector>
#include <string>
#include <cctype>
#include <algorithm>
#include "nn.hpp"

std::vector<std::vector<float>> strKey(std::string str);
std::string keyStr(const std::vector<std::vector<float>>& keys);
std::vector<float> flatten(const std::vector<std::vector<float>>& keys);

int main() {
    Network network({81, 8, 8, 27});

    std::vector<float> i1 = flatten(strKey("yes"));
    std::vector<float> i2 = flatten(strKey("no "));

    std::vector<float> t1 = strKey("y")[0];
    std::vector<float> t2 = strKey("n")[0];

    int epochs = 10000;
    for(int epoch = 0; epoch < epochs; epoch++) {
        network.Train(i1, t1, 0.05);
        network.Train(i2, t2, 0.05);
    }

    std::cout << "-- Outputs --" << std::endl;
    std::cout << "Input: \"yes\" -- " << keyStr({network.Forward(i1).back()}) << std::endl;
    std::cout << "Input: \"no\" -- " << keyStr({network.Forward(i2).back()}) << std::endl;
}

std::vector<std::vector<float>> strKey(std::string str) {
    std::vector<std::vector<float>> output;
    for(int i = 0; i < str.size(); i++) {
        std::vector<float> key(27, 0.0f);
        char c = std::tolower(str[i]);

        if(c >= 'a' && c <= 'z') {
            int index = c - 'a';
            key[index] = 1.0f;
        } else {
            key[26] = 1.0f;
        }
        output.push_back(key);
    }
    return output;
}

std::string keyStr(const std::vector<std::vector<float>>& keys) {
    std::string output = "";

    for(int i = 0; i < keys.size(); i++) {
        auto maxIt = std::max_element(keys[i].begin(), keys[i].end());
        int index = std::distance(keys[i].begin(), maxIt);

        if(index >= 0 && index < 26) {
            char c = index + 'a';
            output += c;
        } else {
            output += ' ';
        }
    }
    return output;
}

std::vector<float> flatten(const std::vector<std::vector<float>>& keys) {
    std::vector<float> output;
    for(const auto& k : keys) {
        output.insert(output.end(), k.begin(), k.end());
    }
    return output;
}

void slide(int windowSize, std::string seed) {
    std::vector<float> input = flatten(strKey(seed));
}