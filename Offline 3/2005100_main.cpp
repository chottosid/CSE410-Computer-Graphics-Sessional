#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <GL/glut.h>
#include <math.h>
#include <ctime>
#include <iomanip>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "Vector3D.h"
#include "CameraController.h"
#include "2005100_classes.h"
#include "bitmap_image.hpp"  // Keep this for other uses if needed

using namespace std;

#define PI (2*acos(0.0))

// Global variables
Camera camera(Vector3D(0, 10 , 10), Vector3D(0, 0, 0), Vector3D(0, -1.0/sqrt(2), 1.0/sqrt(2)));


vector<Object*> objects;
vector<PointLight> pointLights;
vector<SpotLight> spotLights;

unsigned char* textureData = nullptr;
int textureWidth = 0;
int textureHeight = 0;
int textureChannels = 0;
bool useTexture = false;

int recursion_level;
int image_width, image_height;
int capture_count = 1;

void loadData() {
    ifstream file("scene.txt");
    if (!file.is_open()) {
        cout << "Error: Could not open scene.txt" << endl;
        cout << "Current working directory might be different. Please check the file path." << endl;
        return;
    }
    
    // Read recursion level
    file >> recursion_level;
    cout << "Recursion level: " << recursion_level << endl;
    
    // Read image dimensions
    file >> image_width;
    image_height = image_width;
    cout << "Image dimensions: " << image_width << "x" << image_height << endl;
    
    // Read number of objects
    int num_objects;
    file >> num_objects;
    cout << "Number of objects: " << num_objects << endl;
    
    // Read objects
    for (int i = 0; i < num_objects; i++) {
        string object_type;
        file >> object_type;
        cout << "Reading object " << i+1 << ": " << object_type << endl;
        
        if (object_type == "sphere") {
            double x, y, z, radius, r, g, b, ambient, diffuse, specular, reflection;
            int shine;
            
            file >> x >> y >> z >> radius >> r >> g >> b >> ambient >> diffuse >> specular >> reflection >> shine;
            
            Sphere* sphere = new Sphere(Vector3D(x, y, z), radius);
            sphere->setColor(r, g, b);
            sphere->setCoEfficients(ambient, diffuse, specular, reflection);
            sphere->setShine(shine);
            objects.push_back(sphere);
        }
        else if (object_type == "triangle") {
            double x1, y1, z1, x2, y2, z2, x3, y3, z3, r, g, b, ambient, diffuse, specular, reflection;
            int shine;
            
            file >> x1 >> y1 >> z1 >> x2 >> y2 >> z2 >> x3 >> y3 >> z3 >> r >> g >> b >> ambient >> diffuse >> specular >> reflection >> shine;
            
            Triangle* triangle = new Triangle(Vector3D(x1, y1, z1), Vector3D(x2, y2, z2), Vector3D(x3, y3, z3));
            triangle->setColor(r, g, b);
            triangle->setCoEfficients(ambient, diffuse, specular, reflection);
            triangle->setShine(shine);
            objects.push_back(triangle);
        }
        else if (object_type == "general") {
            double A, B, C, D, E, F, G, H, I, J, ref_x, ref_y, ref_z, length, width, height, r, g, b, ambient, diffuse, specular, reflection;
            int shine;
            
            file >> A >> B >> C >> D >> E >> F >> G >> H >> I >> J >> ref_x >> ref_y >> ref_z >> length >> width >> height >> r >> g >> b >> ambient >> diffuse >> specular >> reflection >> shine;
            
            General* general = new General(A, B, C, D, E, F, G, H, I, J);
            general->setCubeClipping(Vector3D(ref_x, ref_y, ref_z), length, width, height);
            general->setColor(r, g, b);
            general->setCoEfficients(ambient, diffuse, specular, reflection);
            general->setShine(shine);
            objects.push_back(general);
        }
    }
    
    // Read number of point lights
    int num_point_lights;
    file >> num_point_lights;
    cout << "Number of point lights: " << num_point_lights << endl;
    
    // Read point lights
    for (int i = 0; i < num_point_lights; i++) {
        double x, y, z, r, g, b;
        file >> x >> y >> z >> r >> g >> b;
        
        PointLight pointLight(Vector3D(x, y, z), r, g, b);
        pointLights.push_back(pointLight);
    }
    
    // Read number of spot lights
    int num_spot_lights;
    file >> num_spot_lights;
    cout << "Number of spot lights: " << num_spot_lights << endl;
    
    // Read spot lights
    for (int i = 0; i < num_spot_lights; i++) {
        double x, y, z, r, g, b, dx, dy, dz, cutoff;
        file >> x >> y >> z >> r >> g >> b >> dx >> dy >> dz >> cutoff;
        
        SpotLight spotLight(Vector3D(x, y, z), r, g, b, Vector3D(dx, dy, dz), cutoff);
        spotLights.push_back(spotLight);
    }
    
    // Add floor
    Floor* floor = new Floor(1000, 20);
    floor->setColor(0.5, 0.5, 0.5);
    floor->setCoEfficients(0.4, 0.2, 0.1, 0.3);
    floor->setShine(10);
    floor->useTexture = useTexture; // Set texture flag
    objects.push_back(floor);
    
    file.close();
    cout << "Loaded " << objects.size() << " objects, " << pointLights.size() 
                << " point lights, " << spotLights.size() << " spot lights" << endl;
}

