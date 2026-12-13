/*
Autor: Daniel Miguel Perozo Medina 
Data: 09/12/2026
Resumo da funcionalidade: acender os LEDs seguindo unha secuencia de pares e impares
e controlar o funcionamento mediante a introdución de secuencias por teclado
*/

#define pinInicial 7
#define cantidadeLEDS 6

String estado = "";
int tempo = 500;

void setup() 
{
  for(int i = pinInicial; i <= pinInicial + cantidadeLEDS; i++){
    pinMode(i, OUTPUT); //Asignanse os pins dos LEDs como saídas
  }
  Serial.begin(9600);	//Comezamos Serial cunha velocidade de 9600
}

void loop()
{
  if (Serial.available()){
    String estadoInicial = estado;	//Gardamos o estado inicial para mantelo en caso de introducir un estado non válido
  	estado = Serial.readString();
    if (estado == "ON"){	//Iniciase a secuencia ao escribir ON
      Serial.println("Iniciando secuencia de LEDs, introduza OFF para detela.");
    }
    else if (estado == "OFF"){	//Detén o bucle unha vez rematada a secuencia que se está a realizar
      Serial.println("Detendo secuencia de LEDs, introduza ON para iniciala.");
    }
    else{	//Ignora as secuencias non válidas e continua coa última introducida
      estado = estadoInicial;
      Serial.println("Orde invalida, conservarase o estado previo.");
    }
  }
  
  if (estado == "ON"){
    iniciarSecuencia();
  }
  
}

void iniciarSecuencia(){
  int i = pinInicial + cantidadeLEDS;
  while (i >= pinInicial){ //Secuencia descendente de pares
    if (i%2 == 0){
      digitalWrite(i, HIGH);
      delay(tempo);
    }
    i--;
  }
  int j = pinInicial;
  while (j <= pinInicial + cantidadeLEDS){	//Secuencia ascendente de impares
    if (j%2 == 1){
      digitalWrite(j, HIGH);
      delay(tempo);
    }
    j++;
  }
  int k = pinInicial + cantidadeLEDS;
  while (k >= pinInicial){	//Secuencia de apagado
    digitalWrite(k, LOW);
    delay(tempo);
    k--;
  }
}
