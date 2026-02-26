#include "EditorState.h"
#include "CanvasScene.h"
#include "Commands.h"
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QDebug>
#include <QCursor>

EditorState::EditorState(CanvasScene *scene) : m_scene(scene) {}

// --- SelectState ---

SelectState::SelectState(CanvasScene *scene) 
    : EditorState(scene), m_isDragging(false), m_selectedShape(nullptr), 
      m_activeHandle(HandleType::None), m_isResizing(false)
{
}

SelectState::~SelectState()
{
    clearHandles();
}

void SelectState::clearHandles()
{
    foreach (QGraphicsRectItem *handle, m_handles) {
        m_scene->removeItem(handle);
        delete handle;
    }
    m_handles.clear();
}

void SelectState::createHandles()
{
    clearHandles();
    if (!m_selectedShape) return;

    bool isLine = (m_selectedShape->shapeType() == ShapeType::Line);
    int count = isLine ? 2 : 8;

    for (int i = 0; i < count; ++i) {
        QGraphicsRectItem *handle = new QGraphicsRectItem(-4, -4, 8, 8);
        handle->setBrush(Qt::blue);
        handle->setPen(QPen(Qt::white));
        handle->setFlag(QGraphicsItem::ItemIgnoresTransformations);
        handle->setZValue(1000);
        m_scene->addItem(handle);
        m_handles.append(handle);
    }
    updateHandles();
}

void SelectState::updateHandles()
{
    if (!m_selectedShape) return;

    bool isLine = (m_selectedShape->shapeType() == ShapeType::Line);
    int expectedCount = isLine ? 2 : 8;

    if (m_handles.size() != expectedCount) {
        createHandles();
        return;
    }

    if (isLine) {
        LineShape *lineShape = dynamic_cast<LineShape*>(m_selectedShape);
        if (lineShape) {
            QPointF p1 = lineShape->mapToScene(lineShape->line().p1());
            QPointF p2 = lineShape->mapToScene(lineShape->line().p2());
            m_handles[0]->setPos(p1);
            m_handles[1]->setPos(p2);
        }
    } else {
        QRectF rect = m_selectedShape->sceneBoundingRect();
        QList<QPointF> points;
        points << rect.topLeft() 
               << QPointF(rect.center().x(), rect.top())
               << rect.topRight()
               << QPointF(rect.left(), rect.center().y())
               << QPointF(rect.right(), rect.center().y())
               << rect.bottomLeft()
               << QPointF(rect.center().x(), rect.bottom())
               << rect.bottomRight();

        for (int i = 0; i < 8; ++i) {
            m_handles[i]->setPos(points[i]);
        }
    }
}

HandleType SelectState::handleAt(const QPointF &pos)
{
    for (int i = 0; i < m_handles.size(); ++i) {
        if (m_handles[i]->contains(m_handles[i]->mapFromScene(pos))) {
            
            if (m_selectedShape && m_selectedShape->shapeType() == ShapeType::Line) {
                if (i == 0) return HandleType::TopLeft;
                if (i == 1) return HandleType::BottomRight;
            }

            // Map index to type
            switch (i) {
                case 0: return HandleType::TopLeft;
                case 1: return HandleType::Top;
                case 2: return HandleType::TopRight;
                case 3: return HandleType::Left;
                case 4: return HandleType::Right;
                case 5: return HandleType::BottomLeft;
                case 6: return HandleType::Bottom;
                case 7: return HandleType::BottomRight;
            }
        }
    }
    return HandleType::None;
}

void SelectState::handleMousePress(QGraphicsSceneMouseEvent *event)
{
    // Check handles first
    HandleType handle = handleAt(event->scenePos());
    if (handle != HandleType::None) {
        m_isResizing = true;
        m_activeHandle = handle;
        m_lastPos = event->scenePos();
        m_initialBounds = m_selectedShape->mapRectToScene(m_selectedShape->selectionRect());
        m_initialTransform = m_selectedShape->transform(); // Capture transform
        // Also capture scale for simple scaling
        return;
    }

    // Normal selection
    QGraphicsItem *item = m_scene->itemAt(event->scenePos(), QTransform());
    
    // Ignore handles in hit test (they are ours)
    if (item && item->zValue() == 1000) {
        // Should have been caught by handleAt, but just in case
        return; 
    }

    if (item) {
        // Traverse up to find top-level shape (Group support)
        QGraphicsItem *topItem = item;
        while (topItem->parentItem() != nullptr) {
             topItem = topItem->parentItem();
        }
        
        // If the top item is a Shape (it should be), select it.
        // But be careful if topItem is some other item (like a handle, but handles are filtered).
        // Our Shapes are added to scene directly or to Group.
        // So topItem should be the root Shape.
        
        item = topItem;
        
        Shape *shape = dynamic_cast<Shape*>(item);
        if (shape) {
             if (!shape->isSelected()) {
                if (!(event->modifiers() & Qt::ControlModifier)) {
                    m_scene->clearSelection();
                }
                shape->setSelected(true);
            }
            m_isDragging = true;
            m_lastPos = event->scenePos();
            m_startDragPos = event->scenePos();
            
            // Update selected shape for handles
            if (m_scene->selectedItems().size() == 1) {
                m_selectedShape = shape;
                createHandles();
            } else {
                m_selectedShape = nullptr;
                clearHandles();
            }
        }
    } else {
        if (!(event->modifiers() & Qt::ControlModifier)) {
            m_scene->clearSelection();
            m_selectedShape = nullptr;
            clearHandles();
        }
        QGraphicsView *view = m_scene->views().first();
        if (view) view->setDragMode(QGraphicsView::RubberBandDrag);
    }
}

