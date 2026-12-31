# Desk Buddy

# Project Journal


# 26th December: Journal 1 - The Beginning

I enjoyed my previous Motor Driver project a lot. So, I decided to do something new again. 

This time I had no Idea what to do. Out of nowhere, I just decided to make something related to chargers. 

I started building a desk charger module that will work as a middleman between charger and the device, showing some cool things on a display. 

<img width="655" height="223" alt="image" src="https://github.com/user-attachments/assets/53933bfc-68c1-4a14-8cde-8c7678bf2932" />

C = Charger

M = Module (This project)

D = Device

---

# 26th December: Journal 2 - The Architecture

To build it as a middle man, I would need two ports to make the electricity go through the module to the device. 

So, I used 2 USB C 16 pin port. 

I used some components those are not widely used in basic projects and I always forget those. 

SO, I had to spend a lot of times on docs. 

I used a ESP 32 as its brain. 

<img width="322" height="403" alt="image" src="https://github.com/user-attachments/assets/d535ce54-c0c1-4037-888f-3be1aa675689" />

As ESP32 runs on 3V3, I had to use a 3V3 converter. 

I did not need a 5V converter cause charger module or any PC port already provides 5V. 

I used APK2112k-3v3 to convert 5V to 3V3. 

<img width="365" height="249" alt="image" src="https://github.com/user-attachments/assets/d037e83d-c870-41b8-81e1-8bd973253968" />

I used an INA219AxD with a 4pin kelvin shunt resistor to monitor the power. 

<img width="1021" height="726" alt="image" src="https://github.com/user-attachments/assets/f7fd8223-fdec-4cdb-89b3-67d03626dd07" />


# 26th December: Journal 3

For display, I used a HS242 oled display. 

<img width="538" height="430" alt="image" src="https://github.com/user-attachments/assets/fcf5b661-5191-439b-9eb8-02c5c6a9f349" />

I also used 6 lights for a cool backlight. 

For a perfect, I added a level shifter for the LEDs. 

<img width="1432" height="642" alt="image" src="https://github.com/user-attachments/assets/4e27eedf-314d-4327-830d-b1b8e852c0ee" />

For the buzzer, I used a 3pin megnatic buzzer. 

I used an NPN transistor as shown in the documentation of CSS-0578-SMT (The buzzer I used)

<img width="872" height="640" alt="image" src="https://github.com/user-attachments/assets/21f42ad3-8a4c-4aec-995d-1a4b18c2af5a" />

I made 4 switches connected to the MCU

---

# 26th December: Journal 4

The schematic was nearly done. 

So, I started adding the resistor values. 

I did some basic calculations and searched on google to find what valus should I use on the resistors. 


After adding the values, assigned footprint on all of the components. 

<img width="1138" height="786" alt="image" src="https://github.com/user-attachments/assets/394e1430-2297-4bb0-bfce-52f7d730ff00" />


---


# 26th December: Journal 5

The schematic was done so far. 

So, I started rounting it in the PCB editor. 

I Updated the footprints in the PCB editor from the schematic. 

I started rounting it from the USB ports. 

<img width="782" height="435" alt="image" src="https://github.com/user-attachments/assets/e35b5a9c-cccb-485a-8820-c742e8ae274f" />

Routing them at once would feel complex so I did one by one module. 

Connected all the modules with their designated parts them placed them inside the PCB border

<img width="583" height="406" alt="image" src="https://github.com/user-attachments/assets/431b6956-bd95-4e18-b5de-d418a8a64a0f" />


---

# 26th December: Journal 6

I faced a problem during placement. 

I was using THT footprints for most of my components. 

As the PCB has a lot or part and using THT footprints occupy space on both top and bottom layer, it was so hard to wire with THT footprints. 

So, I moved all the THT to SMD. 

<img width="449" height="303" alt="image" src="https://github.com/user-attachments/assets/f6eaa3cc-3260-41f7-9e4f-54626683b195" />


