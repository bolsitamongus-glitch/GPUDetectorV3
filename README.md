# GPUDetectorV3

Mod nativo de diagnóstico OpenGL ES para GTA San Andreas Android.

## Objetivo de esta primera fase

- Compilar una biblioteca ARM32 `armeabi-v7a`.
- Cargar como mod AML y limitarse al paquete `com.rockstargames.gtasa`.
- Consultar datos OpenGL ES desde el hook de `eglSwapBuffers`, cuando existe un contexto EGL actual.
- Registrar fabricante, renderer, versión OpenGL ES/GLSL, límites de texturas, renderbuffer, unidades de textura, atributos y precisión de fragment shader.
- Comprobar extensiones relacionadas con profundidad, ETC1, ASTC, S3TC, PVRTC y formatos de color.
- Calcular FPS aproximados en intervalos de cinco segundos.
- Guardar el diagnóstico en `gpudetector.log` dentro del directorio de archivos de Android del juego y también en Logcat.

## Estado de funciones

Esta fase registra el diagnóstico; **todavía no dibuja el HUD en una esquina de la pantalla**. El HUD se añadirá después de verificar la carga del mod y la captura OpenGL en el dispositivo, para no introducir una capa gráfica que pueda provocar cierres antes de confirmar el hook.

El código no modifica shaders, texturas, timecyc, colorcycle ni ajustes gráficos del juego.

## Estructura

- `.github/workflows/build.yml`: compilación automática con GitHub Actions.
- `jni/Application.mk`: configuración NDK ARM32.
- `jni/Android.mk`: bibliotecas y compilación nativa.
- `jni/main.cpp`: registro de capacidades OpenGL ES y FPS.

Los encabezados AML se descargan durante la compilación desde el repositorio oficial de AndroidModLoader.

## Compilación

Cada push a `main` inicia GitHub Actions. También se puede ejecutar manualmente desde **Actions → Build GPUDetectorV3 → Run workflow**.

El artefacto esperado se llama `GPUDetectorV3-ARM32` e incluye `libGPUDetectorV3.so`.

Una compilación correcta confirma que el NDK generó el ELF ARM32; no demuestra por sí sola que AML lo cargue o que el hook funcione dentro del juego. Eso requiere una prueba real en el dispositivo.

## Requisitos previstos

- GTA San Andreas Android, paquete `com.rockstargames.gtasa`.
- AndroidModLoader 1.4.0 o superior.
- ABI `armeabi-v7a`.
- OpenGL ES 2.0 o superior.

## Referencias

- [AndroidModLoader](https://github.com/RusJJ/AndroidModLoader)
- [Documentación AML](https://github.com/RusJJ/AndroidModLoader/blob/main/docs/DOCUMENTATION_EN.MD)
