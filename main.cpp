/**
 * @file main.cpp
 * @brief A simple C++ application to demonstrate the Abstract Factory design pattern.
 */

#include <iostream>
using namespace std;

/**
 * @class Shape
 * @brief An abstract base class for geometric shapes.
 *
 * This class provides a common interface for all shapes. It includes a pure
 * virtual function `draw()` that must be implemented by derived classes.
 */
class Shape {
public:
    /**
     * @brief Constructor for Shape.
     *
     * Initializes the shape with a unique ID.
     */
    Shape() {
        id_ = total_++;
    }

    /**
     * @brief Pure virtual function to draw the shape.
     *
     * This function must be implemented by all concrete shape classes.
     */
    virtual void draw() = 0;

protected:
    int id_; ///< Unique identifier for the shape.
    static int total_; ///< Static counter for the total number of shapes created.
};
int Shape::total_ = 0;

/**
 * @class Circle
 * @brief A concrete implementation of a Circle shape.
 */
class Circle : public Shape {
public:
    /**
     * @brief Draws the circle.
     */
    void draw() {
        cout << "circle " << id_ << ": draw" << endl;
    }
};

/**
 * @class Square
 * @brief A concrete implementation of a Square shape.
 */
class Square : public Shape {
public:
    /**
     * @brief Draws the square.
     */
    void draw() {
        cout << "square " << id_ << ": draw" << endl;
    }
};

/**
 * @class Ellipse
 * @brief A concrete implementation of an Ellipse shape.
 */
class Ellipse : public Shape {
public:
    /**
     * @brief Draws the ellipse.
     */
    void draw() {
        cout << "ellipse " << id_ << ": draw" << endl;
    }
};

/**
 * @class Rectangle
 * @brief A concrete implementation of a Rectangle shape.
 */
class Rectangle : public Shape {
public:
    /**
     * @brief Draws the rectangle.
     */
    void draw() {
        cout << "rectangle " << id_ << ": draw" << endl;
    }
};

/**
 * @class Factory
 * @brief An abstract factory for creating shapes.
 *
 * This class defines the interface for creating families of related objects
 * (curved and straight shapes) without specifying their concrete classes.
 */
class Factory {
public:
    /**
     * @brief Creates an instance of a curved shape.
     * @return A pointer to a Shape object.
     */
    virtual Shape* createCurvedInstance() = 0;

    /**
     * @brief Creates an instance of a straight-sided shape.
     * @return A pointer to a Shape object.
     */
    virtual Shape* createStraightInstance() = 0;
};

/**
 * @class SimpleShapeFactory
 * @brief A concrete factory for creating simple shapes (Circle and Square).
 */
class SimpleShapeFactory : public Factory {
public:
    /**
     * @brief Creates a Circle.
     * @return A pointer to a new Circle object.
     */
    Shape* createCurvedInstance() {
        return new Circle;
    }

    /**
     * @brief Creates a Square.
     * @return A pointer to a new Square object.
     */
    Shape* createStraightInstance() {
        return new Square;
    }
};

/**
 * @class RobustShapeFactory
 * @brief A concrete factory for creating robust shapes (Ellipse and Rectangle).
 */
class RobustShapeFactory : public Factory {
public:
    /**
     * @brief Creates an Ellipse.
     * @return A pointer to a new Ellipse object.
     */
    Shape* createCurvedInstance()   {
        return new Ellipse;
    }

    /**
     * @brief Creates a Rectangle.
     * @return A pointer to a new Rectangle object.
     */
    Shape* createStraightInstance() {
        return new Rectangle;
    }
};

/**
 * @brief The main function of the application.
 *
 * This function demonstrates the use of the Abstract Factory pattern. It
 * creates a factory based on a preprocessor directive (`SIMPLE` or `ROBUST`),
 * then uses the factory to create a series of shapes and draw them.
 *
 * @return 0 on successful execution.
 */
int main() {
#ifdef SIMPLE
    Factory* factory = new SimpleShapeFactory;
#elif ROBUST
    Factory* factory = new RobustShapeFactory;
#endif
    Shape* shapes[3];

    shapes[0] = factory->createCurvedInstance();
    shapes[1] = factory->createStraightInstance();
    shapes[2] = factory->createCurvedInstance();

    for (int i=0; i < 3; i++) {
        shapes[i]->draw();
    }
}
