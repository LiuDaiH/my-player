#include "LyricLoader.h"
#include <QFile>
#include <QFileInfo>
#include <QTextStream>
#include <QRegularExpression>

QList<LyricLine> parseLrcFile(const QString &mediaPath){
    QList<LyricLine> lyrics;

    // 找同名 .lrc 文件（song.mp3 → song.lrc）
    QFileInfo fi(mediaPath);
    QString lrcPath = fi.absolutePath() + "/" + fi.completeBaseName() + ".lrc";
    QFile file(lrcPath);
    if(!file.open(QIODevice::ReadOnly | QIODevice::Text)){
        return lyrics;  // 文件不存在，返回空列表
    }

    // 正则匹配 [mm:ss.xx]歌词文本
    QRegularExpression rx("\\[(\\d+):(\\d+)\\.(\\d+)\\](.*)");
    QTextStream in(&file);
    in.setCodec("UTF-8");

    while(!in.atEnd()){
        QString line = in.readLine();
        QRegularExpressionMatch match = rx.match(line);
        if(match.hasMatch()){
            int min = match.captured(1).toInt();
            int sec = match.captured(2).toInt();
            QString msStr = match.captured(3);
            int ms;
            if(msStr.length() == 2) ms = msStr.toInt() * 10;
            else                    ms = msStr.toInt();

            qint64 totalMs = min * 60000 + sec * 1000 + ms;//转化
            QString text = match.captured(4).trimmed();
            lyrics.append({totalMs, text});
        }
    }
    file.close();
    return lyrics;
}
