int DS = 2;  //貨物DIN
int DT = 3;  //出發CS
int SH = 4;  //上貨CLK
int NDS = 5;    //貨物(Data pin)
int STCP = 6;  //出發(Latch pin)
int SHCP = 7;  //上貨(Clock pin)
int vrx = A0;
int vry = A1;
int sw = A2;
int button = 12;  // 按鍵的接腳
int x, y;
bool bpd = false;
int lon = 2;
int dir = 1;
int score = 0;
int applea;
int appleb;
int snakex[64]={0,0,0};
int snakey[64]={0,1,2};
bool data[8][8] = {
  { 0, 0, 0, 0, 0, 0, 0, 0 }, /*第1行數值*/
  { 0, 0, 0, 0, 0, 0, 0, 0 }, /*第2行數值*/
  { 0, 0, 0, 0, 0, 0, 0, 0 }, /*第3行數值*/
  { 0, 0, 0, 0, 0, 0, 0, 0 }, /*第4行數值*/
  { 0, 0, 0, 0, 0, 0, 0, 0 }, /*第5行數值*/
  { 0, 0, 0, 0, 0, 0, 0, 0 }, /*第6行數值*/
  { 0, 0, 0, 0, 0, 0, 0, 0 }, /*第7行數值*/
  { 0, 0, 0, 0, 0, 0, 0, 0 }  /*第8行數值*/
};
int digital[10][8] = {
  //a, b, c, d, e, f, g, p
  { 1, 1, 1, 1, 1, 1, 0, 0 },  //0
  { 0, 1, 1, 0, 0, 0, 0, 0 },  //1
  { 1, 1, 0, 1, 1, 0, 1, 0 },  //2
  { 1, 1, 1, 1, 0, 0, 1, 0 },  //3
  { 0, 1, 1, 0, 0, 1, 1, 0 },  //4
  { 1, 0, 1, 1, 0, 1, 1, 0 },  //5
  { 1, 0, 1, 1, 1, 1, 1, 0 },  //6
  { 1, 1, 1, 0, 0, 0, 0, 0 },  //7
  { 1, 1, 1, 1, 1, 1, 1, 0 },  //8
  { 1, 1, 1, 1, 0, 1, 1, 0 },  //9
};                             //0~9
int show(){       //將顯示數字的程式封裝在show函數裡
  score = lon-2;
  if(score>9){score=0;}
  digitalWrite(STCP, LOW);
    for (int i = 0; i < 8; i++) {
      digitalWrite(SHCP, LOW);
      digitalWrite(NDS, digital[score][i]);
      digitalWrite(SHCP, HIGH);
    }
  digitalWrite(STCP, HIGH);
}
void setup() {
  pinMode(DS, OUTPUT);
  pinMode(DT, OUTPUT);
  pinMode(SH, OUTPUT);
  pinMode(NDS, OUTPUT);
  pinMode(STCP, OUTPUT);
  pinMode(SHCP, OUTPUT);
  Serial.begin(9600);
  pinMode(button, INPUT);  //設定按鈕的接腳為輸入，因為我們要讀取它的狀態
  Init_max7219();
  data[snakex[0]][snakey[0]]=1;
  data[snakex[1]][snakey[1]]=1;
  apple();
  max7219();
}
bool pressed = false;  // 按鍵的狀態
void apple() {
  applea = random(0, 8);
  appleb = random(0, 8);
  while (data[applea][appleb] == 1) {  // 隨機生成蘋果的位置，確保不在蛇身上
    applea = random(0, 8);
    appleb = random(0, 8);
  }
  data[applea][appleb] = 1;  //顯示蘋果
}

