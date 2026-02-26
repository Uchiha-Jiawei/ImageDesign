#include "Commands.h"
#include <QDebug>

// --- AddShapeCommand ---

AddShapeCommand::AddShapeCommand(QGraphicsScene *scene, Shape *shape, QUndoCommand *parent)
    : QUndoCommand(parent), m_scene(scene), m_shape(shape), m_ownShape(false)
{
    setText("添加图形");
}

AddShapeCommand::~AddShapeCommand()
{
    if (m_ownShape && m_shape) {
        delete m_shape;
    }
}

void AddShapeCommand::undo()
{
    m_scene->removeItem(m_shape);
    m_ownShape = true;
}

void AddShapeCommand::redo()
{
    m_scene->addItem(m_shape);
    m_shape->clearFocus();
    m_scene->clearSelection();
    m_shape->setSelected(true);
    m_ownShape = false;
}

// --- DeleteShapeCommand ---

DeleteShapeCommand::DeleteShapeCommand(QGraphicsScene *scene, const QList<QGraphicsItem*> &items, QUndoCommand *parent)
    : QUndoCommand(parent), m_scene(scene)
{
    setText("删除图形");
    foreach (QGraphicsItem *item, items) {
        Shape *shape = dynamic_cast<Shape*>(item);
        if (shape) {
            m_shapes.append(shape);
        }
    }
}

void DeleteShapeCommand::undo()
{
    foreach (Shape *shape, m_shapes) {
        m_scene->addItem(shape);
    }
}

void DeleteShapeCommand::redo()
{
    foreach (Shape *shape, m_shapes) {
        m_scene->removeItem(shape);
    }
}

// --- MoveShapeCommand ---

MoveShapeCommand::MoveShapeCommand(const QList<QGraphicsItem*> &items, const QPointF &delta, QUndoCommand *parent)
    : QUndoCommand(parent), m_delta(delta)
{
    setText("移动图形");
    foreach (QGraphicsItem *item, items) {
        Shape *shape = dynamic_cast<Shape*>(item);
        if (shape) {
            m_shapes.append(shape);
        }
    }
}

void MoveShapeCommand::undo()
{
    foreach (Shape *shape, m_shapes) {
        shape->moveBy(-m_delta.x(), -m_delta.y());
    }
}

void MoveShapeCommand::redo()
{
    foreach (Shape *shape, m_shapes) {
        shape->moveBy(m_delta.x(), m_delta.y());
    }
}

// --- GroupCommand ---

GroupCommand::GroupCommand(QGraphicsScene *scene, const QList<QGraphicsItem*> &items, QUndoCommand *parent)
    : QUndoCommand(parent), m_scene(scene), m_group(nullptr), m_ownGroup(false)
{
    setText("组合图形");
    foreach (QGraphicsItem *item, items) {
        Shape *shape = dynamic_cast<Shape*>(item);
        if (shape) {
            m_items.append(shape);
        }
    }
}

GroupCommand::~GroupCommand()
{
    if (m_ownGroup && m_group) {
        delete m_group;
    }
}

void GroupCommand::undo()
{
    m_scene->removeItem(m_group);
    
    foreach (Shape *item, m_items) {
        item->setParentItem(nullptr);
        m_scene->addItem(item);
        // We assume redo() sets pos correctly, and undo needs to restore.
        // Wait, if we undo, items are just children of scene, but their pos is relative to group!
        // We need to map pos back to scene.
        
        QPointF scenePos = m_group->mapToScene(item->pos());
        item->setPos(scenePos);
        item->setSelected(true);
    }
    
    m_ownGroup = true;
}

void GroupCommand::redo()
{
    if (!m_group) {
        m_group = new GroupShape();
    }
    
    m_scene->addItem(m_group);
    
    QRectF rect;
    foreach (Shape *item, m_items) {
        if (rect.isNull()) rect = item->sceneBoundingRect();
        else rect = rect.united(item->sceneBoundingRect());
    }
    
    m_group->setPos(rect.center());
    
    foreach (Shape *item, m_items) {
        QPointF scenePos = item->scenePos();
        m_scene->removeItem(item); 
        item->setParentItem(m_group);
        item->setPos(m_group->mapFromScene(scenePos));
    }
    
    m_scene->clearSelection();
    m_group->setSelected(true);
    m_ownGroup = false;
}

