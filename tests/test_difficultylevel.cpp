#include "difficultylevel.h"

#include <QObject>
#include <QtTest/QtTest>

#include <vector>

class TestDifficultyLevel: public QObject
{
    Q_OBJECT

private slots:
    void testAccessors() {
        const DifficultyLevel level("Medium", 6, 8);
        QCOMPARE(level.getName(), QString("Medium"));
        QCOMPARE(static_cast<int>(level.getNumberOfRows()), 6);
        QCOMPARE(static_cast<int>(level.getNumberOfColumns()), 8);
    }

    void testRequiredNumberOfImages() {
        QCOMPARE(DifficultyLevel("Easy", 4, 5).getRequiredNumberOfImages(), 10u);
        QCOMPARE(DifficultyLevel("Medium", 6, 8).getRequiredNumberOfImages(), 24u);
        QCOMPARE(DifficultyLevel("Hard", 10, 10).getRequiredNumberOfImages(), 50u);
    }

    void testGetHighestAvailableDifficultyLevel() {
        const std::vector<DifficultyLevel> levels{
            DifficultyLevel("Easy", 4, 5),
            DifficultyLevel("Medium", 6, 8),
            DifficultyLevel("Hard", 10, 10)};

        QCOMPARE(getHighestAvailableDifficultyLevel(levels, 0), -1);
        QCOMPARE(getHighestAvailableDifficultyLevel(levels, 9), -1);
        QCOMPARE(getHighestAvailableDifficultyLevel(levels, 10), static_cast<int>(EASY));
        QCOMPARE(getHighestAvailableDifficultyLevel(levels, 23), static_cast<int>(EASY));
        QCOMPARE(getHighestAvailableDifficultyLevel(levels, 24), static_cast<int>(MEDIUM));
        QCOMPARE(getHighestAvailableDifficultyLevel(levels, 49), static_cast<int>(MEDIUM));
        QCOMPARE(getHighestAvailableDifficultyLevel(levels, 50), static_cast<int>(HARD));
        QCOMPARE(getHighestAvailableDifficultyLevel(levels, 1000), static_cast<int>(HARD));
    }

    void testIsDifficultyLevelAvailable() {
        const std::vector<DifficultyLevel> levels{
            DifficultyLevel("Easy", 4, 5),
            DifficultyLevel("Medium", 6, 8),
            DifficultyLevel("Hard", 10, 10)};

        QVERIFY(!isDifficultyLevelAvailable(levels, EASY, 9));
        QVERIFY(isDifficultyLevelAvailable(levels, EASY, 10));
        QVERIFY(!isDifficultyLevelAvailable(levels, MEDIUM, 23));
        QVERIFY(isDifficultyLevelAvailable(levels, MEDIUM, 24));
        QVERIFY(!isDifficultyLevelAvailable(levels, HARD, 49));
        QVERIFY(isDifficultyLevelAvailable(levels, HARD, 50));
    }
};

QTEST_MAIN(TestDifficultyLevel)
#include "test_difficultylevel.moc"
