#version 460 core
layout(binding = 0) uniform sampler2D uDiffuseMap;
layout(binding = 1) uniform sampler2D uSpecularMap;
layout(binding = 2) uniform sampler2D uEmissionMap;

struct Material
{
    vec3 DiffuseColor;
    vec3 SpecularColor;
    vec3 EmissionColor;
    float Shininess;
};

struct Light
{
    vec3 Position;
    vec3 Direction;
    vec3 Color;

    // Attenuation
    float Constant;
    float Linear;
    float Quadratic;

    float InnerCutoff;
    float OuterCutoff;

    // Direction / Point / Spot
    int LightingType;
};

#define MAX_LIGHTS 16
uniform Light uLights[MAX_LIGHTS];
uniform int uLightCount;
uniform float uAmbientStrength;

vec3 CalculateDirLight(Light InLight, vec3 InNorm, vec3 InFragPos, vec3 InViewDir);
vec3 CalculatePointLight(Light InLight, vec3 InNorm, vec3 InFragPos, vec3 InViewDir);
vec3 CalculateSpotLight(Light InLight, vec3 InNorm, vec3 InFragPos, vec3 InViewDir);

uniform vec3 uViewPos;
uniform Material uMaterial;

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;

out vec4 FragColor;

void main()
{
    vec3 Norm = normalize(Normal);
    vec3 ViewDir = normalize(uViewPos - FragPos);
    
                  // Ambient 
    vec3 Result = uAmbientStrength * texture(uDiffuseMap, TexCoords).rgb * uMaterial.DiffuseColor;
    
    for (int i = 0; i < uLightCount; ++i)
    {
        switch (uLights[i].LightingType)
        {
            case 0: // Direction light
                {
                    Result += CalculateDirLight(uLights[i], Norm, FragPos, ViewDir);
                    break;
                }
            case 1: // Point light
                {
                    Result += CalculatePointLight(uLights[i], Norm, FragPos, ViewDir);
                    break;
                }
            case 2: // Spot light
                {
                    Result += CalculateSpotLight(uLights[i], Norm, FragPos, ViewDir);
                    break;
                }
        }
    }
    
    // Emission
    Result += texture(uEmissionMap, TexCoords).rgb * uMaterial.EmissionColor;
    
    FragColor = vec4(Result, 1.0f);
}

vec3 CalculateDirLight(Light InLight, vec3 InNorm, vec3 InFragPos, vec3 InViewDir)
{
    // Diffuse
    vec3 LightDir = normalize(-InLight.Direction);
    float Diff = max(dot(InNorm, LightDir), 0.0f);
    vec3 Diffuse = InLight.Color * (Diff * texture(uDiffuseMap, TexCoords).rgb * uMaterial.DiffuseColor);

    // Specular and Shininess
    vec3 ReflectDir = reflect(-LightDir, InNorm);
    float Spec = pow(max(dot(InViewDir, ReflectDir), 0.0f), uMaterial.Shininess);
    vec3 Specular = InLight.Color * (Spec * texture(uSpecularMap, TexCoords).rgb * uMaterial.SpecularColor);

    // Return final color
    return (Diffuse + Specular);
}

vec3 CalculatePointLight(Light InLight, vec3 InNorm, vec3 InFragPos, vec3 InViewDir)
{
    // Diffuse
    vec3 LightDir = normalize(InLight.Position - InFragPos);
    float Diff = max(dot(InNorm, LightDir), 0.0f);
    vec3 Diffuse = InLight.Color * (Diff * texture(uDiffuseMap, TexCoords).rgb * uMaterial.DiffuseColor);

    // Specular and Shininess
    vec3 ReflectDir = reflect(-LightDir, InNorm);
    float Spec = pow(max(dot(InViewDir, ReflectDir), 0.0f), uMaterial.Shininess);
    vec3 Specular = InLight.Color * (Spec * texture(uSpecularMap, TexCoords).rgb * uMaterial.SpecularColor);

    // Attenuation
    float Distance = length(InLight.Position - InFragPos);
    float Attenuation = 1.0f /
    (InLight.Constant + InLight.Linear * Distance +
    InLight.Quadratic * (Distance * Distance));

    Diffuse *= Attenuation;
    Specular *= Attenuation;

    // Return final color
    return (Diffuse + Specular);
}

vec3 CalculateSpotLight(Light InLight, vec3 InNorm, vec3 InFragPos, vec3 InViewDir)
{
    // Diffuse
    vec3 LightDir = normalize(InLight.Position - InFragPos);
    float Diff = max(dot(InNorm, LightDir), 0.0f);
    vec3 Diffuse = InLight.Color * (Diff * texture(uDiffuseMap, TexCoords).rgb * uMaterial.DiffuseColor);

    // Specular and Shininess
    vec3 ReflectDir = reflect(-LightDir, InNorm);
    float Spec = pow(max(dot(InViewDir, ReflectDir), 0.0f), uMaterial.Shininess);
    vec3 Specular = InLight.Color * (Spec * texture(uSpecularMap, TexCoords).rgb * uMaterial.SpecularColor);

    // Attenuation
    float Distance = length(InLight.Position - InFragPos);
    float Attenuation = 1.0f /
    (InLight.Constant + InLight.Linear * Distance +
    InLight.Quadratic * (Distance * Distance));
    
    Diffuse *= Attenuation;
    Specular *= Attenuation;

    float Theta = dot(LightDir, normalize(-InLight.Direction));
    float Epsilon = InLight.InnerCutoff - InLight.OuterCutoff;
    float Intensity = clamp((Theta - InLight.OuterCutoff) / Epsilon, 0.0f, 1.0f);

    Diffuse *= Intensity;
    Specular *= Intensity;

    // Return final color
    return (Diffuse + Specular);
}