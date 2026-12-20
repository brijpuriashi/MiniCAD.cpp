#include <algorithm>
#include <cmath>
#include <QGraphicsItem>
#include <QAction>
#include <QApplication>
#include <QBrush>
#include <QGraphicsEllipseItem>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QMainWindow>
#include <QMouseEvent>
#include <QPen>
#include <QTimer>
#include <QToolBar>
#include <QKeyEvent>
#include "shapes.h"
#include <memory>
#include <utility>
#include <vector>

class CadView : public QGraphicsView
{
public:
    enum class Tool
    {
        Selector,
        Line,
        Circle,
        Rectangle
    };

    explicit CadView(QGraphicsScene *scene)
        : QGraphicsView(scene) {}

    void setTool(Tool newTool)
    {
        tool = newTool;
        hasStartPoint = false;

        // Clear any temporary point markers from an unfinished drawing.
        removeMarker(centerMarker);
        removeMarker(firstCornerMarker);
        removeMarker(lineStartMarker);
    }

protected:
    void mousePressEvent(QMouseEvent *event) override
    {
        QPointF point = mapToScene(event->pos());
        if (tool == Tool::Selector)
        {
            QGraphicsView::mousePressEvent(event);
            return;
        }
        if (!hasStartPoint)
        {
            startPoint = point;
            hasStartPoint = true;

            if (tool == Tool::Circle)
            {
                centerMarker = scene()->addEllipse(
                    point.x() - 5,
                    point.y() - 5,
                    10,
                    10,
                    QPen(Qt::darkGreen),
                    QBrush(Qt::green));
            }
            else if (tool == Tool::Rectangle)
            {
                lineStartMarker = scene()->addEllipse(
                    point.x() - 3,
                    point.y() - 3,
                    6,
                    6,
                    QPen(Qt::red),
                    QBrush(Qt::red));
            }
            else if (tool == Tool::Line)
            {
                scene()->addEllipse(
                    point.x() - 3,
                    point.y() - 3,
                    6,
                    6,
                    QPen(Qt::red),
                    QBrush(Qt::red));
            }

            return;
        }

        if (tool == Tool::Line)
        {
            auto lineShape = std::make_unique<Line>(
                Point{startPoint.x(), startPoint.y()},
                Point{point.x(), point.y()});

            const Point &start = lineShape->start();
            const Point &end = lineShape->end();
            auto *item = scene()->addLine(
                start.x, start.y, end.x, end.y, QPen(Qt::blue, 2));

            item->setFlag(QGraphicsItem::ItemIsSelectable);
            item->setFlag(QGraphicsItem::ItemIsMovable);
            shapes.push_back(std::move(lineShape));
        }
        else if (tool == Tool::Rectangle)
        {
            const double left = std::min(startPoint.x(), point.x());
            const double top = std::min(startPoint.y(), point.y());
            const double width = std::abs(point.x() - startPoint.x());
            const double height = std::abs(point.y() - startPoint.y());

            auto rectangleShape = std::make_unique<Rectangle>(
                Point{left, top}, width, height);
            const Point &topLeft = rectangleShape->topLeft();
            auto *item = scene()->addRect(
                topLeft.x, topLeft.y,
                rectangleShape->width(), rectangleShape->height(),
                QPen(Qt::darkBlue, 2));

            item->setFlag(QGraphicsItem::ItemIsSelectable);
            item->setFlag(QGraphicsItem::ItemIsMovable);
            shapes.push_back(std::move(rectangleShape));

            auto *secondCornerMarker = scene()->addEllipse(
                point.x() - 5,
                point.y() - 5,
                10,
                10,
                QPen(Qt::darkBlue),
                QBrush(Qt::blue));

            QGraphicsEllipseItem *first = firstCornerMarker;
            QGraphicsScene *drawingScene = scene();
            QTimer::singleShot(700, this, [drawingScene, first, secondCornerMarker]()
                               {
                drawingScene->removeItem(first);
                delete first;
                drawingScene->removeItem(secondCornerMarker);
                delete secondCornerMarker; });
            firstCornerMarker = nullptr;
        }
        else if (tool == Tool::Circle)
        {
            const double radius = std::hypot(
                point.x() - startPoint.x(),
                point.y() - startPoint.y());
            auto circleShape = std::make_unique<Circle>(
                Point{startPoint.x(), startPoint.y()}, radius);

            const Point &center = circleShape->center();
            const double modelRadius = circleShape->radius();
            auto *item = scene()->addEllipse(
                center.x - modelRadius,
                center.y - modelRadius,
                modelRadius * 2,
                modelRadius * 2,
                QPen(Qt::darkGreen, 2));

            item->setFlag(QGraphicsItem::ItemIsSelectable);
            item->setFlag(QGraphicsItem::ItemIsMovable);
            shapes.push_back(std::move(circleShape));
            removeMarker(lineStartMarker);
            removeMarker(centerMarker);
        }

        hasStartPoint = false;
    }

    void keyPressEvent(QKeyEvent *event) override
    {
        if (event->key() == Qt::Key_Delete)
        {
            const auto selectedItems = scene()->selectedItems();
            for (QGraphicsItem *item : selectedItems)
            {
                scene()->removeItem(item);
                delete item;
            }
            return;
        }

        QGraphicsView::keyPressEvent(event);
    }

private:
    std::vector<std::unique_ptr<::Shape>> shapes;
    Tool tool = Tool::Line;
    bool hasStartPoint = false;
    QPointF startPoint;
    QGraphicsEllipseItem *lineStartMarker = nullptr;
    QGraphicsEllipseItem *centerMarker = nullptr;
    QGraphicsEllipseItem *firstCornerMarker = nullptr;

    void removeMarker(QGraphicsEllipseItem *&marker)
    {
        if (marker != nullptr)
        {
            scene()->removeItem(marker);
            delete marker;
            marker = nullptr;
        }
    }
};

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QGraphicsScene scene;
    scene.setSceneRect(0, 0, 800, 600);

    QMainWindow window;
    auto *view = new CadView(&scene);

    window.setWindowTitle("MiniCAD");
    window.setCentralWidget(view);
    QToolBar *toolbar = window.addToolBar("Drawing tools");

    QAction *selectAction = toolbar->addAction("Select");
    QObject::connect(selectAction, &QAction::triggered,
                     [view]()
                     { view->setTool(CadView::Tool::Selector); });

    QAction *lineAction = toolbar->addAction("Line");
    QAction *circleAction = toolbar->addAction("Circle");
    QAction *rectangleAction = toolbar->addAction("Rectangle");

    QObject::connect(lineAction, &QAction::triggered,
                     [view]()
                     { view->setTool(CadView::Tool::Line); });

    QObject::connect(circleAction, &QAction::triggered,
                     [view]()
                     { view->setTool(CadView::Tool::Circle); });

    QObject::connect(rectangleAction, &QAction::triggered,
                     [view]()
                     { view->setTool(CadView::Tool::Rectangle); });

    window.resize(900, 700);
    window.show();

    return app.exec();
}