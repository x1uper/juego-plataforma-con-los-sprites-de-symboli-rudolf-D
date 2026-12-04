# GBA Platformer (prueba)

Juego de plataformas simple para Game Boy Advance.

## Controles
- **D-Pad**: Mover izquierda / derecha
- **A**: Saltar

## Características
- Física básica (gravedad + salto)
- Plataformas
- Personaje con animación simple de caminar
- Dibujado en Mode 3 (pixel a pixel) para máxima compatibilidad

## Compilar
Necesitas `arm-none-eabi-gcc`:

```bash
make
```

El archivo resultante estará en `build/platformer.gba`.

## Notas
- Los "sprites" actuales son rectángulos de colores (placeholders).
- Cuando se puedan generar imágenes de nuevo, se pueden reemplazar por sprites reales de 16x16 / 32x32.
- Estructura lista para expandir con tiles, más niveles, enemigos, etc.

Hecho como prueba para el repo.
