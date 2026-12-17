<h2 align="center"><u>cheetoPet</u></h2>

![**an esp32 s3 based virtual pet**](/photos/pcb.png)
![**(prototype version)**](/photos/main.jpg)
<h4 align="center"> an esp32 s3 based virtual pet </h4>

<p align="center">
    <img src="https://img.shields.io/github/stars/Cheet0sDelet0s/cheetoPet?style=for-the-badge&color=orange">
    <img src="https://img.shields.io/github/issues/Cheet0sDelet0s/cheetoPet?style=for-the-badge&color=red">
<br>
    <img src="https://img.shields.io/badge/Open%20Source-Yes-orange?style=flat-square">
    <img src="https://img.shields.io/badge/Written%20In-C++-blue?style=flat-square">
</p>

### [+] notice
cheetoPet is being completely rebuilt. the pcb and software is still not finished. please star this project and come back to it later!

### [+] description
cheetoPet is a fully open-source modern tamagotchi. it features a 240*280 colour display, 3 face buttons + side rocker, 6 axis gyro and a speaker, all built on a custom pcb.

### [+] firmware
the firmware uses an abstraction layer that allows it to be ran on both esp32 and PC. the drivers for each device can be easily created and swapped in, whilst the actual program sees everything exactly the same no matter what. great for testing!

### [+] building for pc
use the build.sh bash script in cheetoPet-V2:
<br>`./build.sh`<br>
you will need gcc and SDL2 installed. if the build is successful, the executable will run automatically. i develop on linux, so you may have issues if you are on windows/macos. if you are, idfk good luck

### [+] plans??
will turn this into something i sell at some point. only on github because someone might benefit from something i have done on this project. i would not recommend attempting to assemble the board yourself or get it manufactured as it is an absolute pain and probably wont work.