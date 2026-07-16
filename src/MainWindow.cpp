#include "MainWindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTableView>
#include <QPushButton>
#include <QSlider>
#include <QLabel>
#include <QWidget>
#include <QMainWindow>
#include <QMediaPlayer>
#include <QFont>

#include<QFileDialog>
#include<QUrl>
#include <QFileInfo>

#include <QList>
#include <QModelIndex>

#include<QDir>
#include<QSettings>

#include <QCloseEvent>

#include <QRandomGenerator>

#include<QImage>
#include<QPixmap>

#include<QStyle>

#include<QApplication>

#include<QFile>
#include<QTextStream>
#include<QRegularExpression>

#include <QHeaderView>
#include "TimeUtils.h"
#include "ShuffleEngine.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    player = new QMediaPlayer(this);
    setupUI();
    themeManager = new ThemeManager(themeBtn);
    shuffleEngine = new ShuffleEngine();
    setWindowIcon(QIcon("my-player/defaults/table_bg.png"));
    setWindowTitle("My Player");
    setMinimumSize(1600, 700);
}
MainWindow::~MainWindow()
{
}

// ============================================================
//  setupUI：将界面搭建拆为 5 个子步骤
// ============================================================
void MainWindow::setupUI(){
    setupCentralWidget();
    setupTopArea();
    setupTableArea();
    setupControlArea();
    setupSystemTray();
}

// ── 第0步：中央控件 ──
void MainWindow::setupCentralWidget(){
    central=new QWidget(this);
    setCentralWidget(central);
    mainLayout = new QVBoxLayout(central);
}

// ── 第1步：顶部信息区 ──
void MainWindow::setupTopArea(){
    top=new QWidget();
    topLay = new QHBoxLayout(top);

    coverLabel = new QLabel();
    coverLabel->setFixedSize(180,180);
    coverLabel->setStyleSheet("background-color: #8e6598; border-radius: 8px;");
    coverLabel->setAlignment(Qt::AlignCenter);
    coverLabel->setText("🎵");
    topLay->addWidget(coverLabel);

    QVBoxLayout *rightLayout = new QVBoxLayout();

    titleLabel = new QLabel("未知歌曲");
    titleLabel->setFont(QFont("微软雅黑", 20, QFont::Bold));
    rightLayout->addWidget(titleLabel);
    artistLabel = new QLabel("未知艺术家");
    artistLabel->setFont(QFont("微软雅黑", 12));
    rightLayout->addWidget(artistLabel);

    lyricLabel = new QLabel("暂无歌词");
    lyricLabel->setFont(QFont("微软雅黑", 16));
    lyricLabel->setWordWrap(true);
    lyricLabel->setStyleSheet("color: #c44184;");
    rightLayout->addWidget(lyricLabel);

    rightLayout->addStretch();
    topLay->addLayout(rightLayout);

    mainLayout->addWidget(top,1);
}

// ── 第2步：播放列表 ──
void MainWindow::setupTableArea(){
    playlistModel = new QStandardItemModel(0,4,this);
    playlistModel->setHorizontalHeaderLabels(QStringList() << "歌名" << "艺术家" << "专辑" << "时长");
    table = new QTableView();
    table->setModel(playlistModel);

    table->horizontalHeader()->setStretchLastSection(true);

    mainLayout->addWidget(table,2);
    loadPlaylist();
}

