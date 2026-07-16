#ifndef LYRICLOADER_H
#define LYRICLOADER_H

#include <QString>
#include <QList>
#include <QtGlobal>

// 歌词行：时间戳 + 文本
struct LyricLine {
    qint64 timeMs;   // 毫秒
    QString text;
};

// 解析 LRC 歌词文件，返回歌词行列表
// 如果文件不存在或解析失败，返回空列表
QList<LyricLine> parseLrcFile(const QString &mediaPath);

#endif // LYRICLOADER_H
