# MiniDeskbot - Overview

This project shows how to design, build and program a wirelessly controlled robot based on ESP32 microcontroller and ESPNOW protocol. 
An [XIA0 ESP32S3 Sense](https://www.seeedstudio.com/XIAO-ESP32S3-Sense-p-5639.html) development board is used as the main controller for the robot. A second ESP32, specifically [Adafruit ESP32-S2 Reverse TFT Feather](https://www.adafruit.com/product/5345) is used as a transmitter. The two boards communicate via [ESPNOW](https://randomnerdtutorials.com/esp-now-esp32-arduino-ide/) protocol. 

# CAD design

The CAD Fusion and STL files can be found under folder [mechanical](./mechanical).

The robot enclosure has two main parts, the bottom chassis which houses the two double shaft N20 worm gear motors with encoders and a LiPo battery charger. The encoders are not used in this version yet, but will be in the future. The chassis assembly is shown below,

![chassisCAD](./images/chassisCAD.png)
![Chassis](./images/chassis.jpg)

The upper cabin houses a LiPo battery, XIAO ESP32S3 microcontroller and a TB6621FBG dual motor driver (Figure below),

![cabinCAD](./images/cabinCAD.png)
![cabinCAD2](./images/cabinCAD2.png)
![Cabin](./images/cabin.jpg)

# Wiring diagram

The wiring diagram for the robot electronics is as shown below,

![robotschematic](./images/deskBotSchematic.png)

Wiring diagram for the remote,

![remoteschematic](./images/RemoteSchematic.png)

# Robot assembly video

[![Watch the video](https://img.youtube.com/vi/p1hGo3bAwgs/0.jpg)](https://www.youtube.com/watch?v=p1hGo3bAwgs)

# The current protype

![DeskBot](./images/deskbot.jpg)

# Firmwware

- [Transmitter code](./firmware/ESP32S2_Reverse_TFT_Tx_V2.ino)
- [Receiver code](./firmware/ESP32S3_XIAO_Rx_V2.ino)
<!-- [Dual Motor Driver](https://github.com/sparkfun/Motor_Driver-Dual_TB6612FNG.git) --!>

