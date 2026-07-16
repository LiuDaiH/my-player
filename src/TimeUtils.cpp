#include "TimeUtils.h"

QString formatTime(qint64 time){
    int sec = time/1000;
    int min = sec/60;
    sec %= 60;
    return QString("%1:%2")
        .arg(min,2,10,QChar('0')).arg(sec,2,10,QChar('0'));
}
