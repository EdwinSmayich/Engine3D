#include "Transform.h"

void FTransform::UpdateRotationFromEuler()
{
	const glm::quat QYaw = glm::angleAxis(glm::radians(RotationEuler.y), glm::vec3(0.0, 1.0f, 0.0f));
	const glm::quat QPitch = glm::angleAxis(glm::radians(RotationEuler.x), glm::vec3(1.0, 0.0f, 0.0f));
	const glm::quat QRoll = glm::angleAxis(glm::radians(RotationEuler.z), glm::vec3(0.0, 0.0f, 1.0f));

	Rotation = QYaw * QPitch * QRoll;
}

void FTransform::SetPitch(float NewPitch)
{
	RotationEuler.x = NewPitch;
	UpdateRotationFromEuler();
}

void FTransform::SetYaw(float NewYaw)
{
	RotationEuler.y = NewYaw;
	UpdateRotationFromEuler();
}

void FTransform::SetRoll(float NewRoll)
{
	RotationEuler.z = NewRoll;
	UpdateRotationFromEuler();
}

glm::mat4 FTransform::GetMatrix() const
{
	const glm::mat4 T = glm::translate(glm::mat4(1.0f), Position);
	const glm::mat4 R = glm::mat4_cast(Rotation);
	const glm::mat4 S = glm::scale(glm::mat4(1.0f), Scale);

	return T * R * S;
}
