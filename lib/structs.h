#include <cmath>
struct vec2{
  float x, y;
};

vec2 operator+(vec2 a, vec2 b){
  return {a.x+b.x, a.y+b.y};
}

vec2 operator+(vec2 a, float b){
  return {a.x+b, a.y+b};
}

vec2 operator-(vec2 a, vec2 b){
  return {a.x-b.x, a.y-b.y};
}

vec2 operator-(vec2 a, float b){
  return {a.x-b, a.y-b};
}

vec2 operator*(vec2 a, vec2 b){
  return {a.x*b.x, a.y*b.y};
}

vec2 operator*(vec2 a, float b){
  return {a.x*b, a.y*b};
}

vec2 operator/(vec2 a, vec2 b){
  return {a.x/b.x, a.y/b.y};
}

vec2 operator/(vec2 a, float b){
  return {a.x/b, a.y/b};
}

vec2& operator+=(vec2& a, vec2 b){
  a.x += b.x; a.y += b.y;
  return a;
}

vec2& operator+=(vec2& a, float b){
  a.x += b; a.y += b;
  return a;
}

vec2& operator-=(vec2& a, vec2 b){
  a.x -= b.x; a.y -= b.y;
  return a;
}

vec2& operator-=(vec2& a, float b){
  a.x -= b; a.y -= b;
  return a;
}

vec2& operator*=(vec2& a, vec2 b){
  a.x *= b.x; a.y *= b.y;
  return a;
}

vec2& operator*=(vec2& a, float b){
  a.x *= b; a.y *= b;
  return a;
}

vec2& operator/=(vec2& a, vec2 b){
  a.x /= b.x; a.y /= b.y;
  return a;
}

vec2& operator/=(vec2& a, float b){
  a.x /= b; a.y /= b;
  return a;
}

struct vec3{
  float x, y, z;
  vec3 normalize(){
    float sqr = sqrt(x*x + y*y + z*z);
    if(abs(sqr) < 1e-6) return {0, 0, 0};
    return vec3{x/sqr, y/sqr, z/sqr};
  }
};

vec3 operator+(vec3 a, vec3 b){
  return {a.x+b.x, a.y+b.y, a.z+b.z};
}

vec3 operator+(vec3 a, float b){
  return {a.x+b, a.y+b, a.z+b};
}

vec3 operator-(vec3 a, vec3 b){
  return {a.x-b.x, a.y-b.y, a.z-b.z};
}

vec3 operator-(vec3 a, float b){
  return {a.x-b, a.y-b, a.z-b};
}

vec3 operator*(vec3 a, vec3 b){
  return {a.x*b.x, a.y*b.y, a.z*b.z};
}

vec3 operator*(vec3 a, float b){
  return {a.x*b, a.y*b, a.z*b};
}

vec3 operator/(vec3 a, vec3 b){
  return {a.x/b.x, a.y/b.y, a.z/b.z};
}

vec3 operator/(vec3 a, float b){
  return {a.x/b, a.y/b, a.z/b};
}

vec3& operator+=(vec3& a, vec3 b){
  a.x += b.x; a.y += b.y; a.z += b.z;
  return a;
}

vec3& operator+=(vec3& a, float b){
  a.x += b; a.y += b; a.z += b;
  return a;
}

vec3& operator-=(vec3& a, vec3 b){
  a.x -= b.x; a.y -= b.y; a.z -= b.z;
  return a;
}

vec3& operator-=(vec3& a, float b){
  a.x -= b; a.y -= b; a.z -= b;
  return a;
}

vec3& operator*=(vec3& a, vec3 b){
  a.x *= b.x; a.y *= b.y; a.z *= b.z;
  return a;
}

vec3& operator*=(vec3& a, float b){
  a.x *= b; a.y *= b; a.z *= b;
  return a;
}

vec3& operator/=(vec3& a, vec3 b){
  a.x /= b.x; a.y /= b.y; a.z /= b.z;
  return a;
}

vec3& operator/=(vec3& a, float b){
  a.x /= b; a.y /= b; a.z /= b;
  return a;
}

float dot(vec3 a, vec3 b){
  vec3 t = a*b;
  return {t.x+t.y+t.z};
}

struct Camera{
  vec3 position;
  float fovX;
  float camRight, camUp;
};

struct HitInfo{
  bool isHit;
  float dist;
  vec3 color;
  vec3 normal;
  float roughness;
  float emmission;
};

struct Sphere{
  vec3 center;
  vec3 color;
  float radius;
  float roughness;
  float emmission;
};

struct Cube{
  vec3 minCorner;
  vec3 maxCorner;
  vec3 color;
  float radius;
  float roughness;
  float emmission;
};

struct Ray{
  vec3 origin;
  vec3 dir;
};