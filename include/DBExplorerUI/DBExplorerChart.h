#pragma once

/**
 * @file DBExplorerChart.h
 * @brief Chart widget for query result visualization — Bar, Line, Pie, Scatter, Area.
 *        Implemented using QPainter (no Qt Charts dependency).
 *
 * Usage:
 *   auto* chart = new DBExplorerChart(this);
 *   chart->setChartType(DBExplorerChart::Bar);
 *   chart->setData({{"Q1", 100}, {"Q2", 200}, {"Q3", 150}});
 */

#include "DBExplorerUI_Global.h"
#include <QWidget>
#include <QToolBar>
#include <QComboBox>
#include <QString>
#include <QColor>
#include <QVector>
#include <QPair>
#include <functional>

namespace DBExplorerUI {

class DBEXPLORERUI_EXPORT DBExplorerChart : public QWidget {
    Q_OBJECT

public:
    enum ChartType {
        Bar = 0,
        HorizontalBar,
        Line,
        Area,
        Pie,
        Donut,
        Scatter
    };
    Q_ENUM(ChartType)

    /// @brief 막대/선/점 색상 결정 방식.
    enum ColorMode {
        CategoricalColors = 0, ///< 항목(또는 시리즈)마다 팔레트 색 (기존 동작, 기본값)
        SingleColor,           ///< 시리즈 단일 색 (테마 primary). 값 비교용
        ThresholdColors        ///< 값 임계치 기반: < warning = success, >= warning = warning, >= critical = error
    };
    Q_ENUM(ColorMode)

    struct DataPoint {
        QString label;
        double value;
        QColor color;       // optional per-point color
    };

    struct DataSeries {
        QString name;
        QVector<DataPoint> points;
        QColor color;
    };

    /// @brief 차트를 생성합니다.
    /// @param parent 부모 위젯
    explicit DBExplorerChart(QWidget* parent = nullptr);
    virtual ~DBExplorerChart() = default;

    // ─── Chart Type ─────────────────────────────────────────────────

    /// @brief 차트 유형을 설정합니다.
    /// @param type Bar, HorizontalBar, Line, Area, Pie, Donut, Scatter 중 하나
    void setChartType(ChartType type);
    /// @brief 현재 차트 유형을 반환합니다.
    ChartType chartType() const { return m_chartType; }

    // ─── Data ───────────────────────────────────────────────────────

    /// @brief 간단한 라벨-값 쌍으로 데이터를 설정합니다.
    /// @param data {라벨, 값} 쌍의 벡터
    void setData(const QVector<QPair<QString, double>>& data);

    /// @brief 단일 데이터 시리즈를 설정합니다.
    /// @param series 데이터 시리즈
    void setSeries(const DataSeries& series);

    /// @brief 다중 데이터 시리즈를 설정합니다 (그룹 바, 멀티 라인 차트용).
    /// @param seriesList 시리즈 목록
    void setMultiSeries(const QVector<DataSeries>& seriesList);

    /// @brief 모델에서 차트 데이터를 로드합니다.
    /// @param model 데이터 소스 모델
    /// @param labelColumn 라벨로 사용할 컬럼 인덱스
    /// @param valueColumns 값으로 사용할 컬럼 인덱스 목록
    void loadFromModel(QAbstractItemModel* model, int labelColumn,
                       const QList<int>& valueColumns);

    /// @brief 차트 데이터를 모두 지웁니다.
    void clearData();

    // ─── Appearance ─────────────────────────────────────────────────

    /// @brief 차트 제목을 설정합니다.
    void setTitle(const QString& title);
    /// @brief 범례 표시 여부를 설정합니다.
    void setShowLegend(bool show);
    /// @brief 그리드 선 표시 여부를 설정합니다.
    void setShowGrid(bool show);
    /// @brief 데이터 값 레이블 표시 여부를 설정합니다.
    void setShowValues(bool show);
    /// @brief 상단 툴바 표시 여부를 설정합니다.
    void setShowToolbar(bool show);
    /// @brief 차트 애니메이션 사용 여부를 설정합니다.
    void setAnimated(bool animated);
    /// @brief 색상 팔레트를 사용자 정의합니다.
    /// @param colors 사용할 색상 목록
    void setColorPalette(const QVector<QColor>& colors);

