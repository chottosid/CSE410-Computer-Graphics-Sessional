#include<iostream>
#include<GL/glut.h>
#include<math.h>
#include<ctime>
#include "Vector3D.h"
#include "CameraController.h"
#define PI (2*acos(0.0))
#define DIMENSION 10
#define LENGTH 10.0f
#define GRAVITY 9.8f
#define RESTITUTION 0.9f

Camera camera(Vector3D(0, 10, 10), Vector3D(0, 0, 0), Vector3D(0, 0, 1));

Vector3D ball_position(0, 0, 20);
Vector3D ball_velocity(0, 0, 0);
Vector3D ball_angular_velocity(0, 0, 0);
Vector3D ball_rotation(0, 0, 0); 
double ball_mass = 1.0f;
double ball_radius = 5.0f;
double ball_damping = RESTITUTION;
double prevTime = 0;
double initial_speed = 10.0f;
bool simulation_running = true;
bool show_velocity_arrow = true;

void drawCheckboard()
{
    float halfLen = LENGTH*DIMENSION / 2.0f;
    float step = DIMENSION;
    
    glBegin(GL_QUADS);
    for (int i = 0; i < DIMENSION; ++i) {
        for (int j = 0; j < DIMENSION; ++j) {
            if ((i + j) % 2 == 0) {
                glColor3f(1.0f, 1.0f, 1.0f);
            } else {
                glColor3f(0.0f, 0.0f, 0.0f);
            }
            glVertex3f(-halfLen + i * step, -halfLen + j * step, 0.0f);
            glVertex3f(-halfLen + (i + 1) * step, -halfLen + j * step, 0.0f);
            glVertex3f(-halfLen + (i + 1) * step, -halfLen + (j + 1) * step, 0.0f);
            glVertex3f(-halfLen + i * step, -halfLen + (j + 1) * step, 0.0f);
        }
    }
    glEnd();
}

void drawWalls(){
    double size = DIMENSION*LENGTH/2;
    glBegin(GL_QUADS);
    
    glColor3f(1.0f, 1.0f, 0.0f);
    glVertex3f(size, size, 0);
    glVertex3f(size, -size, 0);
    glVertex3f(size, -size, size);
    glVertex3f(size, size, size);

    glColor3f(0.5f, 0.5f, 0.0f);
    glVertex3f(size, size, 0);
    glVertex3f(-size, size, 0);
    glVertex3f(-size, size, size);
    glVertex3f(size, size, size);

    glColor3f(1.0f, 0.5f, 0.0f);
    glVertex3f(-size, size, 0);
    glVertex3f(-size, -size, 0);
    glVertex3f(-size, -size, size);
    glVertex3f(-size, size, size);

    glColor3f(0.5f, 0.25f, 0.0f);
    glVertex3f(-size, -size, 0);
    glVertex3f(size, -size, 0);
    glVertex3f(size, -size, size);
    glVertex3f(-size, -size, size);

    glColor3f(0.5f, 0.5f, 0.5f);
    glVertex3f(-size, -size, size);
    glVertex3f(size, -size, size);
    glVertex3f(size, size, size);
    glVertex3f(-size, size, size);
    glEnd();
}


