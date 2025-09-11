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

// Orbe principal - tonalidad TERRORÍFICA
uniform vec3 orb1Pos = vec3(0.5, 1.0, 0.0);          // Posición del orbe 1
uniform vec3 orb1Color = vec3(0.3, 0.6, 0.2);         // Verde enfermizo siniestro
uniform float orb1Radius = 60.0;      // Radio reducido - más oscuridad

// Orbe secundario - luz TERRORÍFICA complementaria  
uniform vec3 orb2Pos = vec3(250, 2, 0);          // Posición del orbe 2
uniform vec3 orb2Color = vec3(0.2, 0.3, 0.7);         // Azul frío y siniestro
uniform float orb2Radius = 45.0;      // Radio reducido - más oscuridad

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
    return 0.08 * texColor; // MUCHO más oscuro - ambiente terrorífico
}

vec3 calcOrbLight(vec3 fragPos) {
    float dist1 = length(fragPos - orb1Pos);
    float factor1 = clamp(0.4 - (dist1 / orb1Radius), 0.0, 0.4); // Menos iluminación
    vec3 light1 = orb1Color * factor1 * 1.5; // Más intenso pero localizado
    
    float dist2 = length(fragPos - orb2Pos);
    float factor2 = clamp(0.4 - (dist2 / orb2Radius), 0.0, 0.4); // Menos iluminación  
    vec3 light2 = orb2Color * factor2 * 1.5; // Más intenso pero localizado
    
    return light1 + light2;
}

vec3 calcPlayerHalo(vec3 fragPos) {
    float dist = length(fragPos - playerPos);
    float factor = clamp(1.0 - (dist / playerGlowRadius), 0.0, 1.0);
    return vec3(0.4, 0.5, 0.8) * factor * 0.3; // Halo frío y tenue - terrorífico
}

vec3 retroTone(vec3 color) {
    // TONALIDAD TERRORÍFICA RETRO - frío y siniestro
    color.r *= 0.6;  // Rojo reducido drásticamente 
    color.g *= 0.8;  // Verde ligeramente reducido
    color.b *= 1.4;  // MÁS azul para frialdad terrorífica
    
    // Tinte FRÍO y siniestro
    color += vec3(0.01, 0.02, 0.08) * (color.r + color.g + color.b) / 3.0;
    
    // Contraste más dramático
    color = pow(color, vec3(1.3)); // Gamma más alto = más contraste
    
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

    // NIEBLA TERRORÍFICA - más densa y siniestra
    float playerDist = length(FragPos - playerPos);
    float globalFogFactor = clamp(playerDist / 15.0, 0.0, 0.95); // Niebla MÁS densa - 15 unidades
    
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