void capture() {
    cout << "Capturing image... This may take several seconds. Please wait." << endl;
    glutSetWindowTitle("Ray Tracing - RENDERING IN PROGRESS - Please wait...");
    
    bitmap_image image(image_width, image_height);
    
    // Record start time (using simpler timing method)
    clock_t start_time = clock();
    
    // Calculate viewing parameters
    double viewAngle = 100.0 * PI / 180.0;
    double windowHeight = 2.0, windowWidth = 2.0;
    double planeDistance = (windowHeight / 2.0) / tan(viewAngle / 2.0);
    
    Vector3D l = (camera.v_center - camera.v_cam).normalize();
    Vector3D r = l.cross(camera.v_up).normalize();
    Vector3D u = r.cross(l).normalize();
    
    Vector3D topleft = camera.v_cam + l * planeDistance - r * (windowWidth / 2) + u * (windowHeight / 2);
    
    double du = windowWidth / image_width;
    double dv = windowHeight / image_height;
    topleft = topleft + r * (0.5 * du) - u * (0.5 * dv);
    
    // Progress tracking
    int total_pixels = image_width * image_height;
    int progress_interval = max(1, total_pixels / 10);  // Update ~10 times
    int pixels_completed = 0;
    
    for (int i = 0; i < image_width; i++) {
        for (int j = 0; j < image_height; j++) {
            Vector3D curPixel = topleft + r * (i * du) - u * (j * dv);
            Ray ray(camera.v_cam, curPixel - camera.v_cam);
            
            double tMin = 1e9;
            int nearest = -1;
            double color[3] = {0, 0, 0};
            
            // Find nearest intersection
            for (size_t k = 0; k < objects.size(); k++) {
                double t = objects[k]->intersect(&ray, color, 0);
                if (t > 0 && t < tMin) {
                    tMin = t;
                    nearest = (int)k;
                }
            }
            
            if (nearest != -1) {
                objects[nearest]->intersect(&ray, color, 1);
            }
            
            // Clamp colors to valid range [0,1] before converting to RGB
            color[0] = max(0.0, min(1.0, color[0]));
            color[1] = max(0.0, min(1.0, color[1]));
            color[2] = max(0.0, min(1.0, color[2]));

            // Check for NaN values
            if (isnan(color[0]) || isnan(color[1]) || isnan(color[2])) {
                color[0] = color[1] = color[2] = 0.0;
            }

            int red = (int)(color[0] * 255);
            int green = (int)(color[1] * 255);
            int blue = (int)(color[2] * 255);
            
            image.set_pixel(i, j, red, green, blue);
            
            pixels_completed++;
            if (pixels_completed % progress_interval == 0) {
                int percent_done = (pixels_completed * 100) / total_pixels;
                cout << "\rRendering: " << percent_done << "% complete..." << flush;
            }
        }
    }
    
    clock_t end_time = clock();
    double duration_seconds = double(end_time - start_time) / CLOCKS_PER_SEC;
    
    string filename = "Output_1" + to_string(capture_count++) + ".bmp";
    image.save_image(filename);
    cout << "\nImage saved as " << filename << endl;
    cout << "Rendering completed in " << fixed << setprecision(2) << duration_seconds << " seconds." << endl;
    
    glutSetWindowTitle("Ray Tracing - Student ID: 2005100");
    glutPostRedisplay();
}

