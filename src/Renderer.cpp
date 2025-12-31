#include <hollow/Renderer.h>

using namespace hollow;

unsigned int Renderer::screenWidth = Window::getWidth();
unsigned int Renderer::screenHeight = Window::getHeight();
std::string title = Window::getTitle();

void hollow::Renderer::init() {

	glm::vec3 cameraPosition(0.0f, 0.0f, -6.0f);


	// systems initialization
	Logger::init();
	Window::createWindow(screenWidth, screenHeight, title);
	Input::init();
	//std::cout << "OpenGL version: " << glGetString(GL_VERSION) << "\n";
	//std::cout << "Graphics version: " << glGetString(GL_RENDERER) << "\n";
}

void hollow::Renderer::run() {

	const char* vertexPath = "src/vendor/shaders/shader.vert";
	const char* fragmentPath = "src/vendor/shaders/shader.frag";

	const char* lightVertex = "src/vendor/shaders/light.vert";
	const char* lightFragment = "src/vendor/shaders/light.frag";

	glm::vec3 lightPos(1.2f, 1.0f, 2.0f);
	glm::vec3 viewPos(0.0f, 0.0f, -6.0f);
	glm::vec3 camPosition(0.0f, 0.0f, 3.0f);

	Shader Cube(vertexPath, fragmentPath);
	Shader Icosahedron(vertexPath, fragmentPath);
	Shader Tetrahedron(vertexPath, fragmentPath);
	Shader lightTest(lightVertex, lightFragment);
	Camera camera(camPosition);

	std::vector<float> cubeData = {
		 // vertices          // normals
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
	std::vector<float> icosahedronData = {
		 // position           // normals
		 // front upper face
		 1.0f,  0.0f,  1.6f,   0.0f,  -0.351f, -0.937f,
	    -1.0f,  0.0f,  1.6f,   0.0f,  -0.351f, -0.937f,
		 0.0f,  1.6f,  1.0f,   0.0f,  -0.351f, -0.937f,
		 // upper left front face
		 0.0f,  1.6f,  1.0f,   0.577f, -0.577f, -0.577f,
	    -1.0f,  0.0f,  1.6f,   0.577f, -0.577f, -0.577f,
	    -1.6f,  1.0f,  0.0f,   0.577f, -0.577f, -0.577f,
		 // upper left face
	     0.0f,  1.6f,  1.0f,   0.351f, -0.937f,  0.0f,
	    -1.6f,  1.0f,  0.0f,   0.351f, -0.937f,  0.0f,
	     0.0f,  1.6f, -1.0f,   0.351f, -0.937f,  0.0f,
	     // upper right face
	     0.0f,  1.6f,  1.0f,  -0.351f, -0.937f,  0.0f,
	     0.0f,  1.6f, -1.0f,  -0.351f, -0.937f,  0.0f,
	     1.6f,  1.0f,  0.0f,  -0.351f, -0.937f,  0.0f,
	     // upper right front face
	     0.0f,  1.6f,  1.0f,  -0.577f, -0.577f, -0.577f,
	     1.6f,  1.0f,  0.0f,  -0.577f, -0.577f, -0.577f,
	     1.0f,  0.0f,  1.6f,  -0.577f, -0.577f, -0.577f,
	     // lower front face
	     1.0f,  0.0f,  1.6f,   0.0f,    0.351f, -0.937f,
	     0.0f, -1.6f,  1.0f,   0.0f,    0.351f, -0.937f,
	    -1.0f,  0.0f,  1.6f,   0.0f,    0.351f, -0.937f,
	     // lower left front face
	    -1.0f,  0.0f,  1.6f,   0.577f,  0.577f, -0.577f,
	     0.0f, -1.6f,  1.0f,   0.577f,  0.577f, -0.577f,
	    -1.6f, -1.0f,  0.0f,   0.577f,  0.577f, -0.577f,
	     // left front face
	    -1.6f, -1.0f,  0.0f,  -0.937f,  0.0f,    0.351f,
	    -1.0f,  0.0f,  1.6f,  -0.937f,  0.0f,    0.351f,
	    -1.6f,  1.0f,  0.0f,  -0.937f,  0.0f,    0.351f,
	     // left back face
        -1.6f,  1.0f,  0.0f,   0.937f,  0.0f,    0.351f,
        -1.6f, -1.0f,  0.0f,   0.937f,  0.0f,    0.351f,
        -1.0f,  0.0f, -1.6f,   0.937f,  0.0f,    0.351f,
         // upper left back face
        -1.0f,  0.0f, -1.6f,  -0.577f,  0.577f, -0.577f,
        -1.6f,  1.0f,  0.0f,  -0.577f,  0.577f, -0.577f,
         0.0f,  1.6f, -1.0f,  -0.577f,  0.577f, -0.577f,
         // upper back face
         0.0f,  1.6f, -1.0f,   0.0f,   -1.0f,    0.0f,
        -1.0f,  0.0f, -1.6f,   0.0f,   -1.0f,    0.0f,
         1.0f,  0.0f, -1.6f,   0.0f,   -1.0f,    0.0f,
         // right back upper face
         1.0f,  0.0f, -1.6f,   0.577f,  0.577f, -0.577f,
         0.0f,  1.6f, -1.0f,   0.577f,  0.577f, -0.577f,
         1.6f,  1.0f,  0.0f,   0.577f,  0.577f, -0.577f,
         // right back face
         1.0f,  0.0f, -1.6f,  -0.937f,  0.0f,    0.351f,
         1.6f, -1.0f,  0.0f,  -0.937f,  0.0f,    0.351f,
         1.6f,  1.0f,  0.0f,  -0.937f,  0.0f,    0.351f,
         // right front face
         1.6f,  1.0f,  0.0f,  -0.937f,  0.0f,   -0.351f,
         1.6f, -1.0f,  0.0f,  -0.937f,  0.0f,   -0.351f,
         1.0f,  0.0f,  1.6f,  -0.937f,  0.0f,   -0.351f,
         // lower right front face
         1.0f,  0.0f,  1.6f,  -0.577f,  0.577f, -0.577f,
         1.6f, -1.0f,  0.0f,  -0.577f,  0.577f, -0.577f,
         0.0f, -1.6f,  1.0f,  -0.577f,  0.577f, -0.577f,
         // left front bottom face
         0.0f, -1.6f,  1.0f,  -0.351f, -0.937f,  0.0f,
        -1.6f, -1.0f,  0.0f,  -0.351f, -0.937f,  0.0f,
         0.0f, -1.6f, -1.0f,  -0.351f, -0.937f,  0.0f,
         // left back bottom face
         0.0f, -1.6f, -1.0f,  -0.461f, -0.602f, -0.461f,
        -1.6f, -1.0f,  0.0f,  -0.461f, -0.602f, -0.461f,
        -1.0f,  0.0f, -1.6f,  -0.461f, -0.602f, -0.461f,
         // lower back face
        -1.0f,  0.0f, -1.6f,   0.0f,    0.351f,  0.936f,
         0.0f, -1.6f, -1.0f,   0.0f,    0.351f,  0.936f,
         1.0f,  0.0f, -1.6f,   0.0f,    0.351f,  0.936f,
         // right back bottom face
         1.0f,  0.0f, -1.6f,  -0.577f,  0.577f,  0.577f,
         0.0f, -1.6f, -1.0f,  -0.577f,  0.577f,  0.577f,
         1.6f, -1.0f,  0.0f,  -0.577f,  0.577f,  0.577f,
         // right front bottom face
         1.6f, -1.0f,  0.0f,  -1.0f,    0.0f,    0.0f,
         0.0f, -1.6f, -1.0f,  -1.0f,    0.0f,    0.0f,
         0.0f, -1.6f,  1.0f,  -1.0f,    0.0f,    0.0f,
	};
	std::vector<float> tetrahedronData = {
		// Face 1: V0, V1, V2
		1.0f,  1.0f,  1.0f,            0.57735f,  0.57735f,  0.57735f, //
	   -1.0f, -1.0f,  1.0f,            0.57735f,  0.57735f,  0.57735f, //
	   -1.0f,  1.0f, -1.0f,            0.57735f,  0.57735f,  0.57735f, //

	    // Face 2: V0, V3, V1			 //
		1.0f,  1.0f,  1.0f,           -0.57735f,  0.57735f, -0.57735f,//
		1.0f, -1.0f, -1.0f,           -0.57735f,  0.57735f, -0.57735f,//
	   -1.0f, -1.0f,  1.0f,           -0.57735f,  0.57735f, -0.57735f,//

	    // Face 3: V0, V2, V3			 //
	    1.0f,  1.0f,  1.0f,           -0.57735f, -0.57735f,  0.57735f,//
	   -1.0f,  1.0f, -1.0f,           -0.57735f, -0.57735f,  0.57735f,//
	    1.0f, -1.0f, -1.0f,           -0.57735f, -0.57735f,  0.57735f,//

	    // Face 4: V1, V3, V2			 //
	   -1.0f, -1.0f,  1.0f,            0.57735f, -0.57735f, -0.57735f,//
	    1.0f, -1.0f, -1.0f,            0.57735f, -0.57735f, -0.57735f,//
	   -1.0f,  1.0f, -1.0f,            0.57735f, -0.57735f, -0.57735f,//
	};
	//std::vector<float> tetrahedronData = {};
    //std::vector<float> dodecahedronData = {};
    //std::vector<float> icosahedronData = {};

	// models
	// cube
	Utils::VAO cubeVAO;
	Utils::VBO cubeVBO;
	
	Utils::createVAO(cubeVAO);
	Utils::createVBO(cubeVBO, cubeData);
	Utils::bindVAO(cubeVAO);
	Utils::bindVBO(cubeVBO, cubeData);
	Utils::vertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
	Utils::vertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
	Utils::unbindVAO();

	glm::vec3 cubePositions[] = {
	   glm::vec3(0.0f,  0.0f,  0.0f),
	   glm::vec3(2.0f,  5.0f, -15.0f),
	   glm::vec3(-1.5f, -2.2f, -2.5f),
	   glm::vec3(-3.8f, -2.0f, -12.3f),
	   glm::vec3(2.4f, -0.4f, -3.5f),

	};


	// icosahedron
	Utils::VAO icoVAO;
	Utils::VBO icoVBO;

	Utils::createVAO(icoVAO);
	Utils::createVBO(icoVBO, icosahedronData);
	Utils::bindVAO(icoVAO);
	Utils::bindVBO(icoVBO, icosahedronData);
	Utils::vertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
	Utils::vertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
	Utils::unbindVAO();

	glm::vec3 icosahedronPositions[] = {
		glm::vec3(0.1f, 0.0f, -3.4f),
		glm::vec3(0.2f, -1.0f, -8.0f),
		glm::vec3(-1.0f, 0.4f, 2.3f),
		glm::vec3(-4.4f, 5.0f, -0.2f),
		glm::vec3(-2.1f, 0.5f, 0.7f)
	};


	// tetrahedron
	Utils::VAO tetraVAO;
	Utils::VBO tetraVBO;

	Utils::createVAO(tetraVAO);
	Utils::createVBO(tetraVBO, tetrahedronData);
	Utils::bindVAO(tetraVAO);
	Utils::bindVBO(tetraVBO, tetrahedronData);
	Utils::vertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
	Utils::vertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));

	glm::vec3 tetrahedronPositions[] = {
	   glm::vec3(-1.7f,  3.0f, -7.5f),
	   glm::vec3(1.3f, -2.0f, -2.5f),
	   glm::vec3(1.5f,  2.0f, -2.5f),
	   glm::vec3(1.5f,  0.2f, -1.5f),
	   glm::vec3(-1.3f,  1.0f, -1.5f)
	};


	// light 
	Utils::VAO lightVAO;

	Utils::createVAO(lightVAO);
	Utils::bindVAO(lightVAO);
	Utils::bindVBO(cubeVBO, cubeData);
	Utils::vertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);


	glDisable(GL_CULL_FACE);

	while (Window::run()) {
		Input::update();
		camera.processInput();
		Window::backgroundColor();

		// models
		// cube
		Cube.use();
		Cube.setVec3("light.position", lightPos);
		Cube.setVec3("viewPos", camPosition);

		// light properties
		Cube.setVec3("light.ambient", 0.2f, 0.2f, 0.2f);
		Cube.setVec3("light.diffuse", 0.5f, 0.5f, 0.5f);
		Cube.setVec3("light.specular", 1.0f, 1.0f, 1.0f);
		Cube.setFloat("light.constant", 1.0f);
		Cube.setFloat("light.linear", 0.09f);
		Cube.setFloat("light.quadratic", 0.032f);

		// material properties
		Cube.setVec3("material.ambient", 1.0f, 0.0f, 0.0f);
		Cube.setVec3("material.diffuse", 1.0f, 0.0f, 0.0f);
		Cube.setVec3("material.specular", 1.0f, 0.0f, 0.0f);
		Cube.setFloat("material.shininess", 32.0f);

		//glm::mat4 model = glm::mat4(1.0f);
		glm::mat4 view = glm::mat4(1.0f);
		glm::mat4 projection = glm::mat4(1.0f);


		//model = glm::rotate(model, glm::radians((float)glfwGetTime() * 100), glm::vec3(1.0f, 1.0f, 2.0f));
		view = camera.getViewMatrix();
		projection = glm::perspective(glm::radians(camera.Zoom), (float)Renderer::screenWidth / (float)Renderer::screenHeight, 0.1f, 100.0f);

		Cube.setMat4("view", view);
		Cube.setMat4("projection", projection);

		for (int i = 0; i < 5; i++) {
			glm::mat4 model = glm::mat4(1.0f);
			model = glm::translate(model, cubePositions[i]);
			//model = glm::rotate(model, glm::radians((float)glfwGetTime() * 100), glm::vec3(1.0f, 1.0f, 0.0f));
			Cube.setMat4("model", model);
			Utils::bindVAO(cubeVAO);
			glDrawArrays(GL_TRIANGLES, 0, 36);
		}


		// icosahedron
		Icosahedron.use();
		Icosahedron.setVec3("light.position", lightPos);
		Icosahedron.setVec3("viewPos", camPosition);

		// light properties
		Icosahedron.setVec3("light.ambient", 0.2f, 0.2f, 0.2f);
		Icosahedron.setVec3("light.diffuse", 0.5f, 0.5f, 0.5f);
		Icosahedron.setVec3("light.specular", 1.0f, 1.0f, 1.0f);
		Icosahedron.setFloat("light.constant", 1.0f);
		Icosahedron.setFloat("light.linear", 0.09f);
		Icosahedron.setFloat("light.quadratic", 0.032f);

		// material properties
		Icosahedron.setVec3("material.ambient", 1.0f, 0.0f, 1.0f);
		Icosahedron.setVec3("material.diffuse", 1.0f, 0.0f, 1.0f);
		Icosahedron.setVec3("material.specular", 1.0f, 0.0f, 1.0f);
		Icosahedron.setFloat("material.shininess", 32.0f);

		Icosahedron.setMat4("view", view);
		Icosahedron.setMat4("projection", projection);

		for (int i = 0; i < 5; i++) {
			glm::mat4 model = glm::mat4(1.0f);
			model = glm::translate(model, icosahedronPositions[i]);
			model = glm::scale(model, glm::vec3(0.5f));
			Icosahedron.setMat4("model", model);
			Utils::bindVAO(icoVAO);
			glDrawArrays(GL_TRIANGLES, 0, 60);
		}

		
		// tetrahedron
		Tetrahedron.use();
		Tetrahedron.setVec3("light.position", lightPos);
		Tetrahedron.setVec3("viewPos", viewPos);

		// light properties
		Tetrahedron.setVec3("light.ambient", 0.2f, 0.2f, 0.2f);
		Tetrahedron.setVec3("light.diffuse", 0.5f, 0.5f, 0.5f);
		Tetrahedron.setVec3("light.specular", 1.0f, 1.0f, 1.0f);
		Tetrahedron.setFloat("light.constant", 1.0f);
		Tetrahedron.setFloat("light.linear", 0.09f);
		Tetrahedron.setFloat("light.quadratic", 0.032f);

		// material properties
		Tetrahedron.setVec3("material.ambient", 0.0f, 1.0f, 0.0f);
		Tetrahedron.setVec3("material.diffuse", 0.0f, 1.0f, 0.0f);
		Tetrahedron.setVec3("material.specular", 0.0f, 1.0f, 0.0f);
		Tetrahedron.setFloat("material.shininess", 32.0f);

		Tetrahedron.setMat4("view", view);
		Tetrahedron.setMat4("projection", projection);

		for (int i = 0; i < 5; i++) {
			glm::mat4 model = glm::mat4(1.0f);
			model = glm::translate(model, tetrahedronPositions[i]);
			model = glm::scale(model, glm::vec3(0.5f));
			Tetrahedron.setMat4("model", model);
			Utils::bindVAO(tetraVAO);
			glDrawArrays(GL_TRIANGLES, 0, 12);
		}


		// light
		lightTest.use();
		lightTest.setMat4("projection", projection);
		lightTest.setMat4("view", view);

		glm::mat4 model = glm::mat4(1.0f);
		model = glm::mat4(1.0f);
		model = glm::translate(model, lightPos);
		model = glm::scale(model, glm::vec3(0.2f));
		lightTest.setMat4("model", model);

		Utils::bindVAO(lightVAO);
		glDrawArrays(GL_TRIANGLES, 0, 36);

		Window::handleEvents();
	}

	Utils::deleteVBO(cubeVBO);
	Utils::deleteVBO(icoVBO);
	Utils::deleteVAO(cubeVAO);
	Utils::deleteVAO(icoVAO);
	Utils::deleteVAO(lightVAO);
}

void hollow::Renderer::shutDown() {
	Logger::log(INFO, "Shutting down...\n");
	Window::destroy();
}