void SelectState::handleMouseMove(QGraphicsSceneMouseEvent *event)
{
    if (m_isResizing && m_selectedShape) {
        QPointF pos = event->scenePos();
        
        if (m_selectedShape->shapeType() == ShapeType::Line) {
            LineShape *lineShape = dynamic_cast<LineShape*>(m_selectedShape);
            if (lineShape) {
                // Map scene pos to local pos
                QPointF localPos = lineShape->mapFromScene(pos);
                
                if (m_activeHandle == HandleType::TopLeft) { // Start Point
                    lineShape->setP1(localPos);
                } else if (m_activeHandle == HandleType::BottomRight) { // End Point
                    lineShape->setP2(localPos);
                }
                updateHandles();
            }
            return; // Done for Line
        }

        QRectF initialRect = m_initialBounds;
        
        QPointF center = initialRect.center();
        // The handlePos must be calculated based on the *initial* state, because we are scaling the initial transform.
        QPointF handlePos;
        
        // Calculate handle position relative to center in the initial rect
        switch (m_activeHandle) {
            case HandleType::TopLeft: handlePos = initialRect.topLeft(); break;
            case HandleType::Top: handlePos = QPointF(center.x(), initialRect.top()); break;
            case HandleType::TopRight: handlePos = initialRect.topRight(); break;
            case HandleType::Left: handlePos = QPointF(initialRect.left(), center.y()); break;
            case HandleType::Right: handlePos = QPointF(initialRect.right(), center.y()); break;
            case HandleType::BottomLeft: handlePos = initialRect.bottomLeft(); break;
            case HandleType::Bottom: handlePos = QPointF(center.x(), initialRect.bottom()); break;
            case HandleType::BottomRight: handlePos = initialRect.bottomRight(); break;
            default: break;
        }
        
        qreal dx = handlePos.x() - center.x();
        qreal dy = handlePos.y() - center.y();
        
        qreal sx = 1.0;
        qreal sy = 1.0;
        
        // We scale relative to center.
        // New distance from center / Old distance from center
        
        if (qAbs(dx) > 1.0) {
            sx = (pos.x() - center.x()) / dx;
        }
        
        if (qAbs(dy) > 1.0) {
            sy = (pos.y() - center.y()) / dy;
        }
        
        // Check for DoubleWinding shape to enforce aspect ratio
        if (m_selectedShape->shapeType() == ShapeType::DoubleWinding) {
            // Use the maximum scale factor for both dimensions to keep aspect ratio
            // Or maybe just average? Or max?
            // Usually shift-drag does this, but user requested always keep aspect ratio for this shape.
            // Let's take the one that changed most? Or just average?
            // If dragging corner, sx and sy might differ.
            // Let's just use the max magnitude to grow/shrink uniformly.
            
            // Wait, if we drag a side handle (Top, Bottom, Left, Right), one of sx/sy is 1.0.
            // If we drag Top, dy changes, dx is 0 (so sx=1).
            // So if we drag Top, we want sx to follow sy?
            
            if (m_activeHandle == HandleType::Top || m_activeHandle == HandleType::Bottom) {
                sx = sy;
            } else if (m_activeHandle == HandleType::Left || m_activeHandle == HandleType::Right) {
                sy = sx;
            } else {
                // Corner handle
                // Take the larger change to drive the scale?
                // Or simply take one?
                // Let's take the max.
                if (qAbs(sx) > qAbs(sy)) sy = sx;
                else sx = sy;
            }
        }
        
        // Apply scaling to the initial transform
        // Note: m_initialTransform already includes the rotation and initial scale.
        // We want to apply an *additional* scale factor.
        // But QTransform::scale() appends the scaling. 
        // If we want to scale around the object's center (which is usually (0,0) in local coords),
        // we can just multiply the scale.
        // However, m_initialTransform maps local to scene.
        // We want: NewTransform = LocalScale * InitialTransform
        // Or InitialTransform * SceneScale?
        
        // Let's assume we want to scale in the local coordinate system (e.g. stretching the shape).
        // Since our shapes are centered at (0,0) in local coords, scaling in local coords scales around center.
        
        QTransform scaleTrans;
        scaleTrans.scale(sx, sy);
        
        // Apply scale *before* the initial transform (local scaling)
        // Order: Local Point -> Scale -> InitialTransform -> Scene Point
        m_selectedShape->setTransform(scaleTrans * m_initialTransform);
        
        updateHandles();
    } else if (m_isDragging) {
        QPointF delta = event->scenePos() - m_lastPos;
        foreach (QGraphicsItem *item, m_scene->selectedItems()) {
            item->moveBy(delta.x(), delta.y());
        }
        m_lastPos = event->scenePos();
        updateHandles();
    }
}

