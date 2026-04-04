<p align="center">
  <img src="https://capsule-render.vercel.app/api?type=waving&color=0:0f2027,50:203a43,100:2c5364&height=220&section=header&text=OSI%20Layer%20Simulator&fontSize=48&fontAlignY=37&fontColor=ffffff&animation=fadeIn&desc=C%2B%2B%20Network%20Encapsulation%20Demo&descAlignY=55&descSize=16" />
</p>

<div align="center">

  <img src="https://readme-typing-svg.herokuapp.com?font=JetBrains+Mono&size=22&duration=2500&pause=800&color=6A11CB&center=true&vCenter=true&width=600&lines=OSI+Model+Simulation;Packet+Encapsulation;Layered+Architecture;C%2B%2B+Networking+Concepts;Binary+Visualization" />

  <br><br>

  <img src="https://img.shields.io/badge/Language-C%2B%2B-blue?style=for-the-badge&logo=c%2B%2B">
  <img src="https://img.shields.io/badge/Concept-OSI%20Model-purple?style=for-the-badge">
  <img src="https://img.shields.io/badge/Level-University-orange?style=for-the-badge">

</div>

---

## 📦 Overview

This program is written in **C++** and represents a sequence of functions that simulate the **encapsulation process in the OSI model**.

Each function corresponds to one of the **seven OSI layers** and is responsible for adding a specific header to the message. The program demonstrates how data is progressively wrapped as it travels through the network stack.

---

## ⚙️ Key Features

- 🧱 Adds headers for all **7 OSI layers**
- 🔧 Basic configuration of common protocols:
  - HTTP
  - TCP
  - IP
  - Ethernet
- 📥 Accepts user input as a message (string)
- 📤 Outputs:
  - Intermediate states at each layer
  - Final encapsulated message
  - Binary representation of the message

---

## 🧠 How It Works

The program defines a function for each OSI layer (**layer1 → layer7**).

Each function:
1. Adds its corresponding **text header** to the message  
2. Prints the updated message  
3. Calls the function of the **next lower layer**

### 🔄 Flow Example

- `layer7` adds the Layer 7 header and calls `layer6`
- `layer6` adds its header and calls `layer5`
- ...
- `layer1` finalizes the encapsulation

At every step, the current state of the message is printed, allowing you to observe how the data evolves.

---

## 🧾 Input & Output

### 📥 Input
- A message entered by the user (string)

### 📤 Output
- Message after each layer’s header is added  
- Final fully encapsulated message  
- Binary (bit-level) representation of the message  

---

## 🔍 Utility Functions

### `printData`
- Displays the message in **text format**

### `printBits`
- Displays the message in **binary format**
- Helps visualize how data is represented at the lowest level

---

## 🌐 Purpose

This project demonstrates how a message travels through the **OSI model layers**, showing:

- How headers are added at each layer  
- How data is transformed during transmission  
- How different layers interact to prepare data for network communication  

By printing both the **textual and binary representations**, the program provides a clear and practical understanding of how data is processed and transmitted in a network.

---

## 🚀 Example Concept

Think of the message as a letter:

- Each OSI layer adds its own **envelope or label**
- By the end, the message is wrapped in **seven layers**
- The final packet is ready to travel across the network

---

## 📁 Possible Improvements

- Add real protocol structures (TCP/IP headers)
- Implement **decapsulation (reverse process)** 🔄
- Use binary/bit-level headers instead of strings
- Visualize packet structure graphically

---

<div align="center">

✨ *From a simple string to a fully encapsulated network packet* ✨

</div>
