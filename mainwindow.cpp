#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_Instuctions_clicked()
{

}

void MainWindow::on_Exit_clicked(){

    QMessageBox::StandardButton reply = QMessageBox::question(this, "Exit",
                                                              "Are you sure you want to exit?");

    if (reply == QMessageBox::Yes){
        QApplication::quit();
    }
}

void MainWindow::on_Player1Typebtn_clicked()
{
    playertype1 = clicked1 ? "HUMAN" : "COMPUTER";
    ui->Player1Typebtn->setText(playertype1);
    clicked1 = !clicked1;
}

void MainWindow::on_Player2Typebtn_clicked()
{
    playertype2 = clicked2 ? "HUMAN" : "COMPUTER";
    ui->Player2Typebtn->setText(playertype2);
    clicked2 = !clicked2;
}

void MainWindow::on_SUS_clicked()
{
    startGame1();
}

void MainWindow::on_Four_row_clicked()
{
    startGame2();
}

void MainWindow::on_Five_clicked()
{
    startGame3();
}

void MainWindow::on_Word_clicked()
{
    startGame4();
}

void MainWindow::on_Misere_clicked()
{
    startGame5();
}

void MainWindow::on_Diamond_clicked()
{
    startGame6();
}

void MainWindow::on_Four_clicked()
{
    startGame7();
}


void MainWindow::on_Pyramid_clicked()
{
    startGame8();
}


void MainWindow::on_Numerical_clicked()
{
    startGame9();
}


void MainWindow::on_Obstacles_clicked()
{
    startGame10();
}

void MainWindow::on_Infinity_clicked()
{
    startGame11();
}

// Game 12

void MainWindow::on_Memory_clicked()
{
    startGame13();
}

void MainWindow::handleCellClick(int r, int c)
{
    if (!gameActive) return;   // game not running yet

    Move<char> move(r, c, currentPlayer);

    if (!game->update_board(&move)) {
        qDebug() << "Cell already used.";
        return;
    }

    Player<char>* player = (currentPlayer == 'X' ? p1 : p2);

    // Update UI grid
    gridButtons[r][c]->setText(QString(currentPlayer));

    // Check winner
    Player<char>* current = (currentPlayer == 'X') ? p1 : p2;
    if (game->is_win(current)) {
        QMessageBox::information(this, "Winner",
                                 QString::fromStdString(player->get_name()) + " wins!");
        gameActive = false;
        return;
    }

    // If board is full
    if (game->is_draw(current)) {
        QMessageBox::information(this, "Draw", "It's a draw!");
        gameActive = false;
        return;
    }

    // Switch player
    currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
}

void MainWindow::createGrid(int rCount, int cCount){

    // Clean old layout
    if (ui->gameArea->layout()) {
        QLayoutItem* item;
        while ((item = ui->gameArea->layout()->takeAt(0))) {
            delete item->widget();
            delete item;
        }
        delete ui->gameArea->layout();
    }

     QGridLayout* layout = new QGridLayout(ui->gameArea);

    gridButtons.resize(rCount);
    for (int r = 0; r < rCount; r++) {
        gridButtons[r].resize(cCount);

        for (int c = 0; c < cCount; c++) {
            QPushButton* b = new QPushButton("");
            b->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
            b->setMinimumSize(40, 40);  // safety baseline
            b->setStyleSheet("font-size: 30px; font-weight: bold;");

            layout->addWidget(b, r, c);

            connect(b, &QPushButton::clicked, this, [=]() {
                handleCellClick(r, c);
            });

            gridButtons[r][c] = b;
        }
    }

    ui->gameArea->setLayout(layout);
}

void MainWindow::startGame1()
{
    qDebug() << "Starting SUS Tic-Tac-Toe...";

    createGrid(3,3);

    delete game;
    delete p1;
    delete p2;

    game = new G1_Board();
    p1 = new Player<char>("Mazen", 'S', PlayerType::HUMAN);
    p2 = new Player<char>("KOFTA", 'U', PlayerType::HUMAN);

    currentPlayer = 'S';
    gameActive = true;
}

void MainWindow::startGame2(){

    qDebug() << "Starting Connect 4 Tic-Tac-Toe...";

    createGrid(6,7);

    delete game;
    delete p1;
    delete p2;

    game = new G2_Board();
    p1 = new Player<char>("Mazen", 'X', PlayerType::HUMAN);
    p2 = new Player<char>("KOFTA", 'O', PlayerType::HUMAN);

    currentPlayer = 'X';
    gameActive = true;
}

