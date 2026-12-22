#pragma once
#include <glm/vec3.hpp>
#include <glm/mat4x4.hpp>

namespace Math
{
/*
     * OC — The vector from the camera to the center of the sphere.
     * Tca — The distance along the ray from the point closest to the center. Negative → sphere behind → misses.
     * D2 - is the square of the perpendicular distance from the center of the sphere to the ray.
     * If R² is greater, the ray passed on the outside → it missed.
     * Thc — the half-length of the ray segment inside the sphere; Tca − Thc = the distance to the point where the ray enters the sphere.
     */
bool RayHitsSphere(const glm::vec3& InO, const glm::vec3& InD, const glm::vec3& InC, float InR, float& OutT);
bool RayHitsPlane(
	const glm::vec3& InO,
	const glm::vec3& InD,
	const glm::vec3& InPlanePoint,
	const glm::vec3& InPlaneNormal,
	glm::vec3& OutHit);

glm::vec3 ScreenToWorldRay(
	double InMouseX,
	double InMouseY,
	int32_t InWidth,
	int32_t InHeight,
	const glm::mat4& InProj,
	const glm::mat4& InView);
} // namespace Math
