#include "gamelogic.h"

GameLogic::GameLogic(QObject* parent) : QObject(parent) {
    reset();
}

void GameLogic::reset() {
    for (auto& r : m_board) {
        r.fill(' ');
    }
    m_current = 'X';
    m_winner = ' ';
    m_moves = 0;
    emit boardReset(m_current);
}

char GameLogic::currentPlayer() const { return m_current; }
char GameLogic::winner() const { return m_winner; }
bool GameLogic::isDraw() const { return m_winner == ' ' && m_moves == 9; }

char GameLogic::cell(int row, int col) const {
    return m_board[row][col];
}

bool GameLogic::isCellEmpty(int row, int col) const {
    return m_board[row][col] == ' ';
}

bool GameLogic::makeMove(int row, int col) {
    if (m_winner != ' ') return false;
    if (row < 0 || row > 2 || col < 0 || col > 2) return false;
    if (!isCellEmpty(row, col)) return false;

    m_board[row][col] = m_current;
    ++m_moves;
    emit moveMade(row, col, m_current);

    if (checkWinFromLastMove(row, col)) {
        m_winner = m_current;
        emit winDetected(m_winner);
        return true;
    }

    if (isDraw()) {
        emit drawDetected();
        return true;
    }

    m_current = (m_current == 'X') ? 'O' : 'X';
    return true;
}

bool GameLogic::checkWinFromLastMove(int row, int col) {
    const char p = m_board[row][col];
    if (m_board[row][0] == p && m_board[row][1] == p && m_board[row][2] == p) return true;
    if (m_board[0][col] == p && m_board[1][col] == p && m_board[2][col] == p) return true;
    if (row == col && m_board[0][0] == p && m_board[1][1] == p && m_board[2][2] == p) return true;
    if (row + col == 2 && m_board[0][2] == p && m_board[1][1] == p && m_board[2][0] == p) return true;

    return false;
}
