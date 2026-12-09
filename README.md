# AUTOMIXER 0.3 — Smart Mix
Entrega final del código fuente, candidata a distribución. Basada en Alpha 9. No es un instalador ni una versión certificada.

## Compilación sin Terminal
Conservar los ejecutables 0.2 y Alpha 8. Crear un repositorio privado nuevo (por ejemplo automixer-final), subir el contenido de este ZIP, con Source, Tests y CMakeLists.txt en la raíz. Crear .github/workflows/build.yml si no se subió la carpeta oculta, pegando el contenido del archivo incluido. En Actions seleccionar Compilar AUTOMIXER 0.3, Run workflow, rama main. Descargar los dos artifacts cuando ambos trabajos terminen correctamente. En Mac descomprimir los ZIP y abrir AUTOMIXER.app; en Windows extraer AUTOMIXER.exe. No sustituir los respaldos.

## Uso
Importar archivos o carpeta, analizar biblioteca (obligatorio tras actualizar), seleccionar canción inicial y modo fijo, progresivo o libre, pulsar Iniciar AutoMix. Mantener Beat Sync OFF inicialmente. Los filtros se aplican a una nueva sesión. R/T/E/A indican ritmo, tempo, energía y anclaje. Sin candidatos compatibles la sesión termina; no se fuerza una mezcla. La caché conserva el nombre de Alpha 9 para evitar repetir análisis ya realizados con ese motor.

## Validación pendiente
Siete pruebas independientes en Linux; falta compilar esta entrega en Mac/Windows y validar audio real. Probar al menos diez transiciones de varios ritmos, estabilidad prolongada y biblioteca grande. Beat Sync experimental cambia tonalidad; Time Stretch sin cambio de tonalidad no incluido. No se garantiza precisión BPM ni compatibilidad musical. No se ha validado con 20,000 archivos reales. No se prioriza extracción de género. No hay firma ni notarización de Mac en el flujo. Revisar licencia AGPL/comercial de JUCE antes de distribuir a terceros. JUCE 8.0.6 y SQLite son las dependencias principales. Documentación histórica ALPHA*.md incluida.
