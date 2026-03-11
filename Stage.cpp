#include "Base.h"
#include "Stage.h"
#include "Math2D.h"
#include "Cannon.h"
#include "Bullet.h"
#include "Target.h"

#include "globals.h"
#include <DxLib.h>
#include "Input.h"
#include <vector>


namespace
{
	const Vector2D CANNON_POS = { 100.0f, 100.0f };
	const unsigned int CANNON_COLOR = GetColor(0, 255, 0);
	
	const Vector2D TARGET_POS = { WIN_WIDTH - 100.0f, 400.0f };
	const float TARGET_RADIUS = 30.0f;
	const unsigned int TARGET_COLOR = GetColor(255, 0, 0);

	const float BULLET_SPEED_MIN = 10.0f;
	const float BULLET_SPEED_MAX = 25.0f;
	const float BULLET_SPEED_STEP = 0.2f;
	const float BULLET_RADIUS = 5.0f;
	const unsigned int BULLET_COLOR = GetColor(255, 255, 255);

	std::vector<Base*> objects;

	void AddObject(Base* obj)
	{
		objects.push_back(obj);
	}

	void UpdateAllObjects()
	{
		for (auto& obj : objects)
		{
			obj->Update();
		}
	}

	void DrawAllObjects()
	{
		for (auto& obj : objects)
		{
			obj->Draw();
		}
	}

	int stageState = 0;
	bool isHit = false;
}


Stage::Stage()
{
}

Stage::~Stage()
{
}

void Stage::Initialize()
{
	objects.clear();

	stageState = 1;
	
	isHit = false;

	Cannon* cannon = new Cannon(CANNON_POS, CANNON_COLOR);
	AddObject(cannon);

	Target* target = new Target(TARGET_POS, TARGET_RADIUS, TARGET_COLOR);
	AddObject(target);
}

void Stage::TitleUpdate()
{
}

void Stage::PlayUpdate()
{
	Bullet_vs_Target();

	DeleteInactiveBullet();

	UpdateAllObjects();

	Cannon* cannon = nullptr;
	for (auto& obj : objects)
	{
		if (obj->GetType() == OBJ_TYPE::CANNON)
		{
			cannon = (Cannon*)obj;
			break;
		}
	}

	if (cannon != nullptr && Input::IsKeyDown(KEY_INPUT_SPACE))
	{
		ShootBullet(cannon);
	}
}

void Stage::GameOverUpdate()
{
}

void Stage::TitleDraw()
{
}

void Stage::PlayDraw()
{
	DrawAllObjects();

	Cannon* cannon = nullptr;
	for (auto& obj : objects)
	{
		if (obj->GetType() == OBJ_TYPE::CANNON)
		{
			cannon = (Cannon*)obj;
			break;
		}
	}

	if (cannon != nullptr)
	{
		float angleDeg = cannon->GetAngle() * 180.0f / Math2D::PI;
		DrawFormatString(10, 10, GetColor(255, 255, 255), _T("Angle: %.1f deg"), angleDeg);
		DrawFormatString(10, 30, GetColor(255, 255, 255), _T("Speed: %.1f"), cannon->GetSpeed());
	
	}

	if (isHit)
	{
		int fsize = GetFontSize();
		SetFontSize(60);
		DrawString(WIN_WIDTH / 2 - 60, WIN_HEIGHT / 2 - 30, _T("HIT!"), GetColor(255, 255, 0));
		SetFontSize(fsize);
	}
}

void Stage::GameOverDraw()
{
}

void Stage::Update()
{
	if (stageState == 0)
	{
		TitleUpdate();
	}
	else if(stageState == 1)
	{
		PlayUpdate();
	}
	else if (stageState == 2)
	{
		GameOverUpdate();
	}
}


void Stage::Release()
{
	for (auto& obj : objects)
	{
		if (obj != nullptr)
		{
			delete obj;
			obj = nullptr;
		}
	}
	objects.clear();
}


void Stage::Bullet_vs_Target()
{
	std::vector<Bullet*> activeBullets;
	std::vector<Target*> targets;
 


	activeBullets.clear();
	targets.clear();

	for (auto& obj : objects)
	{
		if (obj->GetType() == OBJ_TYPE::BULLET)
		{
			Bullet* b = (Bullet*)obj;
			if (b->IsActive())
			{
				activeBullets.push_back(b);
			}
		}
		else if (obj->GetType() == OBJ_TYPE::TARGET)
		{
			Target* t = (Target*)obj;
			if (!t->IsHit())
			{
				targets.push_back(t);
			}
		}
	}


	for (auto& bullet : activeBullets)
	{
		for (auto& target : targets)
		{
      Vector2D diff = Math2D::Sub(bullet->GetPos(), target->GetPos());
      float dist = Math2D::Length(diff);
      float collisionDist = bullet->GetRadius() + target->GetRadius();
      if (dist < collisionDist)
      {
        target->SetHit();
        bullet->SetInactive();
        isHit = true;
        gameScore_ += 100;
      }
		}
	}
}

void Stage::Draw()
{
	if (stageState == 0)
	{
		TitleDraw();
	}
	else if (stageState == 1)
	{
		PlayDraw();
	}
	else if(stageState == 2)
	{
		GameOverDraw();
	}
}

void Stage::DeleteInactiveBullet()
{
	for (auto& itr : objects)
	{
		if(itr->GetType() == OBJ_TYPE::BULLET)
		{
			Bullet* b = (Bullet*)(itr);
			if (!b->IsActive())
			{
				delete b;
				itr = nullptr;
			}
		}
	}

	for (auto it = objects.begin(); it != objects.end(); )
	{
		if (*it == nullptr)
		{
			it = objects.erase(it);
		}
		else
		{
			it++;
		}
	}
}


void Stage::ShootBullet(Cannon* cannon)
{
  if (cannon == nullptr) return;

  
  Vector2D pos = cannon->GetTipPosition();
  Vector2D dir = cannon->GetDirection();
  Vector2D v = Math2D::Mul(dir, cannon->GetSpeed());
  Bullet* b = new Bullet(pos, v, BULLET_COLOR, BULLET_RADIUS);
  AddObject(b);
}
