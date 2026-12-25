#pragma once

#include <vector>
#include <random>
#include "Math.hpp"

struct Neuron{
    float bias = 0.0f;
    float biasGradient = 0.0f;

    std::vector<float> weights;
    std::vector<float> weightGradients;

    ActivationFunction function;
    
    Neuron(int inputSize, ActivationFunction function) : weights(inputSize), weightGradients(inputSize), function(function) {

        static std::mt19937 rng{std::random_device{}()};
        static std::uniform_real_distribution<float> dist{-1.0f, 1.0};

        for(float& weight : weights){
            weight = dist(rng);
        }
    }
    
    float process(std::vector<float>& inputs) const{
        float value = 0;

        for (size_t i = 0; i < inputs.size(); i++)
        {
            value += inputs[i] * weights[i];
        }
        
        value += bias;
        
        return activate(value, function);
    } 
};

struct Layer{
    std::vector<Neuron> neurons;

    Layer(int inputSize, int neuronSize, ActivationFunction function){

        for(int i = 0; i < neuronSize; i++){
            neurons.push_back({inputSize, function});
        }
    }

    std::vector<float> process(std::vector<float> inputs) const{
        std::vector<float> outputs;

        for(const Neuron& neuron : neurons){
            outputs.push_back(neuron.process(inputs));
        }
        return outputs;
    }
};

std::vector<float> runInference(const std::vector<Layer>& layers, const std::vector<float>& input);