void drawBeachBall(float radius)
{
    glPushMatrix();
      glTranslatef(ball_position.x, ball_position.y, ball_position.z);
      
      float rotation_angle = ball_rotation.length() * 180.0f / PI;
      if (rotation_angle > 0.001f) {
          Vector3D rotation_axis = ball_rotation.normalize();
          glRotatef(rotation_angle, rotation_axis.x, rotation_axis.y, rotation_axis.z);
      }

      const int slices = 20;
      const int stacks = 20;
      const int numColors = 6; 
      static const GLfloat colors[numColors][3] = {
          {1.0f, 0.0f, 0.0f},    // red
          {1.0f, 1.0f, 0.0f},    // yellow
          {0.0f, 1.0f, 0.0f},    // green
          {0.0f, 0.0f, 1.0f},    // blue
          {1.0f, 0.5f, 0.0f},    // orange
          {1.0f, 1.0f, 1.0f}     // white
      };

      for (int i = 0; i < stacks; ++i) {
          float phi1 = PI * ( (float)i / stacks - 0.5f );
          float phi2 = PI * ( (float)(i+1) / stacks - 0.5f );
          float z1   = radius * sinf(phi1), r1 = radius * cosf(phi1);
          float z2   = radius * sinf(phi2), r2 = radius * cosf(phi2);

          glBegin(GL_QUAD_STRIP);
            for (int j = 0; j <= slices; ++j) {
                float theta = 2 * PI * j / slices;
                int ci = (j * numColors / slices) % numColors;
                glColor3fv(colors[ci]);
                float x1 = r1 * cosf(theta);
                float y1 = r1 * sinf(theta);
                glNormal3f(x1/radius, y1/radius, z1/radius);
                glVertex3f(x1, y1, z1);

                float x2 = r2 * cosf(theta);
                float y2 = r2 * sinf(theta);
                glNormal3f(x2/radius, y2/radius, z2/radius);
                glVertex3f(x2, y2, z2);
            }
          glEnd();
      }
    glPopMatrix();
}

// Draw velocity direction arrow
void drawVelocityArrow() {
    if (!show_velocity_arrow)
        return;
        
    double velocity_mag = ball_velocity.length();
    if (velocity_mag < 0.001)
        return;
    
    Vector3D vel_dir = ball_velocity.normalize();
    
    Vector3D start = ball_position;
    Vector3D end = start + vel_dir * (ball_radius * 2);
    
    glPushMatrix();
    glLineWidth(3.0);
    glColor3f(1.0, 1.0, 0.0);
    
    glBegin(GL_LINES);
    glVertex3f(start.x, start.y, start.z);
    glVertex3f(end.x, end.y, end.z);
    glEnd();
    
    glTranslatef(end.x, end.y, end.z);
    
    Vector3D default_dir(0, 0, 1);
    Vector3D rotation_axis = default_dir.cross(vel_dir);
    double rotation_angle = acos(default_dir.dot(vel_dir)) * 180.0 / PI;
    
    if (rotation_axis.length() > 0.001) {
        glRotatef(rotation_angle, rotation_axis.x, rotation_axis.y, rotation_axis.z);
    }
    
    glutSolidCone(ball_radius * 0.3, ball_radius, 10, 10);
    
    glPopMatrix();
}

// Reset ball with random position and upward velocity
void resetBall() {
    double size = DIMENSION * LENGTH / 2;
    double margin = ball_radius * 2;
    
    ball_position.x = (((double)rand() / RAND_MAX) * 2 - 1) * (size - margin);
    ball_position.y = (((double)rand() / RAND_MAX) * 2 - 1) * (size - margin);
    ball_position.z = ball_radius + (((double)rand() / RAND_MAX) * (size - margin - ball_radius));
    
    double angle_x = ((double)rand() / RAND_MAX) * 2 * PI;
    double angle_y = ((double)rand() / RAND_MAX) * PI / 3;
    
    initial_speed = 50;
    ball_velocity.x = initial_speed * cos(angle_x) * sin(angle_y);
    ball_velocity.y = initial_speed * sin(angle_x) * sin(angle_y);
    ball_velocity.z = initial_speed * cos(angle_y);
    
    ball_rotation = Vector3D(0, 0, 0);
    //angular velocity high
    ball_angular_velocity = Vector3D(0, 0, 0);
    ball_angular_velocity.x = ((double)rand() / RAND_MAX) * 2 - 1;
    ball_angular_velocity.y = ((double)rand() / RAND_MAX) * 2 - 1;
    ball_angular_velocity.z = ((double)rand() / RAND_MAX) * 2 - 1;
    ball_angular_velocity = ball_angular_velocity.normalize() * 10.0f;
}

