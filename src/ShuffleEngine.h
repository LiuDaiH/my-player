#ifndef SHUFFLEENGINE_H
#define SHUFFLEENGINE_H

#include <QList>

// Fisher-Yates 洗牌算法：生成公平的随机播放顺序
class ShuffleEngine {
public:
    ShuffleEngine();

    // 为 count 首歌生成洗牌顺序
    void generate(int count);

    // 获取当前指向的行号
    int current() const { return order.isEmpty() ? -1 : order[cursor]; }

    // 前进到下一首
    void next();

    // 后退到上一首
    void prev();

    // 指针是否已越界（需要重新生成）
    bool isExhausted() const { return cursor >= order.size(); }

private:
    QList<int> order;   // 洗牌后的行号列表
    int cursor = -1;    // 当前指针
};

#endif // SHUFFLEENGINE_H
