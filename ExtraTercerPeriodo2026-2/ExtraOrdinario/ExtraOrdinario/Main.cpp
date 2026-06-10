#define GLM_ENABLE_EXPERIMENTAL

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

//C++ standard libraries
#include <iostream>
#include <fstream>
#include <cmath>

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "stb_image.h"
#include "SOIL2/SOIL2.h"
#include "Shader.h"
#include "Camera.h"
#include "Model.h"
#include "Texture.h"
#include "Animation.h"
#include "Animator.h"

// Function prototypes
void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mode);
void MouseCallback(GLFWwindow* window, double xPos, double yPos);
void DoMovement();
void AnimationKeys();

// Window dimensions
const GLuint WIDTH = 1920, HEIGHT = 1000;
int SCREEN_WIDTH, SCREEN_HEIGHT;

// Camera
Camera  camera(glm::vec3(1.5f, 0.5f,3.0f), glm::vec3(0.0f, 1.0f, 0.0f), 270.0f);
GLfloat lastX = WIDTH / 2.0;
GLfloat lastY = HEIGHT / 2.0;
bool keys[1024];
bool firstMouse = true;

//Luces
glm::vec3 lightPos(0.0f, 0.0f, 0.0f);
bool active;

// Positions of the point lights
glm::vec3 pointLightPositions[] = {
	glm::vec3(0.0f,2.0f, 0.0f)
};

#define MAX_FRAMES 20
typedef struct _frame {
	float rotGato;
	float rotGatoInc;
	float gatoPosX;
	float gatoPosY;
	float gatoPosZ;
	float incX;
	float incY;
	float incZ;
	float headGato;
	float headIncGato;
	float FLegsGato;
	float FLegsIncGato;
	float BLegsGato;
	float BLegsIncGato;
	float tailGato;
	float tailIncGato;
	float inclinacionGato;
	float inclinacionIncGato;
} FRAME;

FRAME KeyFrame[MAX_FRAMES];
int FrameIndex = 0;
bool play = false;
int playIndex = 0;

float vertices[] = {
	 -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
		0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
		0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
		0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
	   -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
	   -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,

	   -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
		0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
		0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
		0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
	   -0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
	   -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,

	   -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
	   -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
	   -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
	   -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
	   -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
	   -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,

		0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
		0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
		0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
		0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
		0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
		0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,

	   -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
		0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
		0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
		0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
	   -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
	   -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,

	   -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
		0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
		0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
		0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
	   -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
	   -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f
};

// === Animacion ciclo dia-noche ===
float sunAngle = 0.0f;
float sunSpeed = 0.2f;
float sunRadius = 10.0f;
bool dayNightCycle = true;
glm::vec3 sunPosition(0.0f);

// Intensidad luz puntual, se cambia con SPACE
glm::vec3 Light1 = glm::vec3(0);


// === Animaciones FBX (por esqueleto) ===
bool playFBX = false;
Animation* g_SteveAnim = nullptr;
Animator* g_SteveAnimator = nullptr;
float steveSpeed = 1.0f;
int steveEstado = 0;
float steveDir = 1.0f;
float stevePosX = 0.0f, stevePosY = 0.0f, stevePosZ = 0.0f;

// ===== Variables para zorro =====
bool zorroCamina = false;
bool zorroSalta = false;
float posZorroX = -6.0f;
float posZorroY = 0.13f;
float posZorroZ = -3.0f;
float escalaZorro = 0.1f;
float tiempoCaminataZorro = 0.0f;
float movPatasZorro = 0.0f;
float movColaZorro = 0.0f;
float saltoZorro = 0.0f;
float vSaltoZorro = 0.0f;
float direccionZorro = 1.0f;
float limiteZorroIzq = -6.5f;
float limiteZorroDer = 6.5f;

// ===== Variables para abeja =====
bool abejaVuela = true;
float tiempoVueloAbeja = 0.0f;
float centroAbejaX = -20.0f;
float centroAbejaY = 1.5f;
float centroAbejaZ = 15.0f;
float posAbejaX = centroAbejaX;
float posAbejaY = centroAbejaY;
float posAbejaZ = centroAbejaZ;
float movAlasAbeja = 0.0f;
float balanceoAbeja = 0.0f;
float rotacionAbejaY = 0.0f;

// ===== Variables para el pico =====
bool picoAnimacionPausada = false;
float tiempoBalanceoPico = 0.0f;
float balanceoPico = 0.0f;

