#pragma once

#include <cmath>
#include <concepts>

namespace game {

    template <typename T>
    concept NumericType = std::integral<T> || std::floating_point<T>;

    /**
     * @class Vector2D
     * @brief Class representing a 2D vector.
     */
    template <NumericType T>
    class Vector2D {
    public:

        /**
         * @brief Constructor to initialize vector components.
         * @param x_val The x component of the vector.
         * @param y_val The y component of the vector.
         */
        constexpr Vector2D(T x_val, T y_val) : _x(x_val), _y(y_val) {}

        /**
         * @brief Default constructor initializing vector to (0,0).
         */
        constexpr Vector2D() = default;

        /** * @brief Addition operator overload for Vector2D.  * @param other The other Vector2D to add.
         * @return A new Vector2D that is the sum of this and other.
         */
        constexpr Vector2D operator+(const Vector2D &other) const {
            return Vector2D(_x + other._x, _y + other._y);
        }

        /**
         * @brief Subtraction operator overload for Vector2D.
         * @param other The other Vector2D to subtract.
         * @return A new Vector2D that is the difference of this and other.
         */
        constexpr Vector2D operator-(const Vector2D &other) const {
            return Vector2D(_x - other._x, _y - other._y);
        }

        /**
         * @brief Scalar multiplication operator overload for Vector2D.
         * @param scalar The scalar value to multiply with.
         * @return A new Vector2D that is this vector scaled by the scalar.
         */
        constexpr Vector2D operator*(float scalar) const {
            return Vector2D(_x * scalar, _y * scalar);
        }

        /**
         * @brief Compound addition assignment operator overload for Vector2D.
         * @param other The other Vector2D to add.
         * @return A reference to this Vector2D after addition.
         */
        constexpr Vector2D &operator+=(const Vector2D &other) {
            _x += other._x;
            _y += other._y;
            return *this;
        }

        /**
         * @brief Compound subtraction assignment operator overload for Vector2D.
         * @param other The other Vector2D to subtract.`
         * @return A reference to this Vector2D after subtraction.
         */
        constexpr Vector2D &operator-=(const Vector2D &other) {
            _x -= other._x;
            _y -= other._y;
            return *this;
        }

        /**
         * @brief Compound scalar multiplication assignment operator overload for Vector2D.
         * @param scalar The scalar value to multiply with.
         * @return A reference to this Vector2D after scaling.
         */
        constexpr Vector2D &operator*=(float scalar) {
            _x *= scalar;
            _y *= scalar;
            return *this;
        }

        /**
         * @brief Calculates the magnitude of the vector.
         * @return The magnitude of the vector.
         */
        constexpr float magnitude() const {
            return std::sqrt(_x * _x + _y * _y);
        }

        /**
         * @brief Normalizes the vector.
         * @return A reference to this Vector2D after normalization.
         */
        constexpr Vector2D &normalize();

        T _x{};
        T _y{};
    };

    template <NumericType T>
    class Circle;

    template<NumericType T> class Rectangle;

    /**
     * @brief Checks collision between two circles.
     * @param a The first circle.
     * @param b The second circle. 
     * @return True if the circles collide, false otherwise.
     */
    template<NumericType T>
    bool collides(const Circle<T> &a, const Circle<T> &b);

    /**
     * @brief Checks collision between a circle and a rectangle.
     * @param circle The circle.
     * @param rectangle The rectangle.
     * @return True if the circle and rectangle collide, false otherwise.
     */
    template<NumericType T>
    bool collides(const Circle<T> &circle, const Rectangle<T> &rectangle);

    /**
     * @brief Checks collision between two rectangles.
     * @param a The first rectangle.
     * @param b The second rectangle.
     * @return True if the rectangles collide, false otherwise.
     */
    template<NumericType T>
    constexpr bool collides(const Rectangle<T> &a, const Rectangle<T> &b) {
        return (
            a._top_left_x < b._top_left_x + b._width && a._top_left_x + a._width > b._top_left_x &&
            a._top_left_y > b._top_left_y - b._height && a._top_left_y - a._height < b._top_left_y
        );
    }
    
    /**
     * @class Circle
     * @brief Class representing a circle shape.
     */
    template<NumericType T>
    class Circle {
    public:
        /**
         * @brief Constructor to initialize circle with center and radius.
         * @param center The center position of the circle.
         * @param radius The radius of the circle.
         */
        Circle(const Vector2D<T> &center, float radius) : _center(center), _radius(radius) {}

        /**
         * @brief Calculates the area of the circle.
         * @return The area of the circle.
         */
        constexpr float area() const {
            return M_PI * _radius * _radius;
        }

        /**
         * @brief Friend function to check collision between two circles
         * @param a The first circle.
         * @param b The second circle.
         * @return True if the circles collide, false otherwise.
         */
        friend bool collides<T>(const Circle &a, const Circle &b);

        /**
         * @brief Friend function to check collision between a circle and a rectangle.
         * @param circle The circle.
         * @param rectangle The rectangle.
         * @return True if the circle and rectangle collide, false otherwise.
         */
        friend bool collides<T>(const Circle &circle, const Rectangle<T> &rectangle);

    private:
        Vector2D<T> _center{};
        T _radius{};
    };


    /**
     * @class Rectangle
     * @brief Class representing a rectangle shape.
     */
    template <NumericType T>
    class Rectangle {
    public:
        /**
         * @brief Constructor to initialize rectangle with top-left position, width, and height.
         * @param top_left The top-left position of the rectangle.
         * @param width The width of the rectangle.
         * @param height The height of the rectangle.
         */
        constexpr Rectangle(T top_left_x, T top_left_y, T width, T height)
            : _top_left_x(top_left_x), _top_left_y(top_left_y), _width(width), _height(height) {}

        /**
         * @brief Calculates the area of the rectangle.
         * @return The area of the rectangle.
         */
        constexpr float area() const {
            return _width * _height;
        }

        /**
         * @brief Friend function to check collision between two rectangles.
         * @param a The first rectangle.
         * @param b The second rectangle.
         * @return True if the rectangles collide, false otherwise.
         */
        friend bool collides<T>(const Rectangle &a, const Rectangle &b);

        /**
         * @brief Friend function to check collision between a circle and a rectangle.
         * @param circle The circle.
         * @param rectangle The rectangle.
         * @return True if the circle and rectangle collide, false otherwise.
         */
        friend bool collides<T>(const Circle<T> &circle, const Rectangle &rectangle);

        T _top_left_x;
        T _top_left_y;
        T _width{};
        T _height{};
    };

}