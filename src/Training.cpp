#include "Training.hpp"

const float kWeightIncrement = 0.01;
const float kLearningRate = 0.02;
const int kLogThreshold = 20;

float getGradient(float& value, const std::vector<Layer>& layers, const std::vector<float>& input, const std::vector<float>& trueOutput, float oldLoss){
    const float oldValue = value;
    value += kWeightIncrement;

    const std::vector<float> res = runInference(layers, input);

    value = oldValue;
    float newLoss = lossFunction(trueOutput, res);

    return gradient(oldLoss, newLoss, kWeightIncrement);
}

void updateGradients(std::vector<Layer>& layers, const TrainingCard& card, float oldLoss){
    for(Layer& layer : layers){
        for(Neuron& neuron : layer.neurons){
            neuron.biasGradient = getGradient(neuron.bias, layers, card.input, card.output, oldLoss);

            for(size_t i = 0; i < neuron.weights.size(); i++){
                neuron.weightGradients[i] = getGradient(neuron.weights[i], layers, card.input, card.output, oldLoss);
            }
        }
    }
}

void updateWeights(std::vector<Layer>& layers){
    for(Layer& layer : layers){
        for(Neuron& neuron : layer.neurons){
            neuron.bias -= neuron.biasGradient * kLearningRate;

            for(size_t i = 0; i < neuron.weights.size(); i++){
                neuron.weights[i] -= neuron.weightGradients[i] * kLearningRate;
            }
        }
    }
}

void runSchool(std::vector<Layer>& layers, const std::vector<TrainingCard>& cards, int laps){
    std::mt19937 rng{std::random_device{}()};
    std::vector<TrainingCard> workCards = cards;

    for(int i = 0; i < laps; i++){

        for (const TrainingCard& card : workCards){
            std::vector<float> oldRes = runInference(layers, card.input);
    
            float oldLoss = lossFunction(card.output, oldRes);

            if(i % kLogThreshold == 0 || i == laps - 1){
                std::cout << "Lap: " << i << " | Expected: " << floatVectorToString(card.output) << " | Real: " << floatVectorToString(oldRes) << " | Loss: " << oldLoss << std::endl;
            }

            updateGradients(layers, card, oldLoss);

            updateWeights(layers);
        }

        std::shuffle(workCards.begin(), workCards.end(), rng);
    }
}
