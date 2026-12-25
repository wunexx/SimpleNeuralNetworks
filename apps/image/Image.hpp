#pragma once

#include <vector>
#include "Training.hpp"

std::vector<TrainingCard> loadImage(const char* filename, int& width, int& height);
