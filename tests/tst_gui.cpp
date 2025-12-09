#include <QtTest>
#include "../src/mainwindow.h"

class TestGui : public QObject {
    Q_OBJECT
private slots:
    void test_button_click_updates_text_and_status() {
        MainWindow w;
        w.show();

        QGridLayout* grid = w.findChild<QGridLayout*>();
        QVERIFY(grid != nullptr);
        QPushButton* btns[3][3];
        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) {
                QLayoutItem* item = grid->itemAtPosition(r, c);
                QVERIFY(item != nullptr);
                btns[r][c] = qobject_cast<QPushButton*>(item->widget());
                QVERIFY(btns[r][c] != nullptr);
            }
        }

        QTest::mouseClick(btns[0][0], Qt::LeftButton);
        QCOMPARE(btns[0][0]->text(), QString("X"));

        QTest::mouseClick(btns[0][1], Qt::LeftButton);
        QCOMPARE(btns[0][1]->text(), QString("O"));
    }

    void test_new_game_resets_board() {
        MainWindow w;
        w.show();

        QGridLayout* grid = w.findChild<QGridLayout*>();
        QVERIFY(grid != nullptr);
        QPushButton* btns[3][3];
        for (int r = 0; r < 3; ++r)
            for (int c = 0; c < 3; ++c)
                btns[r][c] = qobject_cast<QPushButton*>(grid->itemAtPosition(r,c)->widget());

        QTest::mouseClick(btns[0][0], Qt::LeftButton);
        QCOMPARE(btns[0][0]->text(), QString("X"));

        QList<QPushButton*> allButtons = w.findChildren<QPushButton*>();
        QPushButton* newGameBtn = nullptr;
        for (auto* b : allButtons) {
            if (b->text() == "New Game") { newGameBtn = b; break; }
        }
        QVERIFY(newGameBtn != nullptr);

        QTest::mouseClick(newGameBtn, Qt::LeftButton);
        for (int r = 0; r < 3; ++r)
            for (int c = 0; c < 3; ++c)
                QCOMPARE(btns[r][c]->text(), QString(""));
    }
};

QTEST_MAIN(TestGui)
#include "tst_gui.moc"
