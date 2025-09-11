#version 330 core

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;

out vec4 FragColor;

uniform sampler2D textureSampler;

// =============================
// Iluminación y niebla: parámetros editables
// =============================
uniform vec3 fogColor;         // Color de la niebla

// Orbe principal
uniform vec3 orb1Pos = vec3(0.5, 1.0, 0.0);          // Posición del orbe 1
uniform vec3 orb1Color = vec3(1.0, 0.95, 0.8);        // Color del orbe 1
uniform float orb1Radius = 90.0;      // Radio del orbe 1

// Orbe secundario
uniform vec3 orb2Pos = vec3(250, 2, 0);          // Posición del orbe 2
uniform vec3 orb2Color = vec3(0.8, 0.9, 1.0);        // Color del orbe 2
uniform float orb2Radius = 75.0;      // Radio del orbe 2

// Halo del jugador
uniform vec3 playerPos;        // Posición del jugador
uniform float playerGlowRadius;// Radio del halo del jugador

// Uniforms para efectos CRT
uniform float screenResolutionX; // Debe ser seteado desde Java
uniform float screenResolutionY; // 0.0 a 1.0
uniform float scanlineStrength; // 0.0 a 1.0
uniform float vignetteStrength; // 0.0 a 1.0

// Uniforms para efectos extra
uniform float time; // Debe ser seteado desde Java para animaciones
uniform float flickerStrength; // 0.0 a 1.0
uniform float noiseStrength; // 0.0 a 1.0

// =============================
// Funciones de iluminación
// =============================
vec3 calcAmbient(vec3 texColor) {
    return 0.25 * texColor;
}

vec3 calcOrbLight(vec3 fragPos) {
    float dist1 = length(fragPos - orb1Pos);
    float factor1 = clamp(0.6 - (dist1 / orb1Radius), 0.0, 0.6);
    vec3 light1 = orb1Color * factor1;
    float dist2 = length(fragPos - orb2Pos);
    float factor2 = clamp(0.6 - (dist2 / orb2Radius), 0.0, 0.6);
    vec3 light2 = orb2Color * factor2;
    return light1 + light2;
}

vec3 calcPlayerHalo(vec3 fragPos) {
    float dist = length(fragPos - playerPos);
    float factor = clamp(1.0 - (dist / playerGlowRadius), 0.0, 1.0);
    return vec3(1.0, 0.2, 0.2) * factor * 0.54;
}

vec3 retroTone(vec3 color) {
    color.r *= 0.7;
    color.g *= 0.9;
    color.b *= 0.7;
    return color;
}

// Efecto scanlines
float applyScanlines(float y) {
    float scan = sin(y * screenResolutionY * 3.14159 * 0.5);
    return mix(1.0, 0.7, scanlineStrength * (0.5 + 0.5 * scan));
}

// Efecto esquinas redondeadas (vignette tipo CRT)
float applyVignette(vec2 uv) {
    float dist = distance(uv, vec2(0.5, 0.5));
    float vign = smoothstep(0.7, 0.95, dist);
    return mix(1.0, 1.0 - vignetteStrength * vign, vignetteStrength);
}

// Efecto parpadeo/flicker
float applyFlicker(vec2 uv) {
    float flicker = 0.95 + 0.05 * sin(time * 8.0 + uv.x * 20.0);
    return mix(1.0, flicker, flickerStrength);
}

// Efecto ruido/grano
float applyNoise(vec2 uv) {
    float n = fract(sin(dot(uv * time, vec2(12.9898,78.233))) * 43758.5453);
    return mix(1.0, 0.7 + 0.3 * n, noiseStrength);
}

// Efecto oscurecimiento extra en bordes (terror)
float applyHorrorVignette(vec2 uv) {
    float dist = distance(uv, vec2(0.5, 0.5));
    float vign = smoothstep(0.5, 0.9, dist);
    return 1.0 - 0.5 * vign;
}

void main()
{
    vec4 texColor = texture(textureSampler, TexCoords);

    if (texColor.a < 0.1)
        discard;

    vec3 color = calcAmbient(texColor.rgb);
    color += calcOrbLight(FragPos);
    color += calcPlayerHalo(FragPos);

    // Niebla atmosférica arreglada - distancia global del jugador
    float playerDist = length(FragPos - playerPos);
    float globalFogFactor = clamp(playerDist / 25.0, 0.0, 0.8); // Niebla suave hasta 25 unidades
    
    // Niebla de orbes (áreas iluminadas)
    float distOrb1 = length(FragPos - orb1Pos);
    float fogFactor1 = clamp((orb1Radius - distOrb1) / orb1Radius, 0.0, 1.0);
    float distOrb2 = length(FragPos - orb2Pos);
    float fogFactor2 = clamp((orb2Radius - distOrb2) / orb2Radius, 0.0, 1.0);
    float orbClearFactor = max(fogFactor1, fogFactor2);
    
    // Combinar nieblas: menos niebla cerca de orbes, más lejos del jugador
    float finalFogFactor = globalFogFactor * (1.0 - orbClearFactor * 0.7);
    color = mix(color, fogColor, finalFogFactor);

    color = retroTone(color);

    // =============================
    // Efectos CRT: scanlines y esquinas redondeadas
    // =============================
    vec2 uv = gl_FragCoord.xy / vec2(screenResolutionX, screenResolutionY);
    color *= applyScanlines(uv.y);
    color *= applyVignette(uv);

    // =============================
    // Efectos de cámara antigua y terror
    // =============================
    color *= applyFlicker(uv);
    color *= applyNoise(uv);
    color *= applyHorrorVignette(uv);

    FragColor = vec4(color, texColor.a);
}
