#define STB_IMAGE_IMPLEMENTATION
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <learnopengl/shader_m.h>
#include <learnopengl/camera.h>
#include <learnopengl/model.h>

#include <iostream>
#include <cmath>

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
void processInput(GLFWwindow* window);
void renderPlane();
unsigned int loadTexture(char const* path);
unsigned int loadCubemap(std::vector<std::string> faces);

// 窗口大小
const unsigned int SCR_WIDTH = 1600;
const unsigned int SCR_HEIGHT = 900;

// camera
Camera camera(glm::vec3(0.0f, 2.0f, 3.0f));  // 相机位置
float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
bool firstMouse = true;

// timing
float deltaTime = 0.0f;
float lastFrame = 0.0f;



int main()
{
    // glfw: initialize and configure
    // ------------------------------
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);


    // glfw window creation
    // --------------------
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "LearnOpenGL", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);

    // tell GLFW to capture our mouse
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    // glad: load all OpenGL function pointers
    // ---------------------------------------
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    // configure global opengl state
    // -----------------------------
    glEnable(GL_DEPTH_TEST);

    // 加载shader
    Shader shader("./Shader/shader.vs", "./Shader/shader.fs");
    Shader modelShader("./Shader/model.vs", "./Shader/model.fs");
    Shader pointShader("./Shader/point.vs", "./Shader/point.fs");
    Shader skyboxShader("./Shader/skybox.vs", "./Shader/skybox.fs");

    // 模型加载
    Model houseModel("resources/models/hosue/house.obj");
    Model lanternModel("resources/models/lantern/lantern.obj");
    Model drumModel("resources/models/drum/drum.obj");
    Model stickModel("resources/models/drum/stick.obj");
    Model fuModel("resources/models/fu/fu.obj");
    Model bianPaoModel("resources/models/bianpao/bianpao.obj");

    // 地板图片
    unsigned int woodTexture = loadTexture("resources/textures/wood.png");

    // 头顶点光源的位置
    glm::vec3 lightPos(2.0f, 10.0f, 5.0f);

    // vao vbo用于渲染点
    unsigned int pointVA0, pointVBO;
    glGenVertexArrays(1, &pointVA0);
    glGenBuffers(1, &pointVBO);
    glBindBuffer(GL_ARRAY_BUFFER, pointVBO);
    glBufferData(GL_ARRAY_BUFFER, 3 * sizeof(float), NULL, GL_STATIC_DRAW);
    glBindVertexArray(pointVA0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glBindVertexArray(0);

    // vao vbo 用于渲染曲线
    unsigned int curveVAO, curveVBO;
    glGenVertexArrays(1, &curveVAO);
    glGenBuffers(1, &curveVBO);
    glBindBuffer(GL_ARRAY_BUFFER, curveVBO);
    glBufferData(GL_ARRAY_BUFFER, 3 * sizeof(float), NULL, GL_STATIC_DRAW);
    glBindVertexArray(curveVAO);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glBindVertexArray(0);


    // 天空盒顶点坐标 立方体
    float skyboxVertices[] = {
        // positions          
        -1.0f,  1.0f, -1.0f,
        -1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,
         1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,

        -1.0f, -1.0f,  1.0f,
        -1.0f, -1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f,  1.0f,
        -1.0f, -1.0f,  1.0f,

         1.0f, -1.0f, -1.0f,
         1.0f, -1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,

        -1.0f, -1.0f,  1.0f,
        -1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f, -1.0f,  1.0f,
        -1.0f, -1.0f,  1.0f,

        -1.0f,  1.0f, -1.0f,
         1.0f,  1.0f, -1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
        -1.0f,  1.0f,  1.0f,
        -1.0f,  1.0f, -1.0f,

        -1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f,  1.0f,
         1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f,  1.0f,
         1.0f, -1.0f,  1.0f
    };
    // skybox VAO
    unsigned int skyboxVAO, skyboxVBO;
    glGenVertexArrays(1, &skyboxVAO);
    glGenBuffers(1, &skyboxVBO);
    glBindVertexArray(skyboxVAO);
    glBindBuffer(GL_ARRAY_BUFFER, skyboxVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(skyboxVertices), &skyboxVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);


    // 天空盒的纹理
    std::vector<std::string> faces
    {
        "resources/textures/skybox/bk_right.jpg",
        "resources/textures/skybox/bk_left.jpg",
        "resources/textures/skybox/bk_top.jpg",
        "resources/textures/skybox/bk_bottom.jpg",
        "resources/textures/skybox/bk_front.jpg",
        "resources/textures/skybox/bk_back.jpg",
    };
    unsigned int cubemapTexture = loadCubemap(faces);

    // render loop
    // -----------
    static float durationTime = 0.f;
    int period = 20; // 周期时间 20s为一个周期
    bool isPlayDrum = false;
    bool isPlayFu = false;
    bool isPlayLatern = false;
    bool isPlayBianpao = true;

    float drumStickAngle = 0;
    glm::vec3 fuTranslate(0.f);
    bool flipFu = false;
    float flipFuAngle = 0.f;
    float laternTranslate = 0.0;
    bool isLanternOn = false;
    float bezierIndex = 0;

    while (!glfwWindowShouldClose(window))
    {
        // per-frame time logic
        // --------------------
        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;
        durationTime += deltaTime;

        // 计算一个周期的时间
        float cycle = fmod(durationTime, period);  // 这里取余，多余的又开始循环
        if (cycle > 0 && cycle < 20.0) { // 0-5s打鼓的动画
            isPlayDrum = true;
        }
        else {
            isPlayDrum = false;
        }

        if (cycle > 5.0 && cycle < 9.0) {  // 贴福的动画
            isPlayFu = true;
        }
        else {
            isPlayFu = false;

        }

        if (cycle > 9.0 && cycle < 13.0f) { // 移动灯笼的动画
            isPlayLatern = true;
        }
        else {
            isPlayLatern = false;
        }

        if (cycle > 13.f && cycle < 20.0) {  // 按照贝塞尔曲线移动的鞭炮动画
            isPlayBianpao = true;
        }
        else {
            isPlayBianpao = false;
        }


        // 清0，开始下一次的动画
        if (cycle > 19.9) {

            drumStickAngle = 0;
            isLanternOn = false;
            fuTranslate = glm::vec3(0.f, 0.f, 3.5f);
            flipFu = false;
            flipFuAngle = 0;
            laternTranslate = 0;
            bezierIndex = 0;
        }

        processInput(window);

        glClearColor(0.05f, 0.05f, 0.05f, 1.0f); // 清空屏幕
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


        // 渲染地面的平面
        shader.use();
        glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f); 
        glm::mat4 view = camera.GetViewMatrix(); // 决定相机的位置
        glm::mat4 model(1.0);
        shader.setMat4("projection", projection);
        shader.setMat4("view", view);
        shader.setMat4("model", model);
        shader.setVec3("viewPos", camera.Position);
        // 点光源
        // 设置平面的灯光
        shader.setVec3("pointLights[0].position", lightPos);
        shader.setVec3("pointLights[0].ambient", 0.05f, 0.05f, 0.05f);
        shader.setVec3("pointLights[0].diffuse", 1.5, 1.5, 1.5);
        shader.setVec3("pointLights[0].specular", 1.0f, 1.0f, 1.0f);
        shader.setFloat("pointLights[0].constant", 1.0f);
        shader.setFloat("pointLights[0].linear", 0.01);
        shader.setFloat("pointLights[0].quadratic", 0.007);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, woodTexture);
        renderPlane();  // 渲染平面

        // 设置模型的灯光
        modelShader.use();
        modelShader.setVec3("pointLights[0].position", lightPos);
        modelShader.setVec3("pointLights[0].ambient", 0.05f, 0.05f, 0.05f);
        modelShader.setVec3("pointLights[0].diffuse", 1.5, 1.5, 1.5);
        modelShader.setVec3("pointLights[0].specular", 1.0f, 1.0f, 1.0f);
        modelShader.setFloat("pointLights[0].constant", 1.0f);
        modelShader.setFloat("pointLights[0].linear", 0.01);
        modelShader.setFloat("pointLights[0].quadratic", 0.007);
        //渲染房子
        {
            glm::mat4 model(1.0f);
            modelShader.use();
            modelShader.setMat4("projection", projection);
            modelShader.setMat4("view", view);
            modelShader.setMat4("model", model);

            modelShader.setBool("useTexutre", true);  // 贴图渲染
            modelShader.setVec3("viewPos", camera.Position);
            houseModel.Draw(modelShader);
        }



         //鼓
        {
            glm::mat4 model(1.0f);
            model = glm::translate(model, glm::vec3(0, 0, 6));
            modelShader.use();
            modelShader.setMat4("projection", projection);
            modelShader.setMat4("view", view);
            modelShader.setMat4("model", model);
            modelShader.setBool("useTexutre", false);
            modelShader.setVec3("viewPos", camera.Position);
            modelShader.setVec3("lightPos", lightPos);
            drumModel.Draw(modelShader);

            // 当到时间段的时候，鼓棒就在-30到30度方向旋转
            if (isPlayDrum) {
                static float dir = 1.0;
                if (drumStickAngle > 30) {
                    dir = -1;
                }
                if (drumStickAngle < -30) {
                    dir = 1;
                }
                drumStickAngle += 2.0 * dir;
            }

            // 左边鼓棒
            glm::mat4 sModel(1.0f);
            sModel = glm::translate(sModel, glm::vec3(-0.3, 0.5, 6));
            sModel = glm::rotate(sModel, glm::radians(drumStickAngle), glm::vec3(0, 0, 1));
            sModel = glm::rotate(sModel, glm::radians(45.f), glm::vec3(0, 1, 0));
            modelShader.setMat4("model", sModel);
            stickModel.Draw(modelShader);
            // 右边鼓棒
            sModel = glm::mat4(1.0f);
            sModel = glm::translate(sModel, glm::vec3(0.3, 0.5, 6));
            sModel = glm::rotate(sModel, glm::radians(-drumStickAngle), glm::vec3(0, 0, 1));
            sModel = glm::rotate(sModel, glm::radians(-45.f), glm::vec3(0, 1, 0));
            modelShader.setMat4("model", sModel);
            stickModel.Draw(modelShader);
        }

         //贴福字
        {
            // z距离先减少，靠近强
            if (isPlayFu) {
                fuTranslate.z -= 0.008;
                if (fuTranslate.z < 2.6) {
                    fuTranslate.z = 2.6;
                    flipFu = true; // 旋转福字，旋转180度
                }
            }

            // 旋转福字，转180度停下来
            if (flipFu) {
                flipFuAngle += 2; // 每次旋转都加2度
                if (flipFuAngle > 180) {
                    flipFuAngle = 180;
                }
            }

            // 渲染福
            glm::mat4 model(1.0f);
            model = glm::translate(model, glm::vec3(3.5, 1.3, 0) + fuTranslate);
            model = glm::rotate(model, glm::radians(flipFuAngle), glm::vec3(0.0, 0.0, 1.0));
            model = glm::rotate(model,glm::radians(180.f), glm::vec3(0.0, 1.0, 0.0));
            modelShader.use();
            modelShader.setMat4("projection", projection);
            modelShader.setMat4("view", view);
            modelShader.setMat4("model", model);
            modelShader.setBool("useTexutre", true);
            modelShader.setVec3("viewPos", camera.Position);
            modelShader.setVec3("lightPos", lightPos);
            fuModel.Draw(modelShader);
        }

         //挂灯笼
        {

            // 灯笼先上衣，到达顶点后开灯（2个点光源）
            if (isPlayLatern) {
                laternTranslate += 0.02;
                if (laternTranslate > 2.3) {
                    laternTranslate = 2.3;
                    isLanternOn = true; // 开灯
                }
            }

            if (isLanternOn) {  // 灯源（红色）
                shader.use();
                shader.setVec3("pointLights[1].position", glm::vec3(-2.0, laternTranslate, 3.0));
                shader.setVec3("pointLights[1].ambient", 0.05f, 0.05f, 0.05f);
                shader.setVec3("pointLights[1].diffuse", 1.0, 0.0, 0.0);
                shader.setVec3("pointLights[1].specular", 1.0f, 1.0f, 1.0f);
                shader.setFloat("pointLights[1].constant", 1.0f);
                shader.setFloat("pointLights[1].linear", 0.1);
                shader.setFloat("pointLights[1].quadratic", 0.1);
                shader.setVec3("pointLights[2].position", glm::vec3(2.0, laternTranslate, 3.0));
                shader.setVec3("pointLights[2].ambient", 0.05f, 0.05f, 0.05f);
                shader.setVec3("pointLights[2].diffuse", 1.0, 0.0, 0.0);
                shader.setVec3("pointLights[2].specular", 1.0f, 1.0f, 1.0f);
                shader.setFloat("pointLights[2].constant", 1.0f);
                shader.setFloat("pointLights[2].linear", 0.1);
                shader.setFloat("pointLights[2].quadratic", 0.1);

                modelShader.use();
                modelShader.setVec3("pointLights[1].position", glm::vec3(-2.0, laternTranslate, 3.0));
                modelShader.setVec3("pointLights[1].ambient", 0.05f, 0.05f, 0.05f);
                modelShader.setVec3("pointLights[1].diffuse", 1.0, 0.0, 0.0);
                modelShader.setVec3("pointLights[1].specular", 1.0f, 1.0f, 1.0f);
                modelShader.setFloat("pointLights[1].constant", 1.0f);
                modelShader.setFloat("pointLights[1].linear", 0.1);
                modelShader.setFloat("pointLights[1].quadratic", 0.1);
                modelShader.setVec3("pointLights[2].position", glm::vec3(2.0, laternTranslate, 3.0));
                modelShader.setVec3("pointLights[2].ambient", 0.05f, 0.05f, 0.05f);
                modelShader.setVec3("pointLights[2].diffuse", 1.0, 0.0, 0.0);
                modelShader.setVec3("pointLights[2].specular", 1.0f, 1.0f, 1.0f);
                modelShader.setFloat("pointLights[2].constant", 1.0f);
                modelShader.setFloat("pointLights[2].linear", 0.1);
                modelShader.setFloat("pointLights[2].quadratic", 0.1);
            }
            else {  // 关灯
                shader.use();
                shader.setVec3("pointLights[1].position", glm::vec3(-2.0, laternTranslate, 3.0));
                shader.setVec3("pointLights[1].ambient", 0.f, 0.0f, 0.0f);
                shader.setVec3("pointLights[1].diffuse", 1.0, 0.0, 0.0);
                shader.setVec3("pointLights[1].specular", 0.f, 0.0f, 0.0f);
                shader.setFloat("pointLights[1].constant", 1.0f);
                shader.setFloat("pointLights[1].linear", 0.1);
                shader.setFloat("pointLights[1].quadratic", 0.1);
                shader.setVec3("pointLights[2].position", glm::vec3(2.0, laternTranslate, 3.0));
                shader.setVec3("pointLights[2].ambient", 0.f, 0.f, 0.f);
                shader.setVec3("pointLights[2].diffuse", 0.0, 0.0, 0.0);
                shader.setVec3("pointLights[2].specular", 0.0f, 0.0f, 0.0f);
                shader.setFloat("pointLights[2].constant", 1.0f);
                shader.setFloat("pointLights[2].linear", 0.1);
                shader.setFloat("pointLights[2].quadratic", 0.1);

                modelShader.use();
                modelShader.setVec3("pointLights[1].position", glm::vec3(-2.0, laternTranslate, 3.0));
                modelShader.setVec3("pointLights[1].ambient", 0.f, 0.0f, 0.0f);
                modelShader.setVec3("pointLights[1].diffuse", 0.0, 0.0, 0.0);
                modelShader.setVec3("pointLights[1].specular", 0.0f, 0.0f, 0.0f);
                modelShader.setFloat("pointLights[1].constant", 1.0f);
                modelShader.setFloat("pointLights[1].linear", 0.1);
                modelShader.setFloat("pointLights[1].quadratic", 0.1);
                modelShader.setVec3("pointLights[2].position", glm::vec3(2.0, laternTranslate, 3.0));
                modelShader.setVec3("pointLights[2].ambient", 0.f, 0.f, 0.f);
                modelShader.setVec3("pointLights[2].diffuse", 0.0, 0.0, 0.0);
                modelShader.setVec3("pointLights[2].specular", 0.0f, 0.0f, 0.0f);
                modelShader.setFloat("pointLights[2].constant", 1.0f);
                modelShader.setFloat("pointLights[2].linear", 0.1);
                modelShader.setFloat("pointLights[2].quadratic", 0.1);

            }

            // 渲染灯笼模型
            glm::mat4 model(1.0f);
            model = glm::translate(model, glm::vec3(-2.0, laternTranslate, 2.8));
            modelShader.use();
            modelShader.setMat4("projection", projection);
            modelShader.setMat4("view", view);
            modelShader.setMat4("model", model);
            modelShader.setBool("useTexutre", false);
            modelShader.setVec3("viewPos", camera.Position);
            lanternModel.Draw(modelShader);

            modelShader.use();
            model = glm::translate(model, glm::vec3(4.0, 0.0, 0.0));
            modelShader.setMat4("model", model);
            lanternModel.Draw(modelShader);
        }

   
        // 贝塞尔曲线
        std::vector<float> bezierPointVec;
        { 
            // 初始控制点
            std::vector<float> contrlPointVec = {
                5, 5,6, 
                6, 5,6.5, 
                7, 5,7, 
                8, 5,7, 
                9, 5,6.5, 
                10, 5,6,
                9, 5,5.5,
                8, 5,5, 
                7, 5,5, 
                6, 5,5.5, 
            };
            glm::mat4 model(1.0);
            pointShader.use();
            pointShader.setMat4("projection", projection);
            pointShader.setMat4("view", view);
            pointShader.setMat4("model", model);
            pointShader.setVec3("color", glm::vec3(1.0, 0.0, 0.0));

            // beizier
            // 生成贝塞尔曲线的点
            int num = contrlPointVec.size() / 3 - 1;
            for (float t = 0; t <= 1; t += 0.001) {
                std::vector<float> temp = contrlPointVec;
                for (int i = 0; i < num; ++i) {
                    for (int j = num; j > i; j--) {
                        temp[j * 3 + 0] = (1 - t) * temp[(j - 1) * 3 + 0] + t * temp[j * 3 + 0];
                        temp[j * 3 + 1] = (1 - t) * temp[(j - 1) * 3 + 1] + t * temp[j * 3 + 1];
                        temp[j * 3 + 2] = (1 - t) * temp[(j - 1) * 3 + 2] + t * temp[j * 3 + 2];
                    }
                }
                // 所有的点存在bezierPointVec这个vector里面
                bezierPointVec.push_back(temp[num * 3 + 0]);
                bezierPointVec.push_back(temp[num * 3 + 1]);
                bezierPointVec.push_back(temp[num * 3 + 2]);
            }

            // 渲染贝塞尔曲线
            glBindBuffer(GL_ARRAY_BUFFER, curveVBO);
            glBufferData(GL_ARRAY_BUFFER, bezierPointVec.size() * sizeof(float), bezierPointVec.data(), GL_STATIC_DRAW);
            glBindVertexArray(curveVAO);
            glLineWidth(2);
            glDrawArrays(GL_LINE_STRIP, 0, bezierPointVec.size() / 3);
        }

        // 放鞭炮， 贝塞尔曲线
        {
            if (isPlayBianpao) 
            {
                int beizeirPointNum = bezierPointVec.size() / 3;
                bezierIndex +=1 ;  // 每一个循环index递增
                if (bezierIndex >= beizeirPointNum) {
                    bezierIndex = beizeirPointNum - 1;
                }
            }

            glm::mat4 model(1.0f);
            model = glm::translate(model, glm::vec3(bezierPointVec[bezierIndex * 3 + 0], bezierPointVec[bezierIndex * 3 + 1], bezierPointVec[bezierIndex * 3 + 2]));
            modelShader.use();
            modelShader.setMat4("projection", projection);                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    
            modelShader.setMat4("view", view);
            modelShader.setMat4("model", model);
            modelShader.setBool("useTexutre", false);
            modelShader.setVec3("viewPos", camera.Position);
            bianPaoModel.Draw(modelShader);
        }
    
        // 天空盒
        glDepthFunc(GL_LEQUAL);  // change depth function so depth test passes when values are equal to depth buffer's content
        skyboxShader.use();
        view = glm::mat4(glm::mat3(camera.GetViewMatrix())); // remove translation from the view matrix
        skyboxShader.setMat4("view", view);
        skyboxShader.setMat4("projection", projection);
        // skybox cube
        glBindVertexArray(skyboxVAO);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_CUBE_MAP, cubemapTexture);
        glDrawArrays(GL_TRIANGLES, 0, 36);
        glBindVertexArray(0);
        glDepthFunc(GL_LESS); // set depth function back to default


        // glfw: swap buffers and poll IO events (keys pressed/released, mouse moved etc.)
        // -------------------------------------------------------------------------------
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // glfw: terminate, clearing all previously allocated GLFW resources.
    // ------------------------------------------------------------------
    glfwTerminate();
    return 0;
}


