#include <SoftwareSerial.h>
SoftwareSerial bt(2,3);

#define LIGHT 8
#define AC 9
#define MOTOR 10
#define TV 11

bool lightState=0, acState=0, motorState=0, tvState=0;

unsigned long timerStart=0;
unsigned long timerDuration=0;
int timerDevice=-1;

void setDevice(int pin, bool state){
  digitalWrite(pin, state ? LOW : HIGH); // active LOW relay
}

void allOFF(){
  setDevice(LIGHT,0);
  setDevice(AC,0);
  setDevice(MOTOR,0);
  setDevice(TV,0);
}

void allON(){
  setDevice(LIGHT,1);
  setDevice(AC,1);
  setDevice(MOTOR,1);
  setDevice(TV,1);
}

void startTimer(int device, unsigned long duration){
  timerDevice=device;
  timerDuration=duration;
  timerStart=millis();
}

void setup(){
  pinMode(LIGHT,OUTPUT);
  pinMode(AC,OUTPUT);
  pinMode(MOTOR,OUTPUT);
  pinMode(TV,OUTPUT);

  allOFF();

  bt.begin(9600);
  Serial.begin(9600);
}

void loop(){

  // ===== Timer =====
  if(timerDevice!=-1 && millis()-timerStart > timerDuration){
    digitalWrite(timerDevice,HIGH);
    timerDevice=-1;
  }

  if(bt.available()){

    String cmd = bt.readStringUntil('#');
    cmd.replace("*","");
    cmd.trim();
    cmd.toUpperCase();

    // ===== BASIC =====
    if(cmd=="LIGHT ON"){setDevice(LIGHT,1);}
    else if(cmd=="LIGHT OFF"){setDevice(LIGHT,0);}

    else if(cmd=="AC ON"){setDevice(AC,1);}
    else if(cmd=="AC OFF"){setDevice(AC,0);}

    else if(cmd=="MOTOR ON"){setDevice(MOTOR,1);}
    else if(cmd=="MOTOR OFF"){setDevice(MOTOR,0);}

    else if(cmd=="TV ON"){setDevice(TV,1);}
    else if(cmd=="TV OFF"){setDevice(TV,0);}

    // ===== MASTER =====
    else if(cmd=="ALL ON"){allON();}
    else if(cmd=="ALL OFF"){allOFF();}

    // ===== TOGGLE =====
    else if(cmd=="TOGGLE TV"){tvState=!tvState; setDevice(TV,tvState);}

    // ===== SCENES =====
    else if(cmd=="GOOD MORNING"){
      setDevice(LIGHT,1);
      setDevice(AC,1);
      setDevice(MOTOR,1);
      startTimer(MOTOR,900000);
    }

    else if(cmd=="STUDY TIME"){
      allOFF();
      setDevice(LIGHT,1);
    }

    else if(cmd=="SLEEP TIME"){
      allOFF();
      setDevice(AC,1);
    }

    else if(cmd=="PARTY MODE"){
      setDevice(LIGHT,1);
      setDevice(AC,1);
      setDevice(TV,1);
    }

    else if(cmd=="ECO MODE"){
      allOFF();
      setDevice(AC,1);
      startTimer(AC,600000);
    }

    else if(cmd=="AWAY MODE"){
      allOFF();
    }

    // ===== TIMER COMMANDS =====
    else if(cmd=="MOTOR 5 MINUTES"){ setDevice(MOTOR,1); startTimer(MOTOR,300000); }
    else if(cmd=="TV 10 MINUTES"){ setDevice(TV,1); startTimer(TV,600000); }
  }
}