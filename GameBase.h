#ifndef GAMEBASE_H
#define GAMEBASE_H

#include <QWidget>

class GameBase : public QWidget
{
    Q_OBJECT

public:
    explicit GameBase(QWidget *parent = nullptr) : QWidget(parent) {}
    virtual ~GameBase() {}

    virtual void startGame() = 0;
    virtual void resetGame() = 0;
};

#endif // GAMEBASE_H
