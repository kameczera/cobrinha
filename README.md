# Cobrinha

Jogo da cobrinha em C++20 com [raylib](https://www.raylib.com/). Em desenvolvimento inicial.

## Requisitos

- CMake 3.20 ou superior
- Compilador com suporte a C++20
- Git e acesso à internet na primeira compilação (o raylib 5.5 é baixado automaticamente)

No Fedora:

```bash
sudo dnf install gcc-c++ cmake git alsa-lib-devel mesa-libGL-devel libX11-devel libXrandr-devel libXi-devel libXcursor-devel libXinerama-devel libatomic
```

## Compilar e executar

```bash
cmake -S . -B build
cmake --build build -j
./build/game
```

## Controles

| Ação     | Teclas   |
|----------|----------|
| Mover    | Setas ou WASD |
| Sair     | Esc      |
