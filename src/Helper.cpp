#include "Helper.hpp"

std::string floatVectorToString(const std::vector<float>& input){
    std::string out;
    
    for(size_t i = 0; i < input.size(); i++){
        out += std::to_string(input[i]);
        out += i == input.size() - 1 ? "" : ", ";
    }

    return out;
}