#include "Cannon.h"
#include "Math2D.h"
#include "Input.h"
#include "globals.h"
#include <DxLib.h>

Cannon::Cannon(const Vector2D& pos, unsigned int color)
	: Base(pos, { 0.0f, 0.0f }, color)
	, angle_(Math2D::PI / 4.0f)
	, angleSpeed_(0.02f)
	, barrelLength_(50.0f)
	, bulletSpeed_(15.0f)
	, bulletSpeedMin_(10.0f)
	, bulletSpeedMax_(25.0f)
	, bulletSpeedStep_(0.2f)
{
	objType = OBJ_TYPE::CANNON;
}

Cannon::~Cannon()
{
}

void Cannon::Update()
{
	
	if (Input::IsKeepKeyDown(KEY_INPUT_LEFT))
	{
		angle_ += angleSpeed_;
		if (angle_ > Math2D::PI / 2.0f)
		{
			angle_ = Math2D::PI / 2.0f;
		}
	}
	
	
	if (Input::IsKeepKeyDown(KEY_INPUT_RIGHT))
	{
		angle_ -= angleSpeed_;
		if (angle_ < 0.0f)
		{
			angle_ = 0.0f;
		}
	}


	if (Input::IsKeepKeyDown(KEY_INPUT_UP))
	{
		bulletSpeed_ += bulletSpeedStep_;
		if (bulletSpeed_ > bulletSpeedMax_)
		{
			bulletSpeed_ = bulletSpeedMax_;
		}
	}

	if (Input::IsKeepKeyDown(KEY_INPUT_DOWN))
	{
		bulletSpeed_ -= bulletSpeedStep_;
		if (bulletSpeed_ < bulletSpeedMin_)
		{
			bulletSpeed_ = bulletSpeedMin_;
		}
	}
}

void Cannon::Draw()
{

	Vector2D screenPos = Math2D::World2Screen(pos_);
	DrawCircle((int)screenPos.x, (int)screenPos.y, 20, Color_, TRUE);
  Vector2D tip = GetTipPosition();
  Vector2D screenTip = Math2D::World2Screen(tip);
	DrawLine((int)screenPos.x, (int)screenPos.y, 
	         (int)screenTip.x, (int)screenTip.y, 
	         GetColor(255, 255, 0), 5);
}


Vector2D Cannon::GetDirection() const
{
  return Math2D::FromAngle(angle_);
}

Vector2D Cannon::GetTipPosition() const
{
  Vector2D dir = GetDirection();
  Vector2D offset = Math2D::Mul(dir, barrelLength_);
  return Math2D::Add(pos_, offset);  
}
