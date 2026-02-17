#include <iostream>
#include <GLFW/glfw3.h>
#include <vector>
#include <random>
#include <cmath>
#include "imgui/imgui.h"
#include "imgui/imgui_impl_glfw.h"
#include "imgui/imgui_impl_opengl2.h"

float screenHeight = 600.0f;
float screenWidth = 800.0f;

GLFWwindow* StartGLFW();
float GetDeltaTime();

struct Vec2 {
	float x, y;
};

struct Vec3 {
	float x, y, z;
};

Vec3 HSVtoRGB(float h, float s, float v);
Vec3 RandomVibrantColor();

class Ball {
public:
	Vec2 position;
	Vec2 velocity;
	Vec3 color;
	float radius;
	float mass;

	Ball(Vec2 position, Vec2 velocity, Vec3 color, float radius, float mass) {
		this->position = position;
		this->velocity = velocity;
		this->color = color;
		this->radius = radius;
		this->mass = mass;
	}

	void accelerate(float x, float y) {
		this->velocity.x += x;
		this->velocity.y += y;
	}

	void updatePos() {
		this->position.x += this->velocity.x;
		this->position.y += this->velocity.y;
	}

	void DrawCircle(int res = 100) {
		glColor3f(color.x, color.y, color.z);
		glBegin(GL_TRIANGLE_FAN);
		glVertex2d(position.x, position.y);
		for (int i = 0; i <= res; i++) {
			float angle = 2.0f * 3.141592653589 * (static_cast<float>(i) / res);
			float x = position.x + cos(angle) * radius;
			float y = position.y + sin(angle) * radius;
			glVertex2d(x, y);
		}
		glEnd();
	}
};

void ResolveCollision(Ball& a, Ball& b, float restitution);

int main() {
	GLFWwindow* window = StartGLFW();

	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO(); (void)io;
	ImGui::StyleColorsDark();
	ImGui_ImplGlfw_InitForOpenGL(window, true);
	ImGui_ImplOpenGL2_Init();

	std::vector<Ball> balls;
	
	bool spawnDebounce = false;

	std::vector<float> prevPosX;
	std::vector<float> prevPosY;
	double prevTime = 0.0;
	Ball* draggedBall = nullptr;

	static float defaultRadius = 25.0f;
	static float defaultMass = 1.0f;
	static float gravity = -9.81f;
	static float throwVelocity = -20.0f;
	static float defaultRestitution = 0.8f;
	static float defaultFriction = 0.99f;

	while (!glfwWindowShouldClose(window)) {
		float dt = GetDeltaTime();

		ImGui_ImplOpenGL2_NewFrame();
		ImGui_ImplGlfw_NewFrame();
		ImGui::NewFrame();

		glClear(GL_COLOR_BUFFER_BIT);

		ImGui::Begin("Settings");
		ImGui::SliderFloat("Radius", &defaultRadius, 5.0f, 100.0f);
		ImGui::SliderFloat("Mass", &defaultMass, 0.1f, 100.0f);
		ImGui::SliderFloat("Gravity", &gravity, -50.0f, 0.0f);
		ImGui::SliderFloat("Throw Velocity", &throwVelocity, -100.0f, 0.0f);
		ImGui::SliderFloat("Restitution", &defaultRestitution, 0.1f, 1.0f);
		ImGui::SliderFloat("Friction", &defaultFriction, 1.0f, 0.1f);
		if (ImGui::Button("Clear All")) {
			balls.clear();
			draggedBall = nullptr;
			prevPosX.clear();
			prevPosY.clear();
			prevTime = 0.0;
		}
		if (ImGui::Button("Reset Defaults")) {
			defaultRadius = 25.0f;
			defaultMass = 1.0f;
			gravity = -9.81f;
			throwVelocity = -20.0f;
			defaultRestitution = 0.8f;
			defaultFriction = 0.99f;
		}
		ImGui::End();

		double mx, my;
		glfwGetCursorPos(window, &mx, &my);
		my = screenHeight - my;

		for (auto& ball : balls) {
			if (draggedBall != &ball)
				ball.accelerate(0, gravity * dt);
			ball.updatePos();
			ball.DrawCircle();

			float dx = mx - ball.position.x;
			float dy = my - ball.position.y;
			float dist = dx * dx + dy * dy;

			if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS) {
				if (!draggedBall && dist <= ball.radius * ball.radius) {
					ball.velocity = { 0.0f, 0.0f };
					draggedBall = &ball;
				}
				if (draggedBall == &ball) {
					ball.position = { static_cast<float>(mx), static_cast<float>(my) };
					prevPosX.push_back(ball.position.x);
					prevPosY.push_back(ball.position.y);
					prevTime += dt;
				}
			}
			else {
				if (draggedBall == &ball) {
					ball.velocity.x = (prevPosX[prevPosX.size() - 1] - prevPosX[prevPosX.size() - 10]) / (prevTime - throwVelocity);
					ball.velocity.y = (prevPosY[prevPosY.size() - 1] - prevPosY[prevPosY.size() - 10]) / (prevTime - throwVelocity);
					prevPosX.clear();
					prevPosY.clear();
					prevTime = 0.0;
					draggedBall = nullptr;
				}
			}

			if (ball.position.y < ball.radius) {
				ball.position.y = ball.radius;
				if (std::abs(ball.velocity.y) < 0.35f)
					ball.velocity.y = 0.0f;
				else
					ball.velocity.y *= -defaultRestitution;
				ball.velocity.x *= defaultFriction;
			}
			if (ball.position.y > screenHeight - ball.radius) {
				ball.position.y = screenHeight - ball.radius;
				ball.velocity.y *= -defaultRestitution;
				ball.velocity.x *= defaultFriction;
			}
			if (ball.position.x < ball.radius) {
				ball.position.x = ball.radius;
				ball.velocity.x *= -defaultRestitution;
				ball.velocity.y *= defaultFriction;
			}
			if (ball.position.x > screenWidth - ball.radius) {
				ball.position.x = screenWidth - ball.radius;
				ball.velocity.x *= -defaultRestitution;
				ball.velocity.y *= defaultFriction;
			}
		}

		for (size_t i = 0; i < balls.size(); i++) {
			for (size_t j = i + 1; j < balls.size(); j++) {
				ResolveCollision(balls[i], balls[j], defaultRestitution);
			}
		}

		if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS && !spawnDebounce) {
			double mx, my;
			glfwGetCursorPos(window, &mx, &my);
			my = screenHeight - my;
			Vec3 randColor = RandomVibrantColor();

			balls.emplace_back(Vec2{ static_cast<float>(mx), static_cast<float>(my) }, Vec2{ 0.0f, 0.0f }, randColor, defaultRadius, defaultMass);
			spawnDebounce = true;
		}
		if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_RELEASE && spawnDebounce)
			spawnDebounce = false;
		
		glfwPollEvents();
		ImGui::Render();
		ImGui_ImplOpenGL2_RenderDrawData(ImGui::GetDrawData());
		glfwSwapBuffers(window);
	}
	ImGui_ImplOpenGL2_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();
	return 0;
}

