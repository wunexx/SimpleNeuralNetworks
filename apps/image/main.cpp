#include <iostream>
#include <vector>
#include <string>

#include "Math.hpp"
#include "Network.hpp"
#include "Training.hpp"
#include "Image.hpp"
#include "image_lib/stb_image_write.h"
#include <cmath>
#include <numbers>

std::vector<Layer> layers; 

int main(){
    layers.push_back({18, 32, ActivationFunction::TanH});
    layers.push_back({32, 32, ActivationFunction::TanH});
    layers.push_back({32, 3, ActivationFunction::Sigmoid});

    int width = 50;
    int height = 37;
    const char* filename = "materials/gandalf_small.png";
    const char* outFilename = "materials/out.png";

    runSchool(layers, loadImage(filename, width, height), 300);

    std::vector<unsigned char> bytes;

    for(int y = 0; y < height; y++){
        for(int x = 0; x < width; x++){

            float normalizedX = static_cast<float>(x) / width;
            float normalizedY = static_cast<float>(y) / height;

            std::vector<float> input; 
            input.push_back(normalizedX);
            input.push_back(normalizedY);

            for(int i = 1; i <= 8; i *= 2){
                float angleX = i * std::numbers::pi_v<float> * normalizedX; 
                float angleY = i * std::numbers::pi_v<float> * normalizedY; 

                input.push_back((std::sin(angleX) + 1.0f) / 2.0f);
                input.push_back((std::cos(angleX) + 1.0f) / 2.0f);
                input.push_back((std::sin(angleY) + 1.0f) / 2.0f);
                input.push_back((std::cos(angleY) + 1.0f) / 2.0f);
            }


            std::vector<float> output = runInference(layers, input);

            for(float out : output){
                bytes.push_back(static_cast<unsigned char>(out * 255));
            }
        }
    }
    
    stbi_write_png(outFilename, width, height, 3, bytes.data(), width * 3);

    std::cout << "Result is ready at: " << outFilename << std::endl;

    return 0;
}