void SelectState::handleMouseRelease(QGraphicsSceneMouseEvent *event)
{
    QGraphicsView *view = m_scene->views().first();
    if (view) view->setDragMode(QGraphicsView::NoDrag);

    if (m_isResizing) {
        m_isResizing = false;
        m_activeHandle = HandleType::None;
        // Push ResizeCommand (not implemented)
    }

    if (m_isDragging) {
        m_isDragging = false;
        QPointF totalDelta = event->scenePos() - m_startDragPos;
        if (totalDelta.manhattanLength() > 0.1 && !m_scene->selectedItems().isEmpty()) {
            QList<QGraphicsItem*> items = m_scene->selectedItems();
            foreach (QGraphicsItem *item, items) {
                item->moveBy(-totalDelta.x(), -totalDelta.y());
            }
            m_scene->undoStack()->push(new MoveShapeCommand(items, totalDelta));
            // Re-update handles after undo/redo logic (which moves item)
            updateHandles();
        }
    }
}

// --- DrawState ---

DrawState::DrawState(CanvasScene *scene, ShapeFactory *factory) 
    : EditorState(scene), m_factory(factory), m_currentShape(nullptr) 
{}

DrawState::~DrawState()
{
    if (m_factory) delete m_factory;
}

void DrawState::handleMousePress(QGraphicsSceneMouseEvent *event)
{
    if (event->button() != Qt::LeftButton) return;
    
    m_startPos = event->scenePos();
    m_currentShape = m_factory->createShape();
    if (m_currentShape) {
        m_currentShape->setPos(m_startPos);
        m_currentShape->setScale(0.01); 
        m_scene->addItem(m_currentShape);
        m_scene->clearSelection();
        m_currentShape->setSelected(true);
    }
}

void DrawState::handleMouseMove(QGraphicsSceneMouseEvent *event)
{
    if (m_currentShape) {
        QPointF currentPos = event->scenePos();
        qreal dist = QLineF(m_startPos, currentPos).length();
        qreal scale = dist / 50.0; 
        
        if (scale > 0.001)
            m_currentShape->setScale(scale);
    }
}

void DrawState::handleMouseRelease(QGraphicsSceneMouseEvent *event)
{
    if (m_currentShape) {
        m_scene->removeItem(m_currentShape);
        m_scene->undoStack()->push(new AddShapeCommand(m_scene, m_currentShape));
        m_currentShape = nullptr;
    }
}

// --- FormatPaintState ---

FormatPaintState::FormatPaintState(CanvasScene *scene, Shape *sourceShape)
    : EditorState(scene)
{
    m_strokeColor = sourceShape->strokeColor();
    m_strokeWidth = sourceShape->strokeWidth();
    m_fillColor = sourceShape->fillColor();
    m_isFilled = sourceShape->isFilled();
}

void FormatPaintState::handleMousePress(QGraphicsSceneMouseEvent *event)
{
    QGraphicsItem *item = m_scene->itemAt(event->scenePos(), QTransform());
    Shape *targetShape = dynamic_cast<Shape*>(item);
    
    if (targetShape) {
        m_scene->undoStack()->beginMacro("格式刷");
        
        QList<Shape*> shapes;
        shapes << targetShape;
        
        m_scene->undoStack()->push(new ChangeColorCommand(shapes, m_strokeColor, false));
        m_scene->undoStack()->push(new ChangeWidthCommand(shapes, m_strokeWidth));
        m_scene->undoStack()->push(new ChangeColorCommand(shapes, m_fillColor, true));
        
        m_scene->undoStack()->endMacro();
    } else {
        m_scene->setEditorState(new SelectState(m_scene));
    }
}

void FormatPaintState::handleMouseMove(QGraphicsSceneMouseEvent *event)
{
    Q_UNUSED(event);
}

void FormatPaintState::handleMouseRelease(QGraphicsSceneMouseEvent *event)
{
    Q_UNUSED(event);
}
