#ifndef CLASSES_2005100_H
#define CLASSES_2005100_H

#include "Vector3D.h"
#include <vector>
#include <cmath>
#include <algorithm>
#include <GL/glut.h>

#define PI (2*acos(0.0))
#define AMBIENT 0
#define DIFFUSE 1
#define SPECULAR 2
#define REFLECTION 3

// Forward declarations
class Object;
class Ray;
struct Color;

// External declarations for vectors to be used in main file
extern std::vector<Object*> objects;
extern std::vector<class PointLight> pointLights;
extern std::vector<class SpotLight> spotLights;
extern int recursion_level;

//declarations for texture data
extern unsigned char* textureData;
extern int textureWidth;
extern int textureHeight; 
extern int textureChannels;
extern bool useTexture;

class Ray {
public:
    Vector3D start;
    Vector3D dir; // normalized
    
    Ray() {
        start = Vector3D(0, 0, 0);
        dir = Vector3D(0, 0, 1);
    }
    
    Ray(Vector3D start, Vector3D dir) {
        this->start = start;
        this->dir = dir.normalize();
    }
};

// Color structure
struct Color {
    double r, g, b;
    Color() : r(0), g(0), b(0) {}
    Color(double r, double g, double b) : r(r), g(g), b(b) {}
};

// Function declarations
bool isObscured(Vector3D from, Vector3D to);
Color sampleTexture(double u, double v);
void calculateLighting(Vector3D intersectionPoint, Vector3D normal, Vector3D viewDir, 
                     Color surfaceColor, double* coEfficients, int shine, double* result);
void calculateReflection(Ray* r, Vector3D intersectionPoint, Vector3D normal, 
                       double* coEfficients, int level, double* result);

//helper functions
Color sampleTexture(double u, double v) {
    if (!textureData || textureWidth <= 0 || textureHeight <= 0) {
        return Color(0.5, 0.5, 0.5); // Gray fallback
    }
    
    // Clamp u and v to [0,1]
    u = std::max(0.0, std::min(1.0, u));
    v = std::max(0.0, std::min(1.0, v));
    
    int pixel_x = (int)(u * (textureWidth - 1));
    int pixel_y = (int)((1.0 - v) * (textureHeight - 1));
    
    pixel_x = std::max(0, std::min(textureWidth - 1, pixel_x));
    pixel_y = std::max(0, std::min(textureHeight - 1, pixel_y));
    
    int index = (pixel_y * textureWidth + pixel_x) * textureChannels;
    int max_index = textureWidth * textureHeight * textureChannels;
    if (index < 0 || index + 2 >= max_index) {
        return Color(1.0, 0.0, 1.0); // Magenta = error
    }
    
    Color color;
    color.r = textureData[index] / 255.0;
    
    if (textureChannels >= 2) {
        color.g = textureData[index + 1] / 255.0;
    } else {
        color.g = color.r;
    }
    
    if (textureChannels >= 3) {
        color.b = textureData[index + 2] / 255.0;
    } else {
        color.b = color.r;
    }
    
    return color;
}

class Object {
public:
    Vector3D reference_point;
    double height, width, length;
    double color[3];
    double coEfficients[4]; // ambient, diffuse, specular, reflection
    int shine;
    
    Object() {
        reference_point = Vector3D(0, 0, 0);
        height = width = length = 0;
        color[0] = color[1] = color[2] = 0;
        coEfficients[0] = coEfficients[1] = coEfficients[2] = coEfficients[3] = 0;
        shine = 0;
    }
    
    virtual ~Object() {}
    
    virtual void draw() {}
    virtual double intersect(Ray* r, double* color, int level) { return -1.0; }
    virtual Vector3D getNormal(Vector3D point) { return Vector3D(0, 0, 1); }
    virtual Color getColorAt(Vector3D point) { 
        return Color(color[0], color[1], color[2]); 
    }
    
    void setColor(double r, double g, double b) {
        color[0] = r;
        color[1] = g;
        color[2] = b;
    }
    
