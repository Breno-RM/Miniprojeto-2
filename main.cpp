#define D1 13
#define D2 12
#define D3 11
#define D4 10
#define BA 9
#define BB 8
#define BC 7
#define BD 6
#define BE 5
#define BF 4
#define BG 3
///////////////
#define pinPiezo 2
#define DO 1
#define RE 2
#define MI 3
#define FA 4
#define SO 5
#define LA 6
#define SI 7
#define DOM 8
#define REM 9
#define MIM 10
#define FAM 11
#define SOM 12
#define LAM 13
#define SIM 14
///////////////

class Att
{
  private:
    int pinSensor;
  	int reading;
  	int stableState;
    int lastReading;
  	unsigned long lastDebounceTime;
    unsigned long debounceDelay;
  
    bool state;
  	
  public:
  	Att(int);
  
  	void begin();
  	bool debounceToggle();
    int getLastReading();
};

Att::Att(int btnPin)
{
  pinSensor = btnPin;
  stableState = HIGH;
  lastReading = HIGH;
  lastDebounceTime = 0;
  debounceDelay = 0;
  state = false;
  
}

void Att::begin()
{
  pinMode(pinSensor, INPUT_PULLUP);
}

bool Att::debounceToggle()
{
  reading = digitalRead(pinSensor);

  if (reading != lastReading)
  {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) >= debounceDelay)
  {
    if (reading != stableState)
    {
      stableState = reading;
      
      if (stableState == LOW)
      {
        state = !state;
      }
    }
  }
  
  lastReading = reading;
  return state;
}

int un, de, ce, mi, count = 0;
int ciclo = 0;
uint8_t dnum, show = 0;
uint8_t numeros[] = {0x3F, 0X06, 0X5B, 0X4F, 0X66, 0X6D, 0X7D, 0X07, 0X7F, 0X6F};

bool toggle;
bool played = false;
int stopedTime, initTime;

int music[] = {SO,SO,LA,SO,DOM,SI,
               SO,SO,LA,SO,REM,DOM,DOM,MIM,
               MIM,SOM,MIM,DOM,SI,LA,
               FAM,FAM,MIM,DOM,REM,DOM,DOM};
int sizeMusic = sizeof(music)/sizeof(music[0]);

void nota(int);
void winner();
void loser();
void bu();

Att a(A5);

void setup() {
  Serial.begin(9600);
  
  pinMode(pinPiezo, OUTPUT);
  
  pinMode(BA, OUTPUT);
  pinMode(BB, OUTPUT);
  pinMode(BC, OUTPUT);
  pinMode(BD, OUTPUT);
  pinMode(BE, OUTPUT);
  pinMode(BF, OUTPUT);
  pinMode(BG, OUTPUT);
  
  pinMode(D1, OUTPUT);
  pinMode(D2, OUTPUT);
  pinMode(D3, OUTPUT);
  pinMode(D4, OUTPUT);
  
  pinMode(A5,INPUT_PULLUP);
  a.begin();
}

void loop() {
  bu();
}

void bu(){
  toggle = a.debounceToggle(); 
  if (!toggle) {     
    initTime = millis();
    stopedTime = count;  
    
    if (stopedTime > 0 && count <= 200 && count >=0 && !played) {
      winner();
      played = true;
    } else if (count > 0 && !played) {
      loser();
      played = true;
    }
  }else if (toggle) {
    count = (millis() - initTime);
    played = false;
  }
  
  //Serial.println(count);
  
  un = count % 10;
  de = (count / 10) % 10;
  ce = (count / 100) % 10;
  mi = (count / 1000) % 10;
  
  switch (dnum) {
    case 0:
      digitalWrite(D1, 1);
      digitalWrite(D2, 0);
      digitalWrite(D3, 0);
      digitalWrite(D4, 0);
      show = numeros[un];
      dnum = 1;
      break;
    case 1:
      digitalWrite(D1, 0);
      digitalWrite(D2, 1);
      digitalWrite(D3, 0);
      digitalWrite(D4, 0);
      show = numeros[de];
      dnum = 2;
      break;
    case 2:
      digitalWrite(D1, 0);
      digitalWrite(D2, 0);
      digitalWrite(D3, 1);
      digitalWrite(D4, 0);
      show = numeros[ce];
      dnum = 3;
      break;
    case 3:
      digitalWrite(D1, 0);
      digitalWrite(D2, 0);
      digitalWrite(D3, 0);
      digitalWrite(D4, 1);
      show = numeros[mi];
      dnum = 0;
      break;
  }
  
  digitalWrite(BA, show & 0b00000001);
  digitalWrite(BB, show & 0b00000010);
  digitalWrite(BC, show & 0b00000100);
  digitalWrite(BD, show & 0b00001000);
  digitalWrite(BE, show & 0b00010000);
  digitalWrite(BF, show & 0b00100000);
  digitalWrite(BG, show & 0b01000000);
  
}

void nota(int n = 0) {
  tone(pinPiezo, 162 + ((n-1)*32), 350);
  delay(400);
}

void winner() {
  for (int i = 0; i < sizeMusic; i++) nota(music[i]);
}

void loser() {
  nota(RE);
  nota(DO);
}
