# 🦾 Robotic Arm – Tower of Hanoi

Project developed at **PUCPR** with the goal of building, from scratch, a robotic arm capable of automatically solving the **Tower of Hanoi** puzzle, combining electronics, mechanics, and programming in a single system.

The development covered every stage of a hardware project: soldering components onto the printed circuit board (PCB), assembling the arm's mechanical structure with servo motors, and integrating the physical side with the software.

The biggest challenge was turning an algorithm, which normally only runs on a screen, into precise physical movements, coordinating the servos to pick up and place each disk in the correct order.

## 🛠️ Technologies

- C / C++ (Arduino)
- Arduino Nano
- Servo motors
- PCB
- Embedded systems

## 📋 Project stages

- [x] Soldering and assembly of the printed circuit board (PCB)
- [x] Mechanical assembly of the arm with servo motors
- [x] Hardware and software integration on the Arduino Nano
- [ ] C implementation of the Tower of Hanoi algorithm to control the movements automatically

## 🔌 Hardware

The arm has **4 servo motors**, one for each joint:

| Joint    | Arduino Pin |
|----------|-------------|
| Base     | D2          |
| Shoulder | D3          |
| Elbow    | D4          |
| Gripper  | D5          |

> The servos should be powered by a supply suited to the current they draw, with a common GND shared with the Arduino.

## 📂 Repository structure

```
.
├── ServoAvancado.ino   # Servo calibration and manual control sketch
└── README.md
```

## 💻 Code: `ServoAvancado.ino`

Sketch used to **calibrate and test** the servos through the Serial Monitor, a necessary step to find the angles for each position before automating the Tower of Hanoi.

### How it works

- On startup, all 4 servos move to the initial position of **90°**.
- Each joint has its own movement function (`movimento_base`, `movimento_ombro`, `movimento_cotovelo`, and `movimento_garra`).
- Movement is **smoothed**: starting from the current angle, the servo advances in 18 steps of 20 ms up to the target angle, avoiding jerks that could knock over a disk or strain the structure.
- Commands are received over Serial at **9600 baud**.

### Commands

Send a letter followed by the desired angle, with no space:

| Command | Joint    |
|---------|----------|
| `b`     | Base     |
| `o`     | Shoulder |
| `c`     | Elbow    |
| `g`     | Gripper  |

Examples:

```
b45     → base moves to 45°
o120    → shoulder moves to 120°
g90     → gripper moves to 90°
```

### Predefined movement sequence

Besides manual control through the Serial Monitor, you can also **program a predefined movement sequence** by calling the movement functions inside `void loop()`, in the space reserved for the Tower of Hanoi commands:

```cpp
void loop() {
  // --- Tower of Hanoi commands ---
  movimento_base(45);        // rotate to the source tower
  movimento_ombro(110);      // lower the arm
  movimento_cotovelo(80);
  movimento_garra(30);       // close the gripper and pick up the disk
  movimento_ombro(70);       // lift the disk
  movimento_base(135);       // rotate to the destination tower
  movimento_ombro(110);      // lower the arm
  movimento_garra(90);       // open the gripper and release the disk
}
```

> The angles above are just examples. Use the calibration mode to find the real values for each position of your arm.

Keep in mind that `loop()` repeats indefinitely. To run the sequence only once, place the movements in `setup()` or use a control variable.

## ▶️ How to use

1. Build the circuit following the pin table above.
2. Open `ServoAvancado.ino` in the **Arduino IDE**.
3. Select the **Arduino Nano** board and the correct port (and the right processor/bootloader for your Nano, if needed).
4. Upload the sketch.
5. Open the **Serial Monitor** at **9600 baud** and send the commands.

## 🧩 Current status

The sketch in this repository covers **calibration and manual control** of the servos. A placeholder for the Tower of Hanoi commands is already reserved in `loop()`, where the logic that calls the movement functions in the right sequence to move each disk will go.

## 🎓 Context

Academic project developed at **PUCPR**.
