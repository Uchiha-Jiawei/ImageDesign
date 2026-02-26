#include "Shape.h"
#include <QPainter>
#include <QStyleOptionGraphicsItem>

Shape::Shape(QGraphicsItem *parent)
    : QGraphicsObject(parent),
      m_strokeColor(Qt::black),
      m_strokeWidth(2),
      m_fillColor(Qt::white),
      m_isFilled(false)
{
    setFlags(QGraphicsItem::ItemIsSelectable | QGraphicsItem::ItemIsMovable | QGraphicsItem::ItemSendsGeometryChanges);
}

void Shape::setStrokeColor(const QColor &color)
{
    if (m_strokeColor != color) {
        m_strokeColor = color;
        update();
        emit propertyChanged();
    }
}

QColor Shape::strokeColor() const
{
    return m_strokeColor;
}

void Shape::setStrokeWidth(int width)
{
    if (m_strokeWidth != width) {
        m_strokeWidth = width;
        update();
        emit propertyChanged();
    }
}

int Shape::strokeWidth() const
{
    return m_strokeWidth;
}

void Shape::setFillColor(const QColor &color)
{
    if (m_fillColor != color) {
        m_fillColor = color;
        update();
        emit propertyChanged();
    }
}

QColor Shape::fillColor() const
{
    return m_fillColor;
}

void Shape::setIsFilled(bool filled)
{
    if (m_isFilled != filled) {
        m_isFilled = filled;
        update();
        emit propertyChanged();
    }
}

bool Shape::isFilled() const
{
    return m_isFilled;
}

void Shape::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(widget);
    setupPainter(painter);
    
    // Draw selection border if selected
    if (option->state & QStyle::State_Selected) {
        painter->setPen(QPen(Qt::blue, 1, Qt::DashLine));
        painter->setBrush(Qt::NoBrush);
        painter->drawRect(boundingRect());
    }
}

void Shape::setupPainter(QPainter *painter)
{
    QPen pen(m_strokeColor, m_strokeWidth);
    painter->setPen(pen);
    
    if (m_isFilled) {
        painter->setBrush(QBrush(m_fillColor));
    } else {
        painter->setBrush(Qt::NoBrush);
    }
}

// --- Circle ---
CircleShape::CircleShape(QGraphicsItem *parent) : Shape(parent) {}

QRectF CircleShape::boundingRect() const { return QRectF(-50, -50, 100, 100); }

void CircleShape::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    setupPainter(painter);
    painter->drawEllipse(boundingRect());
    Shape::paint(painter, option, widget); // Draw selection
}

Shape* CircleShape::clone() const
{
    CircleShape* s = new CircleShape();
    s->setPos(pos());
    s->setRotation(rotation());
    s->setScale(scale());
    s->setStrokeColor(strokeColor());
    s->setStrokeWidth(strokeWidth());
    s->setFillColor(fillColor());
    s->setIsFilled(isFilled());
    return s;
}

// --- Rectangle ---
RectangleShape::RectangleShape(QGraphicsItem *parent) : Shape(parent) {}

QRectF RectangleShape::boundingRect() const { return QRectF(-50, -50, 100, 100); }

void RectangleShape::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    setupPainter(painter);
    painter->drawRect(boundingRect());
    Shape::paint(painter, option, widget);
}

Shape* RectangleShape::clone() const
{
    RectangleShape* s = new RectangleShape();
    s->setPos(pos());
    s->setRotation(rotation());
    s->setScale(scale());
    s->setStrokeColor(strokeColor());
    s->setStrokeWidth(strokeWidth());
    s->setFillColor(fillColor());
    s->setIsFilled(isFilled());
    return s;
}

// --- Line ---
LineShape::LineShape(QGraphicsItem *parent) : Shape(parent), m_line(-50, -50, 50, 50) {}

QRectF LineShape::boundingRect() const { 
    // Return rect containing the line plus some padding for pen width
    qreal penWidth = strokeWidth();
    return QRectF(m_line.p1(), m_line.p2()).normalized().adjusted(-penWidth, -penWidth, penWidth, penWidth);
}

void LineShape::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    QPen pen(m_strokeColor, m_strokeWidth);
    painter->setPen(pen);
    painter->drawLine(m_line); 
    Shape::paint(painter, option, widget);
}

Shape* LineShape::clone() const
{
    LineShape* s = new LineShape();
    s->setPos(pos());
    s->setRotation(rotation());
    s->setScale(scale());
    s->setStrokeColor(strokeColor());
    s->setStrokeWidth(strokeWidth());
    s->setLine(m_line);
    return s;
}

void LineShape::setLine(const QLineF &line) {
    if (m_line != line) {
        prepareGeometryChange();
        m_line = line;
        update();
    }
}

QLineF LineShape::line() const {
    return m_line;
}

void LineShape::setP1(const QPointF &p) {
    setLine(QLineF(p, m_line.p2()));
}

void LineShape::setP2(const QPointF &p) {
    setLine(QLineF(m_line.p1(), p));
}

// --- Triangle ---
TriangleShape::TriangleShape(QGraphicsItem *parent) : Shape(parent) {}

QRectF TriangleShape::boundingRect() const { return QRectF(-50, -50, 100, 100); }

