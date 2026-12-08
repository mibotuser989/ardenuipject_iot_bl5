int trig = 9;
int echo = 10;
long timeInMicro;
long distanceInCm;
void initSieuam() {
  // put your setup code here, to run once:
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);
}

long readKhoangCach() {
  // put your main code here, to run repeatedly:
    digitalWrite(trig, LOW) ;
    delayMicroseconds(2);
    digitalWrite(trig, HIGH);
    delayMicroseconds(10);
    digitalWrite(trig,LOW);
    timeInMicro= pulseIn(echo, HIGH);
    distanceInCm = timeInMicro/29/2; //lấy v là 0.034 cm/us
    Serial.print("khoang cach ");
    Serial.println(distanceInCm);
    Serial.print("Thoi gian xung ");
    Serial.println(timeInMicro);
    return distanceInCm;  
}