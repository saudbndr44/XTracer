#include "structs.h"
#include "globals.h"
#include <algorithm>
#include <cmath>
#include <omp.h>
using namespace std;

static float aspect = winWIDTH/(float)winHEIGHT;
Camera cam = {{0, 0, 0}, 110, 0, 0};
static float camTanHalf;
static float sinH, cosH;
static float sinV, cosV;
#define PI 3.14159265
static vector<Sphere> worldSpheres;
void trig(){
  camTanHalf = tanf(cam.fovX * (PI/180) * 0.5);
  sinH = sin(cam.camRight*(PI/180)+180); cosH = cos(cam.camRight*(PI/180)+180);
  sinV = sin(cam.camUp*(PI/180)+90); cosV = cos(cam.camUp*(PI/180)+90);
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

vec2 SampleEquirectangularUV(vec3 dir) {
  
  float u = atan2(dir.z, dir.x) / (2.0f * PI) + 0.5f;
  
  float v = asin(clamp(dir.y, -1.0f, 1.0f)) / PI + 0.5f;
  
  return vec2{u, v};
}

static thread_local uint32_t rngState = 123456789u;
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

vec3 RotateY(vec3 p){
  return{
    p.x * cosH - p.z*sinH,
    p.y,
    p.x * sinH + p.z*cosH,
  };
}

vec3 RotateX(vec3 p){
  return{
    p.x,
    p.y * sinV + p.z*cosV,
    p.y * cosV - p.z*sinV,
  };
}

vec3 trace(float x, float y){
  x += rnd();
  y += rnd();
  float dx = ((x / (float)winWIDTH) * 2 - 1) * camTanHalf;
  float dy = (1 - (y / (float)winHEIGHT) * 2) * camTanHalf / aspect;
  vec3 origin = cam.position, dir = RotateY(RotateX(vec3{dx, dy, 1}.normalize()));
  vec3 light = {0, 0, 0};
  vec3 throughput = {1, 1, 1};
  int MaxBounces = 8;
  for(int i = 0; i < MaxBounces; i++){
    HitInfo info = castRay({origin, dir});
    if(!info.isHit){
      light += throughput * (vec3{12, 12, 24}/255);
      break;
    }
    if(info.emmission > 0){
      throughput *= info.color/255.0f;
      light += throughput*info.emmission;
      break;
    }
    throughput *= info.color/255.0f;
    origin = origin + dir*info.dist + info.normal*0.0001f;
    dir = reflect(dir, info.normal, info.roughness);
  }
  return light*255;
}

static vector<vec3> accum(winWIDTH*winHEIGHT);
static int framesRendered = 1;
static int SPP;
vector<vec3> blurred(winWIDTH*winHEIGHT);
vec3 setAccumBlurred(){
  for(int y = 0; y < winHEIGHT; y++){
    for(int x = 0; x < winWIDTH; x++){
      int i = y*winWIDTH+x;
      if(y == 0 || y == winHEIGHT-1 || x == 0 || x == winWIDTH-1){
        blurred[i] = accum[i];
        continue;
      } 
      blurred[i] += accum[(y + 1)*winWIDTH+(x + 1)];
      blurred[i] += accum[(y + 1)*winWIDTH+(x + 0)];
      blurred[i] += accum[(y + 1)*winWIDTH+(x - 1)];
      blurred[i] += accum[(y + 0)*winWIDTH+(x + 1)];
      blurred[i] += accum[(y + 0)*winWIDTH+(x + 0)];
      blurred[i] += accum[(y + 0)*winWIDTH+(x - 1)];
      blurred[i] += accum[(y - 1)*winWIDTH+(x + 1)];
      blurred[i] += accum[(y - 1)*winWIDTH+(x + 0)];
      blurred[i] += accum[(y - 1)*winWIDTH+(x - 1)];
      blurred[i] /= 9;

    }
  }
}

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
float moveSpeed = 20.f;
float friction = 8.f;
void UpdateCamera(float dt){
  bool moved = 0;
  int dx, dy;
  getMouseDelta(dx, dy);
  cam.camRight += dx*0.08f;
  cam.camUp    += dy*0.08f;
  cam.camUp = clamp(cam.camUp, -90.f, 90.f);
  if(isKeyDown('I')){
    cam.fovX -= 20*dt;
    moved = 1;
  }
  if(isKeyDown('K')){
    cam.fovX += 20*dt;
    moved = 1;
  }
  trig();
  float forwardX =  sinH;
  float forwardZ = -cosH;
  float rightX =    cosH;
  float rightZ =    sinH;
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
  wish = wish.normalize();
  p.velocity += wish*moveSpeed*dt;
  p.velocity *= exp(-friction * dt);
  if(abs(p.velocity.x) < (1e-1) && abs(p.velocity.y) < (1e-1) && abs(p.velocity.z) < (1e-1)){
    p.velocity = {0, 0, 0};
  }
  p.position += p.velocity*dt;
  moved |= p.velocity.x != 0 || p.velocity.y != 0 || p.velocity.z != 0 || abs(dx) > 0 || abs(dy) > 0;
  if(moved){
    accum.clear();
    accum.resize(winWIDTH*winHEIGHT);
    framesRendered = 1;
    SPP = 1;
  }else{
    SPP = 2;
  }
  cam.position = p.position;
}

void addSphere(Sphere s){
  worldSpheres.push_back(s);
}