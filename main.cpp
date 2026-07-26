#include <cstring>
#include <format>
#include <iostream>
#include <fstream>
#include <unistd.h>
#include <glad/glad.h>
#include <glfw/glfw3.h>
#include <glm/glm.hpp>
#include "transform.h"
#include "camera.h"
#include "glmhelpers.h"

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 800

using std::cout, std::endl, std::string;

static bool readFile(const char* filename, string& outfile);

struct Vertex {
  glm::vec3 pos;
  glm::vec3 color;

  Vertex() {}

  Vertex(float x, float y, float z) {
    pos = glm::vec3(x, y, z);

    float red = (float)rand() / (float)RAND_MAX;
    float green = (float)rand() / (float)RAND_MAX;
    float blue = (float)rand() / (float)RAND_MAX;
    color = glm::vec3(red, green, blue);
  }

  Vertex(float x, float y) {
    pos = glm::vec3(x, y, 0.0f);

    float red = (float)rand() / (float)RAND_MAX;
    float green = (float)rand() / (float)RAND_MAX;
    float blue = (float)rand() / (float)RAND_MAX;
    color = glm::vec3(red, green, blue);
  }
};

struct PersProjInfo {
  float FOV = 0.0f;
  float Width = 0.0f;
  float Height = 0.0f;
  float zNear = 0.0f;
  float zFar = 0.0f;
};

float FOV = 70.f;
float zNear = 1.f;
float zFar = 10.f;
PersProjInfo persProjInfo = { FOV, WINDOW_WIDTH, WINDOW_HEIGHT, zNear, zFar };

static mat4 persProjTransform(const PersProjInfo& p);

class Engine {
public:
  Engine();
  ~Engine();

  bool init();

  void mainloop();

private:
  bool createCubeVAO();
  bool compileShaders();
  bool addShader(GLuint shaderProgram, const char* pShaderText, GLenum shaderType);
  void processInput(GLFWwindow* window);
  void processTime();
  void render();

  GLFWwindow* window;

  GLuint cubeVAO = -1;
  GLuint cubeVBO = -1;
  GLuint cubeIBO = -1;
  Transform cubeTransform;

  Camera mainCam;

  GLint mvpLocation;
  GLint timeLocation;

  void resizeWindow(GLFWwindow* window, int width, int height);

  clock_t starttime;
  clock_t lasttime;

  float time;
  float deltaTime;

  int windowWidth, windowHeight;
  int frameWidth, frameHeight;
};

Engine::Engine() {
  windowWidth = WINDOW_WIDTH;
  windowHeight = WINDOW_HEIGHT;

  cubeTransform = Transform();

  mainCam = Camera();
}

Engine::~Engine() {
  if (cubeVAO != -1) {
    glDeleteVertexArrays(1, &cubeVAO);
  }
  if (cubeVBO != -1) {
    glDeleteBuffers(1, &cubeVBO);
  }
  if (cubeIBO != -1) {
    glDeleteBuffers(1, &cubeIBO);
  }
  glfwTerminate();
}

bool Engine::init() {
  if(glfwPlatformSupported(GLFW_PLATFORM_WAYLAND)) glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_WAYLAND);
  glfwInit();
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
  glfwWindowHint(GLFW_POSITION_X, 900);
  glfwWindowHint(GLFW_POSITION_Y, 400);
  //glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

  window = glfwCreateWindow(windowWidth, windowHeight, "lets go", NULL, NULL);
  if (window == NULL) {
    cout << "Failed to create GLFW window" << endl;
    glfwTerminate();
    return false;
  }
  glfwMakeContextCurrent(window);

  glfwGetFramebufferSize(window, &frameWidth, &frameHeight);

  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    cout << "Failed to initialize GLAD" << endl;
    return false;
  }

  glViewport(0, 0, frameWidth, frameHeight);

  glfwSetWindowUserPointer(window, this);

  auto resizefunc = [](GLFWwindow* w, int x, int y)
  {
    static_cast<Engine*>(glfwGetWindowUserPointer(w))->resizeWindow(w, x, y);
  };

  glfwSetFramebufferSizeCallback(window, resizefunc);

  auto inputfunc = [](GLFWwindow* w, int key, int scancode, int action, int mods)
  {
    static_cast<Engine*>(glfwGetWindowUserPointer(w))->mainCam.onKeyboard(w, key, scancode, action, mods);
  };
  glfwSetKeyCallback(window, inputfunc);

  glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
  if (glfwRawMouseMotionSupported())
    glfwSetInputMode(window, GLFW_RAW_MOUSE_MOTION, GLFW_TRUE);
  else
    cout << "raw mouse aint supported" << endl;

  GLclampf red = 0.0f, green = 0.0f, blue = 0.0f, alpha = 1.0f;
  glClearColor(red, green, blue, alpha);

  // in order to make the engine left handed, change the front face to CW, change the set position to be negative
  glEnable(GL_CULL_FACE);
  glFrontFace(GL_CCW);
  glCullFace(GL_BACK);

  if (!createCubeVAO()) return false;

  glBindVertexArray(cubeVAO);

  cubeTransform.setPosition(0.f, 0.f, 0.f);

  if (!compileShaders()) return false;

  starttime = clock();
  lasttime = clock();

  return true;
}

