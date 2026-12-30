# arduino-barometer
arduino uno r4 barometer project using bme680 sensor

This project measures and displays barometric pressure using the LED matrix on the arduino uno r4. This 
project cycles between three screens displayed on the LED matrix. 

<br>
<br>

Screen 1 - barometric pressure trend line over previous 30+ hours
<img width="579" height="469" alt="barometer-trend-line" src="https://github.com/user-attachments/assets/8364e6bd-9978-4ee5-9c62-d3ad0f5c740d" />

<br>
<br>

Screen 2 - changes to barometric pressure over 
last 12 hours (left number)
last 6 hours (middle number) 
last 3 hours (right number)
<img width="579" height="412" alt="12-6-3-hour-pressure-changes" src="https://github.com/user-attachments/assets/d362a342-27e7-46bb-8237-441dafb5dad3" />

In above example, the barometer has fallen by 4 millibars over last 12 hours and fallen by 1 millibar over last 6 hours. Over the last 3 hours, the barometer is holding steady.

<br>
<br>


Screen 3 - last reading of barometric pressure in hPa/millibars.

<img width="579" height="504" alt="pressure-readout" src="https://github.com/user-attachments/assets/7c9022e0-4132-4853-afec-8a6099da93ff" />
