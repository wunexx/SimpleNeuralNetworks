#pragma once

#include <vector>
#include <cmath>
#include <algorithm>

inline float relu(float value){
    return std::max(0.0f, value);
}

inline float sigmoid(float value){
    return 1.0f / (1.0f + std::exp(-value));
}

enum ActivationFunction{
    ReLU,
    Sigmoid,
    TanH,
};

inline float activate(float value, const ActivationFunction& function){
    switch (function){
        case ActivationFunction::ReLU:
            return relu(value);
        case ActivationFunction::Sigmoid:
            return sigmoid(value);
        case ActivationFunction::TanH:
            return std::tanh(value);
    }
}

inline float lossFunction(const std::vector<float>& trueValues, const std::vector<float>& predictedValues){
    float sum = 0;

    for(size_t i = 0; i < trueValues.size(); i++){
        sum += (trueValues[i] - predictedValues[i]) * (trueValues[i] - predictedValues[i]); 
    }

    sum /= trueValues.size();

    return sum;
}

inline float gradient(float oldLoss, float newLoss, float amountAdded){
    return (newLoss - oldLoss) / amountAdded;
}