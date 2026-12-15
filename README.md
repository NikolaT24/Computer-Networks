# LayerChain Engine

A C++17 console program that traces one line of input through four layers of encapsulation. It prints the resulting bytes in hexadecimal and binary, then removes each header and recovers the original message.

The example uses fixed, simplified headers and runs entirely in memory. It opens no sockets and sends no network traffic.

## Build and run

From the repository root, use a C++17 compiler and the standard library.

```sh
c++ -std=c++17 -Wall -Wextra -Wpedantic network-stack-engine.cpp -o layerchain
printf 'Hi\n' | ./layerchain
```

## Read the packet

The two bytes of `Hi` become a 37-byte buffer. The application adds its payload once. Each layer prepends its own bytes, so the last header added occupies the first position.

| Byte offsets, starting at 0 | Layer | Contents |
| --- | --- | --- |
| 0–13 | Ethernet | Two six-byte addresses followed by `08 00` |
| 14–16 | IP | `45 00 40` |
| 17–20 | TCP | `04 d2 00 50` |
| 21–34 | HTTP | `GET / HTTP/1.1` |
| 35–36 | Application | `48 69` (`Hi`) |

In [the implementation](network-stack-engine.cpp), each layer owns its successor through `std::unique_ptr<Layer>`. During decoding, each layer calls its successor first. As the calls return, `ByteBuffer::removeHeader` verifies each prefix before removing it. A missing or mismatched prefix raises an exception.

```text
[Ethernet Decapsulation]
[IP Decapsulation]
[TCP Decapsulation]
[HTTP Decapsulation]
[Payload Extracted]: Hi
```

## Tests

After compiling, run [the Python standard-library checks](check.py).

```sh
python3 check.py ./layerchain
```

The tests compare both byte displays, layer order and the recovered payload for five inputs, including UTF-8 text and embedded zero bytes. An empty line is a valid message. End-of-file before any input returns a nonzero exit code.
