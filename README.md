# AMB82-MINI 超音波測距

使用 AMB82-MINI 與 RCWL-9610A 超音波模組測量距離，透過 Serial Monitor 或電腦瀏覽器顯示結果。這是獨立專案，與其他攝影機專案無關。

## 檔案

- `Ultrasonic_Test/Ultrasonic_Test.ino`：Arduino 測距程式。
- `distance_view.html`：透過 USB 序列埠顯示即時距離的網頁。
- `records/`：測試紀錄與原始 Serial 數據。
- `AI_USE_LOG.md`：AI 協助開發及驗證紀錄。
- `VIDEO_SCRIPT.md`：展示影片腳本。

## 材料與接線

需要 AMB82-MINI、RCWL-9610A 模組、USB 資料線、杜邦線、尺與平整目標。使用 GPIO 模式，斷電後核對模組的模式焊橋及接線：

| 感測器 | AMB82-MINI |
|---|---|
| VCC | VDD33（約 3.3 V） |
| GND | GND |
| Trig | Arduino GPIO 2 / PF_7 |
| Echo | Arduino GPIO 1 / PF_6 |

同型模組資料列出 3.3–5 V 供電，但不代表所有 HC-SR04 變體都相容。使用前須確認實際模組模式及 Echo 高電位和峰值符合開發板輸入規格；未確認前不要連接 Echo 至 GPIO。

## 安裝與執行

1. 在 Arduino IDE 2.x 安裝 AmebaPro2 開發板套件。本次使用 `4.0.9-build20250805`，FQBN 為 `realtek:AmebaPro2:Ameba_AMB82-MINI`。
2. 開啟 `Ultrasonic_Test/Ultrasonic_Test.ino`，選擇 AMB82-MINI 與實際 COM 埠；本機測試使用 COM3。
3. 確認硬體安全後編譯、上傳。若需要手動進入下載模式，按住 UART DOWNLOAD／BURN，按一下 RESET，再放開 DOWNLOAD。上傳會取代板上既有韌體。
4. 上傳後按 RESET，開啟 Serial Monitor 並設定 **115200 baud**。無需安裝額外函式庫。

若使用 Arduino CLI 與此 SDK，需注意上傳工具可能讀取 SDK 共用映像；先重新編譯本專案再上傳，並以 Serial 實際輸出確認執行的程式。避免中間編譯其他 Ameba 專案。

## 網頁顯示

關閉 Serial Monitor，用電腦版 Chrome 或 Edge 開啟 `distance_view.html`，按「連接感測器」並選擇 COM 埠。網頁使用 Web Serial 讀取 115200 baud 資料，不需要重新燒錄。若一直等待，請確認開發板執行的是本程式並按 RESET。序列埠不能同時由網頁與 Serial Monitor 占用；若瀏覽器限制本機檔案，請使用 localhost。瀏覽器端連線尚待實機確認。

## 輸出與測試

程式約每 250 ms 觸發一次，以 12 μs 脈衝啟動測量，並使用 `pulseIn` 的 40 ms 逾時。Serial 格式為 `millis_ms,echo_us,distance_cm,status`；距離按 343 m/s 計算。逾時以 `NO_ECHO_TIMEOUT` 顯示，距離留空；超出 2–400 cm 顯示 `OUT_OF_RANGE`。`OK` 表示讀值在程式範圍內，不保證準確。

| 尺量距離 | 平均讀值 | 平均誤差（讀值減尺量） |
|---:|---:|---:|
| 20 cm | 22.26 cm | +2.26 cm |
| 50 cm | 46.14 cm | −3.86 cm |
| 100 cm | 81.73 cm | −18.27 cm |

100 cm 是第一次全部 21 筆的平均，範圍 44.68–167.83 cm，讀值波動大且尚未重測；角度／材質干擾及無回波測試尚未完成。原始資料詳見 `records/`。

## 參考資料

- [Realtek AMB82-MINI 入門與腳位表](https://github.com/Ameba-AIoT/ameba-arduino-doc/blob/main/source/ameba_pro2/amb82-mini/Getting_Started/Getting%20Started%20with%20Ameba.rst)
- [HC-SR04／RCWL-9610A 同型模組資料](https://littlebirdelectronics.com.au/rails/active_storage/blobs/proxy/BAh7BkkiC19yYWlscwY6BkVUewdJIglkYXRhBjsAVGkCe%2FRJIghwdXIGOwBUSSIMYmxvYl9pZAY7AEY%3D--8e49c06ba7ad576375bddcdfea8358135059e860/Ultrasonic_Ranging_Module_HC-SR04-R__SEN-28798.pdf)
- [RCWL-9610 晶片資料（翻譯版）](https://www.mikrocontroller.net/attachment/618319/RCWL-9610-V3.0.pdf)
