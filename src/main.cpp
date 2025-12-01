#include <iostream>
#include <vector>
#include <cmath>

// GLAD: 管理OpenGL函数指针，必须在GLFW之前包含
#include <glad/glad.h>
// GLFW: 管理窗口创建、上下文和输入
#include <GLFW/glfw3.h>
// GLM: 数学库，用于向量和矩阵运算
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "shader.h"

// 定义圆周率，用于三角函数计算
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// 屏幕尺寸常量
const unsigned int SCR_WIDTH = 1080;
const unsigned int SCR_HEIGHT = 720;

// 简单的结构体来管理网格资源 (VAO/VBO/EBO)
// VAO: 顶点数组对象，记录了顶点属性的配置
// VBO: 顶点缓冲对象，存储实际的顶点数据
// EBO: 元素缓冲对象，存储顶点的索引（用于复用顶点）
struct Mesh {
    GLuint VAO;
    GLuint VBO;
    GLuint EBO; 
    GLsizei indexCount; // 索引数量或顶点数量
    bool useIndices;    // 是否使用索引绘制(EBO)

    Mesh() : VAO(0), VBO(0), EBO(0), indexCount(0), useIndices(false) {}
};

// 创建立方体网格
// 立方体由6个面组成，每个面2个三角形，共36个顶点
// 这里我们直接定义顶点位置和颜色
Mesh CreateCube() {
    Mesh mesh;
    mesh.useIndices = false;

    // 顶点数据：位置 (x, y, z) + 颜色 (r, g, b)
    // 我们使用更鲜艳、更有趣的颜色方案（每个面一种色系）
    GLfloat vertices[] = {
        // 位置 (x,y,z)      // 颜色 (r,g,b) - 红/橙色系
        -0.5f, -0.5f, -0.5f,  1.0f, 0.2f, 0.2f,
         0.5f, -0.5f, -0.5f,  1.0f, 0.4f, 0.2f,
         0.5f,  0.5f, -0.5f,  1.0f, 0.2f, 0.2f,
         0.5f,  0.5f, -0.5f,  1.0f, 0.2f, 0.2f,
        -0.5f,  0.5f, -0.5f,  1.0f, 0.4f, 0.2f,
        -0.5f, -0.5f, -0.5f,  1.0f, 0.2f, 0.2f,

        // 绿色系
        -0.5f, -0.5f,  0.5f,  0.2f, 1.0f, 0.2f,
         0.5f, -0.5f,  0.5f,  0.4f, 1.0f, 0.4f,
         0.5f,  0.5f,  0.5f,  0.2f, 1.0f, 0.2f,
         0.5f,  0.5f,  0.5f,  0.2f, 1.0f, 0.2f,
        -0.5f,  0.5f,  0.5f,  0.4f, 1.0f, 0.4f,
        -0.5f, -0.5f,  0.5f,  0.2f, 1.0f, 0.2f,

        // 蓝色系
        -0.5f,  0.5f,  0.5f,  0.2f, 0.2f, 1.0f,
        -0.5f,  0.5f, -0.5f,  0.4f, 0.4f, 1.0f,
        -0.5f, -0.5f, -0.5f,  0.2f, 0.2f, 1.0f,
        -0.5f, -0.5f, -0.5f,  0.2f, 0.2f, 1.0f,
        -0.5f, -0.5f,  0.5f,  0.4f, 0.4f, 1.0f,
        -0.5f,  0.5f,  0.5f,  0.2f, 0.2f, 1.0f,

        // 黄色系
         0.5f,  0.5f,  0.5f,  1.0f, 1.0f, 0.2f,
         0.5f,  0.5f, -0.5f,  1.0f, 0.9f, 0.4f,
         0.5f, -0.5f, -0.5f,  1.0f, 1.0f, 0.2f,
         0.5f, -0.5f, -0.5f,  1.0f, 1.0f, 0.2f,
         0.5f, -0.5f,  0.5f,  1.0f, 0.9f, 0.4f,
         0.5f,  0.5f,  0.5f,  1.0f, 1.0f, 0.2f,

        // 紫色系
        -0.5f, -0.5f, -0.5f,  0.8f, 0.2f, 1.0f,
         0.5f, -0.5f, -0.5f,  0.6f, 0.4f, 1.0f,
         0.5f, -0.5f,  0.5f,  0.8f, 0.2f, 1.0f,
         0.5f, -0.5f,  0.5f,  0.8f, 0.2f, 1.0f,
        -0.5f, -0.5f,  0.5f,  0.6f, 0.4f, 1.0f,
        -0.5f, -0.5f, -0.5f,  0.8f, 0.2f, 1.0f,

        // 青色系
        -0.5f,  0.5f, -0.5f,  0.2f, 1.0f, 1.0f,
         0.5f,  0.5f, -0.5f,  0.4f, 1.0f, 0.9f,
         0.5f,  0.5f,  0.5f,  0.2f, 1.0f, 1.0f,
         0.5f,  0.5f,  0.5f,  0.2f, 1.0f, 1.0f,
        -0.5f,  0.5f,  0.5f,  0.4f, 1.0f, 0.9f,
        -0.5f,  0.5f, -0.5f,  0.2f, 1.0f, 1.0f
    };
    mesh.indexCount = 36;

    // 1. 生成对象 ID
    glGenVertexArrays(1, &mesh.VAO);
    glGenBuffers(1, &mesh.VBO);

    // 2. 绑定 VAO，之后的操作都会记录在这个 VAO 中
    glBindVertexArray(mesh.VAO);

    // 3. 绑定 VBO 并上传顶点数据
    glBindBuffer(GL_ARRAY_BUFFER, mesh.VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // 4. 设置顶点属性指针 (告诉 OpenGL 如何解析数据)
    // 属性 0: 位置 (3个 float), 步长为 6*float (因为每个顶点有6个float数据)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // 属性 1: 颜色 (3个 float), 偏移量为 3*float (从第4个float开始是颜色)
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // 5. 解绑 (这是一个好习惯)
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    return mesh;
}

// 创建球体网格
// 使用经纬度分割法生成顶点
Mesh CreateSphere(float radius, int sectors, int stacks) {
    Mesh mesh;
    mesh.useIndices = true;

    std::vector<float> vertices;
    std::vector<unsigned int> indices;

    float x, y, z, xy;                              
    float sectorStep = 2 * M_PI / sectors;
    float stackStep = M_PI / stacks;
    float sectorAngle, stackAngle;

    // 生成顶点数据
    for(int i = 0; i <= stacks; ++i)
    {
        stackAngle = M_PI / 2 - i * stackStep;        // 从 pi/2 到 -pi/2
        xy = radius * cosf(stackAngle);             
        z = radius * sinf(stackAngle);              

        for(int j = 0; j <= sectors; ++j)
        {
            sectorAngle = j * sectorStep;           // 从 0 到 2pi

            // 计算顶点位置
            x = xy * cosf(sectorAngle);             
            y = xy * sinf(sectorAngle);             
            
            // 添加位置 (x, y, z)
            vertices.push_back(x);
            vertices.push_back(y);
            vertices.push_back(z);

            // 生成更有趣的颜色：基于位置生成渐变
            // 这里我们做一个漂亮的粉色到紫色的渐变
            float r = 0.8f + 0.2f * sinf(sectorAngle);
            float g = 0.2f + 0.2f * cosf(stackAngle);
            float b = 0.8f;
            
            // 添加颜色 (r, g, b)
            vertices.push_back(r);
            vertices.push_back(g);
            vertices.push_back(b);
        }
    }

    // 生成索引 (EBO)
    // 将相邻的顶点连接成三角形
    for(int i = 0; i < stacks; ++i)
    {
        int k1 = i * (sectors + 1);     // 当前层
        int k2 = k1 + sectors + 1;      // 下一层

        for(int j = 0; j < sectors; ++j, ++k1, ++k2)
        {
            // 两个三角形组成一个矩形面
            if(i != 0)
            {
                indices.push_back(k1);
                indices.push_back(k2);
                indices.push_back(k1 + 1);
            }

            if(i != (stacks - 1))
            {
                indices.push_back(k1 + 1);
                indices.push_back(k2);
                indices.push_back(k2 + 1);
            }
        }
    }

    mesh.indexCount = (GLsizei)indices.size();

    // 生成并绑定缓冲对象
    glGenVertexArrays(1, &mesh.VAO);
    glGenBuffers(1, &mesh.VBO);
    glGenBuffers(1, &mesh.EBO);

    glBindVertexArray(mesh.VAO);

    // 上传顶点数据
    glBindBuffer(GL_ARRAY_BUFFER, mesh.VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

    // 上传索引数据
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh.EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

    // 设置属性指针
    // 属性 0: 位置
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // 属性 1: 颜色
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);

    return mesh;
}

// 通用渲染函数
void RenderMesh(const Mesh& mesh) {
    glBindVertexArray(mesh.VAO);
    if (mesh.useIndices) {
        // 如果有索引缓冲，使用 glDrawElements
        glDrawElements(GL_TRIANGLES, mesh.indexCount, GL_UNSIGNED_INT, 0);
    } else {
        // 否则使用 glDrawArrays
        glDrawArrays(GL_TRIANGLES, 0, mesh.indexCount);
    }
    glBindVertexArray(0);
}

// 窗口大小改变回调，确保视口大小跟随窗口变化
void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

// 全局变量用于控制动画状态
glm::vec3 cubePosition = glm::vec3(0.0f, 0.0f, 0.0f);
bool isJumping = false;
float jumpStartTime = 0.0f;
float initialY = 0.0f;
const float jumpDuration = 0.8f;
const float jumpHeight = 1.0f;

// 键盘输入回调
void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    // 按 ESC 退出
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    // 按空格键跳跃
    if (key == GLFW_KEY_SPACE && (action == GLFW_PRESS)) {
        if (!isJumping) {
            isJumping = true;
            initialY = cubePosition.y;
            jumpStartTime = (float)glfwGetTime();
        }
    }
}

