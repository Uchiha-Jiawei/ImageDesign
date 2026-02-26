#ifndef SHAPEFACTORY_H
#define SHAPEFACTORY_H

#include "Shape.h"

class ShapeFactory
{
public:
    virtual ~ShapeFactory() = default;
    virtual Shape* createShape() = 0;
};

class CircleFactory : public ShapeFactory {
public:
    Shape* createShape() override;
};

class RectangleFactory : public ShapeFactory {
public:
    Shape* createShape() override;
};

class LineFactory : public ShapeFactory {
public:
    Shape* createShape() override;
};

class TriangleFactory : public ShapeFactory {
public:
    Shape* createShape() override;
};

class DiamondFactory : public ShapeFactory {
public:
    Shape* createShape() override;
};

class StarFactory : public ShapeFactory {
public:
    Shape* createShape() override;
};

class DoubleWindingFactory : public ShapeFactory {
public:
    Shape* createShape() override;
};

#endif // SHAPEFACTORY_H
