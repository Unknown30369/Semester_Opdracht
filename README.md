# Semester\_Opdracht

### Study Buddy
Mijn arduino project helpt bij het studeren
Het detecteerd hoever de gebruiker van zijn laptop is 
en laat de gebruiker weten of zijn houding goed is.
En door te detecteren of de gsm neerlicht of niet.


#### tier 1


#### Live statistics and why
De live statistics zijn de afstand tussen de laptop, of ander studie materiaal, en de 
gebruiker. Dit wordt weergegeven in cm tot 2 getallen na de komma. alles tussen 35cm en 45cm 
is een goede houding, dichter bij dan 35cm geeft een waarschuwing, en verder dan 45cm wordt 
gezien als te ver. De andere statistic laat zien of de gsm present of absent is. 
Bij ABSENT wordt er aangenomen dat de gebruiker afgeleid is door de gsm 
en zal de focussed study tracker de tijd niet tellen, bij PRESENT zal de focussed study tracker de tijd wel tellen, als ook de houding van de gebruiker goed is.

#### How to run it
##### 1 software
Om dit project te gebruiken, moet je de volgende software al geïnstalleerd hebben:
- Arduino IDE
- Node.js
- Node-RED

##### 2 arduino
Verbind de Arduino Uno aan de computer met USB.
Open arduino/exquisite_jofo_amberis1_2.ino in Arduino IDE.
Selecteer de juiste serial poort en upload de sketch naar de arduino. Noteer de COM poort voor later.
sluit Arduino IDE.

##### 3 extra nodes
In de terminal, open de Node-RED gebruikersmap met: cd "UserNameHere"\.node-red
En installeer dan 2 nodige nodes met: 
npm install node-red-node-serialport
npm install @flowfuse/node-red-dashboard

##### 4 import flow
Start Node-RED door did in de terminal te typen: node-red
Open de Node-RED editor in een browser http://127.0.0.1:1880/
Open het menu in de rechterbovenhoek en klik op import.
Selecteer het flows.json uit de Node-RED folder op github om de importen.

##### 5 serial input
Dubbel klik op de serial input node en configureer deze settings:
Serial port: COM7 (example)
Baud rate: 9600
Data bits: 8
Parity: None
Stop bits: 1
Output: String

en klik deploy rechtsbovenaan

##### 6 Dashboard
Open het dashboard via http://127.0.0.1:1880/ui/
Als de arduino nog steeds via USB geconnecteerd is, zou de data actief aan het updaten zijn.


#### Process & reflection
Origineel, voordat ik de opdracht had bekeken op canvas, was ik van plan om een ander project te maken. Ik wou de hoeveelheid water in onze waterput kunnen meten en de temperatuur van het water. Na het lezen van de opdracht en het openen van mijn arduino starterkit, ben ik veranderd van gedachten. En begon ik aan de study buddy.

Mijn eerste idee voor het project was om 3 sensoren te gebruiken, de Ultrasonic sensor, LDR sensor en een piezoelectric disk. Dat is het eerste probleem dat ik tegemoet kwam, de starterkit bevatte geen piezo. Dus heb ik er een besteld op amazon en ze werd een paar dagen later geleverd.
Bij het starten van het project zelf, ben ik begonnen in Tinkercad. Nadat alle code en de wiring in Tinkercad werkte, maakte ik de fysieke arduino.
Ik wou dat dat er een groen en een rode LED het signaal gaven, wanneer er iets te dicht bij de ultrasone sensor stond. Ik wou ook dat als er langer dan 3 seconden, iets te dicht bij stond, een buzzer geactiveerd werd. In Tinkercad werkte dit, maar niet in de fysieke arduino. Ondertussen begon tier 2 al wat lastiger te lijken.
Daarom had ik de opdracht wat meer in detail gelezen, en stapte ik over naar tier 1. En heb ik de buzzer simpelweg verwijderd, omdat ik dan maar 1 output nodig had. 

In Node-RED heb ik de inputdata omgezet in json, en als 5 gegevens op het dashboard gezet. De zitafstand met een gauge node en de afgeleide zithouding, die gebaseerd is op bepaalde zitafstanden. De gsm status die afwezig of aanwezig aangeeft, gemeten door de piezoelectric disk. En studie status, die focused of niet focused aangeeft, gebaseerd op gsm status en houding status.
En 2 trackers in tijd en op een lijn grafiek, die goede studie tijd en totale tijd tracken.

ChatGPT werd gebruikt voor de C++ code in Arduino IDE en werd gebruikt voor de javascript code in Node-RED. En ChatGPT werd ook gebruikt om mij uit te leggen hoe ik alles in git kon zetten.