void loop() {
  x = analogRead(vrx);
  y = analogRead(vry);
  Serial.print("VRx = ");
  Serial.print(x);
  Serial.print(", VRy = ");
  Serial.print(y);
  Serial.print(", SW = ");
  Serial.println(sw);
  dir = newDirection(x, y);
  if (snakex[lon] == applea && snakey[lon] == appleb) {// 檢查蛇頭是否吃到蘋果
    snakex[lon+1]=snakex[lon];
    snakey[lon+1]=snakey[lon];
    lon++;    // 蛇長度增加
    apple();  // 生成新的蘋果
  }
  move();
  max7219();
  int buttonRead = digitalRead(button);
  if (buttonRead == HIGH && !bpd){  //只有按下的那一瞬間會觸發
    bpd = true;   //true代表按過了
    while(1){
      delay(1000);
      Serial.println("按我幹嘛拉=_=");
      if(digitalRead(button) == HIGH){break;}
    }
  }
  else if(buttonRead == LOW && bpd){ //手鬆開時才觸發
    bpd = false;     //重設
  }
  show();
  delay(200);
}
int newDirection(int x, int y) {
  int newDir = dir;
  if (x > 900 && dir != 3) {
    newDir = 1;  // 往前
  } else if (x < 200 && dir != 1) {
    newDir = 3;  // 往後
  }

  if (y > 900 && dir != 4) {
    newDir = 2;  // 往右
  } else if (y < 200 && dir != 2) {
    newDir = 4;  // 往左
  }

  return newDir;
}
void move() {
  data[snakex[0]][snakey[0]] = 0;
  for (int i = 0; i < lon; i++) {
    snakex[i] = snakex[i + 1];
  }
  for (int i = 0; i < lon; i++) {
    snakey[i] = snakey[i + 1];
  }
  if (dir == 1) {
    snakey[lon] = (snakey[lon] + 1) % 8;
  }
  if (dir == 2) {
    snakex[lon] = (snakex[lon] + 1) % 8;
  }
  if (dir == 3) {
    snakey[lon] = (snakey[lon] + 7) % 8;
  }
  if (dir == 4) {
    snakex[lon] = (snakex[lon] + 7) % 8;
  }
  data[snakex[lon]][snakey[lon]] = 1;
}
void max7219() {
  bool address[8][8] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 }, /*第1行地址*/
    { 0, 0, 0, 0, 0, 0, 1, 0 }, /*第2行地址*/
    { 0, 0, 0, 0, 0, 0, 1, 1 }, /*第3行地址*/
    { 0, 0, 0, 0, 0, 1, 0, 0 }, /*第4行地址*/
    { 0, 0, 0, 0, 0, 1, 0, 1 }, /*第5行地址*/
    { 0, 0, 0, 0, 0, 1, 1, 0 }, /*第6行地址*/
    { 0, 0, 0, 0, 0, 1, 1, 1 }, /*第7行地址*/
    { 0, 0, 0, 0, 1, 0, 0, 0 }  /*第8行地址*/
  };
  for (int i = 0; i < 8; i++) {
    digitalWrite(DT, LOW);  //貨車開門
    for (int j = 0; j < 8; j++) {
      digitalWrite(SH, LOW);  //活塞收回
      digitalWrite(DS, address[i][j]);
      digitalWrite(SH, HIGH);  //活塞推出
    }
    for (int j = 0; j < 8; j++) {
      digitalWrite(SH, LOW);  //活塞收回
      digitalWrite(DS, data[i][j]);
      digitalWrite(SH, HIGH);  //活塞推出
    }
    digitalWrite(DT, HIGH);  //貨車出發
  }
}
void Init_max7219() {
  bool set_address[5][8] = {
    //初始設定
    { 0, 0, 0, 0, 1, 1, 0, 0 }, /*開啟或關閉顯示器模組*/
    { 0, 0, 0, 0, 1, 0, 0, 1 }, /*選用原始碼或解碼模式*/
    { 0, 0, 0, 0, 1, 1, 1, 1 }, /*開啟或關閉測試模式*/
    { 0, 0, 0, 0, 1, 0, 1, 0 }, /*亮度0~15*/
    { 0, 0, 0, 0, 1, 0, 1, 1 }, /*行數限制0~7*/
  };
  bool set_data[5][8] = {
    //初始設定
    { 0, 0, 0, 0, 0, 0, 0, 1 }, /*開啟(1)或關閉(0)顯示器模組*/
    { 0, 0, 0, 0, 0, 0, 0, 0 }, /*原始碼(0)解碼(1)模式*/
    { 0, 0, 0, 0, 0, 0, 0, 0 }, /*開啟(1)關閉(0)測試模式*/
    { 0, 0, 0, 0, 0, 0, 0, 0 }, /*設置初始亮度0*/
    { 0, 0, 0, 0, 0, 1, 1, 1 }, /*8行LED全用*/
  };
  for (int i = 0; i < 5; i++) {
    digitalWrite(DT, LOW);  //貨車開門
    for (int j = 0; j < 8; j++) {
      digitalWrite(SH, LOW);  //活塞收回
      digitalWrite(DS, set_address[i][j]);
      digitalWrite(SH, HIGH);  //活塞推出
    }
    for (int j = 0; j < 8; j++) {
      digitalWrite(SH, LOW);  //活塞收回
      digitalWrite(DS, set_data[i][j]);
      digitalWrite(SH, HIGH);  //活塞推出
    }
    digitalWrite(DT, HIGH);  //貨車出發
  }
}
