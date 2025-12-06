#include "MainWindow.hpp"
#include "LocalPage.hpp"
#include "PlayerBar.hpp"

MainWindow::MainWindow(QWidget *parent) : QWidget(parent)
{
    initUI();
    resize(900, 600);
}

void MainWindow::initUI()
{
    /* ---------- 左侧导航 ---------- */
    navWidget = new QWidget(this);            // 成员变量，头文件里加 QWidget* navWidget;
    navWidget->setFixedSize(150, 600);
    navWidget->move(0, 0);                    // 贴左上角

    leftLayout = new QVBoxLayout(navWidget);
    leftLayout->setAlignment(Qt::AlignTop);
    leftLayout->setContentsMargins(0, 0, 0, 0);

    navGroup = new QButtonGroup(this);
    navGroup->setExclusive(true);

    auto* homeBtn = createNavBtn("首页");
    auto* favBtn = createNavBtn("收藏");
    auto* localBtn = createNavBtn("本地");
    auto* mineBtn = createNavBtn("我的");

    navGroup->addButton(homeBtn, 0);
    navGroup->addButton(favBtn, 1);
    navGroup->addButton(localBtn, 2);
    navGroup->addButton(mineBtn, 3);

    leftLayout->addWidget(homeBtn);
    leftLayout->addWidget(favBtn);
    leftLayout->addWidget(localBtn);
    leftLayout->addWidget(mineBtn);

    /* ---------- 右侧页面区 ---------- */
    stack = new QStackedWidget(this);
    localPage = new LocalPage(this);
    stack->addWidget(new QLabel("首页"));
    stack->addWidget(new QLabel("收藏"));
    stack->addWidget(localPage);
    stack->addWidget(new QLabel("我的"));

    /* ---------- 底部播放条 ---------- */
    playerBar = new PlayerBar(this);
    playerBar->setFixedHeight(60);            // 假设 60 px 高

    /* ---------- 主布局（只负责右侧+播放条） ---------- */
    auto* rightLay = new QVBoxLayout();       // 右侧垂直布局
    rightLay->addWidget(stack, 1);            // 可伸缩
    rightLay->addWidget(playerBar);

    auto* mainLay = new QHBoxLayout(this);    // 整体左右
    mainLay->setContentsMargins(150, 0, 0, 0);// 左边留出 150 px 给导航
    mainLay->addLayout(rightLay);

    /* ---------- 信号 ---------- */
    connect(navGroup, QOverload<int>::of(&QButtonGroup::idClicked),
        stack, &QStackedWidget::setCurrentIndex);
    connect(localPage, &LocalPage::songSelected,
        playerBar, &PlayerBar::setSong);

    homeBtn->setChecked(true);
    stack->setCurrentIndex(0);
}
QPushButton *MainWindow::createNavBtn(const QString &txt)
{
    auto *btn = new QPushButton(txt, this);
    btn->setCheckable(true);
    btn->setFixedHeight(40);
    return btn;
}