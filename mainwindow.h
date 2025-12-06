#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QScrollArea>
#include <QWidget>
#include "BaseHeaders.h"
#include <vector>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    QVector<QVector<QPushButton*>> gridButtons;

private slots:

    void on_Exit_clicked();
    void on_Instuctions_clicked();
    void createGrid(int rCount, int cCount);
    void on_Player1Typebtn_clicked();
    void on_Player2Typebtn_clicked();

    // Game slots
    void startGame1();
    void startGame2();
    void startGame3();
    void startGame4();
    void startGame5();
    void startGame6();
    void startGame7();
    void startGame8();
    void startGame9();
    void startGame10();
    void startGame11();
    void startGame13();

    void on_SUS_clicked();

    void on_Four_row_clicked();

    void on_Five_clicked();

    void on_Word_clicked();

    void on_Misere_clicked();

    void on_Diamond_clicked();

    void on_Four_clicked();

    void on_Pyramid_clicked();

    void on_Numerical_clicked();

    void on_Obstacles_clicked();

    void on_Infinity_clicked();

    void on_Memory_clicked();

private:
    Ui::MainWindow *ui;

    void onCellClicked(int r, int c);
    void handleCellClick(int r, int c);
    void updateUI();

    char currentPlayer = 'X';
    QString playertype1 = "HUMAN";
    QString playertype2 = "HUMAN";

    Board<char>* game = nullptr;
    G9_Board* game9 = nullptr;
    Player<char>* p1 = nullptr;
    Player<char>* p2 = nullptr;
    bool gameActive = false;
    bool clicked1 = false;
    bool clicked2 = false;
};
#endif // MAINWINDOW_H