// ── 第3步：底部控制栏 + 信号连接 ──
void MainWindow::setupControlArea(){
    bottom=new QWidget();
    bottomLay = new QHBoxLayout(bottom);
    prevBtn = new QPushButton("上一首");
    playBtn = new QPushButton("播放/暂停");
    stopBtn = new QPushButton("停止");
    nextBtn = new QPushButton("下一首");
    progressSlider = new QSlider(Qt::Horizontal);
    timeLabel = new QLabel("00:00/00:00");
    volumeIcon = new QLabel("🔊");
    volumeSlider = new QSlider(Qt::Horizontal);
    volumeSlider->setRange(0, 100);
    volumeSlider->setValue(70);
    muteBtn = new QPushButton("静音");
    openBtn = new QPushButton("打开");
    openFolderBtn = new QPushButton("打开文件夹");
    deleteBtn = new QPushButton("删除歌曲");
    modeBtn = new QPushButton("列表循环");
    themeBtn = new QPushButton("主题");themeBtn = new QPushButton("🌙 暗黑");
    QPushButton *upBtn = new QPushButton("⬆ 上移");
    QPushButton *downBtn = new QPushButton("⬇ 下移");

    bottomLay->addWidget(prevBtn);
    bottomLay->addWidget(playBtn);
    bottomLay->addWidget(stopBtn);
    bottomLay->addWidget(nextBtn);
    bottomLay->addWidget(progressSlider);
    bottomLay->addWidget(timeLabel);
    bottomLay->addWidget(volumeIcon);
    bottomLay->addWidget(volumeSlider);
    bottomLay->addWidget(muteBtn);
    bottomLay->addWidget(openBtn);
    bottomLay->addWidget(openFolderBtn);
    bottomLay->addWidget(deleteBtn);
    bottomLay->addWidget(modeBtn);
    bottomLay->addWidget(themeBtn);
    bottomLay->addWidget(upBtn);
    bottomLay->addWidget(downBtn);

    player->setVolume(70);
    bottom->setLayout(bottomLay);
    mainLayout->addWidget(bottom,1);

    connect(openBtn, &QPushButton::clicked, this, &MainWindow::onOpenFile);
    connect(playBtn, &QPushButton::clicked, this, &MainWindow::onPlayPause);
    connect(player, &QMediaPlayer::positionChanged, this, &MainWindow::onPositionChanged);
    connect(player, &QMediaPlayer::durationChanged, this, &MainWindow::onDurationChanged);
    connect(progressSlider, &QSlider::sliderMoved, this, [this](int position){
        player->setPosition(position);
    });
    connect(volumeSlider,&QSlider::valueChanged,this,[this](int value){
        player->setVolume(value);
    });
    connect(muteBtn,&QPushButton::clicked,this, &MainWindow::onMuteClicked);
    connect(table,&QTableView::doubleClicked,this, &MainWindow::onTableDoubleClicked);
    connect(prevBtn, &QPushButton::clicked,this, &MainWindow::onPrevClicked);
    connect(nextBtn, &QPushButton::clicked,this, &MainWindow::onNextClicked);
    connect(player,&QMediaPlayer::stateChanged,this,&MainWindow::onMediaStateChanged);
    connect(openFolderBtn, &QPushButton::clicked, this, &MainWindow::onOpenFolder);
    connect(deleteBtn,&QPushButton::clicked,this,&MainWindow::onDeleteClicked);
    connect(modeBtn,&QPushButton::clicked,this,&MainWindow::onModeClicked);
    connect(player, SIGNAL(metaDataChanged()), this, SLOT(onMetaDataChanged()));
    connect(stopBtn,&QPushButton::clicked,this,&MainWindow::onStopClicked);
    connect(themeBtn,&QPushButton::clicked,this,&MainWindow::onThemeClicked);

    // ⬆ 上移
    connect(upBtn, &QPushButton::clicked, this, [this](){
        int row = table->currentIndex().row();
        if(row <= 0) return;
        for(int col = 0; col < 4; col++){
            QStandardItem *a = playlistModel->takeItem(row, col);
            QStandardItem *b = playlistModel->takeItem(row - 1, col);
            playlistModel->setItem(row, col, b);
            playlistModel->setItem(row - 1, col, a);
        }
        table->selectRow(row - 1);
        if(currentRow == row) currentRow = row - 1;
        else if(currentRow == row - 1) currentRow = row;
        savePlaylist();
        if(playMode == RandomPlay) shuffleEngine->generate(playlistModel->rowCount());
    });

    // ⬇ 下移
    connect(downBtn, &QPushButton::clicked, this, [this](){
        int row = table->currentIndex().row();
        if(row < 0 || row >= playlistModel->rowCount() - 1) return;
        for(int col = 0; col < 4; col++){//playlistModel->columnCount()更健壮
            QStandardItem *a = playlistModel->takeItem(row, col);
            QStandardItem *b = playlistModel->takeItem(row + 1, col);
            playlistModel->setItem(row, col, b);
            playlistModel->setItem(row + 1, col, a);
        }
        table->selectRow(row + 1);
        if(currentRow == row) currentRow = row + 1;
        else if(currentRow == row + 1) currentRow = row;
        savePlaylist();
        if(playMode == RandomPlay) shuffleEngine->generate(playlistModel->rowCount());
    });
}

