# ROS 1 Finite State Machine (FSM) Robot – C++

## 📌 Overview
This project implements a **Finite State Machine (FSM)** architecture for a robot using **ROS 1 (Noetic/Melodic)** and **C++**. 

The system is designed with a clean separation of concerns:
* **Sensor Simulation**: Simulates environment data.
* **State Decision Logic (FSM)**: Determines the robot's behavior.
* **Motion Execution**: Translates states into velocity commands.

This project is intended for learning, research, and portfolio purposes.

---

## 🧠 FSM States
| State | Description |
| :--- | :--- |
| **IDLE** | Robot is idle / waiting for commands. |
| **MOVE** | Robot moves forward in a clear path. |
| **AVOID** | Robot detects an obstacle and avoids it. |
| **STOP** | Robot stops completely. |



---

## 🏗 System Architecture

The communication flow between nodes:

`sensor_node` (distance topic) ➔ `fsm_node` (state topic) ➔ `motion_node` (cmd_vel)

---

## 📁 Project Structure

```text
fsm_robot/
├── launch/
│   └── fsm_system.launch
├── include/
│   └── fsm_robot/
│       ├── fsm_controller.hpp
│       └── states.hpp
├── src/
│   ├── sensor_node.cpp
│   ├── fsm_node.cpp
│   └── motion_node.cpp
├── CMakeLists.txt
├── package.xml
└── README.md