unsigned int planeVAO = 0;
unsigned int planeVBO;
void renderPlane() {
    if (planeVAO == 0) {
        float planeVertices[] = {
             25.0f, -0.0f,  25.0f,  0.0f, 1.0f, 0.0f,  25.0f,  0.0f,
            -25.0f, -0.0f,  25.0f,  0.0f, 1.0f, 0.0f,   0.0f,  0.0f,
            -25.0f, -0.0f, -25.0f,  0.0f, 1.0f, 0.0f,   0.0f, 25.0f,

             25.0f, -0.0f,  25.0f,  0.0f, 1.0f, 0.0f,  25.0f,  0.0f,
            -25.0f, -0.0f, -25.0f,  0.0f, 1.0f, 0.0f,   0.0f, 25.0f,
             25.0f, -0.0f, -25.0f,  0.0f, 1.0f, 0.0f,  25.0f, 25.0f
        };

        glGenVertexArrays(1, &planeVAO);
        glGenBuffers(1, &planeVBO);
        glBindVertexArray(planeVAO);
        glBindBuffer(GL_ARRAY_BUFFER, planeVBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(planeVertices), planeVertices, GL_STATIC_DRAW);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(2);
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    }

    glBindVertexArray(planeVAO);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);
}

// process all input: query GLFW whether relevant keys are pressed/released this frame and react accordingly
// ---------------------------------------------------------------------------------------------------------
void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
    float span = 5.0 * deltaTime;
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        camera.ProcessKeyboard(FORWARD, span);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        camera.ProcessKeyboard(BACKWARD, span);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        camera.ProcessKeyboard(LEFT, span);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        camera.ProcessKeyboard(RIGHT, span);
}

