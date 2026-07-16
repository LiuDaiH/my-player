// MainWindow.h
#include <QMainWindow>
#include<QLabel>
#include<QPushButton>
#include<QSlider>
#include<QTableView>
#include<QStandardItemModel>
#include<QMediaPlayer>
#include<QVBoxLayout>
#include<QHBoxLayout>
#include<QSystemTrayIcon>//系统托盘图标
#include<QMenu>//菜单
#include<QAction>//菜单项
#include<QIcon>//图标
#include<QList>//歌词列表
#include "LyricLoader.h"
#include "ThemeManager.h"

class ShuffleEngine;

class MainWindow : public QMainWindow {
    Q_OBJECT//信号槽槽，用于信号槽机制
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    enum PlayMode{ListLoop,SingleLoop,RandomPlay};

private slots:
    void onOpenFile();
    void onPlayPause();
    void onPositionChanged(qint64 position);   // 播放位置变了 → 更新进度条和时间
    void onDurationChanged(qint64 duration);   // 歌曲总时长变了 → 设置进度条范围
    void onMuteClicked();
    void onTableDoubleClicked(const QModelIndex &index);  // 双击表格
    void onPrevClicked();   // 上一首
    void onNextClicked();   // 下一首
    void onMediaStateChanged(QMediaPlayer::State state);
    void onOpenFolder();
    void onDeleteClicked();
    void savePlaylist();
    void loadPlaylist();
    void onModeClicked();
    void onMetaDataChanged();
    void onStopClicked();
    void onTrayActivated(QSystemTrayIcon::ActivationReason reason);//右键还是左键呢？
    void onThemeClicked();

protected:
    void closeEvent(QCloseEvent *event) override;


private:
    void setupUI();
    void setupCentralWidget();
    void setupTopArea();
    void setupTableArea();
    void setupControlArea();
    void setupSystemTray();
    void addTrack(const QString &path);
    PlayMode playMode = ListLoop;
    int currentRow = -1;   // 当前播放的行号，-1 表示还没播
    void playAt(int row);   // 播放列表中第 row 行的歌曲
    void updateCover(const QString &mediaPath);
    bool userStopped = false;   // 用户是否手动停止了播放
    bool switchingMedia = false;   // ← 加这行，标记正在切歌

    ThemeManager *themeManager;
    ShuffleEngine *shuffleEngine;

    QSystemTrayIcon *trayIcon;
    QMenu *trayMenu;

    QPushButton *modeBtn;
    // ── 布局容器 ──
    QVBoxLayout *mainLayout;
    QWidget *central;   // setCentralWidget 用的那个
    QWidget *top;
    QWidget *bottom;

    // ── 顶部信息区 ──
    QHBoxLayout *topLay;
    QLabel  *coverLabel;      // 封面 180×180
    QLabel  *titleLabel;      // 歌名，大字
    QLabel  *artistLabel;     // 艺术家
    QLabel  *lyricLabel;      // 歌词显示

    // ── 中间播放列表 ──
    QTableView *table;
    QStandardItemModel *playlistModel;

    // ── 底部控制栏 ──
    QHBoxLayout *bottomLay;
    QPushButton *prevBtn;       // 上一曲
    QPushButton *playBtn;       // 播放/暂停
    QPushButton *nextBtn;       // 下一曲
    QSlider     *progressSlider; // 进度条
    QLabel      *timeLabel;     // 时间显示
    QLabel      *volumeIcon;    // 音量图标
    QSlider     *volumeSlider;  // 音量条
    QPushButton *muteBtn;       // 静音
    QPushButton *openBtn;//文件打开按钮
    QPushButton *openFolderBtn;//文件夹打开按钮
    QPushButton *deleteBtn;//删除wenjian按钮
    QPushButton *stopBtn;//停止播放按钮
    QPushButton *themeBtn;//主题按钮

    // ── 歌词 ──
    QList<LyricLine> lyrics;        // 解析后的歌词列表
    int currentLyricIndex = -1;     // 当前显示的歌词行号
    void loadLyrics(const QString &mediaPath);  // 加载并解析LRC文件

    // ── 播放器核心 ──
    QMediaPlayer *player;  
};
