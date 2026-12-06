// Vibration + Servo
#include <Servo.h>  
const int button_pin = 2;
#define MOTOR_PIN 9  // 使用 PWM 腳位 rope gate
#define MOTOR2_PIN 10 
#define MOTOR3_PIN 11 //continuous rotuation
const int Vibrate_pin = 8;
Servo myservo;
Servo servo2;
Servo servo3;

void setup() {
  Serial.begin(9600);
  pinMode(button_pin, INPUT_PULLUP);  // 啟用內建上拉電阻
  pinMode(Vibrate_pin, OUTPUT);  
  myservo.attach(MOTOR_PIN);
  servo2.attach(MOTOR2_PIN);
  myservo.write(90);
  servo2.write(0);
  myservo.detach();
  servo2.detach();
  servo3.attach(MOTOR3_PIN);
  servo3.write(90);
  servo3.detach();
}

void loop() {
  int button_state = digitalRead(button_pin);
  delay(50);  // 消除彈跳
  button_state = digitalRead(button_pin);  // 再次讀取，確保穩定
 
  if (button_state == LOW) {  // 按鈕按下時 LOW*/
    // **motor1 先轉動**
    myservo.attach(MOTOR_PIN);  // rope gate (motor1)
    myservo.write(180);
    delay(500);
    myservo.detach();  

    // **motor2 和 motor3 同時開始**
    servo3.attach(MOTOR3_PIN);
    servo2.attach(MOTOR2_PIN);

    servo3.write(120);  // 讓 motor3 旋轉
    servo2.write(90);   // 打開 motor2（閘門）
    Serial.println("The switch: ON");
    Serial.println("Vibrating...");
    analogWrite(Vibrate_pin, 150);
    delay(15000);
    
    // **motor3 停止，motor2 仍然開著**
    servo3.write(75);
    delay(5000);
    servo3.write(90);
    delay(5000);

    // **釋放伺服馬達**
    servo2.detach();
    servo3.detach();
    digitalWrite(Vibrate_pin, LOW);
  }
  else {
    servo3.attach(MOTOR3_PIN);
    servo3.write(90);
    servo3.detach();

    myservo.attach(MOTOR_PIN);
    myservo.write(90);
    delay(250);
    myservo.detach();
    
    servo2.attach(MOTOR2_PIN);
    servo2.write(0);
    delay(500);
    servo2.detach();

    Serial.println("The switch: OFF");
    delay(250);
    digitalWrite(Vibrate_pin, LOW);
    Serial.println("Vibrate OFF");
  }
}
