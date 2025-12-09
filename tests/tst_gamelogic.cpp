#include <QtTest>
#include "../src/gamelogic.h"

class TestGameLogic : public QObject {
    Q_OBJECT
private slots:
    void test_initial_state() {
        GameLogic g;
        QVERIFY(g.currentPlayer() == 'X');
        QVERIFY(g.winner() == ' ');
        QVERIFY(!g.isDraw());
        for (int r = 0; r < 3; ++r)
            for (int c = 0; c < 3; ++c)
                QVERIFY(g.isCellEmpty(r, c));
    }

    void test_move_and_signal() {
        GameLogic g;
        QSignalSpy spyMove(&g, &GameLogic::moveMade);
        QVERIFY(g.makeMove(0,0));
        QCOMPARE(spyMove.count(), 1);
        QList<QVariant> args = spyMove.takeFirst();
        QCOMPARE(args.at(0).toInt(), 0);
        QCOMPARE(args.at(1).toInt(), 0);
        QCOMPARE(args.at(2).toChar(), QChar('X'));
        QCOMPARE(g.cell(0,0), 'X');
        QCOMPARE(g.currentPlayer(), 'O');
    }

    void test_win_row_signals() {
        GameLogic g;
        QSignalSpy spyWin(&g, &GameLogic::winDetected);

        QVERIFY(g.makeMove(0,0)); // X
        QVERIFY(g.makeMove(1,0)); // O
        QVERIFY(g.makeMove(0,1)); // X
        QVERIFY(g.makeMove(1,1)); // O
        QVERIFY(g.makeMove(0,2)); // X -> win on row 0

        QCOMPARE(spyWin.count(), 1);
        QList<QVariant> args = spyWin.takeFirst();
        QCOMPARE(args.at(0).toChar(), QChar('X'));
        QCOMPARE(g.winner(), 'X');
    }

    void test_block_invalid_and_finished_game() {
        GameLogic g;
        QVERIFY(g.makeMove(0,0));
        QVERIFY(!g.makeMove(0,0));
        QVERIFY(g.makeMove(1,0));
        QVERIFY(g.makeMove(0,1));
        QVERIFY(g.makeMove(1,1));
        QVERIFY(g.makeMove(0,2));
        QVERIFY(!g.makeMove(2,2));
    }

    void test_draw_signal() {
        GameLogic g;
        QSignalSpy spyDraw(&g, &GameLogic::drawDetected);

        QVERIFY(g.makeMove(0,0));
        QVERIFY(g.makeMove(0,1));
        QVERIFY(g.makeMove(0,2));
        QVERIFY(g.makeMove(1,2));
        QVERIFY(g.makeMove(1,0));
        QVERIFY(g.makeMove(2,0));
        QVERIFY(g.makeMove(1,1));
        QVERIFY(g.makeMove(2,2));
        QVERIFY(g.makeMove(2,1));
        QCOMPARE(spyDraw.count(), 1);
        QVERIFY(g.isDraw());
        QCOMPARE(g.winner(), ' ');
    }

    void test_reset_signal() {
        GameLogic g;
        QSignalSpy spyReset(&g, &GameLogic::boardReset);
        g.reset();
        QCOMPARE(spyReset.count(), 1);
        QList<QVariant> args = spyReset.takeFirst();
        QCOMPARE(args.at(0).toChar(), QChar('X'));
        for (int r = 0; r < 3; ++r)
            for (int c = 0; c < 3; ++c)
                QVERIFY(g.isCellEmpty(r, c));
    }
};

QTEST_MAIN(TestGameLogic)
#include "tst_gamelogic.moc"