void Engine::mainloop() {
  // render loop
  while (!glfwWindowShouldClose(window)) {
    // update time
    processTime();

    // input
    processInput(window);
    mainCam.updateFromInput(window, deltaTime);

    // render
    render();

    // check and call events, and swap buffers
    glfwSwapBuffers(window);
    glfwPollEvents();
  }
}


bool Engine::createCubeVAO() {
  glGenVertexArrays(1, &cubeVAO);
  glBindVertexArray(cubeVAO);

  Vertex vertices[8];

  vertices[0] = Vertex(0.5f, 0.5f, 0.5f);
  vertices[1] = Vertex(-0.5f, 0.5f, -0.5f);
  vertices[2] = Vertex(-0.5f, 0.5f, 0.5f);
  vertices[3] = Vertex(0.5f, -0.5f, -0.5f);
  vertices[4] = Vertex(-0.5f, -0.5f, -0.5f);
  vertices[5] = Vertex(0.5f, 0.5f, -0.5f);
  vertices[6] = Vertex(0.5f, -0.5f, 0.5f);
  vertices[7] = Vertex(-0.5f, -0.5f, 0.5f);

  glGenBuffers(1, &cubeVBO);
  glBindBuffer(GL_ARRAY_BUFFER, cubeVBO);
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

  // position
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), 0);

  // color
  glEnableVertexAttribArray(1);
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));

  unsigned int indices[] = {
                             0, 1, 2,
                             1, 3, 4,
                             5, 6, 3,
                             7, 3, 6,
                             2, 4, 7,
                             0, 7, 6,
                             0, 5, 1,
                             1, 5, 3,
                             5, 0, 6,
                             7, 4, 3,
                             2, 1, 4,
                             0, 2, 7
  };

  glGenBuffers(1, &cubeIBO);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, cubeIBO);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

  glBindVertexArray(0);
  glDisableVertexAttribArray(0);
  glDisableVertexAttribArray(1);
  glBindBuffer(GL_ARRAY_BUFFER, 0);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

  return true;
}

bool Engine::compileShaders() {
  GLuint shaderProgram = glCreateProgram();

  if (shaderProgram == 0) {
    cout << "Error creating shader program" << endl;
    return false;
  }

  string vs, fs;

  if (!readFile("../standard.vert", vs)) {
    cout << "Error reading vertex shader" << endl;
    return false;
  }

  if (!addShader(shaderProgram, vs.c_str(), GL_VERTEX_SHADER)) {
    return false;
  }

  if (!readFile("../standard.frag", fs)) {
    cout << "Error reading fragment shader" << endl;
    return false;
  }

  if (!addShader(shaderProgram, fs.c_str(), GL_FRAGMENT_SHADER)) {
    return false;
  }

  GLint success = 0;
  GLchar errorLog[1024] = { 0 };

  glLinkProgram(shaderProgram);
  glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);

  if (success == 0) {
    glGetProgramInfoLog(shaderProgram, sizeof(errorLog), NULL, errorLog);
    cout << std::format("Error linking shader program: {}", errorLog) << endl;
    return false;
  }

  mvpLocation = glGetUniformLocation(shaderProgram, "mvp");
  if (mvpLocation == -1) {
    cout << "Error getting uniform location of 'mvp'" << endl;
    return false;
  }

  timeLocation = glGetUniformLocation(shaderProgram, "time");
  if (timeLocation == -1) {
    cout << "Error getting uniform location of 'time'" << endl;
    return false;
  }

  glValidateProgram(shaderProgram);
  glGetProgramiv(shaderProgram, GL_VALIDATE_STATUS, &success);
  if (!success) {
    glGetProgramInfoLog(shaderProgram, sizeof(errorLog), NULL, errorLog);
    cout << std::format("Invalid shader program: {}", errorLog) << endl;
    return false;
  }

  glUseProgram(shaderProgram);

  return true;
}