// glfw: whenever the window size changed (by OS or user resize) this callback function executes
// ---------------------------------------------------------------------------------------------
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    // make sure the viewport matches the new window dimensions; note that width and 
    // height will be significantly larger than specified on retina displays.
    glViewport(0, 0, width, height);
}

// glfw: whenever the mouse moves, this callback is called
// -------------------------------------------------------
void mouse_callback(GLFWwindow* window, double xpos, double ypos)
{
    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos; // reversed since y-coordinates go from bottom to top

    lastX = xpos;
    lastY = ypos;

    camera.ProcessMouseMovement(xoffset, yoffset);
}

// glfw: whenever the mouse scroll wheel scrolls, this callback is called
// ----------------------------------------------------------------------
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    camera.ProcessMouseScroll(yoffset);
}

// 加载图片
unsigned int loadTexture(char const* path)
{
    unsigned int textureID;
    glGenTextures(1, &textureID);

    int width, height, nrComponents;
    unsigned char* data = stbi_load(path, &width, &height, &nrComponents, 0);
    if (data)
    {
        GLenum format;
        if (nrComponents == 1)
            format = GL_RED;
        else if (nrComponents == 3)
            format = GL_RGB;
        else if (nrComponents == 4)
            format = GL_RGBA;

        glBindTexture(GL_TEXTURE_2D, textureID);
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, format == GL_RGBA ? GL_CLAMP_TO_EDGE : GL_REPEAT); // for this tutorial: use GL_CLAMP_TO_EDGE to prevent semi-transparent borders. Due to interpolation it takes texels from next repeat 
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, format == GL_RGBA ? GL_CLAMP_TO_EDGE : GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        stbi_image_free(data);
    }
    else
    {
        std::cout << "Texture failed to load at path: " << path << std::endl;
        stbi_image_free(data);
    }

    return textureID;
}


unsigned int loadCubemap(std::vector<std::string> faces)
{
    unsigned int textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_CUBE_MAP, textureID);

    int width, height, nrChannels;
    for (unsigned int i = 0; i < faces.size(); i++)
    {
        unsigned char* data = stbi_load(faces[i].c_str(), &width, &height, &nrChannels, 0);
        if (data)
        {
            glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
            stbi_image_free(data);
        }
        else
        {
            std::cout << "Cubemap texture failed to load at path: " << faces[i] << std::endl;
            stbi_image_free(data);
        }
    }
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

    return textureID;
}
