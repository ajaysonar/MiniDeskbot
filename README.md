# MiniDeskbot - Overview

This project shows how to design, build and program a wirelessly controller robot based on ESP32 microcontroller and ESPNOW protocol. 
An [XIA0 ESP32S3 Sense](https://www.seeedstudio.com/XIAO-ESP32S3-Sense-p-5639.html) development board is used as the main controller for the robot. A second ESP32, specifically [Adafruit ESP32-S2 Reverse TFT Feather](https://www.adafruit.com/product/5345) is used as a transmitter. The two boards communicate via [ESPNOW](https://randomnerdtutorials.com/esp-now-esp32-arduino-ide/) protocol. 


# The final product
![DeskBot](./images/deskbot.jpg)


[Transmitter code](./firmware/ESP32S2_Reverse_TFT_Tx_V2.ino)

[Dual Motor Driver](https://github.com/sparkfun/Motor_Driver-Dual_TB6612FNG.git)

