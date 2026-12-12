#include "ranking.h"

#include <QObject>
#include <QSettings>
#include <QTemporaryDir>
#include <QtTest/QtTest>

#include <memory>

class TestRanking: public QObject
{
    Q_OBJECT

private slots:
    void initTestCase() {
        tempDir = std::make_unique<QTemporaryDir>();
        QVERIFY(tempDir->isValid());
        QSettings::setDefaultFormat(QSettings::IniFormat);
        QSettings::setPath(QSettings::IniFormat, QSettings::UserScope, tempDir->path());
        QSettings::setPath(QSettings::NativeFormat, QSettings::UserScope, tempDir->path());
    }

    void testRankingEntryConstructors() {
        RankingEntry entry1(18, 1, 50);
        QCOMPARE(entry1.getPlayerName(), "UNKNOWN");
        QCOMPARE(entry1.getNumberOfMovements(), 18);
        QCOMPARE(entry1.getElapsedTimeInMinutes(), 1);
        QCOMPARE(entry1.getElapsedTimeSecsMod(), 50);
        QCOMPARE(entry1.getElapsedTime(), "1 minute(s) 50 second(s)");

        RankingEntry entry2("test", 18, 1, 50);
        QCOMPARE(entry2.getPlayerName(), "test");
        QCOMPARE(entry2.getNumberOfMovements(), 18);
        QCOMPARE(entry2.getElapsedTimeInMinutes(), 1);
        QCOMPARE(entry2.getElapsedTimeSecsMod(), 50);
        QCOMPARE(entry2.getElapsedTime(), "1 minute(s) 50 second(s)");

        const auto date{QDateTime::currentDateTime()};
        RankingEntry entry3("test", date, 18, 1, 50);
        QCOMPARE(entry3.getPlayerName(), "test");
        QCOMPARE(entry3.getDate(), date);
        QCOMPARE(entry3.getNumberOfMovements(), 18);
        QCOMPARE(entry3.getElapsedTimeInMinutes(), 1);
        QCOMPARE(entry3.getElapsedTimeSecsMod(), 50);
        QCOMPARE(entry3.getElapsedTime(), "1 minute(s) 50 second(s)");
    }

    void testRankingEntryGreatherThanOperator() {
        RankingEntry entry1("test1", 18, 0, 50);
        RankingEntry entry2("test2", 19, 0, 49);
        RankingEntry entry3("test3", 18, 1, 20);
        RankingEntry entry4("test4", 18, 0, 51);
        RankingEntry entry5("test5", 18, 0, 49);

        QCOMPARE(entry1 > entry2, true);
        QCOMPARE(entry1 > entry3, true);
        QCOMPARE(entry1 > entry4, true);
        QCOMPARE(entry1 > entry5, false);
        QCOMPARE(entry1 > entry1, false);
    }

    void testRankingAddEntriesOverTheMaximum() {
        constexpr static auto MAXIMUM_NUMBER_OF_ENTRIES{10u};
        Ranking ranking;
        for(int i{MAXIMUM_NUMBER_OF_ENTRIES}; i >= 0 ; i--) {
            ranking.insertNewResult("TestPlayer", i, 0, 0);
        }
        QCOMPARE(ranking.getList().size(), MAXIMUM_NUMBER_OF_ENTRIES);
    }

    void testInsertNewResultPositions() {
        Ranking ranking;
        ranking.load("TestInsertResultPositions");

        QCOMPARE(ranking.insertNewResult("A", 20, 0, 0), 0);
        QCOMPARE(ranking.insertNewResult("B", 10, 0, 0), 0);
        QCOMPARE(ranking.insertNewResult("C", 30, 0, 0), 2);
        QCOMPARE(ranking.getList().at(0).getPlayerName(), QString("B"));
        QCOMPARE(ranking.getList().at(1).getPlayerName(), QString("A"));
        QCOMPARE(ranking.getList().at(2).getPlayerName(), QString("C"));
    }

    void testInsertNewResultRejectsWhenFull() {
        Ranking ranking;
        ranking.load("TestInsertResultRejectsWhenFull");
        for(auto i{0u}; i < 10u; i++) {
            ranking.insertNewResult("Player", 100, 0, 0);
        }

        QCOMPARE(ranking.insertNewResult("Worse", 200, 0, 0), -1);
        QCOMPARE(ranking.getList().size(), 10);
    }

    void testCanBeAdded() {
        Ranking ranking;
        ranking.load("TestCanBeAdded");
        QVERIFY(ranking.canBeAdded(100, 0, 0));

        for(auto i{0u}; i < 10u; i++) {
            ranking.insertNewResult("Player", 100, 0, 0);
        }
        QCOMPARE(ranking.getList().size(), 10);

        QVERIFY(ranking.canBeAdded(50, 0, 0));
        QVERIFY(!ranking.canBeAdded(100, 0, 0));
        QVERIFY(!ranking.canBeAdded(200, 0, 0));
    }

    void testSaveAndLoadRoundTrip() {
        Ranking ranking;
        ranking.load("TestSaveAndLoad");
        QVERIFY(ranking.getList().isEmpty());
        QCOMPARE(ranking.getName(), QString("TestSaveAndLoad"));

        ranking.insertNewResult("Alice", 10, 1, 5);
        ranking.insertNewResult("Bob", 12, 2, 10);
        ranking.save();

        Ranking loaded;
        loaded.load("TestSaveAndLoad");
        const auto entries{loaded.getList()};
        QCOMPARE(entries.size(), 2);
        QCOMPARE(entries.at(0).getPlayerName(), QString("Alice"));
        QCOMPARE(entries.at(0).getNumberOfMovements(), 10u);
        QCOMPARE(entries.at(0).getElapsedTimeInMinutes(), 1LL);
        QCOMPARE(entries.at(0).getElapsedTimeSecsMod(), 5LL);
        QCOMPARE(entries.at(1).getPlayerName(), QString("Bob"));
        QCOMPARE(entries.at(1).getNumberOfMovements(), 12u);
    }

private:
    std::unique_ptr<QTemporaryDir> tempDir;
};

QTEST_MAIN(TestRanking)
#include "test_ranking.moc"
