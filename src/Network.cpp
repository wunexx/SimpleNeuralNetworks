#include "Network.hpp"

std::vector<float> runInference(const std::vector<Layer>& layers, const std::vector<float>& input){

    std::vector<float> io = input;

    for(const Layer& layer : layers){
        io = layer.process(io);
    }

    return io;
}
