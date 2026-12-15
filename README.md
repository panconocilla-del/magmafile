# MAGMA DRIVE — saturador one-knob con volcán pixelado

Un solo knob (DRIVE). Más saturación = más erupción: lava, bombas volcánicas,
cielo rojo, temblor de pantalla, y los árboles y casas de la aldea se queman.
El volcán también reacciona al nivel real del audio.

## Compilar en la nube (sin instalar nada)
1. Crea un repositorio vacío en GitHub y sube TODO el contenido de esta carpeta
   (incluida la carpeta oculta `.github`).
2. Ve a la pestaña **Actions** → espera a que termine "Build Magma Drive".
3. Dentro de la ejecución, descarga **MagmaDrive-Windows** y/o **MagmaDrive-macOS**.

## Instalar
- Windows: copia `Magma Drive.vst3` a `C:\Program Files\Common Files\VST3`
- macOS: copia `Magma Drive.vst3` a `/Library/Audio/Plug-Ins/VST3` (y el `.component` a `/Library/Audio/Plug-Ins/Components`).
  Al no estar firmado: `xattr -cr "/Library/Audio/Plug-Ins/VST3/Magma Drive.vst3"`
- Reescanea plugins en tu DAW. También se genera una versión Standalone para probar.

## Compilar en local
    cmake -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build --config Release

## DSP
Entrada x gain(1+3d) → clip ±1 → tanh(k·x)/tanh(k), k = 1+60d²+4d, con oversampling 4x
y compensación de volumen. Con drive = 0 la señal pasa limpia.
