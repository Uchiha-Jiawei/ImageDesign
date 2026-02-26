#ifndef EDITORSTATE_H
#define EDITORSTATE_H

#include <QGraphicsSceneMouseEvent>
#include <QGraphicsRectItem>
#include "Shape.h"
#include "ShapeFactory.h"

class CanvasScene;

enum class HandleType {
    None,
    TopLeft, Top, TopRight,
    Left, Right,
    BottomLeft, Bottom, BottomRight
};

class EditorState
{
public:
    EditorState(CanvasScene *scene);
    virtual ~EditorState() = default;

    // Handle methods (delegated from Context)
    virtual void handleMousePress(QGraphicsSceneMouseEvent *event) = 0;
    virtual void handleMouseMove(QGraphicsSceneMouseEvent *event) = 0;
    virtual void handleMouseRelease(QGraphicsSceneMouseEvent *event) = 0;

protected:
    CanvasScene *m_scene; // Context reference
};

class SelectState : public EditorState
{
public:
    SelectState(CanvasScene *scene);
    ~SelectState();
    
    void handleMousePress(QGraphicsSceneMouseEvent *event) override;
    void handleMouseMove(QGraphicsSceneMouseEvent *event) override;
    void handleMouseRelease(QGraphicsSceneMouseEvent *event) override;

private:
    // ... existing private members ...
    void updateHandles();
    void createHandles();
    void clearHandles();
    HandleType handleAt(const QPointF &pos);
    void setCursorForHandle(HandleType handle);

    QPointF m_lastPos;
    bool m_isDragging;
    QPointF m_startDragPos;
    
    QList<QGraphicsRectItem*> m_handles;
    Shape *m_selectedShape;
    HandleType m_activeHandle;
    bool m_isResizing;
    
    QRectF m_initialBounds;
    QPointF m_initialPos;
    QTransform m_initialTransform;
};

class DrawState : public EditorState
{
public:
    DrawState(CanvasScene *scene, ShapeFactory *factory);
    ~DrawState();
    
    void handleMousePress(QGraphicsSceneMouseEvent *event) override;
    void handleMouseMove(QGraphicsSceneMouseEvent *event) override;
    void handleMouseRelease(QGraphicsSceneMouseEvent *event) override;

private:
    ShapeFactory *m_factory;
    Shape *m_currentShape;
    QPointF m_startPos;
};

class FormatPaintState : public EditorState
{
public:
    FormatPaintState(CanvasScene *scene, Shape *sourceShape);
    void handleMousePress(QGraphicsSceneMouseEvent *event) override;
    void handleMouseMove(QGraphicsSceneMouseEvent *event) override;
    void handleMouseRelease(QGraphicsSceneMouseEvent *event) override;

private:
    QColor m_strokeColor;
    int m_strokeWidth;
    QColor m_fillColor;
    bool m_isFilled;
};

#endif // EDITORSTATE_H