// --- UngroupCommand ---

UngroupCommand::UngroupCommand(QGraphicsScene *scene, GroupShape *group, QUndoCommand *parent)
    : QUndoCommand(parent), m_scene(scene), m_group(group)
{
    setText("取消组合");
    m_items = group->shapes();
}

void UngroupCommand::undo()
{
    m_scene->addItem(m_group);
    foreach (Shape *item, m_items) {
        QPointF scenePos = item->scenePos();
        m_scene->removeItem(item);
        item->setParentItem(m_group);
        item->setPos(m_group->mapFromScene(scenePos));
    }
    m_scene->clearSelection();
    m_group->setSelected(true);
}

void UngroupCommand::redo()
{
    m_scene->removeItem(m_group);
    foreach (Shape *item, m_items) {
        QPointF scenePos = item->scenePos();
        item->setParentItem(nullptr);
        m_scene->addItem(item);
        item->setPos(scenePos);
        item->setSelected(true);
    }
}

// --- ChangeColorCommand ---

ChangeColorCommand::ChangeColorCommand(const QList<Shape*> &shapes, const QColor &newColor, bool isFill, QUndoCommand *parent)
    : QUndoCommand(parent), m_newColor(newColor), m_isFill(isFill)
{
    setText("修改颜色");
    foreach (Shape *shape, shapes) {
        ShapeState state;
        state.shape = shape;
        state.oldColor = isFill ? shape->fillColor() : shape->strokeColor();
        m_states.append(state);
    }
}

void ChangeColorCommand::undo()
{
    foreach (const ShapeState &state, m_states) {
        if (m_isFill) state.shape->setFillColor(state.oldColor);
        else state.shape->setStrokeColor(state.oldColor);
    }
}

void ChangeColorCommand::redo()
{
    foreach (const ShapeState &state, m_states) {
        if (m_isFill) state.shape->setFillColor(m_newColor);
        else state.shape->setStrokeColor(m_newColor);
    }
}

// --- ChangeWidthCommand ---

ChangeWidthCommand::ChangeWidthCommand(const QList<Shape*> &shapes, int newWidth, QUndoCommand *parent)
    : QUndoCommand(parent), m_newWidth(newWidth)
{
    setText("修改线宽");
    foreach (Shape *shape, shapes) {
        ShapeState state;
        state.shape = shape;
        state.oldWidth = shape->strokeWidth();
        m_states.append(state);
    }
}

void ChangeWidthCommand::undo()
{
    foreach (const ShapeState &state, m_states) {
        state.shape->setStrokeWidth(state.oldWidth);
    }
}

void ChangeWidthCommand::redo()
{
    foreach (const ShapeState &state, m_states) {
        state.shape->setStrokeWidth(m_newWidth);
    }
}

// --- ChangeFillStateCommand ---

ChangeFillStateCommand::ChangeFillStateCommand(const QList<Shape*> &shapes, bool filled, QUndoCommand *parent)
    : QUndoCommand(parent), m_newFilled(filled)
{
    setText("修改填充状态");
    foreach (Shape *shape, shapes) {
        ShapeState state;
        state.shape = shape;
        state.oldFilled = shape->isFilled();
        m_states.append(state);
    }
}

void ChangeFillStateCommand::undo()
{
    foreach (const ShapeState &state, m_states) {
        state.shape->setIsFilled(state.oldFilled);
    }
}

void ChangeFillStateCommand::redo()
{
    foreach (const ShapeState &state, m_states) {
        state.shape->setIsFilled(m_newFilled);
    }
}

// --- RotateShapeCommand ---

RotateShapeCommand::RotateShapeCommand(const QList<QGraphicsItem*> &items, qreal angle, QUndoCommand *parent)
    : QUndoCommand(parent), m_angle(angle)
{
    setText("旋转图形");
    foreach (QGraphicsItem *item, items) {
        Shape *shape = dynamic_cast<Shape*>(item);
        if (shape) {
            m_shapes.append(shape);
        }
    }
}

void RotateShapeCommand::undo()
{
    foreach (Shape *shape, m_shapes) {
        shape->setRotation(shape->rotation() - m_angle);
    }
}

void RotateShapeCommand::redo()
{
    foreach (Shape *shape, m_shapes) {
        shape->setRotation(shape->rotation() + m_angle);
    }
}
