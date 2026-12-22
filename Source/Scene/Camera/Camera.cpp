#include "Camera.h"
#include "Input/Input.h"

FCamera::FCamera(const glm::vec3& InPos)
	: MovementSpeed(Speed)
	, MouseSensitivity(Sensitivity)
	, Fov(Zoom)
{
	Transform.Position = InPos;
	Transform.UpdateRotationFromEuler();
}

void FCamera::Update(const FInput& InInput, const float InDeltaTime)
{
	ProcessKeyboard(InInput, InDeltaTime);
	if (!InInput.IsKeyDown(EKeyType::LeftAlt))
	{
		ProcessMouseMovement(InInput.GetMouseDelta().x, -InInput.GetMouseDelta().y);
	}
	ProcessMouseScroll(InInput.GetScrollDelta());
}

void FCamera::ResetToDefaults()
{
	*this = FCamera{};
}

glm::mat4 FCamera::GetViewMatrix() const
{
	return glm::inverse(Transform.GetMatrix());
}

glm::mat4 FCamera::GetProjectionMatrix(float InAspect) const
{
	return glm::perspective(glm::radians(Fov), InAspect, NearDistance, FarDistance);
}

void FCamera::ProcessKeyboard(const FInput& InInput, float InDeltaTime)
{
	glm::vec3 CameraPos = Transform.Position;
	const float Velocity = MovementSpeed * InDeltaTime;

	if (InInput.IsKeyDown(EKeyType::W))
	{
		CameraPos += Transform.GetFrontVector() * Velocity;
	}
	if (InInput.IsKeyDown(EKeyType::S))
	{
		CameraPos -= Transform.GetFrontVector() * Velocity;
	}
	if (InInput.IsKeyDown(EKeyType::E))
	{
		CameraPos += Transform.GetUpVector() * Velocity;
	}
	if (InInput.IsKeyDown(EKeyType::Q))
	{
		CameraPos -= Transform.GetUpVector() * Velocity;
	}
	if (InInput.IsKeyDown(EKeyType::D))
	{
		CameraPos += Transform.GetRightVector() * Velocity;
	}
	if (InInput.IsKeyDown(EKeyType::A))
	{
		CameraPos -= Transform.GetRightVector() * Velocity;
	}

	Transform.Position = CameraPos;
}

void FCamera::ProcessMouseMovement(float InOffsetX, float InOffsetY, bool bInConstrainPitch)
{
	InOffsetX *= MouseSensitivity;
	InOffsetY *= MouseSensitivity;

	Transform.RotationEuler.y -= InOffsetX;
	Transform.RotationEuler.x += InOffsetY;

	if (bInConstrainPitch)
	{
		Transform.RotationEuler.x = glm::min(Transform.RotationEuler.x, 89.0f);
		Transform.RotationEuler.x = glm::max(Transform.RotationEuler.x, -89.0f);
	}

	Transform.UpdateRotationFromEuler();
}

void FCamera::ProcessMouseScroll(float InOffsetY)
{
	Fov -= InOffsetY * ZoomSpeed;
	Fov = glm::clamp(Fov, 1.0f, 90.0f);
}
