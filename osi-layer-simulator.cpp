#include <iostream>
#include <string>
#include <vector>
#include <functional>


void printBits(const std::string& data) {
    for (unsigned char byte : data) {
        for (int i = 7; i >= 0; --i) {
            std::cout << ((byte >> i) & 1);
        }
        std::cout << ' ';
    }
    std::cout << std::endl;
}

void printData(const std::string& data) {
    std::cout << data << std::endl;
}

class Layer {
private:
    std::string name;
    std::string header;
    std::function<std::string(const std::string&)> transform;

public:
    Layer(std::string n, std::string h,
          std::function<std::string(const std::string&)> t)
        : name(std::move(n)), header(std::move(h)), transform(std::move(t)) {}

    std::string process(const std::string& input) const {
        std::string result = transform(input);

        std::cout << name << " packed data:\n";
        printData(result);

        return result;
    }
};

std::vector<Layer> createLayers() {
    std::vector<Layer> layers;

    for (int i = 7; i >= 1; --i) {
        std::string layerName = "Layer " + std::to_string(i);
        std::string header = layerName + " header";

        layers.emplace_back(
            layerName,
            header,
            [header](const std::string& msg) {
                return header + msg;
            }
        );
    }

    return layers;
}

std::string runProtocolStack(const std::string& message,
                             const std::vector<Layer>& layers) {
    std::string current = message;

    for (const auto& layer : layers) {
        current = layer.process(current);
    }

    return current;
}

int main() {
    std::string inputMessage;
    std::getline(std::cin, inputMessage);

    auto layers = createLayers();

    std::string finalMessage = runProtocolStack(inputMessage, layers);

    std::cout << "\nFinal result:\n";
    printData(finalMessage);
    printBits(finalMessage);

    return 0;
}
