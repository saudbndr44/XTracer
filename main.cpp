#include "lib\window.h"
#include "structs.h"
#include <cmath>
using namespace std;

const int winWIDTH  = 1920/2;
const int winHEIGHT = 1080/2;
Camera cam = {{0, 0, 0}, 90, 0, 0};
int main(){
  openWindow(winWIDTH, winHEIGHT, "XTracer");
  setTargetFPS(0);
  float ft = 0.499999;
  while(windowOpen()){
    float dt = getDeltaTime();
    ft += dt;
    if(ft >= 0.5){
      ft = 0;
      setWindowTitle("XTracer | FPS: " + to_string((int)floor(getFPS())));
    }
    drawScreen();
  }
  closeWindow();
  return 0;
}