#version 330 core
// 光源体积光照：几何体就是光源影响范围的球，只有球体覆盖到的屏幕像素才会进来，
// 每个像素靠当前 G-Buffer 的数据算一次光照，最后用加法混合累加到光照缓冲上。
out vec4 FragColor;

uniform sampler2D gPosition;
uniform sampler2D gNormal;
uniform sampler2D gAlbedoSpec;

uniform vec2 screenSize;
uniform vec3 lightPosition;
uniform vec3 lightColor;
uniform vec3 viewPos;
uniform float intensity;
uniform float specularStrength;

void main()
{
    // 当前片段对应的屏幕坐标 -> 去 G-Buffer 里取这个像素真正的几何信息
    vec2 texCoords = gl_FragCoord.xy / screenSize;
    vec3 FragPos = texture(gPosition, texCoords).rgb;
    vec3 Normal = normalize(texture(gNormal, texCoords).rgb);
    vec4 albedoSpec = texture(gAlbedoSpec, texCoords);
    vec3 albedo = albedoSpec.rgb;

    vec3 lightDir = normalize(lightPosition - FragPos);
    float diff = max(dot(Normal, lightDir), 0.0);

    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 halfway = normalize(lightDir + viewDir);
    float spec = pow(max(dot(Normal, halfway), 0.0), 64.0) * albedoSpec.a * specularStrength;

    float distance = length(lightPosition - FragPos);
    float attenuation = 1.0 / (distance * distance);

    vec3 radiance = lightColor * attenuation * intensity;
    FragColor = vec4((albedo * diff + vec3(spec)) * radiance, 1.0);
}
