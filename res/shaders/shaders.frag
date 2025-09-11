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

// Orbe principal - tonalidad ATMOSFÉRICA con NIEBLA
uniform vec3 orb1Pos = vec3(0.5, 1.0, 0.0);          // Posición del orbe 1
uniform vec3 orb1Color = vec3(1.0, 0.95, 0.8);        // Cálido amarillento del archivo
uniform float orb1Radius = 120.0;     // Radio extendido para más niebla

// Orbe secundario - luz ATMOSFÉRICA azulada
uniform vec3 orb2Pos = vec3(250, 2, 0);          // Posición del orbe 2  
uniform vec3 orb2Color = vec3(0.8, 0.9, 1.0);         // Azul claro del archivo
uniform float orb2Radius = 100.0;     // Radio extendido para más niebla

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
    return 0.05 * texColor; // BAJA LUZ - casi sin iluminación ambiental
}

vec3 calcOrbLight(vec3 fragPos) {
    float dist1 = length(fragPos - orb1Pos);
    float factor1 = clamp(0.3 - (dist1 / orb1Radius), 0.0, 0.3); // Luz suave y difusa
    vec3 light1 = orb1Color * factor1 * 0.8; // Intensidad reducida para atmósfera
    
    float dist2 = length(fragPos - orb2Pos);
    float factor2 = clamp(0.3 - (dist2 / orb2Radius), 0.0, 0.3); // Luz suave y difusa
    vec3 light2 = orb2Color * factor2 * 0.8; // Intensidad reducida para atmósfera
    
    return light1 + light2;
}

vec3 calcPlayerHalo(vec3 fragPos) {
    // SOMBRA DEL JUGADOR REMOVIDA - solo un glow muy sutil
    float dist = length(fragPos - playerPos);
    float factor = clamp(1.0 - (dist / playerGlowRadius), 0.0, 1.0);
    return vec3(1.0, 0.2, 0.2) * factor * 0.1; // Glow mínimo, casi invisible
}

vec3 retroTone(vec3 color) {
    // TONALIDAD ATMOSFÉRICA - colores del archivo con ajustes
    color.r *= 0.7;  // Rojo del archivo
    color.g *= 0.9;  // Verde del archivo  
    color.b *= 0.7;  // Azul del archivo
    
    // Tinte cálido y neblinoso
    color += vec3(0.02, 0.015, 0.01) * (color.r + color.g + color.b) / 3.0;
    
    // Contraste suave para atmósfera neblinosa
    color = pow(color, vec3(0.9)); // Gamma reducido = más suave
    
    return color;
}

// Efecto scanlines
float applyScanlines(float y) {
    float scan = sin(y * screenResolutionY * 3.14159 * 0.5);
    return mix(1.0, 0.7, scanlineStrength * (0.5 + 0.5 * scan));
}

// Efecto esquinas redondeadas (vignette TERRORÍFICO)
float applyVignette(vec2 uv) {
    float dist = distance(uv, vec2(0.5, 0.5));
    float vign = smoothstep(0.4, 0.9, dist); // Vignette más agresivo
    return mix(1.0, 1.0 - vignetteStrength * vign * 1.5, vignetteStrength);
}

// Efecto parpadeo/flicker TERRORÍFICO
float applyFlicker(vec2 uv) {
    float flicker = 0.85 + 0.15 * sin(time * 12.0 + uv.x * 30.0 + uv.y * 25.0);
    float randomFlicker = 0.7 + 0.3 * fract(sin(time * 3.7) * 43758.5453);
    return mix(1.0, flicker * randomFlicker, flickerStrength * 1.8);
}

// Efecto ruido/grano INTENSO TERRORÍFICO
float applyNoise(vec2 uv) {
    float n = fract(sin(dot(uv * time, vec2(12.9898,78.233))) * 43758.5453);
    float n2 = fract(sin(dot(uv.yx * time * 1.3, vec2(38.1234,67.891))) * 23421.631);
    float combinedNoise = (n + n2) * 0.5;
    return mix(1.0, 0.5 + 0.5 * combinedNoise, noiseStrength * 1.5);
}

// Efecto oscurecimiento EXTREMO - HORROR RETRO
float applyHorrorVignette(vec2 uv) {
    float dist = distance(uv, vec2(0.5, 0.5));
    float vign = smoothstep(0.3, 0.8, dist); // Más agresivo
    
    // Oscurecimiento asimérico para más terror
    float asymmetric = sin(uv.x * 3.14159) * cos(uv.y * 3.14159) * 0.1;
    vign += asymmetric;
    
    return 1.0 - 0.7 * vign; // MÁS oscurecimiento
}

void main()
{
    vec4 texColor = texture(textureSampler, TexCoords);

    if (texColor.a < 0.1)
        discard;

    vec3 color = calcAmbient(texColor.rgb);
    color += calcOrbLight(FragPos);
    color += calcPlayerHalo(FragPos);

    // NIEBLA ATMOSFÉRICA DENSA - como el archivo pero más intensa
    float playerDist = length(FragPos - playerPos);
    float globalFogFactor = clamp(playerDist / 20.0, 0.0, 0.9); // Niebla densa pero suave
    
    // Niebla de orbes - más sutil y atmosférica
    float distOrb1 = length(FragPos - orb1Pos);
    float fogFactor1 = clamp((orb1Radius - distOrb1) / orb1Radius, 0.0, 0.6); // Más suave
    float distOrb2 = length(FragPos - orb2Pos);
    float fogFactor2 = clamp((orb2Radius - distOrb2) / orb2Radius, 0.0, 0.6); // Más suave
    float orbClearFactor = max(fogFactor1, fogFactor2);
    
    // Niebla volumétrica - efecto como el archivo
    float finalFogFactor = mix(0.8, globalFogFactor, orbClearFactor); // Niebla base alta
    color = mix(fogColor, color, orbClearFactor * 0.8); // Mezcla atmosférica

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
