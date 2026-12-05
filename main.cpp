#include "lib\window.h"
#include "lib\render.h"

int main(){
  openWindow(winWIDTH, winHEIGHT, "XTracer");
  setTargetFPS(0);
  lockCursor();
  setFullscreen(1);
  worldSpheres.push_back({{ -3, 0, 5}, {255, 128, 64}, 1.0f, 1.0f, 0.0f});
  worldSpheres.push_back({{ 0, 0, 5}, {128, 255, 64}, 1.0f, 1.0f, 0.0f});
  worldSpheres.push_back({{ 3, 0, 5}, {64, 128, 255}, 1.0f, 1.0f, 0.0f});
  worldSpheres.push_back({{ 0, 8, 5}, {255, 255, 255}, 3.0f, 1.f, 5.f});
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