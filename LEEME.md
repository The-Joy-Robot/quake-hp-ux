# Quake para HP-UX

*[Read in English](README.md)*

Un port de Quake 1.09 (código fuente GPL de id Software) a una estación de trabajo HP Visualize B2000 con HP-UX 11.00.

![Quake funcionando en la HP Visualize B2000](quake-hp-ux-demo.jpg)

[![Ver el video](https://img.youtube.com/vi/6L7tLV-bWwU/0.jpg)](https://www.youtube.com/watch?v=6L7tLV-bWwU)

## Máquina de prueba

| | |
|---|---|
| Máquina | HP Visualize B2000 |
| CPU | PA-RISC (big-endian) |
| Sistema operativo | HP-UX B.11.00 |
| Compilador | Compilador C de HP (`cc -Ae +O2`) |
| Gráficos | X11 con MIT-SHM |
| Sonido | Audio integrado, `/dev/audio` |

## Cambios

### `src/Makefile.hpux`
Basado en el Makefile de Solaris, porque Solaris también es un UNIX RISC big-endian y ya compila sin el ensamblador x86.
- Se quitó la sintaxis de GNU make y la detección de arquitectura.
- `gcc` se reemplazó por el compilador C de HP (`cc -Ae`, `+O2` para release).
- Las librerías X11 se toman de `/usr/lib/X11R6`.
- Se reemplazaron los archivos de Sun: `sys_sun` por `sys_hpux`, `vid_sunx` por el genérico `vid_x`, y `snd_sun` por `snd_hpux` junto con `snd_dma`, `snd_mix` y `snd_mem`.

### `src/sys_hpux.c`
Una copia de `sys_linux.c`, que soporta `-mem`, `-basedir` y `-nostdout` y restaura la terminal al salir.
- `FNDELAY` no existe en HP-UX, así que se reemplazó por la constante POSIX `O_NDELAY` (4 líneas).

### `src/snd_hpux.c`
Una copia de `snd_sun.c` con los cambios mínimos. Las líneas originales de Sun se mantienen como comentarios `/* SUN: */` y las nuevas están marcadas con `// HP-UX`.
- La cabecera `sys/audioio.h` se reemplazó por `sys/audio.h`.
- La estructura de Sun `audio_info_t` se reemplazó por la de HP-UX `struct audio_status`.
- Un `ioctl` por cada ajuste (formato de 16 bits, 11025 Hz, canales) en lugar de un solo `AUDIO_SETINFO`.
- Se agregó `AUDIO_SET_OUTPUT`, porque la salida de audio queda en "ninguna" después de cada reinicio.
- Nuevo contador `written`. Sun informa las muestras ya reproducidas, pero HP-UX solo informa los bytes que siguen esperando en la cola, así que reproducido = enviado - pendiente.
- El `writebuf` de `SNDDMA_Submit` se amplió de 1024 bytes a `BUFFER_SIZE` (8 KB), para que la tarjeta de sonido nunca se quede sin datos.
- `written` solo suma los bytes que `write` realmente aceptó, para que el contador nunca se adelante a la reproducción real.

### `src/snd_dma.c`
Una línea: se agregó `__hpux` a la condición de Sun, para que el juego use `SNDDMA_GetSamples` (total de muestras reproducidas) en lugar de contar las vueltas del buffer circular.

### `tool/tone.c`
Un pequeño programa de prueba que reproduce un pitido de onda cuadrada de 4 segundos en `/dev/audio`, usado para aprender la API de audio de HP-UX antes de tocar Quake.

## Compilar

En la máquina HP-UX:

```sh
cd src
make -f Makefile.hpux build_release
```

El binario se crea en `src/release/quake.sw`.

Para compilar la prueba de tono:

```sh
cd tool
cc -Ae -o tone tone.c
./tone
```

## Ejecutar

Quake busca los datos del juego en una carpeta `id1` (en minúsculas) junto al binario. Copia `shareware/ID1` ahí como `id1`, con `pak0.pak` también en minúsculas.

```sh
./quake.sw
./quake.sw -winsize 640 480 -mem 16
```

Opciones útiles:

| Opción | Descripción |
|---|---|
| `-winsize <ancho> <alto>` | Tamaño de la ventana, hasta 1280x1024 (por defecto 320x200) |
| `-mem <MB>` | Memoria para el juego (por defecto 8 MB), necesaria para ventanas más grandes |
| `-nosound` | Iniciar sin sonido |

Comandos de consola útiles (la consola se abre con `~`):

| Comando | Descripción |
|---|---|
| `_windowed_mouse 1` | Mantiene el mouse dentro de la ventana |
| `+mlook` | Mirar arriba y abajo con el mouse |
| `timedemo demo1` | Prueba de rendimiento, muestra los cuadros por segundo |

Si HP Aserver está reproduciendo un sonido, `/dev/audio` está ocupado y Quake inicia sin sonido.

## Licencia

El código fuente de Quake fue publicado por id Software bajo la Licencia Pública General de GNU v2.

## Contacto

**Jonathan Pablo Toledo Moya**
info@thejoyrobot.com
