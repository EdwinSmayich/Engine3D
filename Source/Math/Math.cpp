#include "Math.h"
#include "glm/gtc/quaternion.hpp"

namespace Math
{
bool RayHitsSphere(const glm::vec3& InO, const glm::vec3& InD, const glm::vec3& InC, float InR, float& OutT)
{
	const glm::vec3 Oc = InC - InO;      // from the camera to the center of the sphere
	const float Tca = glm::dot(Oc, InD); // projection of OC onto the ray (where the closest approach occurs)
	if (Tca < 0.0f)
	{
		return false; // sphere BEHIND the ray — misses
	}

	const float D2 = glm::dot(Oc, Oc) - Tca * Tca; // square of the distance from the center to the ray line
	const float R2 = InR * InR;
	if (D2 > R2)
	{
		return false; // the ray passes BY the sphere
	}

	const float Thc = glm::sqrt(R2 - D2); // half of the chord inside the sphere
	OutT = Tca - Thc;                     // distance to the NEAREST entry point
	return true;
}

bool RayHitsPlane(
	const glm::vec3& InO,
	const glm::vec3& InD,
	const glm::vec3& InPlanePoint,
	const glm::vec3& InPlaneNormal,
	glm::vec3& OutHit)
{
	const float Denom = glm::dot(InD, InPlaneNormal);
	if (glm::abs(Denom) < 1e-6f)
	{
		return false; // If a ray is parallel to a plane, it will not intersect it.
	}

	const float T = glm::dot(InPlanePoint - InO, InPlaneNormal) / Denom;
	if (T < 0.0f)
	{
		return false; // the plane behind the camera
	}

	OutHit = InO + T * InD; // point of impact
	return true;
}

glm::vec3 ScreenToWorldRay(
	double InMouseX,
	double InMouseY,
	int32_t InWidth,
	int32_t InHeight,
	const glm::mat4& InProj,
	const glm::mat4& InView)
{
	const float X = (2.0f * static_cast<float>(InMouseX)) / static_cast<float>(InWidth) - 1.0f;
	const float Y = 1.0f - (2.0f * static_cast<float>(InMouseY)) / static_cast<float>(InHeight);

	const glm::vec4 RayClip = glm::vec4(X, Y, -1.0f, 1.0f);
	glm::vec4 RayView = glm::inverse(InProj) * RayClip;
	RayView = glm::vec4(RayView.x, RayView.y, -1.0f, 0.0f);

	const glm::vec3 RayWorld = glm::normalize(glm::vec3(glm::inverse(InView) * RayView));

	return RayWorld;
}
} // namespace Math
