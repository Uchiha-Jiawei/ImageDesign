#ifndef COMMANDS_H
#define COMMANDS_H

#include <QUndoCommand>
#include <QGraphicsScene>
#include "Shape.h"
#include "GroupShape.h"
#include <QList>
#include <QColor>

class AddShapeCommand : public QUndoCommand
{
public:
    AddShapeCommand(QGraphicsScene *scene, Shape *shape, QUndoCommand *parent = nullptr);
    ~AddShapeCommand(); 

    void undo() override;
    void redo() override;

private:
    QGraphicsScene *m_scene;
    Shape *m_shape;
    bool m_ownShape;
};

class DeleteShapeCommand : public QUndoCommand
{
public:
    DeleteShapeCommand(QGraphicsScene *scene, const QList<QGraphicsItem*> &items, QUndoCommand *parent = nullptr);
    
    void undo() override;
    void redo() override;

private:
    QGraphicsScene *m_scene;
    QList<Shape*> m_shapes;
};

class MoveShapeCommand : public QUndoCommand
{
public:
    MoveShapeCommand(const QList<QGraphicsItem*> &items, const QPointF &delta, QUndoCommand *parent = nullptr);
    
    void undo() override;
    void redo() override;

private:
    QList<Shape*> m_shapes;
    QPointF m_delta;
};

class GroupCommand : public QUndoCommand
{
public:
    GroupCommand(QGraphicsScene *scene, const QList<QGraphicsItem*> &items, QUndoCommand *parent = nullptr);
    ~GroupCommand();

    void undo() override;
    void redo() override;

private:
    QGraphicsScene *m_scene;
    QList<Shape*> m_items;
    GroupShape *m_group;
    bool m_ownGroup;
};

class UngroupCommand : public QUndoCommand
{
public:
    UngroupCommand(QGraphicsScene *scene, GroupShape *group, QUndoCommand *parent = nullptr);
    
    void undo() override;
    void redo() override;

private:
    QGraphicsScene *m_scene;
    GroupShape *m_group;
    QList<Shape*> m_items; 
};

// --- Property Commands ---

class ChangeColorCommand : public QUndoCommand
{
public:
    ChangeColorCommand(const QList<Shape*> &shapes, const QColor &newColor, bool isFill, QUndoCommand *parent = nullptr);
    
    void undo() override;
    void redo() override;

private:
    struct ShapeState {
        Shape *shape;
        QColor oldColor;
    };
    QList<ShapeState> m_states;
    QColor m_newColor;
    bool m_isFill;
};

class ChangeWidthCommand : public QUndoCommand
{
public:
    ChangeWidthCommand(const QList<Shape*> &shapes, int newWidth, QUndoCommand *parent = nullptr);
    
    void undo() override;
    void redo() override;

private:
    struct ShapeState {
        Shape *shape;
        int oldWidth;
    };
    QList<ShapeState> m_states;
    int m_newWidth;
};

class ChangeFillStateCommand : public QUndoCommand
{
public:
    ChangeFillStateCommand(const QList<Shape*> &shapes, bool filled, QUndoCommand *parent = nullptr);
    
    void undo() override;
    void redo() override;

private:
    struct ShapeState {
        Shape *shape;
        bool oldFilled;
    };
    QList<ShapeState> m_states;
    bool m_newFilled;
};

class RotateShapeCommand : public QUndoCommand
{
public:
    RotateShapeCommand(const QList<QGraphicsItem*> &items, qreal angle, QUndoCommand *parent = nullptr);
    
    void undo() override;
    void redo() override;

private:
    QList<Shape*> m_shapes;
    qreal m_angle;
};

#endif // COMMANDS_H
