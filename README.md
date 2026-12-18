<html>
<head>
<h1 align="center">Der Roboterarm - Projektseite</h1> 
</head>
<h3 align="center"> Ein Projekt von Thilo Conrad und Fiete Oldenettel</h3>
<h3 align="left">Stormarnschule Ahrensburg <br/> Informatik, Bl <br/> Schuljahr 2026/27, 1. Halbjahr </br> </h3> </div>
<h3 align="left"> &#10132; <a href="https://github.com/ThiloConrad/Profilseminar-Stundenblog-FieteThilo"> Stundenprotokolle</a> </h3> 
<br>
<img align="center" width="500" height="800" src="IMG_20261027_101406.jpg">

[Styroporblock mit dem Greifarm greifen YouTube video](https://youtu.be/6EkP8eOIeWM?si=RoYlbdYEQTXX6LPA)

<br>
<hr>
<h3>Navigation</h3>

<b>1. Grundlagen</b>	

<ul>
	<li> <a href="#Arduino"> Arduino & Servosteckboard PCA9685 </a> </li>
	<li> <a href="#Programm"> Verwendete Programme </a> </li>
</ul>

<b>2. Das Projekt</b>	

<ul>
	<li> <a href="#Idee"> Die Idee </a>
		<li> <a href="#Programmierung"> Die Programmierung </a>
</ul>

<b>3. Reflexion</b>

<ul>
	<li> <a href="#Reflexion"> Reflexion des Projektes </a> </li>
</ul>

<hr>
<h4> <a id="Idee"> &#10122; &nbsp Die Idee</a> </h4>
Mit der Ideenfindung haben wir uns am Anfang sehr schwergetan. Unser Problem war nicht, dass wir keine Ideen hatten, sondern vielmehr der noch fehlende Überblick, was in dieser Zeit umsetzbar ist und was uns auch über den gesamten Zeitraum Spaß machen könnte. Zuerst hatten wir überlegt, ob wir nicht ein Videospiel programmieren wollen, aber uns ist schnell aufgefallen, dass wir lieber auch mit etwas Hardware arbeiten wollten. Schließlich haben wir einen Roboterarm aus einem Holzbauset gesehen. Dadurch sind wir dann auf die Idee gekommen, einen Roboterarm zu unserem Projekt zu machen. Diese Idee schien für uns perfekt. Unser Plan war es, einen Arduino als Herzstück des Roboterarms zu benutzen, da wir uns mit dem Arduino schon in den letzten Schuljahren vertraut gemacht haben. Als Ziel hatten wir uns gesetzt, einen Roboter zu kreieren, der Gegenstände aufheben kann und sie an anderer Stelle wieder absetzen kann. Dazu sollte er sich weitestgehend in alle Richtungen drehen können und eine möglichst lange Reichweite haben.
<h4> <a id="Arduino"> &#10122; &nbsp Arduino & Servosteckboard PCA9685</a> </h4>

Für das Projekt haben wurde ein Arduino Uno verwendet. Dieser bot aufgrund seiner Variabilität und den bereits in der 9. Klasse erworbenen Kenntnissen im Informatikunterricht die beste Grundlage für einen schnellen Start in das Projekt. Dieser stößt allerdings beim Betreiben von Servos schnell and seine Grenzen, weshalb ein Servosteckboard PCA9685 angeschlossen werden musste, um alle Servos gleichzeitig zu betreiben, ohne eine Überlastung des Arduinos zu riskieren. Das Servosteckboard benötigt allerdings eine andere Programmierung, die über die Adafruit_PWMServoDriver Bibliothek definiert wird. Die Verbindung von Servosteckboard und Arduino wird über die Wire Bibliothek geregelt.

<h4> <a id="Programm"> &#10122; &nbsp Verwendete Programme</a> </h4>
<li>Arduino IDE</li>
Durch das Wählen des Arduinos als Mikrocontroller und unser Vorwissen aus der 9. Klasse war Arduino IDE als Programm gesetzt. Dort wurde der Code geschrieben und auf den Arduino gespielt, weshalb es den Hauptteil unseres Projektes beinhaltet.
<li>GitHub</li>
<h4> <a id="Programmierung"> &#10122; &nbsp Die Programmierung</a> </h4>
Zuerst wurde das Proof of Concept für das Steuern von Servos mit einem Joystick programmiert. Dies konnte noch mit dem Vorwissen und ohne das Servosteckboard gelöst werden. Hierfür wird eine Map Funktion benutzt, um die Werte des Joystick in die Werte für den Servo umzuwandeln.

<details> 
	<summary> 1. Proof of Concept</summary>	
<img width="951" height="662" alt="image" src="https://github.com/user-attachments/assets/69ddf18d-9de7-4c1a-a346-c0b968a4eec1" />
</details>

Durch das Anschließen des Servosteckboards musste der Code nochmal grundlegend geändert werden, da die Steuerung mit dem Servosteckboard anders funktioniert. Dabei werden Grundbefehle, wie write(); und die benötigten Eingabewerte verändert.

myservo.write(pos); -> servoboard.setPWM(Pin,0,PWMWert);

Im void setup muss die PWMfrequenz des Servosteckboards angegeben werde. Diese wurde auf 50Hz gesetzt. Am Anfang von void loop werden erstmal alle Joystick Werte in PWM-Werte im Bewegungsradius der Servos umgewandelt. Anschließend wird mithilfe von ifelse-Schleifen überprüft, welcher Joystick den Wert ausgibt und ob es sich hierbei um ein herunterdrücken oder ein hochdrücken handelt. Der Joystick gibt einen Wert von 0 bis 1023 aus, was bedeutet, dass 512 der Normalzustand ist und alles über 512 eine Bewegung nach oben bedeutet und alles unter 512 eine Bewegung nach unten bedeutet. Da die Joysticks oftmals sehr empfindlich sind wurde ein Puffer eingebaut der dafür sorgt, dass die Servos bewegt werden, wenn der Joystick stärker bewegt wird. Damit sich die Servos immer nur bewegen, wenn ein Joystick gedrückt wird und er noch im erlaubten Bewegungsradius ist, wurde eine Variable für die Position jedes Servos und eine constrain Funktion in jede Schleife für einen Servo eingefügt. Ist ein Servo an seinem Maximum und es wird versucht ihn noch weiter zu drehen, wird zuerst die aktuelle Position + die Bewegungsänderung gerechnet allerdings direkt danach wieder von der constrain Funktion in die Grenzen des erlaubten Bewegungsraums gesetzt. Wird dieser Positionswert nun in einen setPWM-Befehl eingefügt, bewegt sich der Servo nicht, da sich sein Wert nicht verändert hat. Mit diesem Code kann nun ein von der Schule zur Verfügung gestellter Roboterarm mit Joysticks gesteuert werden. Um zu verhindern, dass die fixierten Servos sich im Roboterarm zu weitdrehen und sich so selbst zerstören, wurden die maximalen Werte für den Bewegungsradius für alle 4 Servos gemessen. 

<details> 
	<summary> Code</summary>	
<img width="948" height="1001" alt="Profilseminar Code Teil 1" src="https://github.com/user-attachments/assets/b2a5de04-b048-463c-8a19-b1b944830724" />
<img width="1352" height="1207" alt="Profilseminar Code Teil 2" src="https://github.com/user-attachments/assets/1a719762-50e5-415f-924e-a2e8eb1831bf" />
<img width="1373" height="1140" alt="Profilseminar Code Teil 3" src="https://github.com/user-attachments/assets/8304b426-da43-4a8a-9d78-3e30bea11aca" />
<img width="1016" height="496" alt="Profilseminar Code Teil 4" src="https://github.com/user-attachments/assets/964e31e9-4082-4042-844a-c7067981dfdf" />
</details>

Noch nicht vollendeter Code: Durch die Bauart des Roboterarms, braucht es aber noch mehr Einschränkungen, damit der Roboterarm sich bei späteren eventuellen selbst gesteuerten Bewegungen nicht selbst zerstört. Fährt man den Roboterarm zum Beispiel voll aus, blockiert der Arm sich beim zurückfahren am Ende. Er kann dort nur weiter zurück, wenn er weit genug runtergefahren ist. Das Gleiche gilt umgekehrt für das nach vorne fahren mit ausgestrecktem Arm. Dort muss sich der eine Servo mit bewegen, damit sich der Arm bewegen kann. Hierfür wurden die Werte, ab denen diese Sonderfälle eintreten zu Teilen bereits gemessen. Die Logik ist bereits Teils in Code umgesetzt oder noch als Kommentar im Code geschrieben.


Quelle, um die Programmierung mit dem Servosteckboard zu verstehen:
https://github.com/adafruit/Adafruit-PWM-Servo-Driver-Library/blob/master/examples/servo/servo.ino

<h4> <a id="Reflexion"> &#10122; &nbsp Reflexion </a> <h4> 
	Der Roboterarm – unser Projekt entstand, als wir uns noch nicht sicher waren, was für uns in dieser Zeit möglich ist. Jetzt kann man unseren Roboterarm mit Joysticks steuern und so kleine Gegenstände aufheben und an einer anderen Stelle wieder absetzen. Insgesamt sind wir mit unserem Projekt zufrieden. Allerdings mussten wir im Laufe der Zeit auf Sachen wie die 360°-Drehung verzichten, da sich die Servos, wie hier zu sehen, nur um 180° drehen können.
Am Anfang konnten wir noch unsere Vorkenntnisse aus den letzten Jahren anwenden, aber im Laufe des Projekts haben wir immer mehr neue Programmierkenntnisse erworben.
Für die Zukunft unseres Projekts haben wir auch schon Ideen gesammelt:
1.)
	Die Steuerung unseres Roboterarms intuitiver gestalten. Das würde unser Projekt verbessern, da die vier Servos unseres Roboterarms derzeit mit zwei Joysticks gesteuert werden. Das funktioniert so, dass jede Achse eines Joysticks jeweils ein Servo steuert. Diese Art der Steuerung hat uns das Programmieren erleichtert, sie ist aber sehr gewöhnungsbedürftig und kann bei Personen, die nicht so vertraut mit unserem Roboterarm sind wie wir, für Verwirrung sorgen.
	2.)
	Den Roboterarm so programmieren, dass er Gegenstände automatisch von Stelle A nach Stelle B transportiert. Bei dieser Funktion bräuchte man niemanden mehr, der den Roboterarm manuell steuert, was für den Anwender natürlich eine große Zeitersparnis bedeuten würde.
Insgesamt hat uns die Arbeit an unserem Projekt trotz einiger Komplikationen viel Spaß bereitet und wir würden uns freuen, wenn wir auch in Zukunft weiter an unserem Projekt arbeiten und zusätzliche Ideen umsetzen könnten.
<li>Arduino IDE</li>




Stundenblog: https://github.com/ThiloConrad/Profilseminar-Stundenblog-FieteThilo

[Der Code](Doppel_joystick_4_Servos_mit_Servoboard.ino)