void idle()
{
    if (!simulation_running) {
        glutPostRedisplay();
        return;
    }

    int currTime = glutGet(GLUT_ELAPSED_TIME);
    int deltaTime = currTime - prevTime;
    prevTime = currTime;
    double dt = deltaTime / 1000.0;
    
    Vector3D newPosition = ball_position + ball_velocity * dt;

    
    double size = DIMENSION * LENGTH / 2;
    double floorZ = 0;
    double ceilingZ = size;
    double leftWallX = -size;
    double rightWallX = size;
    double frontWallY = -size;
    double backWallY = size;
    
    bool collided = false;
    Vector3D collisionNormal(0, 0, 0);
    
    if (newPosition.z - ball_radius < floorZ) {
        newPosition.z = floorZ + ball_radius;
        collisionNormal = Vector3D(0, 0, 1);
        collided = true;
    }
    
    else if (newPosition.z + ball_radius > ceilingZ) {
        newPosition.z = ceilingZ - ball_radius;
        collisionNormal = Vector3D(0, 0, -1);
        collided = true;
    }
    
    else if (newPosition.x - ball_radius < leftWallX) {
        newPosition.x = leftWallX + ball_radius;
        collisionNormal = Vector3D(1, 0, 0);
        collided = true;
    }
    
    else if (newPosition.x + ball_radius > rightWallX) {
        newPosition.x = rightWallX - ball_radius;
        collisionNormal = Vector3D(-1, 0, 0);
        collided = true;
    }
    
    else if (newPosition.y - ball_radius < frontWallY) {
        newPosition.y = frontWallY + ball_radius;
        collisionNormal = Vector3D(0, 1, 0);
        collided = true;
    }
    
    else if (newPosition.y + ball_radius > backWallY) {
        newPosition.y = backWallY - ball_radius;
        collisionNormal = Vector3D(0, -1, 0);
        collided = true;
    }
    
    if (collided) {
        double vdotN = ball_velocity.dot(collisionNormal);
        Vector3D old_velocity = ball_velocity;
        
        // Get moving direction
        if (vdotN < 0) {
            Vector3D reflectionVector = ball_velocity - collisionNormal * (2 * vdotN);
            ball_velocity = reflectionVector * ball_damping;
            Vector3D tangentialVelocity = old_velocity - collisionNormal * vdotN;
            double tangentialSpeed = tangentialVelocity.length();
            
            Vector3D normal_force = (ball_velocity-old_velocity) / dt;
            if (tangentialSpeed > 0.01) {
                Vector3D tangentialDir = tangentialVelocity / tangentialSpeed;
                Vector3D rotationAxis = collisionNormal.cross(tangentialDir).normalize();
                double angularImpulse = tangentialSpeed * fabs(vdotN) * 0.5 / ball_radius;
                
                if (rotationAxis.length() > 0.001) {
                    // Blend new rotation with existing rotation
                    ball_angular_velocity = ball_angular_velocity * 0.4 + rotationAxis * angularImpulse;
                    
                    // Apply some friction to tangential velocity
                    double friction = 0.8;
                    ball_velocity = ball_velocity - tangentialDir * (tangentialSpeed * (1.0 - friction));
                }
            }
        }
    } else {
        ball_velocity.z -= GRAVITY * dt;
    }
    

    bool isOnGround = fabs(newPosition.z - (floorZ + ball_radius)) < 0.01;
    if (isOnGround) {
        Vector3D horizontalVelocity(ball_velocity.x, ball_velocity.y, 0);
        double speed = horizontalVelocity.length();
        
        // Stabilize vertical velocity when close to zero
        if (fabs(ball_velocity.z) < 0.1) {
            ball_velocity.z = 0;
        }
        
        // Rolling physics
        if (speed > 0.01) {
            Vector3D direction = horizontalVelocity.normalize();
            Vector3D surfaceNormal(0, 0, 1);
            
            Vector3D rotationAxis = direction.cross(surfaceNormal).normalize();
            
            // Ideal angular velocity for pure rolling (ω = v/r)
            double idealAngularSpeed = speed / ball_radius;
            
            // Current angular velocity projected along rotation axis
            double currentAngularComponent = ball_angular_velocity.dot(rotationAxis);
            
            // Blend between current and ideal angular velocity
            double blendFactor = 0.1; // Higher values = faster transition to rolling
            Vector3D newAngularVelocity = rotationAxis * (
                currentAngularComponent * (1 - blendFactor) + 
                idealAngularSpeed * blendFactor
            );
            
            // Components of angular velocity not along rotation axis
            Vector3D otherAngularComponents = ball_angular_velocity - rotationAxis * currentAngularComponent;
            
            // Dampen other components (stabilize rotation)
            otherAngularComponents = otherAngularComponents * 0.95;
            
            // Combine components
            ball_angular_velocity = newAngularVelocity + otherAngularComponents;
            
            // Apply rolling friction to slow down the ball
            double rollingFriction = 0.99;
            ball_velocity = ball_velocity * rollingFriction;
            
            // Add rolling resistance (proportional to speed)
            double resistance = 0.2 * dt;
            if (speed > resistance) {
                ball_velocity = ball_velocity - direction * resistance;
            } else {
                ball_velocity.x = 0;
                ball_velocity.y = 0;
            }
        } else {
            // Ball has essentially stopped
            ball_velocity.x = 0;
            ball_velocity.y = 0;
            ball_angular_velocity = ball_angular_velocity * 0.95;
        }
    }
    
    // Update rotation based on angular velocity
    ball_rotation = ball_rotation + ball_angular_velocity * dt;
    
    // Update position
    ball_position = newPosition;
    
    glutPostRedisplay();
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    gluLookAt(camera.v_cam.x, camera.v_cam.y, camera.v_cam.z,
              camera.v_center.x, camera.v_center.y, camera.v_center.z,
              camera.v_up.x, camera.v_up.y, camera.v_up.z);
    
    drawCheckboard();
    drawWalls();
    drawBeachBall(ball_radius);
    drawVelocityArrow();
    glutSwapBuffers();
}
void keyboardListener(unsigned char key, int x, int y)
{
    if(key == '1'){
        camera.handleKey1();
    }
    else if(key == '2'){
        camera.handleKey2();
    }
    else if(key == '3'){
        camera.handleKey3();
    }
    else if(key == '4'){
        camera.handleKey4();
    }
    else if(key == '5'){
        camera.handleKey5();
    }
    else if(key == '6'){
        camera.handleKey6();
    }
    else if(key == 'w'){
        camera.handleKeyW();
    }
    else if(key == 's'){
        camera.handleKeyS();
    }
    else if(key == 'r'){
        resetBall();
    }
    else if(key == ' '){
        simulation_running = !simulation_running;
    }
    else if(key == 'v'){
        show_velocity_arrow = !show_velocity_arrow;
    }
    else if(key == '+' || key == '='){
        initial_speed += 1.0f;
        if (!simulation_running && ball_velocity.length() < 0.001) {
            resetBall();
        }
    }
    else if(key == '-'){
        initial_speed = 1.0f>initial_speed - 1.0f? 1.0f:initial_speed - 1.0f;
        if (!simulation_running && ball_velocity.length() < 0.001) {
            resetBall();
        }
    }
}

void specialkeyListener(int key, int x, int y)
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
void init()
{
    glClearColor(0, 0, 0, 0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(100.0, 1.0, 2.0, 1000.0);
    
    resetBall();
    prevTime = glutGet(GLUT_ELAPSED_TIME);
    srand(time(NULL));
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("3D Square");

    glEnable(GL_DEPTH_TEST);
    glutDisplayFunc(display);
    glutIdleFunc(idle);
    glutKeyboardFunc(keyboardListener);
    glutSpecialFunc(specialkeyListener);
    init();
    glutMainLoop();

    return 0;
}
