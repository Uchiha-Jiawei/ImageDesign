#ifndef CANVASVIEW_H
#define CANVASVIEW_H

#include <QGraphicsView>

class CanvasScene;

class CanvasView : public QGraphicsView
{
    Q_OBJECT
public:
    CanvasView(CanvasScene *scene, QWidget *parent = nullptr);

protected:
    void resizeEvent(QResizeEvent *event) override;
};

#endif // CANVASVIEW_H
