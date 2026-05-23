#include <bits/stdc++.h>
#include "bmp_image_codes/bitmap_image.hpp"
#define PI acos(-1.0)

using namespace std;


class Point {
public:
    double x, y, z, w;
    Point() {
        x = 0;
        y = 0;
        z = 0;
        w = 1.0;
    }
    Point(double x_val, double y_val, double z_val) {
        x = x_val;
        y = y_val;
        z = z_val;
        w = 1.0;
    }
    void normalize() {
        double length = sqrt(x * x + y * y + z * z);
        if (length > 0) {
            x /= length;
            y /= length;
            z /= length;
        }
    }

    Point cross(Point b) {
        Point result;
        result.x = y * b.z - z * b.y;
        result.y = z * b.x - x * b.z;
        result.z = x * b.y - y * b.x;
        return result;
    }
    double dot(Point b) {
        return x * b.x + y * b.y + z * b.z;
    }
    Point operator+(const Point& b) const {
        return Point(x + b.x, y + b.y, z + b.z);
    }
    Point operator-(const Point& b) const {
        return Point(x - b.x, y - b.y, z - b.z);
    }
};

// Helper function to rotate a point around an axis
Point rotatePointAroundAxis(Point p, Point axis, double angle) {
    Point crossPart = axis.cross(p);
    double dotPart = axis.dot(p);

    Point result;
    result.x = p.x * cos(angle) + crossPart.x * sin(angle) + axis.x * dotPart * (1 - cos(angle));
    result.y = p.y * cos(angle) + crossPart.y * sin(angle) + axis.y * dotPart * (1 - cos(angle));
    result.z = p.z * cos(angle) + crossPart.z * sin(angle) + axis.z * dotPart * (1 - cos(angle));
    return result;
}

// Matrix class to represent transformation matrices
class Matrix {
public:
    double mat[4][4];

    Matrix() {
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                mat[i][j] = 0.0;
            }
        }
        for (int i = 0; i < 4; i++) {
            mat[i][i] = 1.0;
        }
    }

    Matrix multiply(Matrix b) {
        Matrix result;
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                result.mat[i][j] = 0.0;
            }
        }
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                for (int k = 0; k < 4; k++) {
                    result.mat[i][j] += mat[i][k] * b.mat[k][j];
                }
            }
        }
        return result;
    }

    Point transform(Point p) {
        double vec[4] = {p.x, p.y, p.z, p.w};
        double result[4] = {0, 0, 0, 0};

        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                result[i] += mat[i][j] * vec[j];
            }
        }

        Point resPoint;
        resPoint.x = result[0] / result[3];
        resPoint.y = result[1] / result[3];
        resPoint.z = result[2] / result[3];
        resPoint.w = 1.0;
        return resPoint;
    }


    static Matrix translation(double tx, double ty, double tz) {
        Matrix T;
        T.mat[0][3] = tx;
        T.mat[1][3] = ty;
        T.mat[2][3] = tz;
        return T;
    }

    static Matrix scaling(double sx, double sy, double sz) {
        Matrix S;
        S.mat[0][0] = sx;
        S.mat[1][1] = sy;
        S.mat[2][2] = sz;
        return S;
    }

    static Matrix rotation(double angle, double ax, double ay, double az) {
        Point axis(ax, ay, az);
        axis.normalize();

        Point i(1, 0, 0);
        Point j(0, 1, 0);
        Point k(0, 0, 1);
        
        double angle_rad = angle * PI / 180.0;
        
        // Rotate basis vectors
        Point c1 = rotatePointAroundAxis(i, axis, angle_rad);
        Point c2 = rotatePointAroundAxis(j, axis, angle_rad);
        Point c3 = rotatePointAroundAxis(k, axis, angle_rad);

        Matrix R;
        R.mat[0][0] = c1.x;
        R.mat[0][1] = c2.x;
        R.mat[0][2] = c3.x;
        R.mat[1][0] = c1.y;
        R.mat[1][1] = c2.y;
        R.mat[1][2] = c3.y;
        R.mat[2][0] = c1.z;
        R.mat[2][1] = c2.z;
        R.mat[2][2] = c3.z;
        return R;
    }
};



