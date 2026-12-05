#include <QTest>
#include <QApplication>
#include <QDir>
#include <QFile>
#include <cmath>
#include <DBExplorerUI/DBExplorerChart.h>

using namespace DBExplorerUI;

class tst_DBExplorerChart : public QObject {
    Q_OBJECT

private slots:
    void testDefaultState() {
        DBExplorerChart chart;
        QCOMPARE(chart.chartType(), DBExplorerChart::Bar);
    }

    void testSetChartType() {
        DBExplorerChart chart;

        chart.setChartType(DBExplorerChart::Pie);
        QCOMPARE(chart.chartType(), DBExplorerChart::Pie);

        chart.setChartType(DBExplorerChart::Line);
        QCOMPARE(chart.chartType(), DBExplorerChart::Line);

        chart.setChartType(DBExplorerChart::Scatter);
        QCOMPARE(chart.chartType(), DBExplorerChart::Scatter);

        chart.setChartType(DBExplorerChart::Area);
        QCOMPARE(chart.chartType(), DBExplorerChart::Area);

        chart.setChartType(DBExplorerChart::Donut);
        QCOMPARE(chart.chartType(), DBExplorerChart::Donut);

        chart.setChartType(DBExplorerChart::HorizontalBar);
        QCOMPARE(chart.chartType(), DBExplorerChart::HorizontalBar);
    }

    void testSetData() {
        DBExplorerChart chart;
        QVector<QPair<QString, double>> data = {
            {"Q1", 100.0},
            {"Q2", 200.0},
            {"Q3", 150.0}
        };
        chart.setData(data);
        // No crash, data loaded
    }

    void testClearData() {
        DBExplorerChart chart;
        QVector<QPair<QString, double>> data = {
            {"A", 10.0}, {"B", 20.0}
        };
        chart.setData(data);
        chart.clearData();
        // No crash on clear
    }

    void testTitle() {
        DBExplorerChart chart;
        chart.setTitle("Revenue by Quarter");
        // Title set without crash
    }

    void testAppearanceSettings() {
        DBExplorerChart chart;
        chart.setShowLegend(true);
        chart.setShowGrid(true);
        chart.setShowValues(true);
        chart.setAnimated(false);
        // No crash on setting appearance
    }

    void testAxes() {
        DBExplorerChart chart;
        chart.setXAxisLabel("Quarter");
        chart.setYAxisLabel("Revenue ($)");
        chart.setYAxisRange(0.0, 500.0);
        chart.setAutoScale(true);
        // No crash on axis configuration
    }

    void testColorPalette() {
        DBExplorerChart chart;
        QVector<QColor> colors = {
            QColor("#FF6384"), QColor("#36A2EB"),
            QColor("#FFCE56"), QColor("#4BC0C0")
        };
        chart.setColorPalette(colors);
        // Custom palette accepted
    }

    void testExportToImage() {
        DBExplorerChart chart;
        QVector<QPair<QString, double>> data = {
            {"A", 100.0}, {"B", 200.0}, {"C", 150.0}
        };
        chart.setData(data);
        chart.setTitle("Test Export");

        QString path = QDir::temp().filePath("dbexplorerui_test_chart.png");
        chart.exportToImage(path, 400, 300);
        QVERIFY(QFile::exists(path));

        QFile f(path);
        QVERIFY(f.size() > 0);
        QFile::remove(path);
    }

    void testSingleSeries() {
        DBExplorerChart chart;
        DBExplorerChart::DataSeries series;
        series.name = "Sales";
        series.color = QColor("#36A2EB");
        series.points = {
            {"Jan", 100.0, QColor()},
            {"Feb", 150.0, QColor()},
            {"Mar", 120.0, QColor()}
        };
        chart.setSeries(series);
        // Data series loaded
    }

    void testMultiSeries() {
        DBExplorerChart chart;
        chart.setChartType(DBExplorerChart::Line);

        DBExplorerChart::DataSeries s1, s2;
        s1.name = "2024";
        s1.color = QColor("#FF6384");
        s1.points = {{"Q1", 100.0, QColor()}, {"Q2", 150.0, QColor()}};

        s2.name = "2025";
        s2.color = QColor("#36A2EB");
        s2.points = {{"Q1", 120.0, QColor()}, {"Q2", 180.0, QColor()}};

        chart.setMultiSeries({s1, s2});
        // Multi-series loaded
    }

    // "nice" 눈금: 간격은 1/2/5 × 10^n, 범위를 감싸고, 0 에서 시작
    void testNiceTicks_data() {
        QTest::addColumn<double>("maxValue");
        QTest::addColumn<double>("expectedStep");
        QTest::addColumn<double>("expectedTop");
        QTest::newRow("percent")     << 99.1    << 20.0   << 100.0;
        QTest::newRow("17530")       << 17530.0 << 5000.0 << 20000.0;
        QTest::newRow("small")       << 0.73    << 0.2    << 0.8;
        QTest::newRow("exact")       << 50.0    << 10.0   << 50.0;
        QTest::newRow("one")         << 1.0     << 0.2    << 1.0;
    }
    void testNiceTicks() {
        QFETCH(double, maxValue);
        QFETCH(double, expectedStep);
        QFETCH(double, expectedTop);
        const QVector<double> t = DBExplorerChart::niceTicks(0.0, maxValue, 5);
        QVERIFY(t.size() >= 2);
        QCOMPARE(t.first(), 0.0);
        QVERIFY(t.last() >= maxValue);
        QVERIFY(qAbs(t.last() - expectedTop) < 1e-9);
        const double step = t[1] - t[0];
        QVERIFY(qAbs(step - expectedStep) < 1e-9);
        // 모든 간격이 동일하고 1/2/5 × 10^n 형태
        for (int i = 1; i < t.size(); ++i)
            QVERIFY(qAbs((t[i] - t[i - 1]) - step) < 1e-9);
        const double mant = step / std::pow(10.0, std::floor(std::log10(step)));
        QVERIFY(qAbs(mant - 1) < 1e-9 || qAbs(mant - 2) < 1e-9 || qAbs(mant - 5) < 1e-9);
    }

    void testNiceTicksDegenerate() {
        // 범위가 0 이거나 음수/역순이어도 최소 2개 눈금, 오름차순
        for (const auto& range : QVector<QPair<double, double>>{{0, 0}, {5, 5}, {-3, -3}, {10, 0}}) {
            const QVector<double> t = DBExplorerChart::niceTicks(range.first, range.second, 5);
            QVERIFY(t.size() >= 2);
            for (int i = 1; i < t.size(); ++i) QVERIFY(t[i] > t[i - 1]);
        }
    }

    void testColorModeAndThresholds() {
        DBExplorerChart chart;
        QCOMPARE(chart.colorMode(), DBExplorerChart::CategoricalColors);
        chart.setData({{"SYSTEM", 99.1}, {"SYSAUX", 91.3}, {"USERS", 88.1}, {"UNDO", 8.1}});
        chart.setColorMode(DBExplorerChart::ThresholdColors);
        chart.setThresholds(85.0, 95.0);
        QCOMPARE(chart.colorMode(), DBExplorerChart::ThresholdColors);
        chart.resize(500, 300);
        QVERIFY(!chart.grab().isNull());   // paint 경로 (축/값 라벨/범례 숨김) 실행
        chart.setColorMode(DBExplorerChart::SingleColor);
        QVERIFY(!chart.grab().isNull());
        chart.setChartType(DBExplorerChart::Pie);
        QVERIFY(!chart.grab().isNull());
    }
};

QTEST_MAIN(tst_DBExplorerChart)
#include "tst_DBExplorerChart.moc"