int main() {
    // 1. 初始化 GLFW
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE); // Mac 需要这行
#endif

    // 2. 创建窗口
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "B23040020郁子涵 - Optimized", nullptr, nullptr);
    if (window == NULL) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    // 注册回调函数
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetKeyCallback(window, keyCallback);

    // 3. 初始化 GLAD (加载 OpenGL 函数指针)
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    // 开启深度测试，确保前后遮挡关系正确
    glEnable(GL_DEPTH_TEST);

    // 4. 创建着色器程序
    Shader shaderProgram("shaders/vertex.glsl", "shaders/fragment.glsl");

    // 5. 创建几何体对象
    Mesh cube = CreateCube();
    // 半径设为 0.5，使其大小与边长为 1 的立方体相当
    Mesh sphere = CreateSphere(0.5f, 36, 18);

    // 渲染循环
    while (!glfwWindowShouldClose(window)) {
        // --- 逻辑更新 ---
        float currentTime = (float)glfwGetTime();
        
        // 处理跳跃动画逻辑
        if (isJumping) {
            float timeElapsed = currentTime - jumpStartTime;
            float progress = timeElapsed / jumpDuration;

            if (progress < 1.0f) {
                // 使用正弦波模拟跳跃抛物线
                float yOffset = sin(progress * M_PI) * jumpHeight;
                cubePosition.y = initialY + yOffset;
            } else {
                cubePosition.y = initialY;
                isJumping = false;
            }
        }

        // --- 渲染绘制 ---
        // 设置背景颜色 (深蓝灰色，更护眼且显高级)
        glClearColor(0.15f, 0.15f, 0.2f, 1.0f);
        // 清除颜色缓冲和深度缓冲
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // 激活着色器
        shaderProgram.UseProgram();

        // 构建透视投影矩阵 (Perspective Projection)
        // 45度视野，屏幕宽高比，近裁剪面0.1，远裁剪面100.0
        float aspect = (float)SCR_WIDTH / (float)SCR_HEIGHT;
        glm::mat4 projection = glm::perspective(glm::radians(45.0f), aspect, 0.1f, 100.0f);
        
        // 构建视图矩阵 (View Matrix) - 相当于相机位置
        // 将相机向后移动 3 个单位
        glm::mat4 view = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, -3.0f));

        // 1. 绘制立方体
        glm::mat4 model = glm::mat4(1.0f);
        // 移动到指定位置
        model = glm::translate(model, cubePosition);
        // 旋转效果
        model = glm::rotate(model, currentTime * 0.5f, glm::vec3(0.5f, 1.0f, 0.0f));
        // 缩放：稍微调大一点，0.7倍
        model = glm::scale(model, glm::vec3(0.7f));
        
        // 组合矩阵: MVP = Projection * View * Model
        // 注意矩阵乘法顺序是从右向左应用
        glm::mat4 mvp = projection * view * model;
        
        // 传递矩阵给着色器
        shaderProgram.SetMatrix4fv("transform", mvp);
        
        RenderMesh(cube);

        // 2. 绘制球体
        model = glm::mat4(1.0f);
        // 让球体绕着原点旋转 (公转)
        float orbitRadius = 1.2f;
        model = glm::translate(model, glm::vec3(cos(currentTime) * orbitRadius, 0.0f, sin(currentTime) * orbitRadius));
        // 自转
        model = glm::rotate(model, currentTime, glm::vec3(0.0f, 1.0f, 0.0f));
        // 缩放：0.6倍
        model = glm::scale(model, glm::vec3(0.6f));

        mvp = projection * view * model;
        shaderProgram.SetMatrix4fv("transform", mvp);
        
        RenderMesh(sphere);

        // 交换缓冲并查询事件
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // 资源清理
    glDeleteVertexArrays(1, &cube.VAO);
    glDeleteBuffers(1, &cube.VBO);
    glDeleteVertexArrays(1, &sphere.VAO);
    glDeleteBuffers(1, &sphere.VBO);
    glDeleteBuffers(1, &sphere.EBO);

    glfwTerminate();
    return 0;
}