    void setShine(int s) {
        shine = s;
    }
    
    void setCoEfficients(double ambient, double diffuse, double specular, double reflection) {
        coEfficients[0] = ambient;
        coEfficients[1] = diffuse;
        coEfficients[2] = specular;
        coEfficients[3] = reflection;
    }
};

// Sphere class
class Sphere : public Object {
public:
    Sphere(Vector3D center, double radius) {
        reference_point = center;
        length = radius; // using length to store radius
    }
    
    void draw() override {
        glPushMatrix();
        glTranslatef(reference_point.x, reference_point.y, reference_point.z);
        glColor3f(color[0], color[1], color[2]);
        glutSolidSphere(length, 20, 20);
        glPopMatrix();
    }

    double intersect(Ray* r, double* intersectionColor, int level) override {
        Vector3D oc = r->start - reference_point;
        double a = r->dir.dot(r->dir);
        double b = 2.0 * oc.dot(r->dir);
        double c = oc.dot(oc) - length * length;
        
        double discriminant = b * b - 4 * a * c;
        if (discriminant < 0)
            return -1.0; // Add missing return
        
        double t1 = (-b - sqrt(discriminant)) / (2 * a);
        double t2 = (-b + sqrt(discriminant)) / (2 * a);
        
        double t = (t1 > 0) ? t1 : t2;
        if (t <= 0)
            return -1.0; // Add missing return
        
        if (level == 0)
            return t; // Add missing return
        
        // Calculate intersection point and lighting
        Vector3D intersectionPoint = r->start + r->dir * t;
        Color surfaceColor = getColorAt(intersectionPoint);
        Vector3D normal = getNormal(intersectionPoint);
        Vector3D viewDir = -r->dir;
        
        // Ambient component
        intersectionColor[0] = surfaceColor.r * coEfficients[AMBIENT];
        intersectionColor[1] = surfaceColor.g * coEfficients[AMBIENT];
        intersectionColor[2] = surfaceColor.b * coEfficients[AMBIENT];
        
        // Calculate lighting and reflection
        calculateLighting(intersectionPoint, normal, viewDir, surfaceColor, coEfficients, shine, intersectionColor);
        calculateReflection(r, intersectionPoint, normal, coEfficients, level, intersectionColor);
        
        return t;
    }

    Vector3D getNormal(Vector3D point) override {
        return (point - reference_point).normalize();
    }

    Color getColorAt(Vector3D point) override {
        return Color(color[0], color[1], color[2]);
    }
};

// Triangle class
class Triangle : public Object {
public:
    Vector3D v1, v2, v3;
    
    Triangle(Vector3D vertex1, Vector3D vertex2, Vector3D vertex3) {
        v1 = vertex1;
        v2 = vertex2;
        v3 = vertex3;
        reference_point = vertex1; // using first vertex as reference
    }
    
    void draw() override {
        glBegin(GL_TRIANGLES);
        glColor3f(color[0], color[1], color[2]);
        glVertex3f(v1.x, v1.y, v1.z);
        glVertex3f(v2.x, v2.y, v2.z);
        glVertex3f(v3.x, v3.y, v3.z);
        glEnd();
    }

