#ifndef VECTOR3D_H
#define VECTOR3D_H

#include <math.h>
#include <stdio.h>

class Vector3D
{
public:
    double x,y,z;
    Vector3D() : x(0), y(0), z(0) {}
    Vector3D(double x, double y, double z) : x(x), y(y), z(z) {}
    Vector3D operator-(const Vector3D& other) const {
        return Vector3D(x - other.x, y - other.y, z - other.z);
    }
    Vector3D operator+(const Vector3D& other) const {
        return Vector3D(x + other.x, y + other.y, z + other.z);
    }
    // -Vector3D
    Vector3D operator-() const {
        return Vector3D(-x, -y, -z);
    }
    Vector3D operator*(double scalar) const {
        return Vector3D(x * scalar, y * scalar, z * scalar);
    }
    Vector3D operator/(double scalar) const {
        return Vector3D(x / scalar, y / scalar, z / scalar);
    }
    Vector3D operator+=(const Vector3D& other) {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    Vector3D operator-=(const Vector3D& other) {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }
    Vector3D& operator=(const Vector3D& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
    Vector3D operator*=(const Vector3D& other) {
        x *= other.x;
        y *= other.y;
        z *= other.z;
        return *this;
    }
    Vector3D cross(const Vector3D& other) const {
        return Vector3D(
            y * other.z - z * other.y,
            z * other.x - x * other.z,
            x * other.y - y * other.x
        );
    }
    double length() const {
        return sqrt(x * x + y * y + z * z);
    }
    double dot(const Vector3D& other) const {
        return x * other.x + y * other.y + z * other.z;
    }
    Vector3D normalize() const {
        double length = sqrt(x * x + y * y + z * z);
        return Vector3D(x / length, y / length, z / length);
    }
    void print() const {
        printf("Vector3D(%lf, %lf, %lf)\n", x, y, z);
    }
};

#endif // VECTOR3D_H