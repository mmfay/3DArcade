# 3DArcade 🎮  
A lightweight C++ / raylib project showcasing arcade-style games.  
**Current Game:** 🏓 **PONG**

---

## 🧩 About the Project

**3DArcade** is a small collection of simple, fast 3D games built with **C++** and **raylib**.  
The goal is to explore fundamentals such as game loops, rendering, input handling, movement, and collision detection — without heavy engines.

This repository begins with a recreation of **PONG**.

---

## 🏓 PONG Controls

### **Left Paddle**
- **W** — Move Up  
- **S** — Move Down  

### **Right Paddle**
- **Up Arrow** — Move Up  
- **Down Arrow** — Move Down

### **Other**
- **Esc** — Quit Game

---

## 🛠️ Installation & Setup

### 1. Install Raylib (via Homebrew on macOS)

```bash
brew install raylib
```

### 2. Compile with g++

```bash
g++ main.cpp menu.cpp -o arcade -std=c++17 -I"$(brew --prefix raylib)/include" -L"$(brew --prefix raylib)/lib" -lraylib -framework Cocoa -framework IOKit -framework CoreVideo
```

### 3. Run Game

```bash
./arcade
```