#ifndef GAMELOGIC_H
#define GAMELOGIC_H

#include <QObject>
#include <array>

class GameLogic : public QObject {
    Q_OBJECT
public:
    explicit GameLogic(QObject* parent = nullptr);

    bool makeMove(int row, int col);
    bool isCellEmpty(int row, int col) const;
    char currentPlayer() const;
    char winner() const;
    bool isDraw() const;
    void reset();
    char cell(int row, int col) const;

signals:
    void moveMade(int row, int col, char player);
    void winDetected(char winner);
    void drawDetected();
    void boardReset(char startingPlayer);

private:
    std::array<std::array<char, 3>, 3> m_board{};
    char m_current{'X'};
    char m_winner{' '};
    int m_moves{0};

    bool checkWinFromLastMove(int row, int col);
};

#endif // GAMELOGIC_H
