#ifndef NN_H
#define NN_H
#include <iostream>
#include <vector>
#include <random>
#include <cmath>

class Network {
    public:
        Network(std::vector<int> architecture) { // arch[0] = input, arch[n] = layers
            std::random_device rd;
            std::mt19937 gen(rd());
            std::uniform_real_distribution<float> dist(-0.1f, 0.1f);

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

        std::vector<std::vector<float>> Forward(std::vector<float> inputs) {
            std::vector<float> currentInputs = inputs;
            std::vector<std::vector<float>> layerOutputs;
            layerOutputs.push_back(inputs);
            int biasI = 0;
            for(int i = 0; i < weights.size(); i++) {
                std::vector<float> outputs;
                for(int n = 0; n < weights[i].size() / currentInputs.size(); n++) {
                    float sum = biases[biasI];
                    biasI++;
                    for(int w = 0; w < currentInputs.size(); w++) {
                        sum += weights[i][n * currentInputs.size() + w] * currentInputs[w];
                    }
                    outputs.push_back(i < weights.size() - 1 ? std::max(0.0f, sum) : sum);
                }

                if(i == weights.size() - 1) {
                    float maxVal = *std::max_element(outputs.begin(), outputs.end());
                    float sumExp = 0.0f;
                    for(float& val : outputs) { // goes through outputs
                        val = std::exp(val - maxVal); // e to the power of current val minus max(makes negative), (e^val-max makes a tiny number)
                        sumExp += val; // total is just all new vals added
                    }
                    for(float& val : outputs) {
                        val /= sumExp;
                    }
                }

                currentInputs = outputs;
                layerOutputs.push_back(outputs);
            }
            return layerOutputs;
        }

        std::vector<float> Train(std::vector<float> inputs, std::vector<float> targets, float lr) {
            std::vector<std::vector<float>> layerOutputs = Forward(inputs);

            std::vector<std::vector<float>> deltas(weights.size());
            int lastLayer = weights.size() - 1;

            for(int i = 0; i < layerOutputs[lastLayer + 1].size(); i++) {
                float out = layerOutputs[lastLayer + 1][i];
                float error = targets[i] - out;
                deltas[lastLayer].push_back(error/* * out * (1.0f - out)*/);
            }

            for(int i = lastLayer - 1; i >= 0; i--) {
                for(int n = 0; n < layerOutputs[i + 1].size(); n++) {
                    float error = 0.0f;
                    for (int nextN = 0; nextN < layerOutputs[i + 2].size(); nextN++) {
                        error += deltas[i + 1][nextN] * weights[i + 1][nextN * layerOutputs[i + 1].size() + n];
                    }
                    deltas[i].push_back(error * (layerOutputs[i + 1][n] > 0.0f ? 1.0f : 0.0f));
                }
            }

            std::vector<float> inputGrad(layerOutputs[0].size(), 0.0f);
            for(int k = 0; k < inputGrad.size(); k++) {
                for(int j = 0; j < deltas[0].size(); j++) { // goes through every neuron of the hidden layer
                    inputGrad[k] += deltas[0][j] * weights[0][j * inputGrad.size() + k];
                }
            }

            int biasI = 0;
            for (int i = 0; i < weights.size(); i++) {
                int numInputs = layerOutputs[i].size();
                int numNeurons = layerOutputs[i + 1].size();

                for (int n = 0; n < numNeurons; n++) {
                    biases[biasI++] += lr * deltas[i][n];

                    for (int w = 0; w < numInputs; w++) {
                        weights[i][n * numInputs + w] += lr * deltas[i][n] * layerOutputs[i][w];
                    }
                }
            }
            return inputGrad;
        }
    
    private:
        std::vector<std::vector<float>> weights;
        std::vector<float> biases;
};

#endif