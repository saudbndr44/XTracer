#include "lib\window.h"
#include "lib\structs.h"
#include <cmath>
#include <omp.h>
using namespace std;

const int winWIDTH  = 1920/1.5;
const int winHEIGHT = 1080/1.5;
float aspect = winWIDTH/(float)winHEIGHT;
Camera cam = {{0, 0, 0}, 110, 0, 0};
#define PI 3.141592654
float camTanHalf;
float sinH, cosH;
float sinV, cosV;
vector<Sphere> worldSpheres;
void trig(){
  camTanHalf = tanf(cam.fovX * (PI/180) * 0.5);
  sinH = sin(cam.camRight); cosH = cos(cam.camRight);
  sinV = sin(cam.camUp); cosV = cos(cam.camUp);
}

HitInfo raySphereIntersect(Ray r, Sphere sphere){
  vec3 oc = r.origin - sphere.center;
  float a = dot(r.dir, r.dir);
  float b = 2.0 * dot(oc, r.dir);
  float c = dot(oc,oc) - sphere.radius*sphere.radius;
  float discriminant = b*b - 4*a*c;
  if(discriminant < 0){
    return {false};
  }
  float sq = sqrt(discriminant);
  float t = (-b - sq) / (2.0*a);
  if(t < 0.001f) t = (-b + sq) / (2.0*a);
  if(t < 0.001f) return {false};
  vec3 hitPoint = r.origin + r.dir*t;
  vec3 normal = (hitPoint - sphere.center).normalize();
  return {true, t, sphere.color, normal, sphere.roughness, sphere.emmission};
}

HitInfo rayFloorIntersect(Ray r, float floorHeight){
  if(fabsf(r.dir.y) < 1e-6) return {false};
  float t = (floorHeight-r.origin.y) / r.dir.y;
  if(t < 0){
    return {false};
  }
  vec3 normal = floorHeight > 0 ? vec3{0, -1, 0} : vec3{0, 1, 0};
  vec3 hitPoint = r.origin + r.dir*t;
  vec3 color  = (int(floor(hitPoint.x) + floor(hitPoint.z)) & 1) ? vec3{255, 255, 255} : vec3{33, 33, 33};
  return {true, t, color, normal, 1.f, 0.f};
}

HitInfo castRay(Ray r){
  HitInfo closest = {false, 1e30f};
  for(Sphere s : worldSpheres){
    HitInfo h = raySphereIntersect(r, s);
    if(h.isHit && h.dist < closest.dist){
      closest = h;
    }
  }
  {
    HitInfo h = rayFloorIntersect(r, -1);
    if(h.isHit && h.dist < closest.dist){
      closest = h;
    }
  }
  return closest;
}

thread_local uint32_t rngState = 123456789u;
float rnd(){
  rngState ^= rngState << 13;
  rngState ^= rngState >> 17;
  rngState ^= rngState << 5;
  return (rngState >> 8) * (1.0f / 16777216.0f);
}

vec3 randomUnitVector(){
  while(true){
    vec3 p = {rnd()*2 - 1, rnd()*2 - 1, rnd()*2 - 1};
    float l2 = dot(p, p);
    if(l2 > 1e-6f && l2 <= 1) return p / sqrtf(l2);
  }
}

vec3 reflect(vec3 dir, vec3 normal, float roughness){
  vec3 mirror  = dir - normal * 2.0f * dot(dir, normal);
  vec3 diffuse = (normal + randomUnitVector()).normalize();
  return (mirror + (diffuse - mirror) * roughness).normalize();
}

vec3 trace(int x, int y){
  float dx = ((x / (float)winWIDTH) * 2 - 1) * camTanHalf;
  float dy = (1 - (y / (float)winHEIGHT) * 2) * camTanHalf / aspect;
  vec3 origin = cam.position, dir = vec3{dx, dy, 1}.normalize();
  vec3 light = {0, 0, 0};
  vec3 throughput = {1, 1, 1};
  int MaxBounces = 5;
  for(int i = 0; i < MaxBounces; i++){
    HitInfo info = castRay({origin, dir});
    if(!info.isHit){
      light += throughput * vec3{0.14f, 0.16f, 0.22f};
      break;
    }
    if(info.emmission > 0){
      throughput *= info.color/255.0f;
      light += throughput*info.emmission;
      break;
    }
    throughput *= info.color/255.0f;
    origin = origin + dir*info.dist + info.normal*0.001f;
    dir = reflect(dir, info.normal, info.roughness);
  }
  return light*255;
}

vector<vec3> accum(winWIDTH*winHEIGHT);
int framesRendered = 1;
int SPP = 2;
void render(){
  #pragma omp parallel for schedule(dynamic, 4)
  for(int y = 0; y < winHEIGHT; y++){
    for(int x = 0; x < winWIDTH; x++){
      vec3 color = {0, 0, 0};
      for(int i = 0; i < SPP; i++) color += trace(x, y);
      color /= SPP;
      int i = y*winWIDTH+x;
      accum[i] += color;
      vec3 avg = accum[i] / (float)framesRendered;
      putPixel(x, y, rgb(clampByte(avg.x), clampByte(avg.y), clampByte(avg.z)));
    } 
  }
}

struct Player{
  vec3 position;
  vec3 velocity;
};
Player p = {{0, 0, 0}, {0, 0, 0}};
float moveSpeed = 3.f;
void UpdateCamera(float dt){
  float forwardX = sinH;
  float forwardZ = cosH;
  float rightX =   cosH;
  float rightZ =  -sinH;
  vec3 wish = {0, 0, 0};
  if(isKeyDown('W')){
    wish.x += forwardX;
    wish.z += forwardZ;
  }
  if(isKeyDown('S')){
    wish.x -= forwardX;
    wish.z -= forwardZ;
  }
  if(isKeyDown('D')){
    wish.x += rightX;
    wish.z += rightZ;
  }
  if(isKeyDown('A')){
    wish.x -= rightX;
    wish.z -= rightZ;
  }
  wish.normalize();
  p.position += wish*moveSpeed*dt;
  if(p.position.x != cam.position.x || p.position.y != cam.position.y || p.position.z != cam.position.z){
    accum.clear();
    accum.resize(winWIDTH*winHEIGHT);
    framesRendered = 1;
    SPP = 1;
  }else{
    SPP = 2;
  }
  cam.position = p.position;
}

int main(){
  openWindow(winWIDTH, winHEIGHT, "XTracer");
  setTargetFPS(0);
  worldSpheres.push_back({{-2, 0, 5}, {255, 0, 0}, 1.0f, 0.0f, 1.0f});
  worldSpheres.push_back({{ 0, 0, 5}, {0, 255, 0}, 1.0f, 0.0f, 1.0f});
  worldSpheres.push_back({{ 2, 0, 5}, {0, 0, 255}, 1.0f, 0.0f, 1.0f});
  worldSpheres.push_back({{ 0, 3, 5}, {222, 222, 222}, 1.0f, 0.08f, 0.0f});
  float ft = 0.49;
  while(windowOpen()){
    float dt = getDeltaTime();
    ft += dt;
    if(ft >= 0.5){
      ft = 0;
      setWindowTitle("XTracer | FPS: " + to_string((int)floor(getFPS())));
    }
    trig();
    UpdateCamera(dt);
    render();
    drawScreen();
    framesRendered++;
  }
  closeWindow();
  return 0;
}