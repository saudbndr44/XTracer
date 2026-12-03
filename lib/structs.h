struct Vec2{
  float x, y;
};

Vec2 operator+(Vec2 a, Vec2 b){
  return {a.x+b.x, a.y+b.y};
}

Vec2 operator+(Vec2 a, float b){
  return {a.x+b, a.y+b};
}

Vec2 operator-(Vec2 a, Vec2 b){
  return {a.x-b.x, a.y-b.y};
}

Vec2 operator-(Vec2 a, float b){
  return {a.x-b, a.y-b};
}

Vec2 operator*(Vec2 a, Vec2 b){
  return {a.x*b.x, a.y*b.y};
}

Vec2 operator*(Vec2 a, float b){
  return {a.x*b, a.y*b};
}

Vec2 operator/(Vec2 a, Vec2 b){
  return {a.x/b.x, a.y/b.y};
}

Vec2 operator/(Vec2 a, float b){
  return {a.x/b, a.y/b};
}

Vec2 operator+=(Vec2 a, Vec2 b){
  return {a.x+b.x, a.y+b.y};
}

Vec2 operator+=(Vec2 a, float b){
  return {a.x+b, a.y+b};
}

Vec2 operator-=(Vec2 a, Vec2 b){
  return {a.x-b.x, a.y-b.y};
}

Vec2 operator-=(Vec2 a, float b){
  return {a.x-b, a.y-b};
}

Vec2 operator*=(Vec2 a, Vec2 b){
  return {a.x*b.x, a.y*b.y};
}

Vec2 operator*=(Vec2 a, float b){
  return {a.x*b, a.y*b};
}

Vec2 operator/=(Vec2 a, Vec2 b){
  return {a.x/b.x, a.y/b.y};
}

Vec2 operator/=(Vec2 a, float b){
  return {a.x/b, a.y/b};
}

struct Vec3{
  float x, y, z;
};

Vec3 operator+(Vec3 a, Vec3 b){
  return {a.x+b.x, a.y+b.y, a.z+b.z};
}

Vec3 operator+(Vec3 a, float b){
  return {a.x+b, a.y+b, a.z+b};
}

Vec3 operator-(Vec3 a, Vec3 b){
  return {a.x-b.x, a.y-b.y, a.z-b.z};
}

Vec3 operator-(Vec3 a, float b){
  return {a.x-b, a.y-b, a.z-b};
}

Vec3 operator*(Vec3 a, Vec3 b){
  return {a.x*b.x, a.y*b.y, a.z*b.z};
}

Vec3 operator*(Vec3 a, float b){
  return {a.x*b, a.y*b, a.z*b};
}

Vec3 operator/(Vec3 a, Vec3 b){
  return {a.x/b.x, a.y/b.y, a.z/b.z};
}

Vec3 operator/(Vec3 a, float b){
  return {a.x/b, a.y/b, a.z/b};
}

Vec3 operator+=(Vec3 a, Vec3 b){
  return {a.x+b.x, a.y+b.y, a.z+b.z};
}

Vec3 operator+=(Vec3 a, float b){
  return {a.x+b, a.y+b, a.z+b};
}

Vec3 operator-=(Vec3 a, Vec3 b){
  return {a.x-b.x, a.y-b.y, a.z-b.z};
}

Vec3 operator-=(Vec3 a, float b){
  return {a.x-b, a.y-b, a.z-b};
}

Vec3 operator*=(Vec3 a, Vec3 b){
  return {a.x*b.x, a.y*b.y, a.z*b.z};
}

Vec3 operator*=(Vec3 a, float b){
  return {a.x*b, a.y*b, a.z*b};
}

Vec3 operator/=(Vec3 a, Vec3 b){
  return {a.x/b.x, a.y/b.y, a.z/b.z};
}

Vec3 operator/=(Vec3 a, float b){
  return {a.x/b, a.y/b, a.z/b};
}

struct Camera{
  Vec3 position;
  float fovX;
  float camRight, camUp;
};
