// C++ code 24-11-25
#include <Servo.h> // para servos
#include <string.h> // para manejo de cadenas
#include <SoftwareSerial.h>   // Incluimos la librería  SoftwareSerial 
// Definimos los pines RX y TX del Arduino conectados al Bluetooth 
SoftwareSerial BT(10,11);    
 
class Pulsador; //  (forward declaration)

class ServoSG90 : public Servo { 
  private:
    byte gear;
  public:
    int pin;
    byte posMin;
    byte posMax;
    byte cajaCAmbios[3];
    String name;
    byte pos;

  ServoSG90(String name, int pin, byte posMin, byte posMax, byte pos, byte v0, byte v1, byte v2) {
    this->name = name;
    this->pin = pin;
    this->posMin = posMin;
    this->posMax = posMax;
    this->pos = pos;
    this->cajaCAmbios[0] = v0;
    this->cajaCAmbios[1] = v1;
    this->cajaCAmbios[2] = v2;
    this->gear = 0; 
  }     

  void mueveServo(byte sentido);

  void changeGear() {
    if (this->gear < (getMarchas() - 1)) {
      this->gear = this->gear + 1;    
    }
    else if(this->gear == getMarchas() - 1) {
      this->gear = 0;    
    }
  }

  int getGear(){
    return this->gear;
  }

  byte getMarchas(){
    return sizeof(this->cajaCAmbios) / sizeof(this->cajaCAmbios[0]);
  }

};

class Pulsador {  // clase para los botones
  public:
    int pin;
    ServoSG90* servo;
    String name;
    byte sentido; // (0) <- izquierda // (1) derecha ->
    byte estado;
    byte prev;

  Pulsador(String name, int pin, byte sentido, ServoSG90* servo ) { 
    this->pin = pin;
    this->name = name;
    this->estado = 0;
    this->prev = 1;
    this->sentido = sentido;
  }

  void actuEsta(){ 
    this->prev = this->estado;
    this->estado = digitalRead(this->pin); 
  }

  void setServo(ServoSG90* servo){ this->servo = servo; }
};

void ServoSG90::mueveServo(byte sentido)  {
  // Si sentido = 1 mover a la derecha
  if (sentido > 0 ) { 
    // Si la posicion actual menos la velocidad no se pasa del tope minimo
    if ((this->pos - this->cajaCAmbios[this->gear]) > this->posMin) {
      // Actualizar posicion a mover en el proximo paso
      this->pos -= this->cajaCAmbios[this->gear];
      // Mover el servo hacia la posicion actualizada
      this->write(this->pos);
      // Imprimir posicion en el monitor serie
      Serial.println("RIGTH(" + String(this->pos) + ")");
    } 
    else if ((this->pos - this->cajaCAmbios[this->gear]) == this->posMin) {
      // Si llega justo al tope minimo
      this->pos = this->posMin;
      // Metodo heredado de Servo, para mover el servo a la posicion 
      this->write(this->pos);
      Serial.println("RIGTH!(" + String(this->pos) + ")");
    } 
    else if ((this->pos - this->cajaCAmbios[this->gear]) < this->posMin) {
      // Mover el servo a la posicion minima porque se ha pasado del tope minimo
      this->write(this->posMin);
      Serial.println("TOPE->|(" + String(this->pos) + ")");
    }
  } 
  else if (sentido == 0 ) {
    // mover a la izquierda
    if ((this->pos + this->cajaCAmbios[this->gear]) < this->posMax ) {
      // Si la posicion actual mas la velocidad no se pasa del tope maximo
      this->pos += this->cajaCAmbios[this->gear];
      this->write(this->pos);
      Serial.println("LEFT(" + String(this->pos) + ")");
    } 
    else if ((this->pos + this->cajaCAmbios[this->gear]) == this->posMax ) {
      // si llega justo al tope maximo
      this->pos = this->posMax;
      this->write(this->pos);
      Serial.println("LEFT!(" + String(this->pos) + ")");
    } 
    else if ((this->pos + this->cajaCAmbios[this->gear]) > this->posMax ) {
      // si se pasa del tope maximo
      this->pos = this->posMax;
      this->write(this->pos);
      Serial.println("|<-TOPE(" + String(this->pos) + ")"); 
    }
  }
}

// nombre, pin, sentido, servo
Pulsador pulsaR("pulsador RIGTH",2,1,nullptr);
Pulsador pulsaL("pulsador LEFT",3,0,nullptr);
Pulsador pulsaU("pulsador UP",5,0,nullptr);
Pulsador pulsaD("pulsador DOWN",4,1,nullptr);
Pulsador pulsaVel("pulsador VELOCIDAD ",8,1,nullptr);
Pulsador pulsaPole1("pulsador POLEA 1 ",12,1,nullptr);
Pulsador pulsaPole2("pulsador POLEA 2",13,1,nullptr);

// nombre, pin, posMin, posMax, posicion, velo 0, velo v1, velo v2
ServoSG90 servoHori("servo horizontal",9,0,180,90,1,2,4); 
ServoSG90 servoVerti("servo vertical",6,20,90,20,1,2,3);
ServoSG90 servoPolea("servo polea",7,0,180,1,2,2,2);

const byte veloCant = sizeof(servoHori.cajaCAmbios) / sizeof(servoHori.cajaCAmbios[0]);
//byte velocidad = 2;
  
