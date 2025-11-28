#include "main.h"
#include "manager.h"
#include "renderer.h"
#include "polygon2D.h"
#include "title.h"
#include "input.h"
#include "game.h"

void Title::Init()
{
	auto poly = Manager::GetScene()->AddGameObject<Polygon2D>(
		0.0, 0.0, 1280, 720, L"asset\\texture\\title.png");
}

void Title::Update()
{
	if (Input::GetKeyTrigger(VK_RETURN))
	{
		Manager::SetScene<Game>();
	}
}