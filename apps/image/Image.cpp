#include "Image.hpp"

#define STB_IMAGE_IMPLEMENTATION
#include "image_lib/stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "image_lib/stb_image_write.h"

#include <cmath>
#include <numbers>

std::vector<TrainingCard> loadImage(const char* filename, int& width, int& height){
    int channels = 3;

    unsigned char* pixels = stbi_load(filename, &width, &height, &channels, 3);

    std::vector<TrainingCard> cards;

    for(int y = 0; y < height; y++){
        for(int x = 0; x < width; x++){
            int start = (y * width + x) * 3;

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

            cards.push_back(
                {
                    input, 
                    {
                        static_cast<float>(pixels[start]) / 255, 
                        static_cast<float>(pixels[start + 1]) / 255, 
                        static_cast<float>(pixels[start + 2]) / 255
                    }
                });
        }
    }

    stbi_image_free(pixels);

    return cards;
}

