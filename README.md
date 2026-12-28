# VxLive – Vocal Performance Suite

**Estado:** prototipo técnico funcional inicial (0.1.0), no es todavía una suite terminada ni un instalador listo para actuaciones.

## Incluido en esta entrega
- Aplicación Windows Standalone basada en JUCE 8 y CMake.
- Motor de audio de entrada/salida con monitorización directa procesada.
- Selección de dispositivo, entradas, salidas y configuración desde el selector JUCE.
- Procesamiento DSP real inicial: ganancia de entrada/salida, compresor, EQ shelving de graves/agudos, reverb, delay y gate básico.
- Controles gráficos conectados a parámetros atómicos.
- Atajos iniciales F2 reverb, F3 delay, F5 compresor, F6 gate y F7 EQ.

## Requisitos
- Windows 10/11 64-bit.
- Visual Studio 2022 con carga de trabajo **Desktop development with C++**.
- CMake 3.22 o superior.
- Conexión a Internet en la primera configuración para descargar JUCE 8.0.6, o JUCE instalado localmente.

## Compilar en Windows
Desde una terminal en la carpeta del proyecto:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

El ejecutable se genera dentro de `build/VxLive_artefacts/Release/` (la ruta exacta puede variar según CMake/JUCE).

## Configurar la Depusheng MD22
1. Conecta y enciende la interfaz antes de abrir VxLive.
2. Pulsa **AUDIO SETUP**.
3. En Windows, selecciona el controlador ASIO del fabricante si está instalado. Si no aparece, prueba WASAPI.
4. Selecciona la entrada del micrófono y la salida conectada a tus audífonos/monitores.
5. Comienza con buffer de 128 o 256 samples. Si hay cortes, sube a 512; si la latencia es alta, prueba bajar gradualmente.
6. Activa la monitorización de entrada en VxLive y evita monitorizar simultáneamente desde otra aplicación para prevenir eco/doble señal.

## Limitaciones conocidas
- No se incluye aún corrección de afinación automática / pitch shifting. No se debe confundir con un Auto-Tune terminado.
- No se incluyen aún reproductor, biblioteca de samples, escenas/presets persistentes, mezclador multibus, MIDI Learn, administrador de atajos, harmonizer ni efectos DJ.
- El control F10 todavía no silencia el micrófono; informa que la función está pendiente.
- Esta versión inicial no ha sido compilada ni validada en una máquina Windows dentro de este entorno. Se entrega el proyecto fuente para compilar y verificar.
- Antes de usar en directo se requiere prueba de latencia, estabilidad, feedback y niveles con el equipo real.

Consulta `Docs/ESTADO.md` para el plan y el progreso exacto.
