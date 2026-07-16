#include "ThemeManager.h"
#include <QApplication>

// 1. 构造函数定义：接收一个 QPushButton 类型的指针参数 themeBtn
ThemeManager::ThemeManager(QPushButton *themeBtn) // 2. 冒号后面是初始化列表
    : btn(themeBtn)// 初始化成员变量 btn 为 themeBtn
{
    // 启动时立即应用当前模式的主题样式，避免启动后一片空白
    if(darkMode) applyDark();
    else         applyLight();
}

void ThemeManager::toggle(){
    darkMode = !darkMode;
    if(darkMode) applyDark();
    else         applyLight();
}

void ThemeManager::applyDark(){
    btn->setText("☀️ 明亮");
    qApp->setStyleSheet(R"(
        QMainWindow, QWidget { background-color: #1e1e2e; color: #cdd6f4; }
        QTableView { background-color: #1e1e2e; color: #cdd1de;
                     gridline-color: #45475a; selection-background-color: #89b4fa; }
        QHeaderView::section { background-color: #313244; color: #cdd6f4;
                               border: 1px solid #45475a; padding: 4px; }
        QPushButton { background-color: #3e324e; color: #a6b6ea;
                      border: 1px solid #45475a; border-radius: 4px; padding: 5px 12px; }
        QPushButton:hover { background-color: #45475a; }
        QSlider::groove:horizontal { background: #45475a; height: 4px; border-radius: 2px; }
        QSlider::handle:horizontal { background: #89b4fa; width: 12px; height: 12px;
                                     margin: -5px 0; border-radius: 6px; }
        QMenu { background-color: #313244; color: #cdd6f4; border: 1px solid #45475a; }
        QMenu::item:selected { background-color: #45475a; }
    )");
}

void ThemeManager::applyLight(){
    btn->setText("🌙 暗黑");
    qApp->setStyleSheet(R"(
        QMainWindow, QWidget { background-color: #fffaf5; color: #3d2c28; }
        QTableView { background-color: #fffaf5; color: #3d2c28;
                     gridline-color: #f0dcd0; selection-background-color: #f28b64; }
        QHeaderView::section { background-color: #fdf0e8; color: #3d2c28;
                               border: 1px solid #f0dcd0; padding: 4px; }
        QPushButton { background-color: #fde1d2; color: #8a3f24;
                      border: 1px solid #f0dcd0; border-radius: 4px; padding: 5px 12px; }
        QPushButton:hover { background-color: #f9cbb5; }
        QSlider::groove:horizontal { background: #f0dcd0; height: 4px; border-radius: 2px; }
        QSlider::handle:horizontal { background: #f28b64; width: 12px; height: 12px;
                                     margin: -5px 0; border-radius: 6px; }
        QMenu { background-color: #fffaf5; color: #3d2c28; border: 1px solid #f0dcd0; }
        QMenu::item:selected { background-color: #fde1d2; }

        QLineEdit { background-color: #ffffff; color: #3d2c28;
                    border: 1px solid #f0dcd0; border-radius: 4px; padding: 5px 8px; }
        QLineEdit:focus { border: 1px solid #f28b64; }

        QComboBox { background-color: #ffffff; color: #3d2c28;
                    border: 1px solid #f0dcd0; border-radius: 4px; padding: 5px 8px; }
        QComboBox:hover { border: 1px solid #f28b64; }
        QComboBox::drop-down { border: none; width: 20px; }
        QComboBox QAbstractItemView { background-color: #fffaf5; color: #3d2c28;
                                      border: 1px solid #f0dcd0; selection-background-color: #fde1d2; }

        QScrollBar:vertical { background-color: #fffaf5; width: 10px; margin: 0px; border: none; }
        QScrollBar::handle:vertical { background-color: #f0dcd0; min-height: 30px; border-radius: 5px; }
        QScrollBar::handle:vertical:hover { background-color: #f28b64; }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0px; }
        QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical { background: none; }

        QScrollBar:horizontal { background-color: #fffaf5; height: 10px; margin: 0px; border: none; }
        QScrollBar::handle:horizontal { background-color: #f0dcd0; min-width: 30px; border-radius: 5px; }
        QScrollBar::handle:horizontal:hover { background-color: #f28b64; }
        QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal { width: 0px; }
        QScrollBar::add-page:horizontal, QScrollBar::sub-page:horizontal { background: none; }

        QCheckBox { color: #3d2c28; spacing: 6px; }
        QCheckBox::indicator { width: 16px; height: 16px; border: 1px solid #f0dcd0; border-radius: 3px; background-color: #ffffff; }
        QCheckBox::indicator:checked { background-color: #f28b64; border: 1px solid #f28b64; }
    )");
}