class Color {
public:
    int r, g, b;
    
    Color() {
        r = 0;
        g = 0;
        b = 0;
    }
    
    Color(int r_val, int g_val, int b_val) {
        r = max(0, min(255, r_val));
        g = max(0, min(255, g_val));
        b = max(0, min(255, b_val));
    }
    
    static Color random() {
        return Color(rand() % 256, rand() % 256, rand() % 256);
    }
};

class Triangle {
public:
    Point points[3];
    Color color;
    
    Triangle(Point p1, Point p2, Point p3) {
        points[0] = p1;
        points[1] = p2;
        points[2] = p3;
        
        // Assign same random color
        Color color = Color::random();
        this->color = color;
    }
};


void writePoint(ofstream& fout, Point p) {
    fout << fixed << setprecision(7) << p.x << " " << p.y << " " << p.z << endl;
}

int main() {
    ifstream fin;
    fin.open("Test Cases\\3\\scene.txt");
    ofstream fout;
    fout.open("stage1.txt");

    if (!fin) {
        cout << "Error opening scene.txt\n";
        return 1;
    }

    string command;
    stack<Matrix> matrixStack;
    matrixStack.push(Matrix()); // Push identity matrix

    Point eye, lookAt, up;
    double fovY;
    fin >> eye.x >> eye.y >> eye.z;
    fin >> lookAt.x >> lookAt.y >> lookAt.z;
    fin >> up.x >> up.y >> up.z;
    fin >> fovY;

    while (fin >> command) {
        if (command == "triangle") {
            for (int i = 0; i < 3; i++) {
                double x, y, z;
                fin >> x >> y >> z;
                Point p(x, y, z);
                Point transformed = matrixStack.top().transform(p);
                writePoint(fout, transformed);
            }
            fout << endl;
        } else if (command == "translate") {
            double tx, ty, tz;
            fin >> tx >> ty >> tz;
            Matrix T = Matrix::translation(tx, ty, tz);
            matrixStack.top() = matrixStack.top().multiply(T);
        } else if (command == "scale") {
            double sx, sy, sz;
            fin >> sx >> sy >> sz;
            Matrix S = Matrix::scaling(sx, sy, sz);
            matrixStack.top() = matrixStack.top().multiply(S);
        } else if (command == "rotate") {
            double angle, ax, ay, az;
            fin >> angle >> ax >> ay >> az;
            Matrix R = Matrix::rotation(angle, ax, ay, az);
            matrixStack.top() = matrixStack.top().multiply(R);
        } else if (command == "push") {
            matrixStack.push(matrixStack.top());
        } else if (command == "pop") {
            if (!matrixStack.empty()) matrixStack.pop();
        } else if (command == "end") {
            break;
        }
    }

    fin.close();
    fout.close();

    Point l = lookAt - eye;
    l.normalize();
    
    Point r = l.cross(up);
    r.normalize();
    
    Point u = r.cross(l);
    
    Matrix T = Matrix::translation(-eye.x, -eye.y, -eye.z);
    

    Matrix R;
    R.mat[0][0] = r.x;
    R.mat[0][1] = r.y; 
    R.mat[0][2] = r.z;
    R.mat[1][0] = u.x; 
    R.mat[1][1] = u.y; 
    R.mat[1][2] = u.z;
    R.mat[2][0] = -l.x; 
    R.mat[2][1] = -l.y; 
    R.mat[2][2] = -l.z;
    
    Matrix V = R.multiply(T);
    
    ifstream stage1("stage1.txt");
    ofstream stage2("stage2.txt");
    
    if (!stage1) {
        cout << "Error opening stage1.txt\n";
        return 1;
    }
    
    Point p;
    int pointCount = 0;
    
    while (stage1 >> p.x >> p.y >> p.z) {
        Point transformed = V.transform(p);
        writePoint(stage2, transformed);
        pointCount++;
        if (pointCount % 3 == 0) {
            stage2 << endl;
        }
    }
    
    stage1.close();
    stage2.close();

    double near = 1.0;  // Near plane distance
    double far = 100.0; // Far plane distance
    double aspectRatio = 1.0; // Aspect ratio (width/height)
    double fovY_rad = fovY * PI / 180.0; // Convert FovY to radians

    double fovX = fovY * aspectRatio;
    double fovX_rad = fovX * PI / 180.0;
    double t = near * tan(fovY_rad / 2.0);
    double w = near * tan(fovX_rad / 2.0);

    Matrix Q;
    Q.mat[0][0] = near / w;
    Q.mat[1][1] = near / t;
    Q.mat[2][2] = -(far + near) / (far - near);
    Q.mat[2][3] = -(2 * far * near) / (far - near);
    Q.mat[3][2] = -1.0;
    Q.mat[3][3] = 0.0; 

    ifstream stage2o("stage2.txt");
    ofstream stage3("stage3.txt");

    if (!stage2) {
        cout << "Error opening stage2.txt\n";
        return 1;
    }

    pointCount = 0;
    
    while (stage2o >> p.x >> p.y >> p.z) {
        Point transformed = Q.transform(p);
        writePoint(stage3, transformed);
        pointCount++;
        if (pointCount % 3 == 0) {
            stage3 << endl;
        }
    }

    stage2o.close();
    stage3.close();
    
    ifstream configFile("Test Cases\\3\\config.txt");
    if (!configFile) {
        cout << "Error opening config.txt\n";
        return 1;
    }
    
    int Screen_Width, Screen_Height;
    double left_limit, right_limit, bottom_limit, top_limit, z_front_limit, z_max;
    
    configFile >> Screen_Width >> Screen_Height;
    configFile >> left_limit;
    right_limit = -left_limit; // Right limit is negation of left limit
    configFile >> bottom_limit;
    top_limit = -bottom_limit; // Top limit is negation of bottom limit
    configFile >> z_front_limit >> z_max;
    
    configFile.close();
    
    ifstream stage3File("stage3.txt");
    if (!stage3File) {
        cout << "Error opening stage3.txt\n";
        return 1;
    }
    
    vector<Triangle> triangles;
    Point p1, p2, p3;

    srand(static_cast<unsigned int>(time(nullptr)));
    
    while (stage3File >> p1.x >> p1.y >> p1.z) {
        stage3File >> p2.x >> p2.y >> p2.z;
        stage3File >> p3.x >> p3.y >> p3.z;
        triangles.push_back(Triangle(p1, p2, p3));
    }
    stage3File.close();
    
    cout << "Loaded " << triangles.size() << " triangles from stage3.txt" << endl;
    cout << "Config: Screen " << Screen_Width << "x" << Screen_Height 
         << ", X: [" << left_limit << ", " << right_limit << "]"
         << ", Y: [" << bottom_limit << ", " << top_limit << "]" 
         << ", Z: [" << z_front_limit << ", " << z_max << "]" << endl;
    
    double dx = (right_limit - left_limit) / Screen_Width;
    double dy = (bottom_limit-top_limit) / Screen_Height;
    
    double Top_Y = top_limit + dy/2;
    double Left_X = left_limit + dx/2;
    
    double** z_buffer = new double*[Screen_Height];
    for (int i = 0; i < Screen_Height; i++) {
        z_buffer[i] = new double[Screen_Width];
        for (int j = 0; j < Screen_Width; j++) {
            z_buffer[i][j] = z_max;
        }
    }

    bitmap_image image(Screen_Width, Screen_Height);
    
    for(int i = 0; i < Screen_Width; i++) {
        for(int j = 0; j < Screen_Height; j++) {
            image.set_pixel(i, j, 0, 0, 0);
        }
    }
    for (const Triangle& triangle : triangles) {
        double max_y = max(max(triangle.points[0].y, triangle.points[1].y), triangle.points[2].y);
        double min_y = min(min(triangle.points[0].y, triangle.points[1].y), triangle.points[2].y);
        
        int top_scanline, bottom_scanline;
        if (max_y > Top_Y) {
            top_scanline = 0;
        } else {
            top_scanline = (int)((max_y-Top_Y ) / dy);
        }
        
        if (min_y < bottom_limit) {
            bottom_scanline = Screen_Height - 1;
        } else {
            bottom_scanline = (int)((min_y-Top_Y) / dy);
        }
        
        top_scanline = max(0, top_scanline);
        bottom_scanline = min(Screen_Height - 1, bottom_scanline);
        
        for (int row_no = top_scanline; row_no <= bottom_scanline; row_no++) {
            double y = Top_Y + row_no * dy;
            
            vector<vector<double>> intersects;
            
            for (int i = 0; i < 3; i++) {
                int j = (i + 1) % 3;
                double y1 = triangle.points[i].y;
                double y2 = triangle.points[j].y;
                if (fabs(y1 - y2) < 1e-6 || (y < min(y1, y2) || y > max(y1, y2)))
                    continue;
                
                double x = triangle.points[i].x + 
                          (y - triangle.points[i].y) * 
                          (triangle.points[j].x - triangle.points[i].x) / 
                          (triangle.points[j].y - triangle.points[i].y);
                double z = triangle.points[i].z + 
                          (y - triangle.points[i].y) * 
                          (triangle.points[j].z - triangle.points[i].z) / 
                          (triangle.points[j].y - triangle.points[i].y);
                intersects.push_back({x, z});
            }
        
            if (intersects.size() < 2)
                continue;
            sort(intersects.begin(), intersects.end());
            
            int left_intersecting_column, right_intersecting_column;
            
            double min_x = intersects[0][0];
            double max_x = intersects[1][0];
            if (min_x < left_limit) {
                left_intersecting_column = 0;
            } else {
                left_intersecting_column = (int)((min_x - Left_X) / dx) + 1;
            }
            
            if (max_x > right_limit) {
                right_intersecting_column = Screen_Width - 1;
            } else {
                right_intersecting_column = (int)((max_x - Left_X) / dx);
            }
            
            left_intersecting_column = max(0, left_intersecting_column);
            right_intersecting_column = min(Screen_Width - 1, right_intersecting_column);
            
            for (int col_no = left_intersecting_column; col_no <= right_intersecting_column; col_no++) {
                double x = Left_X + col_no * dx;
                double z_pixel = intersects[0][1] + (intersects[1][1] - intersects[0][1]) * 
                                 (x - intersects[0][0]) / (intersects[1][0] - intersects[0][0]);
                if (z_pixel < z_buffer[row_no][col_no] and z_pixel >= z_front_limit) {
                    // Update z-buffer
                    z_buffer[row_no][col_no] = z_pixel;
                    
                    // Update pixel color
                    Color color = triangle.color;
                    image.set_pixel(col_no, row_no, color.r, color.g, color.b);
                }
            }
        }
    }
    
    image.save_image("out.bmp");
    
    ofstream zBufferFile("z_buffer.txt");
    for (int row = 0; row < Screen_Height; row++) {
        for (int col = 0; col < Screen_Width; col++) {
            if (z_buffer[row][col] < z_max) {
                zBufferFile << fixed << setprecision(6) << z_buffer[row][col] << "\t";
            }
            else zBufferFile << "\t";
        }
        zBufferFile << endl;
    }
    zBufferFile.close();
    
    for (int i = 0; i < Screen_Height; i++) {
        delete[] z_buffer[i];
    }
    delete[] z_buffer;
    
    return 0;
}
