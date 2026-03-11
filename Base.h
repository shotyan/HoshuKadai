#pragma once
#include "Math2D.h"
#include <string>

enum OBJ_TYPE
{
	UNKNOWN,
	PLAYER,
	ENEMY,
	BULLET,
	EFFECT,
	CANNON,
	TARGET,
	MAX_OBJ_TYPE
};


class Base
{
public:
	Base();
	Base(const Vector2D& pos, const Vector2D& vel, unsigned int color);
	~Base();
	virtual void Update();
	virtual void Draw();
public:
	void SetPos(const Vector2D& pos) { pos_ = pos; }
	Vector2D GetPos() const { return pos_; }
	void SetVel(const Vector2D& vel) { vel_ = vel; }
	Vector2D GetVel() const { return vel_; }
	void SetCharaColor(const unsigned int color) { Color_ = color; }
	unsigned int GetCharaColor() const { return Color_; }
	void SetObjType(const OBJ_TYPE& objtype) { objType = objtype; }
	OBJ_TYPE GetType() const { return objType; }
protected:
  Vector2D pos_;
	Vector2D vel_;
  unsigned int Color_;
	OBJ_TYPE objType;
};

