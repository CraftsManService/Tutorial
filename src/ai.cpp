#include <iostream>
#include <vector>
#include <string>
#include <cctype>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <random>
#include <cmath>
#include "nn.hpp"

std::vector<std::vector<float>> strKey(std::string str);
std::string keyStr(const std::vector<std::vector<float>>& keys, float temp = 1.0f);
std::vector<float> flatten(const std::vector<std::vector<float>>& keys);
std::string slide(int windowSize, std::string seed, int length, Network& network,float temp = 1.0f);
std::string loadTxt(const std::string& filename);

int main() {
    int windowSize = 8;
    Network network({windowSize * 27, 192, 27});

    std::string text = loadTxt("../src/training.txt");
    if(text.size() <= windowSize) {return 1;}

    std::vector<std::vector<float>> inputs;
    std::vector<std::vector<float>> targets;
    for(int i = 0; i < text.size() - windowSize; i++) {
        inputs.push_back(flatten(strKey(text.substr(i, windowSize))));
        targets.push_back(strKey(text.substr(i + windowSize, 1))[0]);
    }

    int epochs = 7500;
    for(int epoch = 0; epoch < epochs; epoch++) {
        if (epoch % 500 == 0) {std::cout << "Epochs left: " << (epochs - epoch) << std::endl;}
        for(int i = 0; i < text.size() - windowSize; i++) {
            network.Train(inputs[i], targets[i], 0.02f);
        }
    }

    std::cout << "-- Outputs --" << std::endl;
    std::cout << "Seed: \"quiet hi\" -- Temperature: 0.5 -- " << slide(windowSize, "quiet hi", 40, network, 0.5f) << std::endl;
    std::cout << "Seed: \"quiet hi\" -- Temperature: 0.0 -- " << slide(windowSize, "quiet hi", 40, network, 0.0f) << std::endl;
    for(int i = 0; i < 25; i++) {
        std::string input = "";
        std::cout << "TemuGPT: ";
        std::getline(std::cin, input);
        std::cout << "\nResponse: " << slide(windowSize, input, 40, network, 0.125f) << "\n" << std::endl;
    }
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

std::string keyStr(const std::vector<std::vector<float>>& keys, float temp) {
    std::string output = "";
    static std::mt19937 gen(std::random_device{}());

    for(int i = 0; i < keys.size(); i++) {
        int index;
        if (temp <= 0.0f) {
            index = std::distance(keys[i].begin(), std::max_element(keys[i].begin(), keys[i].end()));
        } else {
            std::vector<double> w(keys[i].size());
            std::transform(keys[i].begin(), keys[i].end(), w.begin(), [temp](float x) { 
                return std::pow(std::max(0.0f, x), 1.0f / temp); 
            });
            index = std::discrete_distribution<>(w.begin(), w.end())(gen);
        }

        if(index >= 0 && index < 26) {
            output += (char)(index + 'a');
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

std::string slide(int windowSize, std::string seed, int length, Network& network, float temp) {
    while (seed.size() < windowSize) {seed = " " + seed; }
    for(int i = 0; i < length; i++) {
        std::string window = seed.substr(seed.size() - windowSize);
        std::vector<float> input = flatten(strKey(window));
        std::string next = keyStr({network.Forward(input).back()}, temp);
        seed += next;
    }
    return seed;
}

std::string loadTxt(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open " << filename << std::endl;
        return "";
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}