bool Engine::addShader(GLuint shaderProgram, const char *pShaderText, GLenum shaderType) {
  GLuint shaderObj = glCreateShader(shaderType);

  if (shaderObj == 0) {
    cout << std::format("Error creating shader type {}", shaderType) << endl;
    return false;
  }

  const GLchar* p[1];
  p[0] = pShaderText;

  GLint lengths[1];
  lengths[0] = std::strlen(pShaderText);

  glShaderSource(shaderObj, 1, p, lengths);

  glCompileShader(shaderObj);

  GLint success;
  glGetShaderiv(shaderObj, GL_COMPILE_STATUS, &success);

  if (!success) {
    GLchar infoLog[1024];
    glGetShaderInfoLog(shaderObj, 1024, NULL, infoLog);
    cout << std::format("Error compiling shader type {}: {}", shaderType, infoLog) << endl;
    return false;
  }

  glAttachShader(shaderProgram, shaderObj);

  return true;
}

void Engine::render() {
  glClear(GL_COLOR_BUFFER_BIT);

  float YRotationAngle = 1.f;

  float turnDelta = 0;
  const float wah = 1.f;
  vec3 moveDelta = glm::vec3zero;
  if (glfwGetKey(window, GLFW_KEY_UP)) {
    moveDelta += cubeTransform.forward() * deltaTime;
  }
  if (glfwGetKey(window, GLFW_KEY_DOWN)) {
    moveDelta -= cubeTransform.forward() * deltaTime;
  }
  if (glfwGetKey(window, GLFW_KEY_LEFT)) {
    turnDelta += 1.f;
  }
  if (glfwGetKey(window, GLFW_KEY_RIGHT)) {
    turnDelta -= 1.f;
  }
  cubeTransform.move(moveDelta);
  cubeTransform.setRotation(cubeTransform.getRotation() * Quaternion::angleAxis(turnDelta, glm::vec3up));
  // cubeTransform.rotate(0.f, turnDelta, 0.f);
  const mat4 world = cubeTransform.getMatrix();

  const mat4 view = mainCam.getMatrix();

  // vec3 camPos = mainCam.getPosition();
  // cout << camPos.x << ", " << camPos.y << ", " << camPos.z << endl;

  const mat4 projection = persProjTransform(persProjInfo);

  mat4 mvp = projection * view * world;

  glUniform1f(timeLocation, time);
  glUniformMatrix4fv(mvpLocation, 1, GL_FALSE, &mvp[0][0]);

  GLint currentVAO;
  glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &currentVAO);

  if (currentVAO == cubeVAO) {
    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
  }
  else {
    glDrawElements(GL_TRIANGLES, 54, GL_UNSIGNED_INT, 0);
  }
}

void Engine::processInput(GLFWwindow *window) {
  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    glfwSetWindowShouldClose(window, true);
}

void Engine::processTime() {
  auto currenttime = clock();
  time = float(currenttime - starttime) / float(CLOCKS_PER_SEC);
  deltaTime = float(currenttime - lasttime) / float(CLOCKS_PER_SEC);
  lasttime = currenttime;
}


void Engine::resizeWindow(GLFWwindow *window, int width, int height) {
  glViewport(0, 0, width, height);
  frameWidth = width;
  frameHeight = height;
  persProjInfo.Width = width;
  persProjInfo.Height = height;
}

int main() {
  srand(getpid());

  auto engine = Engine();
  if (!engine.init()) return 1;

  engine.mainloop();

  return 0;
}

static bool readFile(const char* filename, string& outfile) {
  std::ifstream f(filename);

  if (f.fail()) {
    cout << std::strerror(errno) << endl;
  }

  bool ret = false;
  if (f.is_open()) {
    string line;
    while (std::getline(f, line)) {
      outfile.append(line);
      outfile.append("\n");
    }

    f.close();

    ret = true;
  }

  return ret;
}

static mat4 persProjTransform(const PersProjInfo& p) {
  // in order to change it to left handed coordinates, swap the far and near in the zrange
  // change b to be positive, and change w2 to be positive
  const float zRange = p.zFar - p.zNear;
  const float tanHalfFOV = glm::tan(glm::radians(p.FOV / 2.0f));
  const float ar = p.Width / p.Height;
  const float d = 1.f / tanHalfFOV;
  const float a = (-p.zFar - p.zNear)/zRange;
  const float b = (-2*p.zFar*p.zNear)/zRange;

  glm::mat4x4 projection = glm::mat4x4(d/ar, 0.0f, 0.0f, 0.0f,
                                       0.0f, d,    0.0f,  0.0f,
                                       0.0f, 0.0f, a,    -1.0f,
                                       0.0f, 0.0f, b,    0.0f);

  return projection;
}