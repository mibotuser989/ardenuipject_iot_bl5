const int mq135Pin = A0; 

void initKhoi() {
  pinMode(mq135Pin, INPUT);
} 
int readKhoi() {
  int giaTriKhoi = analogRead(mq135Pin); 

  Serial.print("Nong do khoi: ");
  Serial.println(giaTriKhoi);
  return giaTriKhoi;
}