// ===== Luces =====
bool spotRojaActiva = true;
bool spotAzulActiva = true;


int i_max_steps = 140;
int i_curr_steps = 0;


// Deltatime
GLfloat deltaTime = 0.0f;	// Time between current frame and last frame
GLfloat lastFrame = 0.0f;  	// Time of last frame


// ================ Funcion para las luces ================
static void SetSpotLightUniforms(Shader& shader, const std::string& baseName, const glm::vec3& position,
	const glm::vec3& direction, const glm::vec3& ambient, const glm::vec3& diffuse, const glm::vec3& specular,
	float cutOff, float outerCutOff, float constant, float linear, float quadratic)
{
	glUniform3f(glGetUniformLocation(shader.Program, (baseName + ".position").c_str()), position.x, position.y, position.z);
	glUniform3f(glGetUniformLocation(shader.Program, (baseName + ".direction").c_str()), direction.x, direction.y, direction.z);
	glUniform1f(glGetUniformLocation(shader.Program, (baseName + ".cutOff").c_str()), glm::cos(glm::radians(cutOff)));
	glUniform1f(glGetUniformLocation(shader.Program, (baseName + ".outerCutOff").c_str()), glm::cos(glm::radians(outerCutOff)));
	glUniform1f(glGetUniformLocation(shader.Program, (baseName + ".constant").c_str()), constant);
	glUniform1f(glGetUniformLocation(shader.Program, (baseName + ".linear").c_str()), linear);
	glUniform1f(glGetUniformLocation(shader.Program, (baseName + ".quadratic").c_str()), quadratic);
	glUniform3f(glGetUniformLocation(shader.Program, (baseName + ".ambient").c_str()), ambient.x, ambient.y, ambient.z);
	glUniform3f(glGetUniformLocation(shader.Program, (baseName + ".diffuse").c_str()), diffuse.x, diffuse.y, diffuse.z);
	glUniform3f(glGetUniformLocation(shader.Program, (baseName + ".specular").c_str()), specular.x, specular.y, specular.z);
}