I also did a small edit. 

According to my plan, I will place the display on the top cover and it will connect to the PCB through a hole. 

So, I edited the display footprint, removed its borders and kept the 4 holes only. 

---

# 26th December: Journal 5

After making all the components SMD, I started routing them again. 

This time, I placed the ESP on the top border. 

Placed all the components inside the border. 

<img width="881" height="517" alt="image" src="https://github.com/user-attachments/assets/2fa5b388-b682-4e05-9814-ef26c0b9cd03" />


I used mx switch footprint for my 4 switches as these would look cool rather than 4 tactile switches. 

I placed those footprints under the PCB boder. 

<img width="700" height="490" alt="image" src="https://github.com/user-attachments/assets/39ba0a56-3596-443d-946b-d201875bf477" />


Routed all the wires as they should be wired. 

The wiring was a mess and it took a lot of time. 

# 26th December: Journal 8

I ran DRC to check if all are ok. 

But BANG!!

I got a massive number of errors. 

<img width="478" height="394" alt="image" src="https://github.com/user-attachments/assets/5bf6695d-4495-4859-9504-03b84c20b46f" />


Some of the errors were in the screw pads.

The screws was PTH, I shfited these to NPTH.

This solved 4 problems and other problems were thermal releife and unconnected components. 

I connected all the unconnected parts and added some thermal pads. 

These worked. I got 0 errors. 

<img width="770" height="566" alt="image" src="https://github.com/user-attachments/assets/02c3c7f6-9fb7-4386-9a16-d05466d8839b" />


# 26th December: Journal 9

As the PCB was done, I moved to CAD. 

In the CAD I made some shit. 

Then I realised, I need to have DXF file for my switches. 

So, I made 4 switch layer in the Keyboard layout editor. 

<img width="516" height="349" alt="image" src="https://github.com/user-attachments/assets/87db0b99-b7de-4e5f-9a3c-770128098c63" />


Used this DXF file in the PCB editor to align the switches properly. 

Then rerouted the switches again. 

Out of nowhere, this made a error. 

<img width="467" height="374" alt="image" src="https://github.com/user-attachments/assets/cacec005-6510-48a2-8bca-7bd907724974" />

I did not even know what is this error. 

I tried many ways to solve this. Then after some random tries, one try solved the issue. 



# 26th December: Journal 10

CAD again

I started cad again. 

This time I imported the DXF first. Made borders, edges and however made the Top layer. 

<img width="708" height="561" alt="image" src="https://github.com/user-attachments/assets/5244e5fc-255b-4650-acfc-e39c458f5484" />


Added display 3d model on it. Made holes cutouts in it. 

Added screws to make it a proper demo. 

<img width="729" height="530" alt="image" src="https://github.com/user-attachments/assets/0cf8f9d2-a9b5-4355-bfab-f02ccf01b146" />


Made the bottom Case. 

<img width="614" height="372" alt="image" src="https://github.com/user-attachments/assets/574c23df-b015-49c7-a377-792b1365bb09" />


I followed the sandwich mount method. 

Split the Bottom case and made the bottom layer with acrylic to make it transparent and give it a cool backlight look. 

<img width="640" height="486" alt="image" src="https://github.com/user-attachments/assets/c9d77bcb-d52a-4768-ace2-6f0edd5e6164" />


Did some micro adjustments and checks. 

Added a USB C port 3d model and cutouts to connect wire. 

<img width="771" height="410" alt="image" src="https://github.com/user-attachments/assets/eb51be01-6998-4f92-b474-be9f34094537" />

After all the Project was done for now. 

Exported all the files and stuffs 


<img width="1527" height="956" alt="image" src="https://github.com/user-attachments/assets/538e7374-33e7-4bed-9bb8-d27981ebbb43" />


## Lapse

https://lapse.hackclub.com/timelapse/y4RYf6hMTPy5

https://lapse.hackclub.com/timelapse/3oDdzp2NiVSO