void loadTexture(const string& filename) {
    int width, height, channels;
    
    // Clean up old texture if it exists
    if (textureData) {
        delete[] textureData;
        textureData = nullptr;
    }
    
    unsigned char* data = stbi_load(filename.c_str(), &width, &height, &channels, 0);
    
    if (!data) {
        cout << "Error: Could not load texture from " << filename << endl;
        cout << "STB Image error: " << stbi_failure_reason() << endl;
        cout << "Creating a default checker pattern texture instead..." << endl;
        
        // Create a simple checker pattern texture
        width = 256;
        height = 256;
        channels = 3;
        
        textureData = new unsigned char[width * height * channels];
        
        // Fill with checker pattern
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                int idx = (y * width + x) * channels;
                bool isWhite = ((x / 32) % 2 == 0) != ((y / 32) % 2 == 0);
                
                if (isWhite) {
                    textureData[idx] = 240;     
                    textureData[idx + 1] = 240; 
                    textureData[idx + 2] = 240;
                } else {
                    textureData[idx] = 80; 
                    textureData[idx + 1] = 80;
                    textureData[idx + 2] = 80;
                }
            }
        }
    } else {
        textureWidth = width;
        textureHeight = height;
        textureChannels = channels;
        
        textureData = new unsigned char[width * height * channels];
        memcpy(textureData, data, width * height * channels);
        
        stbi_image_free(data);
    }
    
    textureWidth = width;
    textureHeight = height;
    textureChannels = channels;
    
    cout << "Texture loaded: " << width << "x" << height << " pixels, " 
         << channels << " channels" << endl;
    useTexture = true;
}

void toggleTexture() {
    useTexture = !useTexture;
    
    for (Object* obj : objects) {
        Floor* floor = dynamic_cast<Floor*>(obj);
        if (floor) {
            floor->useTexture = useTexture;
        }
    }
    
    cout << "Floor texture: " << (useTexture ? "ENABLED" : "DISABLED") << endl;
}

void drawAxes() {
    int drawaxes = 1;
    if(drawaxes == 1) {
        glColor3f(1.0, 1.0, 1.0);
        glBegin(GL_LINES);{
            glVertex3f( 100,0,0);
            glVertex3f(-100,0,0);

            glVertex3f(0,-100,0);
            glVertex3f(0, 100,0);

            glVertex3f(0,0, 100);
            glVertex3f(0,0,-100);
        }glEnd();
    }
}

void display() {
    // Clear screen and depth buffer
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Set up MODELVIEW matrix
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Camera position
    gluLookAt(camera.v_cam.x, camera.v_cam.y, camera.v_cam.z,
              camera.v_center.x, camera.v_center.y, camera.v_center.z,
              camera.v_up.x, camera.v_up.y, camera.v_up.z);
              
    // Draw axes
    glColor3f(1, 1, 1);
    drawAxes();
    
    // Draw all objects
    for (Object* obj : objects) {
        obj->draw();
    }
    
    // Swap buffers for double buffering
    glutSwapBuffers();
}

void keyboardListener(unsigned char key, int posx, int posy) {
    if(key=='1'){
        camera.handleKey1();
    }
    else if(key=='2'){
        camera.handleKey2();
    }
    else if(key=='3'){
        camera.handleKey3();
    }
    else if(key=='4'){
        camera.handleKey4();
    }
    else if(key=='5'){
        camera.handleKey5();
    }
    else if(key=='6'){
        camera.handleKey6();
    }
    else if(key == 'w'){
        camera.handleKeyW();
    }
    else if(key == 's'){
        camera.handleKeyS();
    }
    else if(key == '0'){
        capture();
    }
    else if(key == 't' || key == 'T'){
        toggleTexture();
    }
}

void specialkeyListener(int key, int posx, int posy) {
    if(key == GLUT_KEY_UP){
        camera.handleArrowUp();
    }
    else if(key == GLUT_KEY_DOWN){
        camera.handleArrowDown();
    }
    else if(key == GLUT_KEY_LEFT){
        camera.handleArrowLeft();
    }
    else if(key == GLUT_KEY_RIGHT){
        camera.handleArrowRight();
    }
    else if(key == GLUT_KEY_PAGE_UP){
        camera.handlePageUp();
    }
    else if(key == GLUT_KEY_PAGE_DOWN){
        camera.handlePageDown();
    }
}

void idle() {
    glutPostRedisplay(); // Redraw the scene
}

void init() {
    // Set clear color to black
    glClearColor(0, 0, 0, 0);

    // Set up the projection matrix
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    // Perspective projection (FOV, aspect ratio, near, far)
    gluPerspective(100.0, 1.0, 2.0, 1000.0);
}

int main(int argc, char** argv) {
    // Load scene data
    loadData();
    
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Ray Tracing - Student ID: 2005100");

    glEnable(GL_DEPTH_TEST);  // Enable depth buffer

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboardListener);
    glutSpecialFunc(specialkeyListener);
    glutIdleFunc(idle);
    init();
    
    // Try to load texture
    loadTexture("wood_table_001_diff_4k.jpg");
    
    glutMainLoop();
    // Clean up
    for (Object* obj : objects) {
        delete obj;
    }
    
    // Clean up texture data
    if (textureData) {
        delete[] textureData;
    }
    
    return 0;
}
