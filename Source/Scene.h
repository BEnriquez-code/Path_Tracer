#pragma once
#include "Object.h"
#include "Ray.h"
#include <glm/glm.hpp>
#include <vector>
#include <memory>

class Scene
{
public:
	Scene() = default;

	void Render(class Framebuffer& framebuffer, class Camera& camera);
	void AddObject(std::unique_ptr<Object> object);

private:
	glm::vec3 GetSkyColor(const Ray& ray) const;

private:
	std::vector<std::unique_ptr<Object>> m_objects;
	glm::vec3 m_skyTop{ 0.5f, 0.7f, 1.0f };
	glm::vec3 m_skyBottom{ 1.0f, 1.0f, 1.0f };
};