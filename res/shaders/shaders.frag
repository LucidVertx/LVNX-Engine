#version 330 core

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;

out vec4 FragColor;

uniform sampler2D textureSampler;

// =============================
// Iluminación y niebla
// =============================
uniform vec3 fogColor = vec3(0.02, 0.02, 0.02); // Niebla casi negra

// Orbe principal
uniform vec3 orb1Pos = vec3(0.5, 1.0, 0.0);
uniform vec3 orb1Color = vec3(1.0, 0.9, 0.65);   // Amarillo cálido
uniform float orb1Radius = 90.0;

// Halo del jugador (rojo y débil)
uniform vec3 playerPos;
uniform float playerGlowRadius;

// CRT
uniform float screenResolutionX;
uniform float screenResolutionY;
uniform float scanlineStrength;
uniform float vignetteStrength;

// Extra
uniform float time;
uniform float flickerStrength;
uniform float noiseStrength;

// =============================
// Funciones de iluminación
// =============================
vec3 calcAmbient(vec3 texColor) {
    return 0.18 * texColor; // Más oscuro para resaltar luces
}

vec3 calcOrbLight(vec3 fragPos) {
    float d1 = length(fragPos - orb1Pos);
    float f1 = clamp(0.7 - (d1 / orb1Radius), 0.0, 0.7);
    return orb1Color * f1 * 0.6; // SUAVIZADA - era 1.1, ahora 0.6
}

vec3 calcPlayerHalo(vec3 fragPos) {
    float d = length(fragPos - playerPos);
    float factor = clamp(1.0 - (d / playerGlowRadius), 0.0, 1.0);
    float falloff = factor * factor;
    // 🔴 Halo rojo débil
    return vec3(1.0, 0.1, 0.1) * falloff * 0.35;
}

vec3 retroTone(vec3 color) {
    color.r *= 0.85;
    color.g *= 0.95;
    color.b *= 0.75;

    float avg = (color.r + color.g + color.b) / 3.0;
    color += vec3(0.02, 0.015, 0.005) * avg;

    return clamp(pow(color, vec3(0.95)), 0.0, 1.0);
}

// =============================
// Efectos CRT
// =============================
float applyScanlines(float y) {
    float freq = screenResolutionY > 0.0 ? (screenResolutionY * 0.6) : 360.0;
    float s = sin(y * freq * 3.14159);
    return mix(1.0, 0.75, scanlineStrength * (0.5 + 0.5 * s));
}

float applyVignette(vec2 uv) {
    float d = distance(uv, vec2(0.5));
    float vign = smoothstep(0.55, 0.95, d);
    return mix(1.0, 1.0 - vignetteStrength * vign, vignetteStrength);
}

float applyFlicker(vec2 uv) {
    float base = 0.96 + 0.04 * sin(time * 7.0 + uv.x * 15.0);
    float rnd = 0.9 + 0.1 * fract(sin(time * 6.2) * 43758.5453);
    return mix(1.0, base * rnd, flickerStrength);
}

float applyNoise(vec2 uv) {
    float n = fract(sin(dot(uv * time * 0.9, vec2(12.9898,78.233))) * 43758.5453);
    return mix(1.0, 0.7 + 0.3 * n, noiseStrength);
}

float applyEdgeDark(vec2 uv) {
    float d = distance(uv, vec2(0.5));
    float e = smoothstep(0.4, 0.9, d);
    return 1.0 - 0.6 * e * vignetteStrength;
}

// =============================
// Main
// =============================
void main()
{
    vec4 texColor = texture(textureSampler, TexCoords);
    if (texColor.a < 0.1)
        discard;

    vec3 color = calcAmbient(texColor.rgb);
    color += calcOrbLight(FragPos);
    color += calcPlayerHalo(FragPos);

    // NIEBLA más negra y densa
    float distOrb1 = length(FragPos - orb1Pos);
    float playerDist = length(FragPos - playerPos);
    float orbClear = 1.0 - smoothstep(0.0, orb1Radius, distOrb1);
    float haloClear = 1.0 - smoothstep(0.0, playerGlowRadius, playerDist);
    float lightVis = max(orbClear, haloClear);
    float visibility = clamp(0.2 + 0.8 * lightVis, 0.2, 0.95);
    color = mix(fogColor, color, visibility);

    color = retroTone(color);

    vec2 uv = gl_FragCoord.xy / vec2(screenResolutionX, screenResolutionY);
    color *= applyScanlines(uv.y);
    color *= applyVignette(uv);
    color *= applyFlicker(uv);
    color *= applyNoise(uv);
    color *= applyEdgeDark(uv);

    FragColor = vec4(color, texColor.a);
}