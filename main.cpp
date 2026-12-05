#include "lib\window.h"
#include "lib\render.h"

int main(){
  openWindow(winWIDTH, winHEIGHT, "XTracer");
  setTargetFPS(0);
  lockCursor();
  setFullscreen(1);
  // small spheres (radius 0.25, resting on the floor)
  addSphere({{-1.5f, -0.75f, 3}, {255, 255, 255}, 0.25f, 0.0f, 0.0f}); // mirror
  addSphere({{ 1.5f, -0.75f, 3}, {255, 40, 40},   0.25f, 0.3f, 0.0f}); // glossy red
  addSphere({{ 0.0f, -0.75f, 3}, {160, 64, 255},  0.25f, 1.0f, 0.0f}); // matte purple

  // tiny spheres (radius 0.1)
  addSphere({{-2, -0.9f, 2}, {255, 64, 64},  0.1f, 1.0f, 0.0f});
  addSphere({{-1, -0.9f, 2}, {255, 200, 64}, 0.1f, 1.0f, 0.0f});
  addSphere({{ 0, -0.9f, 2}, {64, 255, 64},  0.1f, 1.0f, 0.0f});
  addSphere({{ 1, -0.9f, 2}, {64, 255, 255}, 0.1f, 1.0f, 0.0f});
  addSphere({{ 2, -0.9f, 2}, {128, 64, 255}, 0.1f, 1.0f, 0.0f});

  // big spheres
  addSphere({{-7, 1.5f, 12}, {200, 200, 200}, 2.5f, 0.0f, 0.0f}); // mirror
  addSphere({{ 7, 1.5f, 12}, {255, 220, 64},  2.5f, 1.0f, 0.0f}); // matte yellow
  addSphere({{ 0, 5,    28}, {30, 50, 140},   6.0f, 0.5f, 0.0f}); // background giant

  // small bright light (noise test)
  addSphere({{-1.5f, 1.5f, 3}, {255, 150, 50}, 0.4f, 1.0f, 40.0f});
  float ft = 0.49;
  while(windowOpen()){
    float dt = getDeltaTime();
    ft += dt;
    if(ft >= 0.5){
      ft = 0;
      setWindowTitle("XTracer | FPS: " + to_string((int)floor(getFPS())));
    }
    UpdateCamera(dt);
    render();
    drawScreen();
    framesRendered++;
  }
  closeWindow();
  return 0;
}