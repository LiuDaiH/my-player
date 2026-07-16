#ifndef THEMEMANAGER_H
#define THEMEMANAGER_H

#include <QPushButton>

class ThemeManager {
public:
    ThemeManager(QPushButton *themeBtn);

    // 切换暗黑/明亮主题
    void toggle();

    // 当前是否为暗黑模式
    bool isDarkMode() const { return darkMode; }//全域可见

private:
    void applyDark();
    void applyLight();

    QPushButton *btn;
    bool darkMode = true;
};

#endif // THEMEMANAGER_H
