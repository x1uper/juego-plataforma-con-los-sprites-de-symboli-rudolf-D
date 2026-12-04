# GBA Platformer (Prueba)

Juego de plataformas simple para Game Boy Advance.

## Controles
- **D-Pad** : Mover izquierda / derecha
- **A** : Saltar

## Características
- Gravedad y colisión básica con tiles
- Cámara que sigue al jugador
- Nivel de prueba con plataformas
- Sprite placeholder del personaje (fácil de reemplazar)

## Compilar

Necesitas **devkitARM** + **libgba**:

```bash
make
```

O con el workflow de GitHub Actions (ya configurado) se genera el `.gba` automáticamente en Releases.

## Estructura
```
src/main.c     → código del juego
Makefile       → compilación
.github/workflows/build.yml → CI que compila y sube a Releases
```

## Notas
Los sprites actuales son placeholders dibujados en Mode 3 (bitmap).  
Más adelante se pueden cambiar a tiles + OBJ reales para mejor rendimiento y animaciones.
