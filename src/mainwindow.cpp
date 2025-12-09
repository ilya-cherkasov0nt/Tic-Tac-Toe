#include "mainwindow.h"
#include <QMessageBox>
#include <QVBoxLayout>
#include <QFont>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), m_game(this) {
    setupUi();
    connectSignals();
    m_status->setText(QString("Turn: %1").arg(m_game.currentPlayer()));
}

MainWindow::~MainWindow() {}

void MainWindow::setupUi() {
    m_central = new QWidget(this);
    setCentralWidget(m_central);

    auto *vbox = new QVBoxLayout(m_central);

    m_status = new QLabel("Status", m_central);
    QFont f = m_status->font();
    f.setPointSize(12);
    m_status->setFont(f);
    vbox->addWidget(m_status);

    m_grid = new QGridLayout();
    vbox->addLayout(m_grid);

    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            auto *btn = new QPushButton("", m_central);
            btn->setFixedSize(100, 100);
            QFont bf = btn->font();
            bf.setPointSize(28);
            bf.setBold(true);
            btn->setFont(bf);

            m_buttons[r][c] = btn;
            m_grid->addWidget(btn, r, c);
            connect(btn, &QPushButton::clicked, this, &MainWindow::handleButtonClick);
        }
    }

    m_reset = new QPushButton("New Game", m_central);
    vbox->addWidget(m_reset);
    connect(m_reset, &QPushButton::clicked, this, &MainWindow::newGame);
}

void MainWindow::connectSignals() {
    connect(&m_game, &GameLogic::moveMade, this, &MainWindow::onMoveMade);
    connect(&m_game, &GameLogic::winDetected, this, &MainWindow::onWinDetected);
    connect(&m_game, &GameLogic::drawDetected, this, &MainWindow::onDrawDetected);
    connect(&m_game, &GameLogic::boardReset, this, &MainWindow::onBoardReset);
}

void MainWindow::handleButtonClick() {
    auto *btn = qobject_cast<QPushButton*>(sender());
    int row = -1, col = -1;
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (m_buttons[r][c] == btn) { row = r; col = c; }
        }
    }
    if (row == -1 || col == -1) return;

    m_game.makeMove(row, col);
}

void MainWindow::onMoveMade(int row, int col, char player) {
    m_buttons[row][col]->setText(QString(player));
    if (m_game.winner() == ' ') {
        m_status->setText(QString("Turn: %1").arg(m_game.currentPlayer()));
    }
}

void MainWindow::onWinDetected(char winner) {
    m_status->setText(QString("Winner: %1").arg(winner));
    QMessageBox::information(this, "Victory", QString("Player %1 wins!").arg(winner));
}

void MainWindow::onDrawDetected() {
    m_status->setText("Draw");
    QMessageBox::information(this, "Draw", "All cells are filled. It's a draw.");
}

void MainWindow::onBoardReset(char startingPlayer) {
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c)
            m_buttons[r][c]->setText("");
    m_status->setText(QString("Turn: %1").arg(startingPlayer));
}

void MainWindow::newGame() {
    m_game.reset();
}
