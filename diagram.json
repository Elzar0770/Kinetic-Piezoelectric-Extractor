{
  "version": 1,
  "author": "Kinetic Piezo",
  "editor": "wokwi",
  "parts": [
    { "type": "wokwi-arduino-uno", "id": "uno", "top": 0, "left": 0, "attrs": {} },
    { "type": "wokwi-analog-joystick", "id": "joy1", "top": -120, "left": -150, "attrs": {} },
    { "type": "wokwi-analog-joystick", "id": "joy2", "top": -115.8, "left": 149.4, "attrs": {} },
    {
      "type": "wokwi-led",
      "id": "ledRed",
      "top": -150,
      "left": -260,
      "attrs": { "color": "red" }
    },
    {
      "type": "wokwi-led",
      "id": "ledGreen",
      "top": -150,
      "left": -220,
      "attrs": { "color": "limegreen" }
    },
    {
      "type": "wokwi-resistor",
      "id": "r1",
      "top": -60,
      "left": -260,
      "rotate": 90,
      "attrs": { "value": "220" }
    },
    {
      "type": "wokwi-resistor",
      "id": "r2",
      "top": -60,
      "left": -220,
      "rotate": 90,
      "attrs": { "value": "220" }
    }
  ],
  "connections": [
    [ "joy1:VCC", "uno:5V", "red", [ "v0" ] ],
    [ "joy1:GND", "uno:GND.1", "black", [ "v0" ] ],
    [ "joy1:HORZ", "uno:A0", "green", [ "v0" ] ],
    [ "joy1:VERT", "uno:A1", "blue", [ "v0" ] ],
    [ "joy2:VCC", "uno:5V", "red", [ "v0" ] ],
    [ "joy2:GND", "uno:GND.1", "black", [ "v0" ] ],
    [ "joy2:HORZ", "uno:A2", "green", [ "v0" ] ],
    [ "uno:8", "r1:1", "green", [ "v0" ] ],
    [ "r1:2", "ledRed:A", "green", [ "v0" ] ],
    [ "ledRed:C", "uno:GND.2", "black", [ "v0" ] ],
    [ "uno:9", "r2:1", "green", [ "v0" ] ],
    [ "r2:2", "ledGreen:A", "green", [ "v0" ] ],
    [ "ledGreen:C", "uno:GND.2", "black", [ "v0" ] ]
  ],
  "dependencies": {}
}
