

\# Task 5 - Servo-Driven Robotic Arm



\## 1. Project Description



This project implements a four-servo robotic arm controller using ESP32 and the official ESP-IDF framework.



The robotic arm is designed to pick up a small block from position A and place it at a target position B.



\## 2. Technologies Used



\- ESP32

\- ESP-IDF 6.1.1

\- C Programming Language

\- LEDC PWM Driver

\- FreeRTOS



\## 3. Hardware Requirements



\- ESP32 Development Board

\- 4 Servo Motors (SG90 / MG90S / MG996R)

\- Robotic Arm and Gripper Kit

\- External 5V-6V Servo Power Supply (2A or higher)

\- 470-1000 uF Capacitor

\- Jumper Wires

\- Small Blocks



Note: Hardware was not available during this implementation. Physical assembly and testing are pending.



\## 4. Servo Pin Configuration



| Servo | GPIO | Function |

|-------|------|----------|

| Base | GPIO 18 | Arm Rotation |

| Shoulder | GPIO 19 | Up and Down |

| Elbow | GPIO 21 | Arm Extension |

| Gripper | GPIO 22 | Pick and Release |



\## 5. PWM Configuration



\- PWM Frequency: 50 Hz

\- Minimum Pulse Width: 500 microseconds

\- Maximum Pulse Width: 2500 microseconds

\- Servo Resolution: 16-bit

\- Movement: Smooth one-degree steps

\- Individual servo angle limits are configured in the source code.



\## 6. Pick and Place Sequence



1\. Home Position

2\. Reach Block

3\. Grip Block

4\. Lift Block

5\. Move to Target

6\. Release Block

7\. Return Home



\## 7. Software Implementation



The program includes:



\- Servo initialization using ESP-IDF LEDC.

\- Angle-to-PWM duty conversion.

\- Individual servo calibration limits.

\- Smooth servo movement.

\- Automated pick-and-place sequence.



\## 8. Wiring Diagram



For future hardware implementation:



\- Connect each servo signal wire to its assigned ESP32 GPIO.

\- Connect servo power to an external regulated 5V-6V supply.

\- Connect the external supply ground to ESP32 GND.

\- Do not power multiple servos directly from the ESP32 3.3V pin.



\## 9. Build Instructions



Open ESP-IDF PowerShell and navigate to the task5 directory.



Set the target:



```powershell

idf.py set-target esp32

```



Build the project:



```powershell

idf.py build

```



\## 10. Build Result



Firmware generated successfully:



`build/task5.bin`



ESP-IDF build status: Project build complete.



\## 11. Testing Status



Software compilation: Successful.



Physical servo movement: Pending hardware availability.



Block pick-and-place validation: Pending hardware availability.



\## 12. Future Improvements



\- Add push-button control.

\- Add serial command support.

\- Calibrate servo angles using the physical arm.

\- Perform physical pick-and-place testing.

\- Record a demonstration video.



\## 13. Conclusion



This project demonstrates an ESP-IDF-based robotic arm controller using C programming and PWM servo control. The firmware implements the complete pick-and-place movement sequence and successfully compiles for the ESP32 target.