    /// @brief 색상 결정 방식을 설정합니다 (기본: CategoricalColors).
    /// @note 파이/도넛은 항목 구분이 필요하므로 항상 범주형 색을 사용합니다.
    void setColorMode(ColorMode mode);
    /// @brief 현재 색상 결정 방식을 반환합니다.
    ColorMode colorMode() const { return m_colorMode; }
    /// @brief ThresholdColors 모드의 임계치를 설정합니다.
    /// @param warning 이 값 이상이면 경고색
    /// @param critical 이 값 이상이면 오류색
    void setThresholds(double warning, double critical);

    /// @brief "보기 좋은" 축 눈금(1/2/5 × 10^n 간격)을 계산합니다.
    /// @param minValue 데이터 최소값
    /// @param maxValue 데이터 최대값
    /// @param targetTicks 원하는 눈금 구간 수 (대략)
    /// @return 오름차순 눈금 값 목록 (첫 값 <= minValue, 마지막 값 >= maxValue)
    static QVector<double> niceTicks(double minValue, double maxValue, int targetTicks = 5);

    // ─── Axes ───────────────────────────────────────────────────────

    /// @brief X축 라벨을 설정합니다.
    void setXAxisLabel(const QString& label);
    /// @brief Y축 라벨을 설정합니다.
    void setYAxisLabel(const QString& label);
    /// @brief Y축 범위를 수동으로 설정합니다.
    /// @param min 최소값
    /// @param max 최대값
    void setYAxisRange(double min, double max);
    /// @brief Y축 자동 스케일링 여부를 설정합니다.
    void setAutoScale(bool enabled);

    // ─── Export ──────────────────────────────────────────────────────

    /// @brief 차트를 이미지 파일로 내보냅니다.
    /// @param filePath 저장 경로
    /// @param width 이미지 너비 (px)
    /// @param height 이미지 높이 (px)
    void exportToImage(const QString& filePath, int width = 800, int height = 600);
    /// @brief 차트를 클립보드에 복사합니다.
    void copyToClipboard();

    // ─── Toolbar ────────────────────────────────────────────────────

    /// @brief 차트 상단 툴바 포인터를 반환합니다.
    QToolBar* toolbar() const { return m_toolbar; }

signals:
    /// @brief 데이터 포인트가 클릭되었을 때 발생합니다.
    /// @param seriesIndex 시리즈 인덱스
    /// @param pointIndex 포인트 인덱스
    void pointClicked(int seriesIndex, int pointIndex);
    /// @brief 차트 유형이 변경되었을 때 발생합니다.
    void chartTypeChanged(ChartType type);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void leaveEvent(QEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;

private:
    void setupUI();
    void drawBarChart(QPainter& painter, const QRect& chartArea);
    void drawLineChart(QPainter& painter, const QRect& chartArea);
    void drawPieChart(QPainter& painter, const QRect& chartArea);
    void drawScatterChart(QPainter& painter, const QRect& chartArea);
    void drawAxes(QPainter& painter, const QRect& chartArea);
    void drawGrid(QPainter& painter, const QRect& chartArea);
    void drawLegend(QPainter& painter, const QRect& area);
    void drawTitle(QPainter& painter, const QRect& area);

    QVector<QColor> defaultPalette() const;
    double maxValue() const;
    double minValue() const;
    // 내부 헬퍼 (축/색/레이아웃 공통 계산)
    QVector<double> axisTicks() const;
    double axisMax() const;
    QColor resolvePointColor(int seriesIndex, int pointIndex) const;
    QVector<QColor> effectivePalette() const;
    bool legendVisible() const;
    QRect computeChartArea() const;
    static QString formatAxisValue(double v, double step);

    ChartType m_chartType = Bar;
    QVector<DataSeries> m_series;
    QString m_title;
    QString m_xAxisLabel;
    QString m_yAxisLabel;
    double m_yMin = 0, m_yMax = -1;
    bool m_autoScale = true;
    bool m_showLegend = true;
    bool m_showGrid = true;
    bool m_showValues = true;
    bool m_animated = false;
    QVector<QColor> m_palette;
    bool m_customPalette = false;   // setColorPalette() 호출 여부 (아니면 테마 팔레트 사용)
    ColorMode m_colorMode = CategoricalColors;
    double m_warnThreshold = 0.0;
    double m_critThreshold = 0.0;
    bool m_hasThresholds = false;
    bool m_autoPointColors = false; // setData() 로 로드 → 항목별 팔레트 색 (범주형 모드)
    QToolBar* m_toolbar = nullptr;
    QComboBox* m_typeCombo = nullptr;

    // Hover tracking
    int m_hoverSeries = -1;
    int m_hoverPoint = -1;
    QRect m_lastChartArea;
};

} // namespace DBExplorerUI