int main()
{
	// Inicializacion de GLFW y creacion de ventana
	glfwInit();
	GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "Extraordinario CG", nullptr, nullptr);

	if (nullptr == window)
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();

		return EXIT_FAILURE;
	}

	glfwMakeContextCurrent(window);

	glfwGetFramebufferSize(window, &SCREEN_WIDTH, &SCREEN_HEIGHT);

	// Set the required callback functions
	glfwSetKeyCallback(window, KeyCallback);
	glfwSetCursorPosCallback(window, MouseCallback);
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

	// Set this to true so GLEW knows to use a modern approach to retrieving function pointers and extensions
	glewExperimental = GL_TRUE;
	// Initialize GLEW to setup the OpenGL Function pointers
	if (GLEW_OK != glewInit())
	{
		std::cout << "Failed to initialize GLEW" << std::endl;
		return EXIT_FAILURE;
	}

	// Define the viewport dimensions
	glViewport(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);

	// === Carga de shaders ===
	Shader lightingShader("Shader/lighting.vs", "Shader/lighting.frag");
	Shader lampShader("Shader/lamp.vs", "Shader/lamp.frag");
	Shader skyboxShader("Shader/SkyBox.vs", "Shader/SkyBox.frag");


	// === Carga de modelos ===

	//Model Aldea
	Model Aldea((char*)"ModelsExtra/Floor.obj");


	Model tree((char*)"ModelsExtra/Tree/Tree.obj");

	//Model Steve
	Model Steve((char*)"ModelsExtra/Steve/steveAnimated.fbx");
	g_SteveAnim = new Animation("ModelsExtra/Steve/steveAnimated.fbx", &Steve);
	g_SteveAnimator = new Animator(g_SteveAnim);
	g_SteveAnimator->Reset();

	// Model Zorro
	Model cuerpoZorro((char*)"ModelsExtra/Zorro/cuerpo.obj");
	Model cabezaZorro((char*)"ModelsExtra/Zorro/cabeza.obj");
	Model pDDZorro((char*)"ModelsExtra/Zorro/pataDerDelante.obj");
	Model pDIZorro((char*)"ModelsExtra/Zorro/pataIzqDelante.obj");
	Model pTDZorro((char*)"ModelsExtra/Zorro/pataDerDetras.obj");
	Model pTIZorro((char*)"ModelsExtra/Zorro/pataIzqDetras.obj");
	Model colaZorro((char*)"ModelsExtra/Zorro/cola.obj");

	// Linterna
	Model linterna((char*)"ModelsExtra/Linterna/Linterna.obj");

	// Mesa
	Model mesa((char*)"ModelsExtra/Mesa/Mesa.obj");

	// Abeja
	Model cuerpoAbeja((char*)"ModelsExtra/Abeja/CuerpoAbeja.obj");
	Model alaDerechaA((char*)"ModelsExtra/Abeja/AlaDerecha.obj");
	Model alaIzquierdaA((char*)"ModelsExtra/Abeja/AlaIzquierda.obj");

	// Pico
	Model pico((char*)"ModelsExtra/Pico/Pico.obj");



	// Vertices skybox
	GLfloat skyboxVertices[] = {
		// Positions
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

	GLuint indices[] =
	{  // Note that we start from 0!
		0,1,2,3,
		4,5,6,7,
		8,9,10,11,
		12,13,14,15,
		16,17,18,19,
		20,21,22,23,
		24,25,26,27,
		28,29,30,31,
		32,33,34,35
	};

	// First, set the container's VAO (and VBO)
	GLuint VBO, VAO, EBO;
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);


	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);


	// Position attribute
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (GLvoid*)0);
	glEnableVertexAttribArray(0);
	// normal attribute
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	// Set texture units
	lightingShader.Use();
	glUniform1i(glGetUniformLocation(lightingShader.Program, "material.diffuse"), 0);
	//glUniform1i(glGetUniformLocation(lightingShader.Program, "material.specular"), 1);

	//Skybox
	GLuint skyboxVBO, skyboxVAO;
	glGenVertexArrays(1, &skyboxVAO);
	glGenBuffers(1, &skyboxVBO);
	glBindVertexArray(skyboxVAO);
	glBindBuffer(GL_ARRAY_BUFFER, skyboxVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(skyboxVertices), &skyboxVertices, GL_STATIC_DRAW);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), (GLvoid*)0);

	// Load textures
	vector < const GLchar*> faces;
	faces.push_back("SkyBox/right.jpg");
	faces.push_back("SkyBox/left.jpg");
	faces.push_back("SkyBox/top.jpg");
	faces.push_back("SkyBox/bottom.jpg");
	faces.push_back("SkyBox/back.jpg");
	faces.push_back("SkyBox/front.jpg");

	GLuint cubemapTexture = TextureLoading::LoadCubemap(faces);


	glm::mat4 projection = glm::perspective(camera.GetZoom(), (GLfloat)SCREEN_WIDTH / (GLfloat)SCREEN_HEIGHT, 0.1f, 100.0f);

	// === Loop para renderizar la escena ===
	while (!glfwWindowShouldClose(window))
	{

		// Calculate deltatime of current frame
		GLfloat currentFrame = glfwGetTime();
		deltaTime = currentFrame - lastFrame;
		lastFrame = currentFrame;

		sunPosition = glm::vec3(0.0f, 10.0f, 0.0f);
		float dayFactor = 0.5f;

		// Dirección de la luz hacia abajo
		glm::vec3 sunDir = glm::vec3(0.0f, -1.0f, 0.0f);

		// Check if any events have been activiated (key pressed, mouse moved etc.) and call corresponding response functions
		glfwPollEvents();
		DoMovement();
		AnimationKeys();


		// Clear the colorbuffer

		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		// OpenGL options
		glEnable(GL_DEPTH_TEST);


		glm::mat4 modelTemp = glm::mat4(1.0f); //Temp

		
		// Use corresponding shader when setting uniforms/drawing objects
		lightingShader.Use();
		glUniform1i(glGetUniformLocation(lightingShader.Program, "material.diffuse"), 0);
		//glUniform1i(glGetUniformLocation(lightingShader.Program, "material.specular"), 1);

		SetSpotLightUniforms(
			lightingShader,
			"spotLights[0]",
			glm::vec3(-8.0f, 1.2f, -15.0f),
			glm::vec3(0.0f, -1.0f, 0.0f),
			glm::vec3(0.08f, 0.0f, 0.0f),
			spotRojaActiva ? glm::vec3(1.0f, 0.0f, 0.0f) : glm::vec3(0.0f),
			spotRojaActiva ? glm::vec3(1.0f, 0.0f, 0.0f) : glm::vec3(0.0f),
			20.0f, 30.0f, 1.0f, 0.09f, 0.032f
		);

		SetSpotLightUniforms(
			lightingShader,
			"spotLights[1]",
			glm::vec3(8.0f, 1.2f, -15.0f),
			glm::vec3(0.0f, -1.0f, 0.0f),
			glm::vec3(0.0f, 0.0f, 0.08f),
			spotAzulActiva ? glm::vec3(0.0f, 0.0f, 1.0f) : glm::vec3(0.0f),
			spotAzulActiva ? glm::vec3(0.0f, 0.0f, 1.0f) : glm::vec3(0.0f),
			20.0f, 30.0f, 1.0f, 0.09f, 0.032f
		);

		GLint viewPosLoc = glGetUniformLocation(lightingShader.Program, "viewPos");
		glUniform3f(viewPosLoc, camera.GetPosition().x, camera.GetPosition().y, camera.GetPosition().z);

		// === Directional light (sun/moon) ===
		// Sunlight color shifts: warm orange near horizon, white at noon
		glm::vec3 noonColor = glm::vec3(0.1f, 0.1f, 0.1f);   // bright daylight

		glm::vec3 sunColor = noonColor;

		// Night ambient/diffuse values (cool, dim moonlight)
		glm::vec3 nightAmbient = glm::vec3(1.0f, 1.0f, 1.0f);
		glm::vec3 nightDiffuse = glm::vec3(1.0f, 1.0f, 1.0f);

		// Interpolate between night and day depending on dayFactor
		glm::vec3 ambient = glm::mix(nightAmbient, sunColor * 0.4f, dayFactor);
		glm::vec3 diffuse = glm::mix(nightDiffuse, sunColor * 0.8f, dayFactor);
		glm::vec3 specular = glm::mix(glm::vec3(0.1f), sunColor * 0.5f, dayFactor);

		glUniform3f(glGetUniformLocation(lightingShader.Program, "dirLight.direction"), sunDir.x, sunDir.y, sunDir.z);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "dirLight.ambient"), ambient.x, ambient.y, ambient.z);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "dirLight.diffuse"), diffuse.x, diffuse.y, diffuse.z);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "dirLight.specular"), specular.x, specular.y, specular.z);


		// Set material properties
		glUniform1f(glGetUniformLocation(lightingShader.Program, "material.shininess"), 5.0f);


		// Create camera transformations
		glm::mat4 view;
		view = camera.GetViewMatrix();

		// Get the uniform locations
		GLint modelLoc = glGetUniformLocation(lightingShader.Program, "model");
		GLint viewLoc = glGetUniformLocation(lightingShader.Program, "view");
		GLint projLoc = glGetUniformLocation(lightingShader.Program, "projection");

		// Pass the matrices to the shader
		glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
		glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));


		glm::mat4 model(1);
		glUniform1i(glGetUniformLocation(lightingShader.Program, "useBones"), 0);

		view = camera.GetViewMatrix();
		model = glm::mat4(1);
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		Aldea.Draw(lightingShader);

		model = modelTemp;
		model = glm::mat4(1);
		model = glm::translate(model, glm::vec3(0, 0, 8));
		model = glm::scale(model, glm::vec3(2.0f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		tree.Draw(lightingShader);

		model = modelTemp;
		model = glm::mat4(1);
		model = glm::translate(model, glm::vec3(8, 0, 0));
		model = glm::scale(model, glm::vec3(2.0f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		tree.Draw(lightingShader);

		model = modelTemp;
		model = glm::mat4(1);
		model = glm::translate(model, glm::vec3(-8, 0, 0));
		model = glm::scale(model, glm::vec3(2.0f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		tree.Draw(lightingShader);

		model = modelTemp;
		model = glm::mat4(1);
		model = glm::translate(model, glm::vec3(0, 0, -10));
		model = glm::scale(model, glm::vec3(2.0f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		tree.Draw(lightingShader);

		model = modelTemp;
		model = glm::mat4(1);
		model = glm::translate(model, glm::vec3(3, 0, -15));
		model = glm::scale(model, glm::vec3(2.0f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		tree.Draw(lightingShader);

		// === Animacion de Steve caminando ===
		model = modelTemp;
		if (playFBX)
		{
			// Maquina estados
			if (steveEstado == 0) // Estado 0: Caminando hacia adelante
			{
				g_SteveAnimator->UpdateAnimation(deltaTime);
				stevePosZ += steveDir * steveSpeed * deltaTime;

				if (stevePosZ >= 2.8f)
				{
					stevePosZ = 2.8f;   
					steveDir = -1.0f;
					steveEstado = 1;    
				}
			}
			else if (steveEstado == 1) // Estado 1: Regresando al origen
			{
				g_SteveAnimator->UpdateAnimation(deltaTime);
				stevePosZ += steveDir * steveSpeed * deltaTime;

				if (stevePosZ <= 0.0f)
				{
					stevePosZ = 0.0f;    
					steveEstado = 2;     
					playFBX = false;
				}
			}

			glUniform1i(glGetUniformLocation(lightingShader.Program, "useBones"), 1);
			model = glm::translate(model, glm::vec3(2.0f + stevePosX, 0.1f + stevePosY, 0.0f + stevePosZ));
			if (steveEstado == 1)
				model = glm::rotate(model, glm::radians(180.0f), glm::vec3(0.0f, 1.0f, 0.0f));
			model = glm::scale(model, glm::vec3(0.05f));
			const auto& transforms = g_SteveAnimator->GetFinalBoneMatrices();
			for (int i = 0; i < (int)transforms.size(); i++)
			{
				string uniformName = "finalBonesMatrices[" + to_string(i) + "]";
				glUniformMatrix4fv(
					glGetUniformLocation(lightingShader.Program, uniformName.c_str()),
					1, GL_FALSE, glm::value_ptr(transforms[i])
				);
			}
		}
		else
		{
			glUniform1i(glGetUniformLocation(lightingShader.Program, "useBones"), 0);
			model = glm::translate(model, glm::vec3(2.0f + stevePosX, 0.1f + stevePosY, 0.0f + stevePosZ));
			model = glm::rotate(model, glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
			model = glm::scale(model, glm::vec3(0.05f));
		}
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		Steve.Draw(lightingShader);

		glUniform1i(glGetUniformLocation(lightingShader.Program, "useBones"), 0);


		// === Animacion zorro ===
		// Caminata Zorro
		if (zorroCamina)
		{
			tiempoCaminataZorro += deltaTime * 8.0f;
			posZorroZ += direccionZorro * deltaTime * 1.5f; // Movimiento horizontal
			movPatasZorro = sin(tiempoCaminataZorro) * 7.0f;// Movimiento de patas y cola
			movColaZorro = sin(tiempoCaminataZorro * 0.75f) * 15.0f;

			// Limites del recorrido
			if (posZorroZ >= limiteZorroDer)
			{
				posZorroZ = limiteZorroDer;
				direccionZorro = -1.0f;
			}
			else if(posZorroZ <= limiteZorroIzq)
			{
				posZorroZ = limiteZorroIzq;
				direccionZorro = 1.0f;
			}
		}
		else
		{
			movPatasZorro = 0.0f;
			movColaZorro = 0.0f;
		}


		// Salto Zorro
		if (zorroSalta)
		{
			saltoZorro += vSaltoZorro * deltaTime;
			vSaltoZorro -= 9.8f * deltaTime; // Simulación de gravedad

			// Cuando vuelve al suelo
			if (saltoZorro <= 0.0f)
			{
				saltoZorro = 0.0f;
				vSaltoZorro = 0.0f;
				zorroSalta = false;
			}
		}

		// === Animacion abeja ===
		if (abejaVuela)
		{
			tiempoVueloAbeja += deltaTime;

			// Movimiento circular
			float radioAbeja = 6.0f;
			posAbejaX = centroAbejaX + cos(tiempoVueloAbeja * 0.8f) * radioAbeja;
			posAbejaZ = centroAbejaZ + sin(tiempoVueloAbeja * 0.8f) * radioAbeja;

			posAbejaY = centroAbejaY + sin(tiempoVueloAbeja * 3.0f) * 0.4f; // Subida y bajada suave
			movAlasAbeja = sin(tiempoVueloAbeja * 30.0f) * 45.0f; // Aleteo
			balanceoAbeja = sin(tiempoVueloAbeja * 4.0f) * 6.0f; // Pequeño balanceo del cuerpo
		}
		else
		{
			movAlasAbeja = 0.0f;
			balanceoAbeja = 0.0f;
			rotacionAbejaY = 0.0f;
		}

		// === Animacion pico ===
		if (!picoAnimacionPausada)
		{
			tiempoBalanceoPico += deltaTime * 4.0f; // Tiempo avanza si la animación está activa
			balanceoPico = sin(tiempoBalanceoPico) * 24.0f; // Balanceo continuo
		}


		// Zorro
		glm::mat4 modelZorroBase(1.0f);

		// Posición del zorro
		modelZorroBase = glm::translate(modelZorroBase, glm::vec3(posZorroX, posZorroY + saltoZorro, posZorroZ));

		// Escala
		modelZorroBase = glm::scale(modelZorroBase, glm::vec3(escalaZorro));

		// Cuerpo
		glm::mat4 modelCuerpo = modelZorroBase;
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(modelCuerpo));
		cuerpoZorro.Draw(lightingShader);

		// Cabeza
		glm::mat4 modelCabeza = modelZorroBase;
		modelCabeza = glm::translate(modelCabeza, glm::vec3(0.0f, 0.0f, 0.0f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(modelCabeza));
		cabezaZorro.Draw(lightingShader);

		// Cola
		glm::mat4 modelCola = modelZorroBase;
		modelCola = glm::translate(modelCola, glm::vec3(0.0f, 0.0f, 0.0f));
		modelCola = glm::rotate(modelCola, glm::radians(movColaZorro), glm::vec3(0.0f, 0.0f, 1.0f));
		glUniformMatrix4fv(modelLoc,1,GL_FALSE,glm::value_ptr(modelCola));
		colaZorro.Draw(lightingShader);

		// Pata delantera derecha
		glm::mat4 modelPataDerDelante = modelZorroBase;
		modelPataDerDelante = glm::translate(modelPataDerDelante,glm::vec3(0.0f, 0.1f, 0.0f));
		modelPataDerDelante = glm::rotate(modelPataDerDelante,glm::radians(-movPatasZorro),glm::vec3(1.0f, 0.0f, 0.0f));
		glUniformMatrix4fv(modelLoc,1,GL_FALSE,glm::value_ptr(modelPataDerDelante));
		pDDZorro.Draw(lightingShader);
		
		// Pata delantera izquierda
		glm::mat4 modelPataIzqDelante = modelZorroBase;
		modelPataIzqDelante = glm::translate(modelPataIzqDelante,glm::vec3(0.0f, 0.1f, 0.0f));
		modelPataIzqDelante = glm::rotate(modelPataIzqDelante,glm::radians(movPatasZorro),glm::vec3(1.0f, 0.0f, 0.0f));
		glUniformMatrix4fv(modelLoc,1,GL_FALSE,glm::value_ptr(modelPataIzqDelante));
		pDIZorro.Draw(lightingShader);

		// Pata trasera derecha
		glm::mat4 modelPataDerDetras = modelZorroBase;
		modelPataDerDetras = glm::translate(modelPataDerDetras,glm::vec3(0.0f, 0.1f, 0.0f));
		modelPataDerDetras = glm::rotate(modelPataDerDetras,glm::radians(movPatasZorro),glm::vec3(1.0f, 0.0f, 0.0f));
		glUniformMatrix4fv(modelLoc,1,GL_FALSE,glm::value_ptr(modelPataDerDetras));
		pTDZorro.Draw(lightingShader);

		// Pata trasera izquierda
		glm::mat4 modelPataIzqDetras = modelZorroBase;
		modelPataIzqDetras = glm::translate(modelPataIzqDetras,glm::vec3(0.0f, 0.1f, 0.0f));
		modelPataIzqDetras = glm::rotate(modelPataIzqDetras,glm::radians(-movPatasZorro),glm::vec3(1.0f, 0.0f, 0.0f));
		glUniformMatrix4fv(modelLoc,1,GL_FALSE,glm::value_ptr(modelPataIzqDetras));
		pTIZorro.Draw(lightingShader);

		// Linterna
		glm::mat4 modelLinternaBase(1.0f);
		modelLinternaBase = glm::translate(modelLinternaBase, glm::vec3(-8.0f, 0.0f, -15.0f));
		modelLinternaBase = glm::scale(modelLinternaBase, glm::vec3(0.4f));
		glm::mat4 modelLinterna = modelLinternaBase;
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(modelLinterna));
		linterna.Draw(lightingShader);

		// Mesa
		glm::mat4 modelMesaBase(1.0f);
		modelMesaBase = glm::translate(modelMesaBase, glm::vec3(8.0f, 0.0f, -15.0f));
		modelMesaBase = glm::scale(modelMesaBase, glm::vec3(0.05f));
		glm::mat4 modelMesa = modelMesaBase;
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(modelMesa));
		mesa.Draw(lightingShader);

		// Abeja
		// Matriz base de la abeja
		glm::mat4 modeloAbejaBase(1.0f);
		modeloAbejaBase = glm::translate(modeloAbejaBase, glm::vec3(posAbejaX, posAbejaY, posAbejaZ));
		modeloAbejaBase = glm::rotate(modeloAbejaBase, glm::radians(balanceoAbeja), glm::vec3(0.0f, 0.0f, 1.0f));
		modeloAbejaBase = glm::scale(modeloAbejaBase, glm::vec3(0.1f));

		// Cuerpo
		glm::mat4 modeloCuerpoAbeja = modeloAbejaBase;
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(modeloCuerpoAbeja));
		cuerpoAbeja.Draw(lightingShader);

		// Ala derecha
		glm::mat4 modeloAlaDerecha = modeloAbejaBase;
		modeloAlaDerecha = glm::translate(modeloAlaDerecha, glm::vec3(0.0f, 0.05f, 0.0f));
		modeloAlaDerecha = glm::rotate(modeloAlaDerecha, glm::radians(movAlasAbeja), glm::vec3(1.0f, 0.0f, 0.0f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(modeloAlaDerecha));
		alaDerechaA.Draw(lightingShader);

		// Ala izquierda
		glm::mat4 modeloAlaIzquierda = modeloAbejaBase;
		modeloAlaIzquierda = glm::translate(modeloAlaIzquierda, glm::vec3(0.0f, 0.05f, 0.0f));
		modeloAlaIzquierda = glm::rotate(modeloAlaIzquierda, glm::radians(-movAlasAbeja), glm::vec3(1.0f, 0.0f, 0.0f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(modeloAlaIzquierda));
		alaIzquierdaA.Draw(lightingShader);

		// Pico
		glm::mat4 modelPico(1.0f);
		modelPico = glm::translate(modelPico, glm::vec3(0.0f, 0.0f, 0.0f));
		modelPico = glm::rotate(modelPico, glm::radians(balanceoPico), glm::vec3(0.0f, 0.0f, 1.0f));
		modelPico = glm::scale(modelPico, glm::vec3(0.2f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(modelPico));
		pico.Draw(lightingShader);


		// Also draw the lamp object, again binding the appropriate shader
		lampShader.Use();
		// Get location objects for the matrices on the lamp shader (these could be different on a different shader)
		modelLoc = glGetUniformLocation(lampShader.Program, "model");
		viewLoc = glGetUniformLocation(lampShader.Program, "view");
		projLoc = glGetUniformLocation(lampShader.Program, "projection");

		// Set matrices
		glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
		glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glBindVertexArray(0);


		// === Dibujo del skybox ===
		glDepthFunc(GL_LEQUAL);
		skyboxShader.Use();
		view = glm::mat4(glm::mat3(camera.GetViewMatrix()));
		glUniformMatrix4fv(glGetUniformLocation(skyboxShader.Program, "view"), 1, GL_FALSE, glm::value_ptr(view));
		glUniformMatrix4fv(glGetUniformLocation(skyboxShader.Program, "projection"), 1, GL_FALSE, glm::value_ptr(projection));

		glBindVertexArray(skyboxVAO);
		glActiveTexture(GL_TEXTURE1);
		glBindTexture(GL_TEXTURE_CUBE_MAP, cubemapTexture);
		glDrawArrays(GL_TRIANGLES, 0, 36);
		glBindVertexArray(0);
		glDepthFunc(GL_LESS);

		// Swap the screen buffers
		glfwSwapBuffers(window);
	}

	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
	glDeleteBuffers(1, &EBO);
	glDeleteVertexArrays(1, &skyboxVAO);
	glDeleteBuffers(1, &skyboxVAO);
	delete g_SteveAnim;
	delete g_SteveAnimator;
	glfwTerminate();
	return 0;
}


void DoMovement()
{
	// Camera controls
	if (keys[GLFW_KEY_W] || keys[GLFW_KEY_UP]) camera.ProcessKeyboard(FORWARD, deltaTime);
	if (keys[GLFW_KEY_S] || keys[GLFW_KEY_DOWN]) camera.ProcessKeyboard(BACKWARD, deltaTime);
	if (keys[GLFW_KEY_A] || keys[GLFW_KEY_LEFT]) camera.ProcessKeyboard(LEFT, deltaTime);
	if (keys[GLFW_KEY_D] || keys[GLFW_KEY_RIGHT]) camera.ProcessKeyboard(RIGHT, deltaTime);

}

// Is called whenever a key is pressed/released via GLFW
void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mode)
{
	if (key == GLFW_KEY_T && action == GLFW_PRESS)
	{
		stevePosZ = 0.0f;
		steveEstado = 0;
		steveDir = 1.0f;

		g_SteveAnimator->PlayAnimation(g_SteveAnim);
		playFBX = true;

		printf("Animaci�n de Steve iniciada\n");

	}
	if (GLFW_KEY_ESCAPE == key && GLFW_PRESS == action)
	{
		glfwSetWindowShouldClose(window, GL_TRUE);
	}
	if (key >= 0 && key < 1024)
	{
		if (action == GLFW_PRESS)
			keys[key] = true;
		else if (action == GLFW_RELEASE)
			keys[key] = false;
	}

	//Zorro
	if (GLFW_KEY_Z == key &&  GLFW_PRESS == action)
	{
		zorroCamina = !zorroCamina;
	}

	if (GLFW_KEY_X == key && GLFW_PRESS == action)
	{
		if (!zorroSalta)
		{
			zorroSalta = true;
			zorroCamina = false;
			vSaltoZorro = 5.0f;
			saltoZorro = 0.0f;
		}
	}

	// Pico
	// C - Detiene
	if (GLFW_KEY_C == key && GLFW_PRESS == action)
	{
		picoAnimacionPausada = true;
	}
	// V - Reanuda
	if (GLFW_KEY_V == key && GLFW_PRESS == action)
	{
		picoAnimacionPausada = false;
	}

	//Luces
	// R - Activa/desactiva luz roja en la linterna
	if (GLFW_KEY_R == key && GLFW_PRESS == action)
	{
		spotRojaActiva = !spotRojaActiva;
	}
	// B - Activa/desactiva luz azul en la mesa
	if (GLFW_KEY_B == key && GLFW_PRESS == action)
	{
		spotAzulActiva = !spotAzulActiva;
	}
}

// Function to handle keyframe animation logic
void AnimationKeys() {
	
}

// Is called whenever the mouse moves
void MouseCallback(GLFWwindow* window, double xPos, double yPos)
{
	if (firstMouse)
	{
		lastX = xPos;
		lastY = yPos;
		firstMouse = false;
	}

	GLfloat xOffset = xPos - lastX;
	GLfloat yOffset = lastY - yPos;  // Reversed since y-coordinates go from bottom to left

	lastX = xPos;
	lastY = yPos;

	camera.ProcessMouseMovement(xOffset, yOffset);
}


void interpolation(void)
{

	KeyFrame[playIndex].incX = (KeyFrame[playIndex + 1].gatoPosX - KeyFrame[playIndex].gatoPosX) / i_max_steps;
	KeyFrame[playIndex].incY = (KeyFrame[playIndex + 1].gatoPosY - KeyFrame[playIndex].gatoPosY) / i_max_steps;
	KeyFrame[playIndex].incZ = (KeyFrame[playIndex + 1].gatoPosZ - KeyFrame[playIndex].gatoPosZ) / i_max_steps;
	KeyFrame[playIndex].headIncGato = (KeyFrame[playIndex + 1].headGato - KeyFrame[playIndex].headGato) / i_max_steps;
	KeyFrame[playIndex].FLegsIncGato = (KeyFrame[playIndex + 1].FLegsGato - KeyFrame[playIndex].FLegsGato) / i_max_steps;
	KeyFrame[playIndex].BLegsIncGato = (KeyFrame[playIndex + 1].BLegsGato - KeyFrame[playIndex].BLegsGato) / i_max_steps;
	KeyFrame[playIndex].tailIncGato = (KeyFrame[playIndex + 1].tailGato - KeyFrame[playIndex].tailGato) / i_max_steps;

	KeyFrame[playIndex].rotGatoInc = (KeyFrame[playIndex + 1].rotGato - KeyFrame[playIndex].rotGato) / i_max_steps;
	KeyFrame[playIndex].inclinacionIncGato = (KeyFrame[playIndex + 1].inclinacionGato - KeyFrame[playIndex].inclinacionGato) / i_max_steps;
}