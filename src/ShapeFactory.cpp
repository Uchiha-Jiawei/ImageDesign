#include "ShapeFactory.h"

Shape* CircleFactory::createShape() { return new CircleShape(); }
Shape* RectangleFactory::createShape() { return new RectangleShape(); }
Shape* LineFactory::createShape() { return new LineShape(); }
Shape* TriangleFactory::createShape() { return new TriangleShape(); }
Shape* DiamondFactory::createShape() { return new DiamondShape(); }
Shape* StarFactory::createShape() { return new StarShape(); }
Shape* DoubleWindingFactory::createShape() { return new DoubleWindingShape(); }
