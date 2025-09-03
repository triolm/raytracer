# Raytracer

## Compiling & Running
Compile with `make`

Run with `./bin`

## Editing the Scene
All components of the scene are configured in `main.cpp`. The scene contains lights which are instances of child classes of `Light`, and shapes which are instances of child classes of `Shape`.

The FOV and resolution are controlled with the `cam.render` method.