    double intersect(Ray* r, double* intersectionColor, int level) override {
        // Using Möller-Trumbore intersection algorithm
        Vector3D edge1 = v2 - v1;
        Vector3D edge2 = v3 - v1;
        Vector3D h = r->dir.cross(edge2);
        double a = edge1.dot(h);
        
        if (a > -1e-6 && a < 1e-6) // Ray is parallel to triangle
            return -1.0; // Add missing return
        
        double f = 1.0 / a;
        Vector3D s = r->start - v1;
        double u = f * s.dot(h);
        
        if (u < 0.0 || u > 1.0)
            return -1.0; // Add missing return
        
        Vector3D q = s.cross(edge1);
        double v = f * r->dir.dot(q);
        
        if (v < 0.0 || u + v > 1.0)
            return -1.0; // Add missing return
        
        double t = f * edge2.dot(q);
        
        if (t <= 1e-6)
            return -1.0; // Add missing return
        
        if (level == 0)
            return t; // Add missing return
        
        // Calculate intersection point and lighting
        Vector3D intersectionPoint = r->start + r->dir * t;
        Color surfaceColor = getColorAt(intersectionPoint);
        Vector3D normal = getNormal(intersectionPoint);
        Vector3D viewDir = -r->dir;
        
        // Ambient component
        intersectionColor[0] = surfaceColor.r * coEfficients[AMBIENT];
        intersectionColor[1] = surfaceColor.g * coEfficients[AMBIENT];
        intersectionColor[2] = surfaceColor.b * coEfficients[AMBIENT];
        
        // Calculate lighting and reflection
        calculateLighting(intersectionPoint, normal, viewDir, surfaceColor, coEfficients, shine, intersectionColor);
        calculateReflection(r, intersectionPoint, normal, coEfficients, level, intersectionColor);
        
        return t;
    }

    Vector3D getNormal(Vector3D point) override {
        Vector3D edge1 = v2 - v1;
        Vector3D edge2 = v3 - v1;
        return edge1.cross(edge2).normalize();
    }

    Color getColorAt(Vector3D point) override {
        return Color(color[0], color[1], color[2]);
    }
};

// General quadric surface class
class General : public Object {
public:
    double A, B, C, D, E, F, G, H, I, J;
    Vector3D cube_ref_point;
    double cube_length, cube_width, cube_height;
    
    General(double a, double b, double c, double d, double e, double f,
            double g, double h, double i, double j) {
        A = a; B = b; C = c; D = d; E = e; F = f;
        G = g; H = h; I = i; J = j;
        cube_length = cube_width = cube_height = 0;
        cube_ref_point = Vector3D(0, 0, 0);
    }
    
    void setCubeClipping(Vector3D ref, double l, double w, double h) {
        cube_ref_point = ref;
        cube_length = l;
        cube_width = w;
        cube_height = h;
    }
    
    void draw() override {
        // Don't draw general quadric surface
    }

    double intersect(Ray* r, double* intersectionColor, int level) override {
        // Quadratic equation: Ax² + By² + Cz² + Dxy + Exz + Fyz + Gx + Hy + Iz + J = 0
        Vector3D d = r->dir;
        Vector3D o = r->start;
        
        double a = A*d.x*d.x + B*d.y*d.y + C*d.z*d.z + D*d.x*d.y + E*d.x*d.z + F*d.y*d.z;
        double b = 2*A*o.x*d.x + 2*B*o.y*d.y + 2*C*o.z*d.z + D*(o.x*d.y + o.y*d.x) + 
                E*(o.x*d.z + o.z*d.x) + F*(o.y*d.z + o.z*d.y) + G*d.x + H*d.y + I*d.z;
        double c = A*o.x*o.x + B*o.y*o.y + C*o.z*o.z + D*o.x*o.y + E*o.x*o.z + F*o.y*o.z + 
                G*o.x + H*o.y + I*o.z + J;
        
        double discriminant = b*b - 4*a*c;
        if (discriminant < 0)
            return -1.0; // Add missing return
        
        double t1 = (-b - sqrt(discriminant)) / (2*a);
        double t2 = (-b + sqrt(discriminant)) / (2*a);
        
        // Check both intersection points
        double t = -1;
        
        // Try first intersection point
        if (t1 > 0) {
            Vector3D point1 = r->start + r->dir * t1;
            bool isValid1 = true;
            
            // Check cube clipping for first point
            if (cube_length > 0 || cube_width > 0 || cube_height > 0) {
                Vector3D relativePos = point1 - cube_ref_point;
                
                if (cube_length > 0 && (relativePos.x < 0 || relativePos.x > cube_length)) isValid1 = false;
                if (cube_width > 0 && (relativePos.y < 0 || relativePos.y > cube_width)) isValid1 = false;
                if (cube_height > 0 && (relativePos.z < 0 || relativePos.z > cube_height)) isValid1 = false;
            }
            
            if (isValid1) t = t1;
        }
        
        // Try second intersection point
        if (t2 > 0 && (t < 0 || t2 < t)) {
            Vector3D point2 = r->start + r->dir * t2;
            bool isValid2 = true;
            
            // Check cube clipping for second point
            if (cube_length > 0 || cube_width > 0 || cube_height > 0) {
                Vector3D relativePos = point2 - cube_ref_point;
                
                if (cube_length > 0 && (relativePos.x < 0 || relativePos.x > cube_length)) isValid2 = false;
                if (cube_width > 0 && (relativePos.y < 0 || relativePos.y > cube_width)) isValid2 = false;
                if (cube_height > 0 && (relativePos.z < 0 || relativePos.z > cube_height)) isValid2 = false;
            }
            
            if (isValid2) t = (t < 0) ? t2 : std::min(t, t2);
        }
        
        if (t <= 0)
            return -1.0; // Add missing return
        
        if (level == 0)
            return t; // Add missing return
        
        // Calculate lighting
        Vector3D intersectionPoint = r->start + r->dir * t;
        Color surfaceColor = getColorAt(intersectionPoint);
        Vector3D normal = getNormal(intersectionPoint);
        Vector3D viewDir = -r->dir;
        
        // Ambient component
        intersectionColor[0] = surfaceColor.r * coEfficients[AMBIENT];
        intersectionColor[1] = surfaceColor.g * coEfficients[AMBIENT];
        intersectionColor[2] = surfaceColor.b * coEfficients[AMBIENT];
        
        // Calculate lighting and reflection
        calculateLighting(intersectionPoint, normal, viewDir, surfaceColor, coEfficients, shine, intersectionColor);
        calculateReflection(r, intersectionPoint, normal, coEfficients, level, intersectionColor);
        
        return t;
    }

