# LayerChain Engine

A C++17 console demo of encapsulation. Type one line and follow its bytes through HTTP, TCP, IP and Ethernet, then watch the layers recover the original message in reverse order. All processing happens in memory. The headers are short, fixed examples for studying byte order and ownership.

## Run

```sh
c++ -std=c++17 -Wall -Wextra -Wpedantic network-stack-engine.cpp -o layerchain
printf 'Hi\n' | ./layerchain
```

The program prints the packet in hexadecimal and binary. The final two bytes are `48 69` for `Hi`. The return trip ends with these lines.

```text
[Ethernet Decapsulation]
[IP Decapsulation]
[TCP Decapsulation]
[HTTP Decapsulation]
[Payload Extracted]: Hi
```

## How the round trip works

Each layer owns its successor through `std::unique_ptr<Layer>`. The application adds the payload once. Each successive layer prepends its bytes before calling the next layer. To decode, each layer calls its successor **first**, then verifies and removes its own header as the calls return. A missing or mismatched header raises an exception before that header can be removed.

## Check the demo

Run `python3 check.py ./layerchain` after compiling. The standard-library checks compare both packet displays, the layer order and the extracted bytes for empty, spaced, non-ASCII and binary input. End-of-file without a message is checked separately.
