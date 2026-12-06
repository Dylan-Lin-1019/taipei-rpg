#ifndef STORAGE_H
#define STORAGE_H

#include <string>
using namespace std;

// 存檔位置的小工具。
// 在電腦上：存檔就是目前資料夾的 savegame.txt。
// 在網頁上：瀏覽器沒有一般的檔案系統，所以存到瀏覽器的 IndexedDB（重新整理也不會不見）。
void storageInit();             // 程式一開始呼叫一次
string storageSavePath();       // 存檔檔名
void storageAfterSave();        // 存檔後呼叫（網頁版會把檔案同步到瀏覽器）

#endif
