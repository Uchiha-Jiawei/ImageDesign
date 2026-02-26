#ifndef SHAPE_H
#define SHAPE_H

#include <QGraphicsObject>
#include <QPen>
#include <QBrush>

enum class ShapeType {
    Circle,
    Rectangle,
    Line,
    Triangle,
    Diamond,
    Star,
    DoubleWinding,
    Group
};

class Shape : public QGraphicsObject
{
    Q_OBJECT
public:
    Shape(QGraphicsItem *parent = nullptr);
    virtual ~Shape() = default;

    // Prototype Pattern
    virtual Shape* clone() const = 0;
    
    // Attributes
    void setStrokeColor(const QColor &color);
    QColor strokeColor() const;

    void setStrokeWidth(int width);
    int strokeWidth() const;

    void setFillColor(const QColor &color);
    QColor fillColor() const;

    void setIsFilled(bool filled);
    bool isFilled() const;

    virtual ShapeType shapeType() const = 0;

    // QGraphicsItem interface
    QRectF boundingRect() const override = 0;
    virtual QRectF selectionRect() const { return boundingRect(); }
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

signals:
    void propertyChanged();

protected:
    QColor m_strokeColor;
    int m_strokeWidth;
    QColor m_fillColor;
    bool m_isFilled;
    
    // Helper to setup painter
    void setupPainter(QPainter *painter);
};

// Concrete Shapes

class CircleShape : public Shape
{
public:
    CircleShape(QGraphicsItem *parent = nullptr);
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    Shape* clone() const override;
    ShapeType shapeType() const override { return ShapeType::Circle; }
};

class RectangleShape : public Shape
{
public:
    RectangleShape(QGraphicsItem *parent = nullptr);
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    Shape* clone() const override;
    ShapeType shapeType() const override { return ShapeType::Rectangle; }
};

class LineShape : public Shape
{
public:
    LineShape(QGraphicsItem *parent = nullptr);
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    Shape* clone() const override;
    ShapeType shapeType() const override { return ShapeType::Line; }
    
    void setLine(const QLineF &line);
    QLineF line() const;
    
    void setP1(const QPointF &p);
    void setP2(const QPointF &p);

private:
    QLineF m_line;
};

class TriangleShape : public Shape
{
public:
    TriangleShape(QGraphicsItem *parent = nullptr);
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    Shape* clone() const override;
    ShapeType shapeType() const override { return ShapeType::Triangle; }
};

class DiamondShape : public Shape
{
public:
    DiamondShape(QGraphicsItem *parent = nullptr);
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    Shape* clone() const override;
    ShapeType shapeType() const override { return ShapeType::Diamond; }
};

class StarShape : public Shape
{
public:
    StarShape(QGraphicsItem *parent = nullptr);
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    Shape* clone() const override;
    ShapeType shapeType() const override { return ShapeType::Star; }
};

class DoubleWindingShape : public Shape
{
public:
    DoubleWindingShape(QGraphicsItem *parent = nullptr);
    QRectF boundingRect() const override;
    QRectF selectionRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    Shape* clone() const override;
    ShapeType shapeType() const override { return ShapeType::DoubleWinding; }
};

#endif // SHAPE_H
