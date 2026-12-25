#pragma once

#include <vector>
#include "Network.hpp"
#include <iostream>
#include "Math.hpp"
#include "Helper.hpp"
#include <algorithm>
#include <random>

struct TrainingCard{
    std::vector<float> input;
    std::vector<float> output;
    
    TrainingCard(const std::vector<float>& input, const std::vector<float>& output) : input(input), output(output){
    }
};

void runSchool(std::vector<Layer>& layers, const std::vector<TrainingCard>& cards, int laps);
