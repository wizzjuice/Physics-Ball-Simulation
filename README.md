# Physics Ball Simulation

A 2D physics-based ball simulation built in **C++** using **OpenGL**, **GLFW**, and **ImGui**.  
Users can spawn, drag, and throw balls while adjusting physics parameters like gravity, friction, mass, and restitution in real time.

![Physics Ball Simulation](https://github.com/user-attachments/assets/e67c6440-3b3e-4725-88a2-505a04d0b1f6)

## Features

- Realistic 2D ball physics with collisions
- Adjustable physics settings via ImGui:
  - Radius, Mass
  - Gravity, Throw Velocity
  - Restitution, Friction
- Click-and-drag balls to throw
- Spawn balls with right-click
- Multiple balls with collision handling
- Uses vibrant colors generated randomly for each ball

## Dependencies

This project depends on:

- [GLFW](https://www.glfw.org/) – for windowing and input
- [OpenGL](https://www.opengl.org/) – for rendering
- [ImGui](https://github.com/ocornut/imgui) – for GUI controls

---

## Getting Started

### 1. Clone the repository

-bash
git clone https://github.com/wizzjuice/Physics-Ball-Simulation.git
cd PhysicsBall
2. Install Dependencies
GLFW: Download and unzip precompiled binaries for Windows (e.g., glfw-3.4.bin.WIN64)

ImGui: Include imgui folder in the project (already included in this repo)

3. Open in Visual Studio 2022
Open the .sln file in Visual Studio 2022.

Configure Include Directories:

C:\path\to\glfw-3.4.bin.WIN64\include

imgui folder included in the repo

Configure Library Directories:

C:\path\to\glfw-3.4.bin.WIN64\lib-vc2019

Add Additional Dependencies under Linker → Input:

glfw3.lib
opengl32.lib
gdi32.lib
user32.lib
shell32.lib
ole32.lib
oleaut32.lib
uuid.lib
advapi32.lib
If using static GLFW (glfw3.lib static), add GLFW_STATIC to Preprocessor Definitions.

4. Build & Run
Build the project in Debug or Release mode.

If using dynamic linking, copy glfw3.dll into the build folder (Debug or Release).

Run the executable. Use the GUI to adjust physics parameters and interact with balls.

Controls
Right-click: Spawn a new ball at the cursor

Left-click and drag: Drag and throw a ball

Settings GUI: Adjust physics parameters, clear all balls, or reset defaults

Notes
This project is cross-platform in principle, but instructions are for Windows + Visual Studio 2022.

Make sure to have OpenGL and GLFW installed to build.

Screenshots or GIFs can be added to demonstrate the simulation.

License
This project is open-source and free to use.
