## ESP32 Wi-Fi Robotic Arm Controller

<table>
  <tr>
    <td align="center">
      <img src="https://github.com/Sasidu-Tech/ESP32-WiFi-Robotic-Arm/blob/main/Images/Robot%20Arm/Robot%20Arm%20(5).jpeg" width="400">
    </td>
    <td align="center">
      <img src="https://github.com/Sasidu-Tech/ESP32-WiFi-Robotic-Arm/blob/main/Images/Web%20Control%20interface/web%20controler%20interface%20(1).jpeg" width="400">
    </td>
  </tr>
</table>


Overview

This project focuses on developing a Wi-Fi-controlled wooden robotic arm using an ESP32 microcontroller and four SG90 servo motors.

The robotic arm is controlled through a mobile-friendly web application hosted directly on the ESP32. Users can control individual joints wirelessly using angle sliders.

Features

- Wi-Fi Access Point communication
- Mobile-friendly web dashboard
- Individual control of four servo motors
- Custom servo calibration ranges
- Live servo angle display
- Home position functionality
- Wireless control without an internet connection

Hardware Components

Component| Quantity
ESP32 Development Board| 1
SG90 Servo Motors| 4
Wooden Robotic Arm Structure| 1
External 5V Power Supply| 1
Jumper Wires| As required

Pin Configuration

Servo Motor| ESP32 GPIO
Base| GPIO 18
Shoulder| GPIO 19
Elbow| GPIO 21
Gripper| GPIO 22

Servo Calibration

Each servo motor has an individually calibrated movement range.

Joint| Minimum| Maximum| Home
Base| 0°| 100°| 50°
Shoulder| 130°| 170°| 150°
Elbow| 20°| 120°| 70°
Gripper| 45°| 65°| 55°

These values are specific to the current robotic arm's mechanical configuration.

Software & Technologies

- Arduino IDE
- Embedded C++
- ESP32Servo Library
- HTML
- CSS
- JavaScript
- ESP32 Wi-Fi Web Server

Wi-Fi Configuration

The ESP32 creates its own Wi-Fi Access Point.

Setting| Value
Network| ROBOT_ARM_ESP32
Default IP| 192.168.4.1
Server Port| 80

Connect a mobile phone to the ESP32 network and open:

"http://192.168.4.1"

Security note: Change the default Wi-Fi password before deployment. Do not publish private credentials in the repository.

Installation

1. Install Arduino IDE.
2. Install the ESP32 board package.
3. Install the ESP32Servo library.
4. Open "Arduino/Robotic_Arm_Controller/Robotic_Arm_Controller.ino".
5. Select the correct ESP32 board and COM port.
6. Upload the firmware.
7. Connect your phone to the ESP32 Wi-Fi network.
8. Open "http://192.168.4.1" in a browser.

Power Supply

The servo motors use an external regulated 5V power supply.

- Connect servo power wires to the external 5V supply.
- Connect all servo grounds to the supply GND.
- Connect external supply GND to ESP32 GND.
- Do not power all four servos directly from the ESP32 3.3V pin.

Ensure the supply can handle the combined servo current.



Future Improvements

- Touch joystick control
- Dedicated gripper open/close controls
- Position saving and playback
- Pick-and-place automation
- Emergency power cutoff
- Improved movement smoothing

Author

Sasidu Wishshanka

BICT Undergraduate | Rajarata University of Sri Lanka

- GitHub: "Sasidu-Tech" (https://github.com/Sasidu-Tech)
- LinkedIn: "Sasidu Wishshanka" (https://www.linkedin.com/in/sasidu-wishshanka-434938428)

License

This project is licensed under the MIT License.

---

Built with ESP32, Arduino and Robotics Technology.
