#include <iostream>
#include <GL/glut.h>
#include <math.h>
#include "Vector3D.h"
#include "CameraController.h"



Camera camera(Vector3D(0, 10, 10), Vector3D(0, 0, 0), Vector3D(0, 0, 1));

void square(float length)
{
    float halfLen = length / 2.0f;

    glBegin(GL_QUADS);
    
    // +X face (right)
    glColor3f(1.0f, 0.0f, 0.0f);  // Red
    glVertex3f(halfLen, -halfLen, -halfLen);
    glVertex3f(halfLen, -halfLen,  halfLen);
    glVertex3f(halfLen,  halfLen,  halfLen);
    glVertex3f(halfLen,  halfLen, -halfLen);
    
    // -X face (left)
    glColor3f(0.0f, 1.0f, 0.0f);  // Green
    glVertex3f(-halfLen, -halfLen, -halfLen);
    glVertex3f(-halfLen,  halfLen, -halfLen);
    glVertex3f(-halfLen,  halfLen,  halfLen);
    glVertex3f(-halfLen, -halfLen,  halfLen);
    
    // +Y face (top)
    glColor3f(0.0f, 0.0f, 1.0f);  // Blue
    glVertex3f(-halfLen, halfLen, -halfLen);
    glVertex3f(halfLen,  halfLen, -halfLen);
    glVertex3f(halfLen,  halfLen,  halfLen);
    glVertex3f(-halfLen, halfLen,  halfLen);
    
    // -Y face (bottom)
    glColor3f(1.0f, 1.0f, 0.0f);  // Yellow
    glVertex3f(-halfLen, -halfLen, -halfLen);
    glVertex3f(-halfLen, -halfLen,  halfLen);
    glVertex3f(halfLen,  -halfLen,  halfLen);
    glVertex3f(halfLen,  -halfLen, -halfLen);
    
    // +Z face (front)
    glColor3f(1.0f, 0.0f, 1.0f);  // Magenta
    glVertex3f(-halfLen, -halfLen, halfLen);
    glVertex3f(-halfLen,  halfLen, halfLen);
    glVertex3f(halfLen,   halfLen, halfLen);
    glVertex3f(halfLen,  -halfLen, halfLen);
    
    // -Z face (back)
    glColor3f(0.0f, 1.0f, 1.0f);  // Cyan
    glVertex3f(-halfLen, -halfLen, -halfLen);
    glVertex3f(halfLen,  -halfLen, -halfLen);
    glVertex3f(halfLen,   halfLen, -halfLen);
    glVertex3f(-halfLen,  halfLen, -halfLen);

    glEnd();
}

void drawAxes()
{
    int drawaxes = 1;
    if(drawaxes == 1)
    {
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

void display()
{
    // Clear screen and depth buffer
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Set up MODELVIEW matrix
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Camera position (eyeX, eyeY, eyeZ), lookAt (centerX, centerY, centerZ), up vector
    gluLookAt(camera.v_cam.x, camera.v_cam.y, camera.v_cam.z,
              camera.v_center.x, camera.v_center.y, camera.v_center.z,
              camera.v_up.x, camera.v_up.y, camera.v_up.z);
              
    // Set color to white
    glColor3f(1, 1, 1);
    drawAxes();
    
    // Draw the square
    glColor3f(1,0,0);
    square(3);
    
    // Swap buffers for double buffering
    glutSwapBuffers();
}

void keyboardListener(unsigned char key, int posx, int posy)
{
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
}

void specialkeyListener(int key, int posx, int posy)
{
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

void idle()
{
    glutPostRedisplay(); // Redraw the scene
}

void init()
{
    // Initialize camera happens in constructor
    
    // Set clear color to black
    glClearColor(0, 0, 0, 0);

    // Set up the projection matrix
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    // Perspective projection (FOV, aspect ratio, near, far)
    gluPerspective(100.0, 1.0, 2.0, 1000.0);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("3D Square");

    glEnable(GL_DEPTH_TEST);  // Enable depth buffer

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboardListener);
    glutSpecialFunc(specialkeyListener);
    glutIdleFunc(idle);
    init();
    glutMainLoop();

    return 0;
}
