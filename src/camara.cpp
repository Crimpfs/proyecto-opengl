#include "camara.h"
#include <GL/glut.h>

int ancho = 1000;
int alto  = 700;

ViewportInfo viewportsCamaras[7];

camara camaras[7] = {
    camara( 20.0, 15.0,  30.0,  33.0, -22.0, 0.0), 
    camara( 25.0,  5.0,   0.0,  90.0, -10.0, 0.0), 
    camara(  0.0,  5.0,  25.0,   0.0, -10.0, 0.0), 
    camara(-25.0,  5.0,   0.0, -90.0, -10.0, 0.0), 
    camara(  0.0,  5.0, -25.0, 180.0, -10.0, 0.0), 
    camara(  0.0, 35.0,   0.1,   0.0, -88.0, 0.0),
    camara( 20.0, 35.0,   0.1,   0.0, -88.0, 0.0),
};

// podria añadirle a class camara
/*
void redimensionar(int w, int h) {
    if (w < 4) w = 4;
    if (h < 3) h = 3;
    ancho = w;
    alto  = h;
    int mitad = h / 2;

    viewportsCamaras[0] = { 0,              mitad, (w * 2) / 3,     h - mitad }; // Cam 1 
    viewportsCamaras[1] = { (w * 2) / 3,    mitad, w - (w * 2) / 3, h - mitad }; // Cam 2
    viewportsCamaras[5] = { 0,              0,     w / 4,           mitad };     // Cam 6
    viewportsCamaras[4] = { w / 4,          0,     w / 4,           mitad };     // Cam 5
    viewportsCamaras[3] = { w / 2,          0,     w / 6,           mitad };     // Cam 4
    viewportsCamaras[2] = { (w * 2) / 3,    0,     w - (w * 2) / 3, mitad }; 
    viewportsCamaras[6] = { 0,    0,     w / 4,           mitad }; 
}

*/

void redimensionar(int w, int h) {
    if (w < 4) w = 4;
    if (h < 3) h = 3;
    ancho = w;
    alto  = h;

   
    int corte_x = (w * 3) / 4; 
    int corte_y = h / 3;       
    viewportsCamaras[0] = { 0, corte_y, corte_x, h - corte_y };

    int h_lado1 = h / 3;
    int h_lado2 = (h * 2) / 3;
    viewportsCamaras[1] = { corte_x, h_lado2, w - corte_x, h - h_lado2 };       
    viewportsCamaras[2] = { corte_x, h_lado1, w - corte_x, h_lado2 - h_lado1 }; 
    viewportsCamaras[3] = { corte_x, 0,       w - corte_x, h_lado1 };          

    int w_abajo1 = w / 4;
    int w_abajo2 = w / 2;
    viewportsCamaras[4] = { 0,        0, w_abajo1, corte_y };           
    viewportsCamaras[5] = { w_abajo1, 0, w_abajo2 - w_abajo1, corte_y }; 
    viewportsCamaras[6] = { w_abajo2, 0, corte_x - w_abajo2, corte_y }; 
}

void dibujarVista(int i) {
    glViewport(viewportsCamaras[i].x, viewportsCamaras[i].y, viewportsCamaras[i].w, viewportsCamaras[i].h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    int safeH = viewportsCamaras[i].h > 0 ? viewportsCamaras[i].h : 1;
    float asp = (float)viewportsCamaras[i].w / (float)safeH;
    if (i == 0)
        glFrustum(-2.0 * asp, 2.0 * asp, -2.0, 2.0, 2.0, 500.0);
    else
        glFrustum(-1.0 * asp, 1.0 * asp, -1.0, 1.0, 2.0, 500.0);
    
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}