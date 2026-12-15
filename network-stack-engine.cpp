#include <algorithm>
#include <bitset>
#include <cstddef>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using std::uint8_t;

class ByteBuffer {
private:
    std::vector<uint8_t> buffer;

public:
    void prepend(const std::vector<uint8_t>& data) {
        buffer.insert(buffer.begin(), data.begin(), data.end());
    }

    void append(const std::vector<uint8_t>& data) {
        buffer.insert(buffer.end(), data.begin(), data.end());
    }

    const std::vector<uint8_t>& data() const {
        return buffer;
    }

    void removePrefix(std::size_t size) {
        if (size > buffer.size()) {
            throw std::out_of_range("Truncated packet");
        }
        buffer.erase(buffer.begin(), buffer.begin() + static_cast<std::ptrdiff_t>(size));
    }

    void removeHeader(const std::vector<uint8_t>& header) {
        if (header.size() > buffer.size() ||
            !std::equal(header.begin(), header.end(), buffer.begin())) {
            throw std::invalid_argument("Missing or incorrect header");
        }
        removePrefix(header.size());
    }
};

namespace Debug {
    void printHex(const ByteBuffer& buf) {
        for (auto b : buf.data()) {
            std::cout << std::hex << std::setw(2)
                      << std::setfill('0') << static_cast<int>(b) << " ";
        }
        std::cout << std::dec << "\n";
    }

    void printBits(const ByteBuffer& buf) {
        for (auto byte : buf.data()) {
            std::cout << std::bitset<8>(byte) << " ";
        }
        std::cout << "\n";
    }
}

class Serializable {
public:
    virtual std::vector<uint8_t> serialize() const = 0;
    virtual ~Serializable() = default;
};

class Layer {
protected:
    std::unique_ptr<Layer> next;

public:
    void setNext(std::unique_ptr<Layer> nxt) {
        next = std::move(nxt);
    }

    virtual void encapsulate(ByteBuffer& buffer) const = 0;
    virtual void decapsulate(ByteBuffer& buffer) const = 0;

    virtual ~Layer() = default;
};

class EthernetLayer : public Layer, public Serializable {
public:
    std::vector<uint8_t> serialize() const override {
        return {
            0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,
            0xbb,0xbb,0xbb,0xbb,0xbb,0xbb,
            0x08,0x00
        };
    }

    void encapsulate(ByteBuffer& buffer) const override {
        buffer.prepend(serialize());
        std::cout << "[Ethernet Encapsulation]\n";
        if (next) next->encapsulate(buffer);
    }

    void decapsulate(ByteBuffer& buffer) const override {
        if (next) next->decapsulate(buffer);
        buffer.removeHeader(serialize());
        std::cout << "[Ethernet Decapsulation]\n";
    }
};

class IPLayer : public Layer, public Serializable {
public:
    std::vector<uint8_t> serialize() const override {
        return {0x45, 0x00, 0x40};
    }

    void encapsulate(ByteBuffer& buffer) const override {
        buffer.prepend(serialize());
        std::cout << "[IP Encapsulation]\n";
        if (next) next->encapsulate(buffer);
    }

    void decapsulate(ByteBuffer& buffer) const override {
        if (next) next->decapsulate(buffer);
        buffer.removeHeader(serialize());
        std::cout << "[IP Decapsulation]\n";
    }
};

class TCPLayer : public Layer, public Serializable {
public:
    std::vector<uint8_t> serialize() const override {
        return {0x04, 0xd2, 0x00, 0x50};
    }

    void encapsulate(ByteBuffer& buffer) const override {
        buffer.prepend(serialize());
        std::cout << "[TCP Encapsulation]\n";
        if (next) next->encapsulate(buffer);
    }

    void decapsulate(ByteBuffer& buffer) const override {
        if (next) next->decapsulate(buffer);
        buffer.removeHeader(serialize());
        std::cout << "[TCP Decapsulation]\n";
    }
};

class HTTPLayer : public Layer, public Serializable {
public:
    std::vector<uint8_t> serialize() const override {
        std::string line = "GET / HTTP/1.1";
        return std::vector<uint8_t>(line.begin(), line.end());
    }

    void encapsulate(ByteBuffer& buffer) const override {
        buffer.prepend(serialize());
        std::cout << "[HTTP Encapsulation]\n";
        if (next) next->encapsulate(buffer);
    }

    void decapsulate(ByteBuffer& buffer) const override {
        if (next) next->decapsulate(buffer);
        buffer.removeHeader(serialize());
        std::cout << "[HTTP Decapsulation]\n";
    }
};

class ApplicationLayer : public Layer {
private:
    std::string message;

public:
    explicit ApplicationLayer(std::string msg) : message(std::move(msg)) {}

    void encapsulate(ByteBuffer& buffer) const override {
        buffer.append(std::vector<uint8_t>(message.begin(), message.end()));
        std::cout << "[Application Data]\n";
        if (next) next->encapsulate(buffer);
    }

    void decapsulate(ByteBuffer& buffer) const override {
        // The last header prepended is the first one removed on the way back.
        if (next) next->decapsulate(buffer);
        std::string result(buffer.data().begin(), buffer.data().end());
        std::cout << "[Payload Extracted]: " << result << "\n";
    }
};

std::unique_ptr<ApplicationLayer> makeStack(const std::string& input) {
    auto app = std::make_unique<ApplicationLayer>(input);
    auto http = std::make_unique<HTTPLayer>();
    auto tcp = std::make_unique<TCPLayer>();
    auto ip = std::make_unique<IPLayer>();
    auto eth = std::make_unique<EthernetLayer>();

    ip->setNext(std::move(eth));
    tcp->setNext(std::move(ip));
    http->setNext(std::move(tcp));
    app->setNext(std::move(http));
    return app;
}

int main() {
    std::string input;
    std::cout << "Enter message: ";
    if (!std::getline(std::cin, input)) {
        std::cerr << "Expected a line of input.\n";
        return 1;
    }

    ByteBuffer buffer;
    auto app = makeStack(input);

    std::cout << "\n--- Encapsulation ---\n";
    app->encapsulate(buffer);

    std::cout << "\nFinal Packet (HEX):\n";
    Debug::printHex(buffer);

    std::cout << "\nFinal Packet (BITS):\n";
    Debug::printBits(buffer);

    std::cout << "\n--- Decapsulation ---\n";
    app->decapsulate(buffer);

    return 0;
}