void MainWindow::startGame3(){

    qDebug() << "Starting Five Tic-Tac-Toe...";

    createGrid(5, 5);

    delete game;
    delete p1;
    delete p2;

    game = new G3_Board();
    p1 = new Player<char>("Mazen", 'X', PlayerType::HUMAN);
    p2 = new Player<char>("KOFTA", 'O', PlayerType::HUMAN);

    currentPlayer = 'X';
    gameActive = true;
}

void MainWindow::startGame4()
{
    qDebug() << "Starting Word Tic-Tac-Toe...";

    createGrid(3, 3);

    delete game;
    delete p1;
    delete p2;

    game = new G4_Board();
    p1 = new Player<char>("Mazen", 'X', PlayerType::HUMAN);
    p2 = new Player<char>("KOFTA", 'O', PlayerType::HUMAN);

    currentPlayer = 'X';
    gameActive = true;
}

void MainWindow::startGame5(){
    qDebug() << "Starting Five Tic-Tac-Toe...";

    createGrid(3, 3);

    delete game;
    delete p1;
    delete p2;

    game = new Misere();
    if(playertype1 == "HUMAN")
        p1 = new Player<char>("Mazen", 'X', PlayerType::HUMAN);
    else
        p1 = new Player<char>("Mazen", 'X', PlayerType::COMPUTER);

    if(playertype2 == "HUMAN")
        p2 = new Player<char>("Mazen", 'X', PlayerType::HUMAN);
    else
        p2 = new Player<char>("Mazen", 'X', PlayerType::COMPUTER);

    currentPlayer = 'X';
    gameActive = true;
}

void MainWindow::startGame6()
{
    qDebug() << "Starting Diamond Tic-Tac-Toe...";

    createGrid(5, 5);

    delete game;
    delete p1;
    delete p2;

    game = new Diamond();
    p1 = new Player<char>("Mazen", 'X', PlayerType::HUMAN);
    p2 = new Player<char>("KOFTA", 'O', PlayerType::HUMAN);

    currentPlayer = 'X';
    gameActive = true;
}

void MainWindow::startGame7()
{
    qDebug() << "Starting 4x4 Moving Tokens Tic-Tac-Toe...";

    createGrid(4, 4);

    delete game;
    delete p1;
    delete p2;

    game = new Tic_4();
    p1 = new Player<char>("Mazen", 'X', PlayerType::HUMAN);
    p2 = new Player<char>("KOFTA", 'O', PlayerType::HUMAN);

    currentPlayer = 'X';
    gameActive = true;
}

void MainWindow::startGame8()
{
    qDebug() << "Starting Pyramid Tic-Tac-Toe...";

    // Technically pyramid is: 1 - 3 - 5 grid
    // But UI-wise we can still use 3x5 and ignore invalid cells

    createGrid(3, 5);

    delete game;
    delete p1;
    delete p2;

    game = new G8_Board();   // TODO
    p1 = new Player<char>("Mazen", 'X', PlayerType::HUMAN);
    p2 = new Player<char>("KOFTA", 'O', PlayerType::HUMAN);

    currentPlayer = 'X';
    gameActive = true;
}

void MainWindow::startGame9()
{
    qDebug() << "Starting Numerical Tic-Tac-Toe...";

    createGrid(3, 3);

    delete game9;   // numerical board type

    game9 = new G9_Board();   // TODO

    // Numerical game uses integers, not chars. You’ll adjust UI later.
    gameActive = true;
}

void MainWindow::startGame10()
{
    qDebug() << "Starting Obstacles Tic-Tac-Toe...";

    createGrid(6, 6);

    delete game;
    delete p1;
    delete p2;

    game = new Obstacles();   // TODO
    p1 = new Player<char>("Mazen", 'X', PlayerType::HUMAN);
    p2 = new Player<char>("KOFTA", 'O', PlayerType::HUMAN);

    currentPlayer = 'X';
    gameActive = true;
}

void MainWindow::startGame11()
{
    qDebug() << "Starting Infinity Tic-Tac-Toe...";

    createGrid(3, 3);

    delete game;
    delete p1;
    delete p2;

    game = new G11_Board();
    p1 = new Player<char>("Mazen", 'X', PlayerType::HUMAN);
    p2 = new Player<char>("KOFTA", 'O', PlayerType::HUMAN);

    currentPlayer = 'X';
    gameActive = true;
}

void MainWindow::startGame13(){

    qDebug() << "Starting Memory Tic-Tac-Toe...";

    createGrid(3, 3);

    delete game;
    delete p1;
    delete p2;

    game = new G13_Board();
    p1 = new Player<char>("Mazen", 'X', PlayerType::HUMAN);
    p2 = new Player<char>("KOFTA", 'O', PlayerType::COMPUTER);

    currentPlayer = 'X';
    gameActive = true;
}

