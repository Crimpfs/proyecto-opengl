#ifndef PLATILLO_H
#define PLATILLO_H

#include "objetos.h" 
#include <GL/glut.h>

class Platillo : public Objeto {
private:
    float yaw;
    float anguloBase;

    void moverLocal(float dx, float dy, float dz) {
        GLfloat matrizMovimiento[16];
        glMatrixMode(GL_MODELVIEW);
        glPushMatrix();
        glLoadIdentity();
        glTranslatef(x, y, z);
        glRotatef(yaw, 0.0f, 1.0f, 0.0f);
        glTranslatef(dx, dy, dz);
        glGetFloatv(GL_MODELVIEW_MATRIX, matrizMovimiento);
        glPopMatrix();

        x = matrizMovimiento[12];
        y = matrizMovimiento[13];
        z = matrizMovimiento[14];
    }

public:
    Platillo(float x, float y, float z, float yaw, float anguloBase) : Objeto(x, y, z) {
        this->yaw = yaw;
        this->anguloBase = anguloBase;
    }

    // Getters
    float getYaw() const { return this->yaw; }
    float getAnguloBase() const { return this->anguloBase; }

    //sets
    
    void setYaw(float yaw) { this->yaw = yaw; }
    void setAnguloBase(float anguloBase) { this->anguloBase = anguloBase; }

    // Metodos de movimiento y rotacion
    void moverAdelante(float distancia) {
        moverLocal(0.0f, 0.0f, -distancia);
    }

    void moverAtras(float distancia) {
        moverLocal(0.0f, 0.0f, distancia);
    }

    void moverIzquierda(float distancia) {
        moverLocal(-distancia, 0.0f, 0.0f);
    }

    void moverDerecha(float distancia) {
        moverLocal(distancia, 0.0f, 0.0f);
    }

    void moverArriba(float distancia) {
        moverLocal(0.0f, distancia, 0.0f);
    }

    void moverAbajo(float distancia) {
        moverLocal(0.0f, -distancia, 0.0f);
    }

    void rotar(float grados) {
        yaw += grados;
    }

    


    void animar() override {
        this->anguloBase += 0.5;
        if (this->anguloBase >= 360.0)
            this->anguloBase -= 360.0;
    }

    void dibujar() override {
        glPushMatrix();
            glTranslatef(this->x, this->y, this->z);
            glRotatef(this->yaw, 0.0, 1.0, 0.0);
            glScalef(0.5, 0.5, 0.5);

        // Base
        glPushMatrix();
        glRotatef(anguloBase, 0.0, 1.0, 0.0);

        glColor3f(0.0, 0.6, 0.0);
        glPushMatrix();
        glScalef(1.0, 0.2, 1.0);
        glutSolidSphere(10.0, 50, 50);
        glPopMatrix();

        glColor3f(1.0, 1.0, 0.0);
        for (int i = 0; i < 360; i += 45) {
            glPushMatrix();
            glRotatef((float)i, 0.0, 1.0, 0.0);
            glTranslatef(9.5, 0.0, 0.0);
            glScalef(1.0, 0.2, 1.0);
            glutSolidSphere(1.0, 20, 20);
            glPopMatrix();
        }
        glPopMatrix(); 

        // Cabina
        glColor3f(0.0, 0.6, 1.0);
        glPushMatrix();
        glTranslatef(0.0, 1.5, 0.0);
        glutSolidSphere(4.0, 40, 40);
        glPopMatrix();

        // Camara visual
        glColor3f(1.0, 0.0, 0.0);
        glPushMatrix();
        glTranslatef(0.0, 3.5, -3.5);
        glutSolidSphere(0.5, 20, 20);
        glPopMatrix();

        glPopMatrix();
    }
};

extern Platillo miNave; 

#endif