void setup() {

  int pausa = 50;
  Serial.begin(9600);
  BT.begin(38400);       // Inicializamos el puerto serie BT (Para Modo AT 2)

  pulsaR.setServo(&servoHori);
  pulsaL.setServo(&servoHori);
  pulsaU.setServo(&servoVerti);
  pulsaD.setServo(&servoVerti);
  
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(pulsaR.pin ,INPUT_PULLUP);
  Serial.println(" ");
  Serial.println("BOTON "+pulsaR.name+" configurado"); delay(pausa);
  pinMode(pulsaL.pin,INPUT_PULLUP);
  Serial.println("BOTON "+pulsaL.name+" configurado"); delay(pausa); 
  pinMode(pulsaU.pin,INPUT_PULLUP);
  Serial.println("BOTON "+pulsaU.name+" configurado"); delay(pausa);
  pinMode(pulsaD.pin,INPUT_PULLUP);
  Serial.println("BOTON "+pulsaD.name+" configurado"); delay(pausa);
  pinMode(pulsaVel.pin,INPUT_PULLUP);
  Serial.println("BOTON "+pulsaVel.name+" configurado"); delay(pausa);
  pinMode(pulsaPole1.pin,INPUT_PULLUP);
  Serial.println("BOTON "+pulsaPole1.name+" configurado"); delay(pausa);
  pinMode(pulsaPole2.pin,INPUT_PULLUP);
  Serial.println("BOTON "+pulsaPole2.name+" configurado"); delay(pausa);
  
  servoHori.attach(servoHori.pin,500,2500);  
  servoHori.write(servoHori.pos);
  Serial.println(servoHori.name + " configurado"); delay(pausa);
  servoVerti.attach(servoVerti.pin,500,2500);  
  servoVerti.write(servoVerti.pos);
  servoPolea.attach(servoPolea.pin,500,2500);  
  servoPolea.write(servoPolea.pos);
  Serial.println(servoVerti.name + " configurado"); delay(pausa);
}

void loop() {
  // --- Prioridad 1: Escuchar Comandos Bluetooth ---
  if (BT.available() > 0) {
    // Si hay un comando de la app, lo procesamos y nos saltamos la lectura de pulsadores físicos en este ciclo.
    char comando = BT.read();
    Serial.print("Comando BT Recibido: ");
    Serial.println(comando);

    switch (comando) {
      case 'U':
        pulsaU.servo->mueveServo(pulsaU.sentido);
        break;
      case 'D':
        pulsaD.servo->mueveServo(pulsaD.sentido);
        break;
      case 'L':
        pulsaL.servo->mueveServo(pulsaL.sentido);
        break;
      case 'R':
        pulsaR.servo->mueveServo(pulsaR.sentido);
        break;
      case 'V':
        servoVerti.changeGear();
        servoHori.changeGear();
        int velocidadActual = servoHori.getGear() + 1; // +1 para que sea 1-based
        Serial.println("Velocidad cambiada a "+String(velocidadActual));
        BT.println(String(velocidadActual)); // Enviar la nueva velocidad al dispositivo Bluetooth
        break;
      default:
        // Comando no reconocido, no hacer nada.
        break;
    }
  }
  else {
    // --- Prioridad 2: Escuchar Pulsadores Físicos ---
    // Si NO hay comandos de Bluetooth, entonces y solo entonces, revisamos los pulsadores físicos.

    // Primero, actualizamos el estado de todos los botones
    pulsaR.actuEsta();
    pulsaL.actuEsta();
    pulsaU.actuEsta();
    pulsaD.actuEsta();
    pulsaVel.actuEsta();

    // Ahora, procesamos la lógica de mantener presionado
    if (pulsaR.estado == 0 && pulsaR.prev == 1) {
      while (pulsaR.estado == 0) {
        pulsaR.servo->mueveServo(pulsaR.sentido);
        delay(50);
        pulsaR.actuEsta();
      }
    }
    else if (pulsaL.estado == 0 && pulsaL.prev == 1) {
      while (pulsaL.estado == 0) {
        pulsaL.servo->mueveServo(pulsaL.sentido);
        delay(50);
        pulsaL.actuEsta();
      }
    }
    else if (pulsaU.estado == 0 && pulsaU.prev == 1) {
      while (pulsaU.estado == 0) {
        pulsaU.servo->mueveServo(pulsaU.sentido);
        delay(50);
        pulsaU.actuEsta();
      }
    }
    else if (pulsaD.estado == 0 && pulsaD.prev == 1) {
      while (pulsaD.estado == 0) {
        pulsaD.servo->mueveServo(pulsaD.sentido);
        delay(50);
        pulsaD.actuEsta();
      }
    }
    else if (pulsaVel.estado == 0 && pulsaVel.prev == 1) {
      servoVerti.changeGear();
      servoHori.changeGear();
      Serial.println("Velocidad ->(" + String(servoHori.getGear() + 1) + ")");
      delay(300);
      pulsaVel.actuEsta();
    }
    else if (pulsaPole1.estado == 0 && pulsaPole1.prev == 1) {
      while (pulsaPole1.estado == 0) {
        servoPolea.mueveServo(1); // Mover en sentido 1
        delay(50);
        pulsaPole1.actuEsta();
      }
    }
    else if (pulsaPole2.estado == 0 && pulsaPole2.prev == 1) {
      while (pulsaPole2.estado == 0) {
        servoPolea.mueveServo(0); // Mover en sentido 0
        delay(50);
        pulsaPole2.actuEsta();
      }
    }
  }

  // Podemos añadir un pequeño delay general al final del loop si es necesario,
  // pero el que está dentro de los 'while' ya hace gran parte del trabajo.
  // delay(10); // Descomentar si ves comportamiento errático.
}
