#pragma once
#include <glm/glm.hpp>

class Material {
public:
	Material() = default;

	Material(const glm::vec3 albedo) :
		m_albedo{ albedo }
	{}

	virtual ~Material() = default;

	const glm::vec3& GetAlbedo() const { return m_albedo; }
	virtual bool Scatter(const struct Ray& incident, const struct HitRecord& hit, glm::vec3& attenuation, struct Ray& scattered) const = 0;
	
	virtual glm::vec3 GetEmission() const { return glm::vec3{ 0,0,0 }; }

	static float Reflectance(float cosine, float refractionRatio);

protected:
	glm::vec3 m_albedo{ 0,0,0 };
};

class Lambertian : public Material {
public:
	Lambertian(const glm::vec3& albedo) :
		Material{ albedo }
	{}

	bool Scatter(const struct Ray& indident, const struct HitRecord& hit, glm::vec3& attenuation, struct Ray& scattered) const override;

};

class Metal : public Material {
public:
	Metal(const glm::vec3& albedo, float fuzz) :
		Material{ albedo },
		m_fuzz{ glm::clamp(fuzz, 0.0f, 1.0f) }
	{}

	bool Scatter(const struct Ray& incident, const struct HitRecord& hit, glm::vec3& attenuation, struct Ray& scattered) const override;

private:
	float m_fuzz{ 0.0f };

};

class Dielectric : public Material {
public:
	Dielectric(const glm::vec3& albedo, float refractiveIndex) :
		Material{ albedo },
		m_refractiveIndex{refractiveIndex}
	{}

	bool Scatter(const struct Ray& incident, const struct HitRecord& hit, glm::vec3& attenuation, struct Ray& scattered) const override;

private:
	float m_refractiveIndex{ 1.0f };
};

class Emissive : public Material {
public:
	Emissive(const glm::vec3& albedo, float intensity = 1) :
		Material{ albedo },
		m_intensity{ intensity }
	{
	}

	// ray that hits emissive material isn't scattered (gets absorbed)
	bool Scatter(const Ray& incident, const HitRecord& hit,
		glm::vec3& attenuation, Ray& scattered) const override
	{
		return false;
	}

	glm::vec3 GetEmission() const override
	{
		return m_albedo * m_intensity;
	}

private:
	float m_intensity{ 1.0f };
};