// ── 第4步：系统托盘 ──
void MainWindow::setupSystemTray(){
    trayMenu = new QMenu(this);
    trayMenu->addAction("上一首",this,&MainWindow::onPrevClicked);
    trayMenu->addAction("播放/暂停", this, &MainWindow::onPlayPause);
    trayMenu->addAction("停止", this, &MainWindow::onStopClicked);
    trayMenu->addAction("下一首", this, &MainWindow::onNextClicked);
    trayMenu->addSeparator();
    trayMenu->addAction("退出", this, &QMainWindow::close);

    trayIcon = new QSystemTrayIcon(this);
    trayIcon->setIcon(QIcon("D:/myVScode/QT-project/music-player/defaults/table_bg.png"));
    trayIcon->setToolTip("My Player");
    trayIcon->setContextMenu(trayMenu);
    trayIcon->show();

    connect(trayIcon, &QSystemTrayIcon::activated, this, &MainWindow::onTrayActivated);
}

void MainWindow::playAt(int row){
    if(row<0||row>=playlistModel->rowCount()) return;

    QStandardItem *item = playlistModel->item(row,0);
    if(!item) return;
    QString path = item->data(Qt::UserRole).toString();
    
    currentRow = row;
    switchingMedia = true;
    
    player->setMedia(QUrl::fromLocalFile(path));
    player->play();

    titleLabel->setText(item->text());
    playBtn->setText("暂停");

    table->selectRow(row);

    updateCover(path);
    loadLyrics(path);

    trayIcon->showMessage(
        "正在播放 🎵",
        titleLabel->text(),
        QSystemTrayIcon::Information,
        700);
}


void MainWindow::loadLyrics(const QString &mediaPath){
    lyrics = parseLrcFile(mediaPath);
    currentLyricIndex = -1;
    if(lyrics.isEmpty()){
        lyricLabel->setText("暂无歌词");
    } else {
        lyricLabel->setText(lyrics[0].text);//默认显示第一行歌词
    }
}

void MainWindow::onThemeClicked()
{
    themeManager->toggle();//切换主题
}

