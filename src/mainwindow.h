#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QGridLayout>
#include <QLabel>
#include "gamelogic.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void handleButtonClick();
    void onMoveMade(int row, int col, char player);
    void onWinDetected(char winner);
    void onDrawDetected();
    void onBoardReset(char startingPlayer);
    void newGame();

private:
    QWidget* m_central{nullptr};
    QGridLayout* m_grid{nullptr};
    QPushButton* m_buttons[3][3]{};
    QLabel* m_status{nullptr};
    QPushButton* m_reset{nullptr};
    GameLogic m_game;

    void setupUi();
    void connectSignals();
};

#endif // MAINWINDOW_H
