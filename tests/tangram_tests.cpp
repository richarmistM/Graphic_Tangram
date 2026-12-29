#include "canvaswidget.h"
#include "drawengine.h"
#include "tangramgame.h"
#include "basetool.h"
#include <QtTest>

class CountingCanvas : public CanvasWidget
{
public:
    using CanvasWidget::CanvasWidget;
    int paints = 0;
    void paintEvent(QPaintEvent* event) override
    {
        ++paints;
        CanvasWidget::paintEvent(event);
    }
};

class TangramTests : public QObject
{
    Q_OBJECT
private slots:
    void canvasRepaintsOnDemand()
    {
        DrawEngine engine(320, 240);
        BaseTool tool;
        CountingCanvas canvas(&engine);
        canvas.show();
        QVERIFY(QTest::qWaitForWindowExposed(&canvas));
        QTest::qWait(60);
        const int idle = canvas.paints;
        QVERIFY(idle > 0);
        QTest::qWait(150);
        QCOMPARE(canvas.paints, idle);
        canvas.setTool(&tool);
        QTRY_VERIFY(canvas.paints > idle);
        const int beforeClick = canvas.paints;
        QTest::mouseClick(&canvas, Qt::LeftButton);
        QTRY_VERIFY(canvas.paints > beforeClick);
    }

    void frontPieceWins()
    {
        DrawEngine engine(800, 600);
        TangramGame game(&engine);
        game.initialize();
        const auto first = game.pieces()[0];
        const auto second = game.pieces()[1];
        second->setPose(first->pose());
        const QPoint center = first->currentCentroid().toPoint();
        game.bringToFront(second);
        QCOMPARE(game.pieceAt(center), second);
        game.bringToFront(first);
        QCOMPARE(game.pieceAt(center), first);
    }

    void scatterCancelsDemo()
    {
        DrawEngine engine(800, 600);
        TangramGame game(&engine);
        game.initialize();
        const auto origin = game.pieces()[0]->currentCentroid();
        game.startDemo();
        QVERIFY(game.isAnimating());
        game.scatter();
        QVERIFY(!game.isAnimating());
        QTest::qWait(80);
        QCOMPARE(game.pieces()[0]->currentCentroid(), origin);
        QCOMPARE(game.interactiveTarget(), TangramFigure::Free);
    }

    void demoFinishesOnce()
    {
        DrawEngine engine(800, 600);
        TangramGame game(&engine);
        QSignalSpy finished(&game, &TangramGame::demoFinished);
        game.startDemo(TangramFigure::Square);
        QTRY_COMPARE_WITH_TIMEOUT(finished.count(), 1, 5000);
        QVERIFY(!game.isAnimating());
        QCOMPARE(game.interactiveTarget(), TangramFigure::Square);
    }
};

QTEST_MAIN(TangramTests)
#include "tangram_tests.moc"
