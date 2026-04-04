#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <bitset>
#include <iomanip>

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

    void removePrefix(size_t size) {
        buffer.erase(buffer.begin(), buffer.begin() + size);
    }
};

namespace Debug {
    void printHex(const ByteBuffer& buf) {
        for (auto b : buf.data()) {
            std::cout << std::hex << std::setw(2)
                      << std::setfill('0') << (int)b << " ";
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
        buffer.removePrefix(14);
        std::cout << "[Ethernet Decapsulation]\n";
        if (next) next->decapsulate(buffer);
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
        buffer.removePrefix(3);
        std::cout << "[IP Decapsulation]\n";
        if (next) next->decapsulate(buffer);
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
        buffer.removePrefix(4);
        std::cout << "[TCP Decapsulation]\n";
        if (next) next->decapsulate(buffer);
    }
};

class HTTPLayer : public Layer, public Serializable {
public:
    std::vector<uint8_t> serialize() const override {
        std::string line = "GET / HTTP/1.1";
        return std::vector<uint8_t>(line.begin(), line.end());
    }

    void encapsulate(ByteBuffer& buffer) const override {
        auto data = serialize();
        buffer.prepend(data);
        std::cout << "[HTTP Encapsulation]\n";
        if (next) next->encapsulate(buffer);
    }

    void decapsulate(ByteBuffer& buffer) const override {
        std::cout << "[HTTP Decapsulation]\n";
        if (next) next->decapsulate(buffer);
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
        std::string result(buffer.data().begin(), buffer.data().end());
        std::cout << "[Payload Extracted]: " << result << "\n";
    }
};

int main() {
    std::string input;
    std::cout << "Enter message: ";
    std::getline(std::cin, input);

    ByteBuffer buffer;

    auto app = std::make_unique<ApplicationLayer>(input);
    auto http = std::make_unique<HTTPLayer>();
    auto tcp = std::make_unique<TCPLayer>();
    auto ip = std::make_unique<IPLayer>();
    auto eth = std::make_unique<EthernetLayer>();

    app->setNext(std::move(http));
    app->next->setNext(std::move(tcp));
    app->next->next->setNext(std::move(ip));
    app->next->next->next->setNext(std::move(eth));

    std::cout << "\n--- Encapsulation ---\n";
    app->encapsulate(buffer);

    std::cout << "\nFinal Packet (HEX):\n";
    Debug::printHex(buffer);

    std::cout << "\nFinal Packet (BITS):\n";
    Debug::printBits(buffer);

    std::cout << "\n--- Decapsulation ---\n";
    eth->decapsulate(buffer);

    return 0;
}
