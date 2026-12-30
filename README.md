# arduino-barometer
hardware:<br>
arduino uno r4<br>
bme680 sensor<br>
<br>
<br>

This project measures, collects and displays barometric pressure on the LED matrix. This 
project continually rotates through three screen formats to present the collected pressure data.

<br>
<br>

Screen 1 - barometric pressure trend line over previous 30+ hours. 
<br>
<br>
<img width="579" height="469" alt="barometer-trend-line" src="https://github.com/user-attachments/assets/8364e6bd-9978-4ee5-9c62-d3ad0f5c740d" />

<br>
<br>

Screen 2 - changes to barometric pressure over last 12 hours (left), 6 hours (midddle) and 3 hours (right). 
<br>
<br>
<img width="579" height="412" alt="12-6-3-hour-pressure-changes" src="https://github.com/user-attachments/assets/d362a342-27e7-46bb-8237-441dafb5dad3" />

In above example, the barometer has fallen by 4 millibars over last 12 hours and fallen by 1 millibar over last 6 hours. Over the last 3 hours the barometer has held steady. Note - the dot above the number signifies a minus sign, so pressure has therefore fallen.

<br>
<br>


Screen 3 - display of last barometric pressure reading in hPa/millibars. 
<br>

<img width="579" height="504" alt="pressure-readout" src="https://github.com/user-attachments/assets/7c9022e0-4132-4853-afec-8a6099da93ff" />
