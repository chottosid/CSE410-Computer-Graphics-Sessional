#ifndef CAMERA_H
#define CAMERA_H

#include "Vector3D.h"
#include <GL/glut.h>
#include <math.h>

#define PI (2*acos(0.0))

class Camera {
public:
    Vector3D v_cam;
    Vector3D v_center;
    Vector3D v_up;
    double speed;
    double angle;

    Camera(Vector3D cam, Vector3D center, Vector3D up) : v_cam(cam), v_center(center), v_up(up) {
        speed = 0.3;
        angle = 0.1; // radians
    }

    void handleKey1() {
        Vector3D forward = (v_center - v_cam).normalize();
        Vector3D left = v_up.cross(forward).normalize();
        forward = forward * cos(angle) + left * sin(angle);
        v_center = v_cam + forward;
    }

    void handleKey2() {
        Vector3D forward = (v_center - v_cam).normalize();
        Vector3D right = forward.cross(v_up).normalize();
        forward = forward * cos(angle) + right * sin(angle);
        v_center = v_cam + forward;
    }

    void handleKey3() {
        Vector3D forward = (v_center - v_cam).normalize();
        Vector3D right = forward.cross(v_up).normalize();
        forward = forward * cos(angle) + v_up * sin(angle);
        v_center = v_cam + forward;
        v_up = right.cross(forward).normalize();
    }

    void handleKey4() {
        Vector3D forward = (v_center - v_cam).normalize();
        Vector3D right = forward.cross(v_up).normalize();
        forward = forward * cos(angle) - v_up * sin(angle);
        v_center = v_cam + forward;
        v_up = right.cross(forward).normalize();
    }

    void handleKey5() {
        Vector3D forward = (v_center - v_cam).normalize();
        Vector3D right = forward.cross(v_up).normalize();
        v_up = (v_up * cos(angle) + right * sin(angle)).normalize();
    }

    void handleKey6() {
        Vector3D forward = (v_center - v_cam).normalize();
        Vector3D right = forward.cross(v_up).normalize();
        v_up = (v_up * cos(angle) - right * sin(angle)).normalize();
    }

    void handleKeyW() {
        // move along the positive z-axis while fixated on the center
        Vector3D forward = (v_center - v_cam).normalize();
        Vector3D right = forward.cross(v_up).normalize();
        v_cam += Vector3D(0, 0, 1) * speed;
        forward = (v_center - v_cam).normalize();
        v_up = right.cross(forward).normalize();
    }

    void handleKeyS() {
        Vector3D forward = (v_center - v_cam).normalize();
        Vector3D right = forward.cross(v_up).normalize();
        v_cam += Vector3D(0, 0, -1) * speed;
        forward = (v_center - v_cam).normalize();
        v_up = right.cross(forward).normalize();
    }

    void handleArrowUp() {
        double len = (v_cam - v_center).length();
        Vector3D dir = (v_cam - v_center).normalize();
        v_cam = v_center + dir * (len - speed);
        v_center = v_center - dir * speed;
    }

    void handleArrowDown() {
        double len = (v_cam - v_center).length();
        Vector3D dir = (v_cam - v_center).normalize();
        v_cam = v_center + dir * (len + speed);
        v_center = v_center + dir * speed;
    }

    void handleArrowLeft() {
        Vector3D dir = (v_cam - v_center).cross(v_up).normalize();
        v_cam = v_cam + dir* speed;
        v_center = v_center + dir* speed;
    }

    void handleArrowRight() {
        Vector3D dir = (v_cam - v_center).cross(v_up).normalize();
        v_cam = v_cam - dir* speed;
        v_center = v_center - dir* speed;
    }

    void handlePageUp() {
        v_cam = v_cam + v_up * speed;
        v_center = v_center + v_up * speed;
    }

    void handlePageDown() {
        v_cam = v_cam - v_up * speed;
        v_center = v_center - v_up * speed;
    }
};

#endif // CAMERA_H