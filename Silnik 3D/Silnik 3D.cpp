#define GLM_ENABLE_EXPERIMENTAL
#include <gl/freeglut.h>
#include <glm/glm.hpp>
#include <glm/gtx/transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#pragma comment(lib, "freeglut.lib")

void OnDraw() {
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glutSwapBuffers();
}

int main(int argc, char* argv[]) {
    glm::vec3 testVec(1.0f, 2.0f, 3.0f);

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Test OpenGL + FreeGLUT + GLM");

    glutDisplayFunc(OnDraw);
    glutMainLoop();
    return 0;
}