GLFWwindow* StartGLFW() {
	if (!glfwInit()) {
		std::cerr << "Failed to initialize GLFW" << std::endl;
		return nullptr;
	}
	GLFWwindow* window = glfwCreateWindow(screenWidth, screenHeight, "ball_sim", nullptr, nullptr);
	if (!window) {
		std::cerr << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return nullptr;
	}
	glfwMakeContextCurrent(window);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(0, screenWidth, 0, screenHeight, -1, 1);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	return window;
}

float GetDeltaTime() {
	static double lastTime = glfwGetTime();
	double currentTime = glfwGetTime();
	float dt = static_cast<float>(currentTime - lastTime);
	lastTime = currentTime;
	return dt;
}

Vec3 HSVtoRGB(float h, float s, float v) {
	float c = v * s;
	float x = c * (1 - std::fabs(fmod(h / 60.0f, 2) - 1));
	float m = v - c;

	float r, g, b;
	if (h < 60) { r = c; g = x; b = 0; }
	else if (h < 120) { r = x; g = c; b = 0; }
	else if (h < 180) { r = 0; g = c; b = x; }
	else if (h < 240) { r = 0; g = x; b = c; }
	else if (h < 300) { r = x; g = 0; b = c; }
	else { r = c; g = 0; b = x; }

	return { r + m, g + m, b + m };
}

Vec3 RandomVibrantColor() {
	static std::mt19937 rng(std::random_device{}());
	static std::uniform_real_distribution<float> hueDist(0.0f, 360.0f);

	float h = hueDist(rng);
	float s = 1.0f;
	float v = 1.0f;
	return HSVtoRGB(h, s, v);
}

void ResolveCollision(Ball& a, Ball& b, float restitution) {
	float dx = b.position.x - a.position.x;
	float dy = b.position.y - a.position.y;
	float distSq = dx * dx + dy * dy;
	float minDist = a.radius + b.radius;

	if (distSq >= minDist * minDist) return;

	float dist = std::sqrt(distSq);
	if (dist < 1e-6f) {
		dist = 1e-6f;
		dx = minDist * 1e-3f;
		dy = 0.0f;
	}

	float nx = dx / dist;
	float ny = dy / dist;

	const float percent = 0.2f;
	const float slop = 0.01f;
	float penetration = minDist - dist;
	float correctionMag = std::max(penetration - slop, 0.0f) / (1.0f / a.mass + 1.0f / b.mass) * percent;

	a.position.x -= correctionMag * (1.0f / a.mass) * nx;
	a.position.y -= correctionMag * (1.0f / a.mass) * ny;
	b.position.x += correctionMag * (1.0f / b.mass) * nx;
	b.position.y += correctionMag * (1.0f / b.mass) * ny;

	float rvx = b.velocity.x - a.velocity.x;
	float rvy = b.velocity.y - a.velocity.y;

	float velAlongNormal = rvx * nx + rvy * ny;

	if (velAlongNormal > 0.0f) return;

	float j = -(1.0f + restitution) * velAlongNormal;
	j /= (1.0f / a.mass + 1.0f / b.mass);

	float impulseX = j * nx;
	float impulseY = j * ny;

	a.velocity.x -= impulseX / a.mass;
	a.velocity.y -= impulseY / a.mass;
	b.velocity.x += impulseX / b.mass;
	b.velocity.y += impulseY / b.mass;
}