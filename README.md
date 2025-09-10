# Autonomous Robot Floor Painter  

This project simulates an **autonomous robot system** that navigates and paints a customizable floor grid. Multiple robots can move simultaneously, each following **colour-based rotation rules** while painting tiles with their own assigned colour.  

It demonstrates concepts of:  
- Autonomous robot movement  
- Grid-based simulation  
- Colour-coded decision-making  
- Dynamic memory allocation in C  

---

## Features  
- Supports **1–10 robots** moving independently  
- Grid sizes between **12×12 and 100×100**  
- Floor initialization modes:  
  - **Random Stripes** (pseudo-random colour stripes using seed)  
  - **Checkerboard** pattern  
  - **All Magenta** tiles  
- Robots paint the floor as they move  
- **Tile colour influences robot direction** (rotation rules)  
- Output shown both on the **console (coloured)** and in a **file (numeric)**  
- Iterative simulation with configurable number of steps and print intervals  

---

## Input File Format  
The program expects an input file with the following values in order:  

1. Number of rows (12–100)  
2. Number of columns (12–100)  
3. Number of robots (1–10)  
4. Initialization type (1 = Random Stripes, 2 = Checkerboard, 3 = All Magenta)  
5. Initialization seed (10–32767)  
6. Number of iterations (5–2000)  
7. Print interval (1–iterations)  
8. Output file name  


