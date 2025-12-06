#pragma once
#include <QWidget>
#include <QStackedWidget>
#include <QPushButton>
#include <QButtonGroup>
#include <QVBoxLayout>
#include <QHBoxLayout>

class LocalPage;
class PlayerBar;

class MainWindow : public QWidget
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    void initUI();
    QPushButton *createNavBtn(const QString &txt);

    QButtonGroup* navGroup{};
    QVBoxLayout *leftLayout{};
    QStackedWidget *stack{};
    LocalPage *localPage{};
    PlayerBar *playerBar{};
    QWidget* navWidget{};
};