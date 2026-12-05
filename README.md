# GBA Platformer - Oguri Cap

Juego de plataformas simple para Game Boy Advance con sprites de Oguri Cap.

## Controles
- **D-Pad**: Mover
- **A**: Saltar

## Estado actual
- Física básica (gravedad, salto, plataformas)
- Máquina de estados de animación: Idle / Run / Jump / Fall / Die
- Sprites de Oguri Cap preparados (hoja 224x128, frames 32x32)

Los sprites reales aún se dibujan como placeholders (rectángulos) porque el array completo de píxeles es grande. La lógica de animación ya está lista para cuando se integren los frames.

## Animaciones detectadas de la hoja
| Fila | Frames | Animación |
|------|--------|-----------|
| 0 | 0-6 | Run |
| 1 | 7-13 | Idle |
| 2 | 14-20 | Jump / Fall |
| 3 | 21-27 | Die |

## Compilar
El workflow de GitHub Actions compila automáticamente.
También puedes compilar localmente con `arm-none-eabi-gcc`.

## Próximos pasos
1. Integrar los datos de píxeles reales de los 32x32 frames
2. Cambiar a Mode 0 + sprites nativos de GBA (mejor rendimiento)
3. Añadir más animaciones cuando lleguen (golpe, etc.)
