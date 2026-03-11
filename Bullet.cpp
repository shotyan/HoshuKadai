#include "Bullet.h"
#include "Math2D.h"
#include "globals.h"
#include <DxLib.h>

Bullet::Bullet(const Vector2D& pos,const Vector2D& vel,unsigned int color,float radius)
	: Base(pos,vel,color)
	, radius_(radius)
	, isActive_(true)
	, gravity_(0.3f)
{
	objType = OBJ_TYPE::BULLET;
}

Bullet::~Bullet()
{
}


void Bullet::Update()
{
	if (!isActive_) return;
  
    Vector2D gravityVec = { 0.0f, -gravity_ };
    vel_ = Math2D::Add(vel_, gravityVec);
    pos_ = Math2D::Add(pos_ , vel_);
    if (pos_.x < 0 || pos_.x > WIN_WIDTH || pos_.y < 0 || pos_.y > WIN_HEIGHT)
	{
		isActive_ = false;
	}
}

void Bullet::Draw()
{
	if (!isActive_) return;

	Vector2D screenPos = Math2D::World2Screen(pos_);
	DrawCircle((int)screenPos.x, (int)screenPos.y, (int)radius_, Color_, TRUE);
}
