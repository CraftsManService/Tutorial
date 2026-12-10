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

std::vector<std::string> vocab;
std::vector<std::vector<float>> embed; // trained word identifier
int embedSize = 32; // embed size

std::vector<std::vector<float>> strKey(std::string str);
std::string keyStr(const std::vector<std::vector<float>>& keys, float temp = 1.0f);
std::vector<float> flatten(const std::vector<std::vector<float>>& keys);
std::string slide(int windowSize, std::string seed, int length, Network& network,float temp = 1.0f);
std::string loadTxt(const std::string& filename);
std::vector<float> wordKey(std::string word);
std::string keyWord(std::vector<float> key, float temp = 1.0f);
std::string slideWord(int windowSize, std::vector<std::string> seed, int length, Network& network, float temp = 1.0f);
std::vector<std::string> tokenize(const std::string& text);
std::vector<std::string> loadWords(const std::string& filename);
int wordIndex(const std::string& w);
std::vector<float> embedKey(const std::string& w);

int main() {
    std::vector<std::string> words = loadWords("../src/training.txt");
    for(std::string w : words) {
        if(std::find(vocab.begin(), vocab.end(), w) == vocab.end()) {
            vocab.push_back(w);
        }
    }

    int windowSize = 5;

    std::mt19937 gen(std::random_device{}());
    std::uniform_real_distribution<float> dist(-0.1f, 0.1f);
    embed.assign(vocab.size(), std::vector<float>(embedSize));

    for(auto& row : embed) for(float& v : row) v = dist(gen);
    Network network({windowSize * embedSize, 256, (int)vocab.size()});

    std::vector<std::vector<int>> inputIdx;
    std::vector<int> targetIdx;
    for(int i = 0; i < (int)words.size() - windowSize; i++) {
        std::vector<int> idx;
        for(int j = 0; j < windowSize; j++) idx.push_back(wordIndex(words[i + j]));
        inputIdx.push_back(idx);
        targetIdx.push_back(wordIndex(words[i + windowSize]));
    }

    int epochs = 45;
    for(int epoch = 0; epoch < epochs; epoch++) {
        if (epoch % 1 == 0) {std::cout << "Epochs left: " << (epochs - epoch) << std::endl;}
        for(int i = 0; i < (int)inputIdx.size(); i++) {
            std::vector<std::vector<float>> window;
            for(int j = 0; j < windowSize; j++) window.push_back(embed[inputIdx[i][j]]);

            std::vector<float> target(vocab.size(), 0.0f);
            target[targetIdx[i]] = 1.0f;
            std::vector<float> grad = network.Train(flatten(window), target, 0.02f);

            for(int j = 0; j < windowSize; j++)
                for(int d = 0; d < embedSize; d++)
                    embed[inputIdx[i][j]][d] += 0.02f * grad[j * embedSize + d];
        }
    }

    std::cout << "-- Outputs --" << std::endl;
    std::cout << "Seed: \"quiet hills and\" -- Temperature: 0.5 -- " << slideWord(windowSize, tokenize("quiet hills and"), 40, network, 0.5f) << std::endl;
    std::cout << "Seed: \"quiet hills and\" -- Temperature: 0.0 -- " << slideWord(windowSize, tokenize("quiet hills and"), 40, network, 0.0f) << std::endl;
    for(int i = 0; i < 25; i++) {
        std::string input = "";
        std::cout << "TemuGPT: ";
        std::getline(std::cin, input);
        std::cout << "\nResponse: " << slideWord(windowSize, tokenize(input), 40, network, 0.125f) << "\n" << std::endl;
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

std::vector<float> wordKey(std::string word) {
    std::vector<float> key(vocab.size(), 0.0f);
    for(int i = 0; i < vocab.size(); i++) {
        if(vocab[i] == word) {
            key[i] = 1.0f;
            break;
        }
    }
    return key;
}

std::string keyWord(std::vector<float> key, float temp) {
    int index = 0;
    static std::mt19937 gen(std::random_device{}());

        if(temp <= 0) {
            index = std::distance(key.begin(), std::max_element(key.begin(), key.end()));
        } else {
            std::vector<double> w(key.size());
            std::transform(key.begin(), key.end(), w.begin(), [temp](float x) { 
                return std::pow(std::max(0.0f, x), 1.0f / temp); 
            });
            index = std::discrete_distribution<>(w.begin(), w.end())(gen);
        }
    return vocab[index];
}

std::string slideWord(int windowSize, std::vector<std::string> seed, int length, Network& network, float temp) {
    std::string output = "";
    for(auto w : seed) {output += w + ' ';}
    
    while((int)seed.size() < windowSize) seed.insert(seed.begin(), "");
    for(int i = 0; i < length; i++) {
        std::vector<std::vector<float>> window;
        for(int w = seed.size() - windowSize; w < seed.size(); w++) {
            window.push_back(embedKey(seed[w]));
        }
        std::string next = keyWord(network.Forward(flatten(window)).back(), temp);
        seed.push_back(next);
        output += next + ' ';
    }
    return output;
}

std::vector<std::string> tokenize(const std::string& text) {
    std::stringstream ss(text);
    std::vector<std::string> words;
    std::string raw;

    while (ss >> raw) {
        std::string clean;
        for (unsigned char c : raw) {
            if (std::isalpha(c)) clean += std::tolower(c);
        }
        if (!clean.empty()) words.push_back(std::move(clean));
    }

    return words;
}

std::vector<std::string> loadWords(const std::string& filename) {return tokenize(loadTxt(filename));}

int wordIndex(const std::string& w) { // location of embed or smt
    auto it = std::find(vocab.begin(), vocab.end(), w);
    return it == vocab.end() ? -1 : (int)(it - vocab.begin());
}

std::vector<float> embedKey(const std::string& w) { // it's basically word to key
    int idx = wordIndex(w);
    if(idx < 0) return std::vector<float>(embedSize, 0.0f);
    return embed[idx];
}