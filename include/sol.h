#ifndef SOL_H
#define SOL_H

#include "objetos.h"
#include <GL/glut.h>


class Sol : public Objeto {
private:
    float radio;
    float anguloOrbita;
public:
    Sol(float x, float y, float z, float radio,float anguloOrbita) : Objeto(x, y, z) {
        this->radio = radio;
        this ->anguloOrbita = anguloOrbita;
    };

    // Gets
    float getRadio() const { return this->radio; }
    float getAnguloOrbita() const { return this->anguloOrbita; } 

    // Sets
    void setRadio(float radio) { this->radio = radio; }
    void setAnguloOrbita(float anguloOrbita) { this->anguloOrbita = anguloOrbita; }

    void posicionarLuz() {
        GLfloat posLuz[] = { this->x, this->y, this->z, 1.0f };
        glLightfv(GL_LIGHT0, GL_POSITION, posLuz);
    }

    void dibujar() override {
        glDisable(GL_LIGHTING); 
        glPushMatrix();
        glTranslatef(this->x, this->y, this->z);
        glRotatef(this->anguloOrbita, 0.0, 1.0, 0.0);
        glColor3f(1.0, 1.0, 0.0);
        glutSolidSphere(this->radio, 30, 30);
        glColor3f(1.0, 0.4, 0.0);
        glutWireSphere(this->radio * 1.05, 14, 14);
        glPopMatrix();
        glEnable(GL_LIGHTING);  
    }
    
/*
xd
    void dibujar() override {
        glPushMatrix();
        glTranslatef(this->x, this->y, this->z);
        // 1. Color de emisión: el sol irradia luz amarilla/blanca brillante
        GLfloat emisionSol[] = { 1.0f, 0.9f, 0.3f, 1.0f }; 
        glMaterialfv(GL_FRONT, GL_EMISSION, emisionSol);
        // 2. Color base casi blanco (núcleo incandescente)
        glColor3f(1.0f, 1.0f, 0.8f);
        glutSolidSphere(this->radio, 30, 30);
        // 3. ¡IMPORTANTE! Apagar la emisión para que los demás objetos no brillen solos
        GLfloat sinEmision[] = { 0.0f, 0.0f, 0.0f, 1.0f };
        glMaterialfv(GL_FRONT, GL_EMISSION, sinEmision);
        glPopMatrix();
    }
*/


    void animar() override {
        this->anguloOrbita += 0.5f;
        if (this->anguloOrbita >= 360.0f)
            this->anguloOrbita -= 360.0f;
        /*
        this->anguloOrbita += 0.5f; 
        if (this->anguloOrbita >= 360.0f)
            this->anguloOrbita -= 360.0f;
        float rad = this->anguloOrbita * 3.14159265f / 180.0f;
        float radioOrbita = 25.0f;

        this->x = cosf(rad) * radioOrbita;
        this->z = sinf(rad) * radioOrbita;        
        */
        

    }

};
#endif