void TriangleShape::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    setupPainter(painter);
    QPolygonF polygon;
    polygon << QPointF(0, -50) << QPointF(50, 50) << QPointF(-50, 50);
    painter->drawPolygon(polygon);
    Shape::paint(painter, option, widget);
}

Shape* TriangleShape::clone() const
{
    TriangleShape* s = new TriangleShape();
    s->setPos(pos());
    s->setRotation(rotation());
    s->setScale(scale());
    s->setStrokeColor(strokeColor());
    s->setStrokeWidth(strokeWidth());
    s->setFillColor(fillColor());
    s->setIsFilled(isFilled());
    return s;
}

// --- Diamond ---
DiamondShape::DiamondShape(QGraphicsItem *parent) : Shape(parent) {}

QRectF DiamondShape::boundingRect() const { return QRectF(-50, -50, 100, 100); }

void DiamondShape::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    setupPainter(painter);
    QPolygonF polygon;
    polygon << QPointF(0, -50) << QPointF(50, 0) << QPointF(0, 50) << QPointF(-50, 0);
    painter->drawPolygon(polygon);
    Shape::paint(painter, option, widget);
}

Shape* DiamondShape::clone() const
{
    DiamondShape* s = new DiamondShape();
    s->setPos(pos());
    s->setRotation(rotation());
    s->setScale(scale());
    s->setStrokeColor(strokeColor());
    s->setStrokeWidth(strokeWidth());
    s->setFillColor(fillColor());
    s->setIsFilled(isFilled());
    return s;
}

// --- Star ---
StarShape::StarShape(QGraphicsItem *parent) : Shape(parent) {}

QRectF StarShape::boundingRect() const { return QRectF(-50, -50, 100, 100); }

void StarShape::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    setupPainter(painter);
    // Draw a 5-pointed star
    QPolygonF polygon;
    // Simple logic for star points
    // Outer radius 50, inner radius 20
    for (int i = 0; i < 5; ++i) {
        double angle = 2 * M_PI * i / 5 - M_PI / 2;
        polygon << QPointF(50 * cos(angle), 50 * sin(angle));
        angle += 2 * M_PI / 10;
        polygon << QPointF(20 * cos(angle), 20 * sin(angle));
    }
    painter->drawPolygon(polygon);
    Shape::paint(painter, option, widget);
}

Shape* StarShape::clone() const
{
    StarShape* s = new StarShape();
    s->setPos(pos());
    s->setRotation(rotation());
    s->setScale(scale());
    s->setStrokeColor(strokeColor());
    s->setStrokeWidth(strokeWidth());
    s->setFillColor(fillColor());
    s->setIsFilled(isFilled());
    return s;
}

// --- DoubleWinding ---
DoubleWindingShape::DoubleWindingShape(QGraphicsItem *parent) : Shape(parent) {}

QRectF DoubleWindingShape::selectionRect() const {
    return QRectF(-25, -40, 50, 80);//设置中心为（00），宽高比为5：8
}

QRectF DoubleWindingShape::boundingRect() const {
    qreal pw = strokeWidth();
    // Return the selection rect adjusted by pen width.
    // Note: The extending lines will be drawn outside this rect, which is user requested behavior.
    return selectionRect().adjusted(-pw, -pw, pw, pw);
}

void DoubleWindingShape::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(widget);
    setupPainter(painter);
    
    QRectF r = selectionRect();
    qreal w = r.width();
    
    // User Requirement: Diameter equals the width of the selection rect
    // User Requirement: Selection border encloses the two circles.
    
    qreal diameter = w;
    qreal radius = diameter / 2.0;
    qreal centerX = r.center().x();
    
    // Position circles to be tangent to the top and bottom of the selection rect
    // Top Circle Center Y = Top Edge + Radius
    qreal topCenterY = r.top() + radius;
    
    // Bottom Circle Center Y = Bottom Edge - Radius
    qreal bottomCenterY = r.bottom() - radius;
    
    // Draw Top Circle
    painter->drawEllipse(QPointF(centerX, topCenterY), radius, radius);
    
    // Draw Bottom Circle
    painter->drawEllipse(QPointF(centerX, bottomCenterY), radius, radius);
    
    // Draw Lines (Length = Radius)
    // Extending outwards from the circles
    
    // Top Line: From top of top circle (r.top()) UP by radius
    painter->drawLine(QLineF(centerX, r.top(), centerX, r.top() - radius));
    
    // Bottom Line: From bottom of bottom circle (r.bottom()) DOWN by radius
    painter->drawLine(QLineF(centerX, r.bottom(), centerX, r.bottom() + radius));
    
    // Draw custom selection border
    if (option->state & QStyle::State_Selected) {
        painter->save();
        painter->setPen(QPen(Qt::blue, 1, Qt::DashLine));
        painter->setBrush(Qt::NoBrush);
        painter->drawRect(r);
        painter->restore();
    }
}

Shape* DoubleWindingShape::clone() const
{
    DoubleWindingShape* s = new DoubleWindingShape();
    s->setPos(pos());
    s->setRotation(rotation());
    s->setScale(scale());
    s->setStrokeColor(strokeColor());
    s->setStrokeWidth(strokeWidth());
    s->setFillColor(fillColor());
    s->setIsFilled(isFilled());
    return s;
}
