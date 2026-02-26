#include "GroupShape.h"
#include <QPainter>
#include <QStyleOptionGraphicsItem>

GroupShape::GroupShape(QGraphicsItem *parent) : Shape(parent)
{
    // Group usually doesn't have its own stroke/fill, 
    // or if it does, it applies to children?
    // Composite pattern says operations apply recursively.
    // If we set color on Group, it should set color on children.
    // We can override setters in Shape or connect signals.
}

GroupShape::~GroupShape()
{
    // Children are automatically deleted by QGraphicsItem destructor
    // But if we want to preserve them (e.g. ungroup), we must reparent them before deleting Group.
}

void GroupShape::addShape(Shape *shape)
{
    shape->setParentItem(this);
    // Disable selection for child items so only the group is selectable
    shape->setFlag(QGraphicsItem::ItemIsSelectable, false);
    shape->setFlag(QGraphicsItem::ItemIsMovable, false);
}

void GroupShape::removeShape(Shape *shape)
{
    if (shape->parentItem() == this) {
        shape->setParentItem(nullptr);
        // Re-enable selection for child items
        shape->setFlag(QGraphicsItem::ItemIsSelectable, true);
        shape->setFlag(QGraphicsItem::ItemIsMovable, true);
    }
}

QList<Shape*> GroupShape::shapes() const
{
    QList<Shape*> list;
    foreach (QGraphicsItem *item, childItems()) {
        Shape *s = dynamic_cast<Shape*>(item);
        if (s) list.append(s);
    }
    return list;
}

QRectF GroupShape::boundingRect() const
{
    return childrenBoundingRect();
}

void GroupShape::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    // QGraphicsItem handles children painting automatically.
    // We only need to draw selection border if selected.
    Q_UNUSED(painter);
    Q_UNUSED(option);
    Q_UNUSED(widget);
    
    // We can draw a bounding box if selected
    if (option->state & QStyle::State_Selected) {
        painter->setPen(QPen(Qt::blue, 1, Qt::DashLine));
        painter->setBrush(Qt::NoBrush);
        painter->drawRect(boundingRect());
    }
}

Shape* GroupShape::clone() const
{
    GroupShape *group = new GroupShape();
    group->setPos(pos());
    group->setRotation(rotation());
    group->setScale(scale());
    
    foreach (Shape *child, shapes()) {
        Shape *childClone = child->clone();
        group->addShape(childClone);
        // childClone pos is local to group, which is correct because clone copies local pos
    }
    
    return group;
}
