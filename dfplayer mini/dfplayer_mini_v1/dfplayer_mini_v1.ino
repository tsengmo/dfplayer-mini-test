#include <Arduino.h>
#include <DFPlayerMini_Fast.h>

// 使用 ESP32 的 Serial2 (UART2)
HardwareSerial myHardwareSerial(2);
DFPlayerMini_Fast myDFPlayer;

void setup() {
  // 開啟電腦監控通訊埠
  Serial.begin(115200);
  
  // 初始化 ESP32 Serial2 (RX2=16, TX2=17)
  myHardwareSerial.begin(9600, SERIAL_8N1, 16, 17);

  Serial.println(F("正在初始化 DFPlayer..."));
  
  // 檢查 DFPlayer 是否正常回應
  if (!myDFPlayer.begin(myHardwareSerial)) {
    Serial.println(F("無法連接 DFPlayer，請檢查："));
    Serial.println(F("1. 接線是否正確 (RX/TX 有無接反)"));
    Serial.println(F("2. 記憶卡是否已插入並格式化為 FAT32"));
    while (true); // 初始化失敗，停止執行
  }
  
  Serial.println(F("DFPlayer 初始化成功！"));

  // 設定音量 (範圍: 0 ~ 30)
  myDFPlayer.volume(20);

  // 播放第一首音樂
  // 注意：音訊檔案必須放在記憶卡根目錄的 "mp3" 資料夾內，檔名如 "0001.mp3"
  myDFPlayer.play(1);
}

void loop() {
  // 每隔 5 秒自動切換下一首
  delay(5000);
  Serial.println(F("播放下一首..."));
  
  // 修正：將 myDFPlayer.next() 改為 myDFPlayer.playNext()
  myDFPlayer.playNext();
}
