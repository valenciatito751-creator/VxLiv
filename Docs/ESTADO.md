# Estado de desarrollo – VxLive 0.1.0

## Hecho en esta entrega
- [x] Estructura CMake/JUCE para aplicación Standalone Windows.
- [x] Ventana principal adaptable y diseño oscuro inicial.
- [x] Inicialización del dispositivo de audio con entrada y salida.
- [x] Panel de configuración de dispositivo JUCE.
- [x] Motor DSP inicial: ganancia, EQ shelving, compresor, gate, reverb y delay.
- [x] Parámetros UI enlazados a valores atómicos.
- [x] Indicador básico de nivel de entrada.
- [x] Atajos parciales para activar módulos.

## Pendiente (no afirmar terminado)
1. Compilar en Windows, corregir cualquier diferencia de API/compilador y probar MD22.
2. Auto-Tune real: detector de tono robusto, escala/nota objetivo, corrección con preservación de formantes y baja latencia.
3. EQ paramétrico completo con bandas configurables.
4. De-esser, saturación, limiter true-peak, expansor y doubler.
5. Chorus, flanger, tremolo, vibrato, harmonizer, octavador y efectos de voz especiales.
6. Reproductor WAV/MP3, playlist, crossfade y waveform.
7. Lanzador de samples WAV/MP3 con asignaciones de teclado/MIDI.
8. Mezclador de buses y envíos independientes.
9. Presets, escenas, guardado/carga JSON, autosave y backups.
10. MIDI device scan, MIDI Learn y mapeos persistentes.
11. Editor de atajos configurable; completar F1–F10 y combinaciones Ctrl.
12. Medición CPU/latencia, protección anti-clipping y pruebas de estrés.
13. Empaquetado instalador Windows, firma y manual de usuario.

## Cómo continuar sin reiniciar
- Mantener este repositorio/carpeta `VxLive` como raíz.
- No reemplazar los archivos base: ampliar `VocalEngine` y separar cada módulo en archivos propios cuando crezca.
- La interfaz debe controlar parámetros reales del motor; cualquier función no implementada debe aparecer deshabilitada o identificada como pendiente.
- Tras cada módulo: compilar Release y Debug, ejecutar pruebas DSP offline, luego prueba de audio real.

## Riesgos técnicos
- La ruta de audio y el comportamiento ASIO dependen del driver instalado de la interfaz.
- Los algoritmos de pitch correction y harmonizer requieren DSP especializado; no se resuelven con un simple control gráfico.
- Los cambios de parámetros de filtros deben hacerse sin destruir/reasignar objetos en el callback de audio; la versión inicial actualiza algunos coeficientes desde el callback y necesita endurecimiento antes de producción.
