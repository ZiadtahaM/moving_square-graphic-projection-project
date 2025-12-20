#include <GLFW/glfw3.h>
#include <GL/glut.h> 
#include <cstdlib>
#include <ctime>
#include <string>


float playerX = 0.0f;
float playerY = 0.0f;
float playerSize = 0.2f;
float speed = 0.05f;


const float minX = -1.0f;
const float maxX = 1.0f;
const float minY = -1.0f;
const float maxY = 1.0f;


float coinX, coinY;
float coinSize = 0.1f;


int score = 0;


void spawnCoin() {
    coinX = minX + static_cast <float> (rand()) / (static_cast <float> (RAND_MAX / (maxX - coinSize - minX)));
    coinY = minY + static_cast <float> (rand()) / (static_cast <float> (RAND_MAX / (maxY - coinSize - minY)));
}


void drawSquare(float x, float y, float size, float r, float g, float b) {
    glColor3f(r, g, b);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + size, y);
    glVertex2f(x + size, y + size);
    glVertex2f(x, y + size);
    glEnd();
}


bool checkCollision() {
    return !(playerX + playerSize < coinX || playerX > coinX + coinSize ||
             playerY + playerSize < coinY || playerY > coinY + coinSize);
}


void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    if (action == GLFW_PRESS || action == GLFW_REPEAT) {
        switch (key) {
        case GLFW_KEY_LEFT:
            if (playerX - speed >= minX) playerX -= speed;
            break;
        case GLFW_KEY_RIGHT:
            if (playerX + playerSize + speed <= maxX) playerX += speed;
            break;
        case GLFW_KEY_UP:
            if (playerY + playerSize + speed <= maxY) playerY += speed;
            break;
        case GLFW_KEY_DOWN:
            if (playerY - speed >= minY) playerY -= speed;
            break;
        case GLFW_KEY_ESCAPE:
            glfwSetWindowShouldClose(window, true);
            break;
        }
    }
}

void drawScoreText() {
    std::string scoreText = "Score: " + std::to_string(score);
    glColor3f(1.0f, 1.0f, 1.0f); // اللون أبيض
    glRasterPos2f(-0.95f, 0.9f); // مكان النص أعلى اليسار

    for (char c : scoreText) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }
}

int main()
{
    srand(static_cast<unsigned int>(time(0)));

    if (!glfwInit())
        return -1;

   
    int argc = 0;
    char* argv[] = {};
    glutInit(&argc, argv);

    GLFWwindow* window = glfwCreateWindow(600, 600, "Moving Square with Coin", NULL, NULL);
    if (!window) {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSetKeyCallback(window, keyCallback);

    spawnCoin();

    while (!glfwWindowShouldClose(window)) {
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glLoadIdentity();

       
        drawSquare(playerX, playerY, playerSize, 1.0f, 0.0f, 0.0f);
       
        drawSquare(coinX, coinY, coinSize, 1.0f, 1.0f, 0.0f);

        
        if (checkCollision()) {
            score++;
            spawnCoin();
        }

       
        drawScoreText();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}