    Vector3D getNormal(Vector3D point) override {
        // Normal = (∂F/∂x, ∂F/∂y, ∂F/∂z)
        double nx = 2*A*point.x + D*point.y + E*point.z + G;
        double ny = 2*B*point.y + D*point.x + F*point.z + H;
        double nz = 2*C*point.z + E*point.x + F*point.y + I;
        
        return Vector3D(nx, ny, nz).normalize();
    }

    Color getColorAt(Vector3D point) override {
        return Color(color[0], color[1], color[2]);
    }
};

// Floor class
class Floor : public Object {
public:
    double floorWidth, tileWidth;
    bool useTexture;
    
    Floor(double fw, double tw) {
        floorWidth = fw;
        tileWidth = tw;
        reference_point = Vector3D(-fw/2, -fw/2, 0);
        length = tw;
        useTexture = false;
    }
    
    void draw() override {
        double halfWidth = floorWidth / 2.0;
        int numTiles = (int)(floorWidth / tileWidth);
        
        glBegin(GL_QUADS);
        for (int i = 0; i < numTiles; i++) {
            for (int j = 0; j < numTiles; j++) {
                double x1 = -halfWidth + i * tileWidth;
                double y1 = -halfWidth + j * tileWidth;
                double x2 = x1 + tileWidth;
                double y2 = y1 + tileWidth;
                
                // Checkerboard pattern
                if ((i + j) % 2 == 0) {
                    glColor3f(1.0, 1.0, 1.0); // White
                } else {
                    glColor3f(0.0, 0.0, 0.0); // Black
                }
                
                glVertex3f(x1, y1, 0);
                glVertex3f(x2, y1, 0);
                glVertex3f(x2, y2, 0);
                glVertex3f(x1, y2, 0);
            }
        }
        glEnd();
    }

