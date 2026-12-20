# 5-Channel Line Sensor Position Detection Using Arduino UNO



## 📌 Project Overview

This project focuses on five-channel line sensor interfacing and white-line position detection using an Arduino UNO and a custom TLC1543 communication interface.

The program reads five sensor values, processes their signal levels, and calculates the relative position of the detected white line. The detected position is reported through the Serial Monitor at regular intervals of 50 milliseconds.

In the simulation, the robot moves independently along the road at a constant speed of 0.2 m/s for 10 seconds after pressing **Build & Run**. The robot stops automatically after completing the run.

The Arduino program does not control the robot's movement. Its primary responsibility is sensor acquisition, signal processing, and line position reporting.

## 🎯 Project Objectives

- Interface a five-channel line sensor using custom TLC1543 communication code.
- Acquire sensor readings sequentially through digital communication.
- Identify the relative position of a white line.
- Apply signal thresholding and weighted position estimation.
- Report sensor position every 50 milliseconds.
- Understand real-time sensor behavior during straight robot movement.

## 🧩 Block Diagram

```text
       ┌──────────────────────┐
       │      Arduino UNO    │
       │   Microcontroller    │
       └──────────┬───────────┘
                  │
                  ▼
       ┌──────────────────────┐
       │ TLC1543 Communication│
       │   Interface Code     │
       └──────────┬───────────┘
                  │
                  ▼
       ┌──────────────────────┐
       │ 5-Channel Line Sensor│
       │   Data Acquisition  │
       └──────────┬───────────┘
                  │
                  ▼
       ┌──────────────────────┐
       │ Sensor Signal        │
       │ Processing           │
       └──────────┬───────────┘
                  │
                  ▼
       ┌──────────────────────┐
       │ Weighted Position    │
       │   Calculation       │
       └──────────┬───────────┘
                  │
                  ▼
       ┌──────────────────────┐
       │ White Line Position  │
       │     Detection        │
       └──────────┬───────────┘
                  │
                  ▼
       ┌──────────────────────┐
       │ Serial Monitor       │
       │ Output Every 50 ms   │
       └──────────────────────┘
```

## ⚙️ Hardware and Interface

| Component              | Description                                   |
| ---------------------- | --------------------------------------------- |
| Arduino UNO            | Main microcontroller                          |
| TLC1543 Interface      | Custom digital communication implementation   |
| 5-Channel Line Sensor  | Detects the relative white-line position      |
| USB Connection         | Programming and serial monitoring             |
| Simulation Environment | Provides the robot movement and road scenario |

## 🔌 Pin-to-Pin Connections

| Arduino UNO Pin | Sensor Interface Pin | Function            |
| --------------- | -------------------- | ------------------- |
| D10             | CS                   | Chip Select         |
| D13             | CLK                  | Clock Signal        |
| D12             | ADDR                 | Address Selection   |
| D11             | DOUT                 | Digital Data Output |
| 5V              | VCC                  | Power Supply        |
| GND             | GND                  | Common Ground       |

**Note:** Confirm the actual sensor interface pinout and voltage requirements before using this table for physical hardware wiring.

## 🧠 Working Principle

### 1. Sensor Communication

The Arduino communicates with the sensor interface using custom TLC1543 code. The program selects the required channel, generates clock pulses, and reads the digital output.

### 2. Sensor Data Acquisition

The program reads five sensor channels and stores their readings in an array.

Each sensor represents a different position across the robot's sensor bar.

### 3. Signal Processing

The collected sensor values are analyzed to determine their minimum and maximum values.

The program evaluates the signal spread and applies a threshold to reduce the effect of weak readings.

### 4. Weighted Position Calculation

Each sensor is assigned a position index.

| Sensor   | Position Index |
| -------- | -------------: |
| Sensor 1 |              0 |
| Sensor 2 |              1 |
| Sensor 3 |              2 |
| Sensor 4 |              3 |
| Sensor 5 |              4 |

The relative position is estimated using the weighted average:

**Position = Σ(Sensor Value × Sensor Index) / Σ(Sensor Value)**

This calculation estimates where the detected line lies across the sensor array.

### 5. Serial Output

The calculated position is transmitted through the Arduino Serial Monitor every 50 milliseconds.

This allows the user to observe how the detected line moves from one sensor position to another during the simulation.

## 🚗 Simulation Scenario

| Parameter               | Value                                              |
| ----------------------- | -------------------------------------------------- |
| Robot Speed             | 0.2 m/s                                            |
| Simulation Duration     | 10 seconds                                         |
| Robot Movement          | Straight along the road                            |
| Start Condition         | Build & Run                                        |
| Stop Condition          | 10-second completion                               |
| Sensor Channels         | 5                                                  |
| Program Sampling Period | 50 ms                                              |
| Program Function        | Sensor reading and position reporting              |
| Motor Control           | Handled by the simulation, not the Arduino program |

## 📊 Functional Flowchart

```text
       ┌────────────────┐
       │     START      │
       └───────┬────────┘
               │
               ▼
       ┌────────────────┐
       │ Initialize Pins│
       │ Serial Monitor│
       └───────┬────────┘
               │
               ▼
       ┌────────────────┐
       │ Read 5 Sensors │
       │ Using TLC1543  │
       └───────┬────────┘
               │
               ▼
       ┌────────────────┐
       │ Find Min / Max │
       │ Sensor Values  │
       └───────┬────────┘
               │
               ▼
       ┌────────────────┐
       │ Apply Signal   │
       │ Threshold      │
       └───────┬────────┘
               │
               ▼
       ┌────────────────┐
       │ Calculate Line │
       │ Position       │
       └───────┬────────┘
               │
               ▼
       ┌────────────────┐
       │ Print Position │
       │ to Serial      │
       └───────┬────────┘
               │
               ▼
       ┌────────────────┐
       │ Repeat Every   │
       │ 50 Milliseconds│
       └───────┬────────┘
               │
               └───────► Repeat
```

## 📈 Expected Behavior

When the simulation starts, the robot travels straight while the sensor array continuously observes the road.

As the white line changes its position relative to the sensor array, the reported sensor pair or position value changes accordingly.

The program provides real-time information about the detected line without controlling the robot's speed, direction, or movement.

## 🛠️ Technologies Used

- Arduino UNO
- Embedded C/C++
- TLC1543 Communication Interface
- Digital Sensor Interfacing
- Signal Processing
- Weighted Position Estimation
- Robotics Simulation

## 🚀 Future Improvements

- Implement a PID-based line-following control system.
- Add automatic sensor calibration.
- Improve line-loss detection and recovery.
- Develop real-time graphical sensor visualization.
- Integrate sensor position data with motor control for physical robot navigation.

## 👨‍💻 Authors

**Soham Dey**
Engineering Student | Embedded Systems & Robotics

**Srijita Patra**
Engineering Student | Embedded Systems & Robotics

## 📄 License

This project is intended for educational and experimental purposes. A suitable open-source license can be added to the repository as required.


