# Smart-SIP
This is an embedded system I built in 2021. It is a ESP32 microcontroller embedded onto a custom-designed PCB that reads the load acting on the surgical robot's tool.
The device measures the load using 3 load cells then outputs the data wirelessly, in real-time, to the local network.
Software used: Arduino IDE + 2021 KiCAD

The custom 4-layer PCB also supports firmware updates via the Micro B USB port soldered on the PCB.
The PCB has 2 pushbuttons: S1 and S2
                          Tap S1 to reset the PCB.
                          While pressing S2 tap S1 to upload new firmware to the MCU (not usually necessary because of CP2102N USB-to-UART chip).
I use CP210x_Universal_Windows_Driver to enable my PC to see the COM port of my PCB and upload new firmware via the Arduino IDE.

Within the data folder is a HTML file that designs the user interface and graph of the data.
The PCB supports RS485 half-duplex communication though the code has been phased out of the final code.

Final_Code.ino connects to local WiFi, measures the load, and graphs the data.
Loadcell_calib.ino is what I used to calibrate the loadcells.
RS485_Arduino.ino and RS485_ESP32.ino were used to test RS485 communication in the prototype stage.

Remove capacitor C15 from the PCB schematic for it to function.

This project was done in my final semester of undergrad. While some things could have been made prettier with more time, I'm pleased with how the final functioning product turned out.

## Photos
[Full Schematic (PDF)](./Full%20Schematic.pdf)
The first image shows the 3D-printed housing that holds the 3 load cells, robot connector and later the PCB.
The second image of the images folder shows copies of the custom PCB before all the parts were soldered.
The third image shows the output with a working button that noted down the load value in lbs when the button was pressed while viewed from a phone.
![Housing](Images/Housing.png)
![PCBs](Images/PCBs.png)
![Output](Images/Output.png)