    double intersect(Ray* r, double* intersectionColor, int level) override {
        // Floor is at z = 0, normal is (0, 0, 1)
        if (fabs(r->dir.z) < 1e-6) return -1.0; // Ray is parallel to floor
        
        double t = -r->start.z / r->dir.z;
        if (t <= 0) return -1.0;
        
        Vector3D intersectionPoint = r->start + r->dir * t;
        
        // Check if intersection is within floor bounds
        double halfWidth = floorWidth / 2.0;
        if (intersectionPoint.x < -halfWidth || intersectionPoint.x > halfWidth ||
            intersectionPoint.y < -halfWidth || intersectionPoint.y > halfWidth) {
            return -1.0;
        }
        
        if (level == 0) return t;
        
        // Calculate lighting
        Color surfaceColor = getColorAt(intersectionPoint);
        Vector3D normal = getNormal(intersectionPoint);
        Vector3D viewDir = -r->dir;
        
        // Ambient component
        intersectionColor[0] = surfaceColor.r * coEfficients[AMBIENT];
        intersectionColor[1] = surfaceColor.g * coEfficients[AMBIENT];
        intersectionColor[2] = surfaceColor.b * coEfficients[AMBIENT];
        
        // Calculate lighting and reflection
        calculateLighting(intersectionPoint, normal, viewDir, surfaceColor, coEfficients, shine, intersectionColor);
        calculateReflection(r, intersectionPoint, normal, coEfficients, level, intersectionColor);
        
        return t;
    }

    Vector3D getNormal(Vector3D point) override {
        return Vector3D(0, 0, 1);
    }

    Color getColorAt(Vector3D point) override {
        if (useTexture && textureData) {
            // Calculate which tile we're in
            double halfWidth = floorWidth / 2.0;
            int tileX = (int)((point.x + halfWidth) / tileWidth);
            int tileY = (int)((point.y + halfWidth) / tileWidth);
            
            // Calculate local coordinates within the tile (between 0 and 1)
            double localX = ((point.x + halfWidth) - tileX * tileWidth) / tileWidth;
            double localY = ((point.y + halfWidth) - tileY * tileWidth) / tileWidth;
            
            // Use local UV coordinates for texture
            return sampleTexture(localX, localY);
        } else {
            // Checkerboard pattern - unchanged
            double halfWidth = floorWidth / 2.0;
            int tileX = (int)((point.x + halfWidth) / tileWidth);
            int tileY = (int)((point.y + halfWidth) / tileWidth);
            
            if ((tileX + tileY) % 2 == 0) {
                return Color(1.0, 1.0, 1.0); // White
            } else {
                return Color(0.0, 0.0, 0.0); // Black
            }
        }
    }
};

// PointLight class
class PointLight {
public:
    Vector3D light_pos;
    double color[3];
    
    PointLight() {
        light_pos = Vector3D(0, 0, 0);
        color[0] = color[1] = color[2] = 1.0;
    }
    
    PointLight(Vector3D pos, double r, double g, double b) {
        light_pos = pos;
        color[0] = r;
        color[1] = g;
        color[2] = b;
    }
};

// SpotLight class
class SpotLight {
public:
    PointLight point_light;
    Vector3D light_direction;
    double cutoff_angle;
    
    SpotLight() {
        point_light = PointLight();
        light_direction = Vector3D(0, 0, -1);
        cutoff_angle = 30.0;
    }
    
    SpotLight(Vector3D pos, double r, double g, double b, Vector3D dir, double cutoff) {
        point_light = PointLight(pos, r, g, b);
        light_direction = dir.normalize();
        cutoff_angle = cutoff;
    }
};

// Utility function to check if a point is in shadow
bool isObscured(Vector3D from, Vector3D to) {
    Vector3D dir = (to - from).normalize();
    double distance = (to - from).length();
    
    // Use larger epsilon to avoid self-intersection
    Ray shadowRay(from + dir * 0.01, dir); // Increased from 0.001 to 0.01
    
    for (Object* obj : objects) {
        double t = obj->intersect(&shadowRay, nullptr, 0);
        if (t > 0.01 && t < (distance - 0.01)) { // Check if intersection is between light and surface
            return true;
        }
    }
    return false;
}