void MainWindow::onTrayActivated(QSystemTrayIcon::ActivationReason reason){
    if(reason == QSystemTrayIcon::DoubleClick){
        if(isVisible()) hide();//如果当前可见，隐藏窗口
        else {
            show();//否则显示窗口
            raise();//将窗口提升到最前面
            activateWindow();//激活窗口
        }
    }
}
void MainWindow::addTrack(const QString &path){
    QString fileName = QFileInfo(path).fileName();
    
    QList<QStandardItem*> items;
    items << new QStandardItem(fileName)
        << new QStandardItem("未知艺术家")
        << new QStandardItem("未知专辑")
        << new QStandardItem("--:--");

    items[0]->setData(path, Qt::UserRole);

    playlistModel->appendRow(items);
    if(playMode==RandomPlay){
        shuffleEngine->generate(playlistModel->rowCount());
    }
}
void MainWindow::onOpenFile()
{
    QString path = QFileDialog::getOpenFileName(
        this,
        "选择音频文件",
        "",
        "音频文件 (*.mp3 *.wav *.flac);;所有文件 (*.*)"
        );
    if(path.isEmpty())return;

   addTrack(path);

   int row = playlistModel->rowCount()-1;
    playAt(row);
    
}
void MainWindow::onPlayPause()
{
    if (player->state() == QMediaPlayer::PlayingState) {
        player->pause();
        playBtn->setText("播放");
    } else {
        player->play();
        playBtn->setText("暂停");
    }
}
void MainWindow::onStopClicked(){
    userStopped = true;
    player->stop();
    progressSlider->setValue(0);
    timeLabel->setText("00:00/00:00");
    playBtn->setText("播放");
}
void MainWindow::onPositionChanged(qint64 position)
{
    progressSlider->setValue(static_cast<int>(position));
    timeLabel->setText(formatTime(position)+"/"+formatTime(player->duration()));

    if(lyrics.isEmpty()) return;

    int lo = 0, hi = lyrics.size() - 1;
    int result = -1;
    while(lo <= hi){
        int mid = (lo + hi) / 2;
        if(lyrics[mid].timeMs <= position){
            result = mid;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }

    if(result != currentLyricIndex && result >= 0){
        currentLyricIndex = result;
        lyricLabel->setText(lyrics[result].text);
    }
}
void MainWindow::onDurationChanged(qint64 duration)
{
    progressSlider->setRange(0, static_cast<int>(duration));
    if(duration > 0 && currentRow >= 0){
        QStandardItem *durItem = playlistModel->item(currentRow,3);
        if(!durItem) return;
        durItem->setText(formatTime(duration));
    }
}

void MainWindow::onMuteClicked()
{
    if(player->isMuted()){
        player->setMuted(false);
        muteBtn->setText("静音");
    }
    else{
        player->setMuted(true);
        muteBtn->setText("取消静音");
    }

}

void MainWindow::onTableDoubleClicked(const QModelIndex &index)
{
    playAt(index.row());
}
void MainWindow::onPrevClicked()
{
    int count = playlistModel->rowCount();
    if(count==0)return;
    switch(playMode){
    case ListLoop:
        if(currentRow<=0) currentRow=count-1;
        else currentRow--;
        playAt(currentRow);
        break;
    case SingleLoop:
        playAt(currentRow);
        break;  
    case RandomPlay:
        if(count<=1){
            playAt(currentRow);
            break;
        }
        shuffleEngine->prev();
        playAt(shuffleEngine->current());
        break;
   }
}

void MainWindow::onNextClicked()
{
    int count = playlistModel->rowCount();
    if(count==0)return;
    switch(playMode){
    case ListLoop:
        if(currentRow>=count-1) currentRow=0;
        else currentRow++;
        playAt(currentRow);
        break;
    case SingleLoop:
        playAt(currentRow);
        break;  
    case RandomPlay:
        if(count<=1){
            playAt(currentRow);
            break;
        }
        shuffleEngine->next();
        playAt(shuffleEngine->current());
        break;
   }

}
void MainWindow::onMediaStateChanged(QMediaPlayer::State state)
{
    if(userStopped){
        userStopped = false;
        return;
    }
    if(switchingMedia){
    switchingMedia = false;
    return;
    }
    int count = playlistModel->rowCount();
    if(count==0)return;
    if(state == QMediaPlayer::StoppedState)
    {
        switch(playMode){
            case ListLoop:
                playAt((currentRow + 1)%playlistModel->rowCount());
                break;
            case SingleLoop:
                playAt(currentRow);
                break;
            case RandomPlay:
                if(count<=1){
                    playAt(currentRow);
                    break;
                }
                if(shuffleEngine->isExhausted())
                    shuffleEngine->generate(count);
                playAt(shuffleEngine->current());
                shuffleEngine->next();
                break;
        }
    }
}
void MainWindow::onOpenFolder()
{
    QString dirPath = QFileDialog::getExistingDirectory(this,"选择音乐文件");
    if(dirPath.isEmpty()) return;

    QDir dir(dirPath);
    QStringList filters;
    filters<<"*.mp3"<<"*.wav"<<"*.flac";
    dir.setNameFilters(filters);
    QStringList files = dir.entryList(QDir::Files);
    for (const QString &fileName : files) {
        QString fullPath = dir.absoluteFilePath(fileName);
        addTrack(fullPath);
    }
}
void MainWindow::onDeleteClicked(){
    QList<QModelIndex> selected = table->selectionModel()->selectedRows();
    if(selected.isEmpty()) return;

    QList<int> rows;
    for (const QModelIndex &index : selected) {
        rows << index.row();
    }

    std::sort(rows.begin(), rows.end(), std::greater<int>());

    for (int row : rows) {
        playlistModel->removeRow(row);
    }
    if(playMode==RandomPlay){
        shuffleEngine->generate(playlistModel->rowCount());
    }
}
void MainWindow::savePlaylist()
{
    QSettings settings("MyPlayer","MyPlayer");
    settings.beginWriteArray("playlist");

    for(int i = 0;i < playlistModel->rowCount();i++){
        settings.setArrayIndex(i);
        QString path = playlistModel->item(i,0)->data(Qt::UserRole).toString();
        settings.setValue("path",path);
    }
    settings.endArray();
}
void MainWindow::loadPlaylist()
{
    QSettings settings("MyPlayer", "MyPlayer");
    int count = settings.beginReadArray("playlist");
    for (int i = 0; i < count; i++) {
        settings.setArrayIndex(i);
        QString path = settings.value("path").toString();
        if (!path.isEmpty()) {
            addTrack(path);
        }
    }
    settings.endArray();
}
void MainWindow::closeEvent(QCloseEvent *event)
{
    savePlaylist();
    event->accept();
}
void MainWindow::onModeClicked()
{
    switch(playMode){
        case ListLoop:
            playMode = SingleLoop;
            modeBtn->setText("单曲循环");
            break;
        case SingleLoop:
            playMode = RandomPlay;
            modeBtn->setText("随机循环");
            shuffleEngine->generate(playlistModel->rowCount());
            break;
        case RandomPlay:
            playMode = ListLoop;
            modeBtn->setText("列表循环");
            break;
    }
}
void MainWindow::onMetaDataChanged(){
    QString title = player->metaData("Title").toString();
    QString artist = player->metaData("Artist").toString();
    QString album = player->metaData("AlbumTitle").toString();
    if(!title.isEmpty()) titleLabel->setText(title);
    if(!artist.isEmpty()) artistLabel->setText(artist);
    if(currentRow>=0){
        QStandardItem *titleItem = playlistModel->item(currentRow, 0);
        QStandardItem *artistItem = playlistModel->item(currentRow, 1);
        QStandardItem *albumItem = playlistModel->item(currentRow, 2);
        if(titleItem && !title.isEmpty()) titleItem->setText(title);
        if(artistItem && !artist.isEmpty()) artistItem->setText(artist);
        if(albumItem && !album.isEmpty()) albumItem->setText(album);
    }
}
void MainWindow::updateCover(const QString &mediaPath)
{
    QPixmap pix;
    QImage img = player->metaData("CoverArtImage").value<QImage>();
    if(!img.isNull()){
        pix = QPixmap::fromImage(img);
    }
    if(pix.isNull()){
       QDir dir = QFileInfo(mediaPath).dir();
       if(dir.exists("cover.jpg"))pix = dir.absoluteFilePath("cover.jpg");
       if(pix.isNull()&&dir.exists("cover.png"))pix = dir.absoluteFilePath("cover.png");
       if(dir.exists("folder.jpg")&&pix.isNull())pix = dir.absoluteFilePath("folder.jpg");
       if(pix.isNull()&&dir.exists("folder.png"))pix = dir.absoluteFilePath("folder.png");
    }
    if(pix.isNull()){
        coverLabel->setText("🎵");
        coverLabel->setStyleSheet("background-color:#d8a0e7; border-radius: 8px;");
        return;
    }
    pix = pix.scaled(180,180,Qt::KeepAspectRatio,Qt::SmoothTransformation);
    coverLabel->setStyleSheet("");
    coverLabel->setText("");
    coverLabel->setPixmap(pix);
}
/*
.cpp 里 setupUi()布局结构是这样的：

QVBoxLayout（中央主布局）
├── QWidget#topArea（顶部信息区）
│   └── QHBoxLayout
│       ├── QLabel#coverLabel（封面，固定 180×180）
│       └── QVBoxLayout（右侧信息）
│           ├── QLabel（歌名，大字）
│           ├── QLabel（艺术家）
│           └── QLabel（歌词占位）
│
├── QTableView（播放列表，stretch=1 自动填满）
│
└── QWidget#controlBar（底部控制区）
    └── QHBoxLayout
        ├── QPushButton（上一曲）
        ├── QPushButton（播放/暂停）
        ├── QPushButton（下一曲）
        ├── QSlider（进度条，stretch 填充）
        ├── QLabel（时间）
        ├── QLabel（音量图标）
        ├── QSlider（音量，固定 100px 宽）
        └── QPushButton（静音）
（以上是我刚开始的时候第一阶段设计的整个布局图，起点从此开始。）

        Fisher-Yates 洗牌算法->音乐随机播放
        ->这个能保证随机播放且吧每一首歌都听一遍
        例如：
        for(int i = n-1; i > 0; i--) 
        {
        int j = QRandomGenerator::global()->bounded(i + 1);  // 0~i 随机
        std::swap(arr[i], arr[j]);  // 交换
        }
        //时间复杂度：O(n)，一遍过
        公平性：每种排列出现的概率相等，都是 1/n!
        关键：bounded(i+1) 而不是 bounded(n)
        ————每个位置只和"还没处理过的"位置交换

*/
