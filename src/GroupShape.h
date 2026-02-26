#ifndef GROUPSHAPE_H
#define GROUPSHAPE_H

#include "Shape.h"
#include <QList>

class GroupShape : public Shape
{
public:
    GroupShape(QGraphicsItem *parent = nullptr);
    ~GroupShape() override;

    void addShape(Shape *shape);
    void removeShape(Shape *shape);
    QList<Shape*> shapes() const;

    // Shape interface
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    Shape* clone() const override;
    ShapeType shapeType() const override { return ShapeType::Group; }

private:
    // We rely on QGraphicsItem's child management for rendering/transform,
    // but we might keep a list for convenience if needed.
    // Actually QGraphicsItem::childItems() returns all children.
};

#endif // GROUPSHAPE_H
