# Madisen Bailey and Brayden Green
## Our system is designed to aid student driver education programs. The main focus is to have  a driver and a passenger seated with both seatbelts fastened before ignition is allowed. While safety is a focus for the ease of the project, if they exit the car or unbuckle their seatbelt then the engine will stay on. Once ignition is allowed and the engine is indicated to be on, the driver is able to select how they want the headlights to operate. They have a choice between OFF where no lights wil be illuminated, ON, which turns on low beams, and AUTO, which changes from low to off  based on the amount of light outside. When the ignition is turned off the headlights are also automatically turned off.
 | Specification | Test Process | Results|
 | --- | --- | --- | 
 | Enable ignition start (light the Green LED) while both seats are occupied (PS, DS) and seatbelts fastened (PB, DB). Otherwise print appropriate error messages.| 4 Switches: DS, DB, PS, PB 1. All switches up 2. None but one switch (DS) flipped 3. No switches flipped|1.Welcome message displayed, all test passes, Green LED lights up 2.The message “Driver seat belt not fastened, Passenger Seat not occupied, Passenger seat belt not fastened” will appear while the buzzer goes off indicating an error 3. All error messages printed with buzzer indicating an error|
|Start the engine (i.e., light the red LED, turn off Green) when ignition is enabled (green LED) and the ignition button is pressed  (i.e., before the button is released).|5 switches:DS, DB, PS, PB, ES(Engine Start) 1.All 5 switches are flipped (DS,DB,PS,PB,ES) 2. Only DS &ES flipped up 3. No switches flipped| 1.Green LED illuminates after 4 switches are flipped, Once the 5th switch (ES) is flipped the Green LED shuts off, the Red LED illuminates signaling engine start 2. Same error messages are shown, while buzzer goes off, No LED’s illuminated 3. All error messages shown no buzzer sounded or LED’s illuminated|






