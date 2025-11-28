#include "main.h"
#include "manager.h"
#include "renderer.h"
#include "polygon2D.h"
#include "result.h"
#include "input.h"
#include "title.h"

void Result::Init()
{
	auto poly = Manager::GetScene()->AddGameObject<Polygon2D>(
		0.0, 0.0, 1280, 720, L"asset\\texture\\result.png");
}

void Result::Update()
{
	if (Input::GetKeyTrigger(VK_RETURN))
	{
		Manager::SetScene<Title>();
	}
}