#define TRIGGER_PIN 2
#define ECHO_PIN    3
#define RELE_PIN    13

#define MAX_DISTANCE_CM 200 
#define DETECTION_LIMIT 80    

bool objetoDetectado = false;

void setup() {
  pinMode(TRIGGER_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(RELE_PIN, OUTPUT); 

  digitalWrite(RELE_PIN, HIGH); 
  Serial.begin(9600);

  delay(135000);
}

void loop() {
  delay(50);
  unsigned int distancia = medirDistanciaCM();

  if (distancia > 0 && distancia <= DETECTION_LIMIT && !objetoDetectado) {
    objetoDetectado = true;
    digitalWrite(RELE_PIN, LOW);  
    delay(300000);    
    digitalWrite(RELE_PIN, HIGH); 
  }

  if (distancia > DETECTION_LIMIT) {
    objetoDetectado = false;
  }
}

unsigned int medirDistanciaCM() {
  digitalWrite(TRIGGER_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIGGER_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIGGER_PIN, LOW);

  unsigned long duracao = pulseIn(ECHO_PIN, HIGH, MAX_DISTANCE_CM * 58UL * 2);

  if (duracao == 0) return 0;

  return duracao / 58;
}