// Helper function to calculate Phong lighting for all light sources
void calculateLighting(Vector3D intersectionPoint, Vector3D normal, Vector3D viewDir, 
                     Color surfaceColor, double* coEfficients, int shine, double* result) {
    // Calculate lighting for each point light
    for (const PointLight& pl : pointLights) {
        Vector3D lightDir = (intersectionPoint - pl.light_pos).normalize();
        
        if (!isObscured(pl.light_pos, intersectionPoint)) {
            // Diffuse component
            double lambertValue = std::max(0.0, -normal.dot(lightDir));
            
            // Specular component
            Vector3D reflectedDir = lightDir - normal * 2 * lightDir.dot(normal);
            double phongValue = std::max(0.0, viewDir.dot(reflectedDir));
            phongValue = pow(phongValue, shine);
            
            // Add contributions
            result[0] += pl.color[0] * (coEfficients[DIFFUSE] * lambertValue * surfaceColor.r + coEfficients[SPECULAR] * phongValue);
            result[1] += pl.color[1] * (coEfficients[DIFFUSE] * lambertValue * surfaceColor.g + coEfficients[SPECULAR] * phongValue);
            result[2] += pl.color[2] * (coEfficients[DIFFUSE] * lambertValue * surfaceColor.b + coEfficients[SPECULAR] * phongValue);
        }
    }
    
    // Calculate lighting for each spot light
    for (const SpotLight& sl : spotLights) {
        Vector3D lightDir = (intersectionPoint - sl.point_light.light_pos).normalize();
        Vector3D spotDir = sl.light_direction.normalize();
        
        double angle = acos(lightDir.dot(spotDir)) * 180.0 / PI;
        
        if (angle <= sl.cutoff_angle && !isObscured(sl.point_light.light_pos, intersectionPoint)) {
            // Diffuse component
            double lambertValue = std::max(0.0, -normal.dot(lightDir));
            
            // Specular component
            Vector3D reflectedDir = lightDir - normal * 2 * lightDir.dot(normal);
            double phongValue = std::max(0.0, viewDir.dot(reflectedDir));
            phongValue = pow(phongValue, shine);
            
            // Add contributions
            result[0] += sl.point_light.color[0] * (coEfficients[DIFFUSE] * lambertValue * surfaceColor.r + coEfficients[SPECULAR] * phongValue);
            result[1] += sl.point_light.color[1] * (coEfficients[DIFFUSE] * lambertValue * surfaceColor.g + coEfficients[SPECULAR] * phongValue);
            result[2] += sl.point_light.color[2] * (coEfficients[DIFFUSE] * lambertValue * surfaceColor.b + coEfficients[SPECULAR] * phongValue);
        }
    }
}

// Helper function to calculate reflection
void calculateReflection(Ray* r, Vector3D intersectionPoint, Vector3D normal, 
                       double* coEfficients, int level, double* result) {
    // Check if we've reached the recursion limit
    if (level >= recursion_level) {
        return; // Stop recursion
    }
    
    if (coEfficients[REFLECTION] > 0) {
        Vector3D reflectedDir = r->dir - normal * 2 * r->dir.dot(normal);
        Ray reflectedRay(intersectionPoint + reflectedDir * 0.001, reflectedDir);
        
        double tMin = 1e9;
        int nearest = -1;
        
        for (size_t i = 0; i < objects.size(); i++) {
            double t_ref = objects[i]->intersect(&reflectedRay, nullptr, 0);
            if (t_ref > 0 && t_ref < tMin) {
                tMin = t_ref;
                nearest = (int)i;
            }
        }
        
        if (nearest != -1) {
            double color_reflected[3] = {0, 0, 0};
            objects[nearest]->intersect(&reflectedRay, color_reflected, level + 1);
            
            // Add reflected color contribution
            result[0] += color_reflected[0] * coEfficients[REFLECTION];
            result[1] += color_reflected[1] * coEfficients[REFLECTION];
            result[2] += color_reflected[2] * coEfficients[REFLECTION];
        }
    }
}

#endif // CLASSES_2005100_H