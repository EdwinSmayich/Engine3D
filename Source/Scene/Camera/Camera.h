#pragma once
#include "Math/Transform.h"

class FInput;

constexpr float Speed = 15.0f;
constexpr float Sensitivity = 0.1f;
constexpr float Zoom = 45.0f;
constexpr float ZoomSpeed = 5.0f;
constexpr float NearDistance = 0.1f;
constexpr float FarDistance = 200.0f;

// clang-format off
class FCamera
{
public:
    explicit FCamera(const glm::vec3& InPos = glm::vec3(0.0f, 0.0f, 20.0f));
    
	void Update(const FInput& InInput, float InDeltaTime);
    
    void SetSpeed       (float NewSpeed) { MovementSpeed = NewSpeed; }
    void SetSensitivity (float NewSens)  { MouseSensitivity = NewSens; }
    void SetFov         (float NewFov)   { Fov = NewFov; }
	
    void ResetToDefaults();
    
    [[nodiscard]] float             GetSpeed()       const { return MovementSpeed; }
    [[nodiscard]] float             GetSensitivity() const { return MouseSensitivity; }
    [[nodiscard]] float             GetFov()         const { return Fov; }
	
    [[nodiscard]] FTransform&       GetTransform()       { return Transform; }
    [[nodiscard]] const FTransform& GetTransform() const { return Transform; }
	
    [[nodiscard]] glm::mat4 GetViewMatrix()                     const;
    [[nodiscard]] glm::mat4 GetProjectionMatrix(float InAspect) const;
	
private:
	void ProcessKeyboard(const FInput& InInput, float InDeltaTime);
	void ProcessMouseMovement(float InOffsetX, float InOffsetY, bool bInConstrainPitch = true);
	void ProcessMouseScroll(float InOffsetY);
	
    // Camera attributes
    FTransform Transform;

    // Camera options
    float MovementSpeed;
    float MouseSensitivity;
    float Fov;
};
// clang-format on
