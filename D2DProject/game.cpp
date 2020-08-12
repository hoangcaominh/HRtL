#include "pch.h"
#include "game.h"
#include "gamedef.h"

using namespace D2D1;

Game::Game(const std::shared_ptr<Window>& p_window)
	:
	p_window(p_window),
	p_ddraw(std::make_unique<DirectDraw>(p_window->GetGfx())),
	player(SpriteSheet(L"data/image/pl00.png", p_window->GetGfx(), 32, 48), 0),
	ball(SpriteSheet(L"data/image/ball-small.png", p_window->GetGfx()), 0),
	card_manager(CardManager(Card(SpriteSheet(L"data/image/lesanae.png", p_window->GetGfx(), 600, 600), 0))),
	bumper_manager(p_window->GetGfx())
{
	Utility::RNG::Init();
	std::wifstream file("data/stage/stagedef.txt");
	std::wstring stagefile;
	while (std::getline(file, stagefile))
	{
		STAGES.push_back(stagefile);
	}

	player.SetBound(RECT{ -1, -1, p_window->GetWidth(), p_window->GetHeight() });
	ball.SetBound(RECT{ -1, -1, p_window->GetWidth(), p_window->GetHeight() });
	ball.SetAngle(Utility::DegToRad(45.0f));
	p_ddraw->SetBrushColor(ColorF::Lime);
	p_ddraw->FormatText(L"", nullptr, 32.0f, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL);
	LoadStage(stage);

#ifdef  _DEBUG
	// ball.SetSpeed(0.0f);
#endif //  _DEBUG
}

int Game::Main()
{
	// Force quit
	if (p_window->keyboard.IsKeyPressed(VK_ESCAPE))
	{
		return -1;
	}
	// All clear
	else if (stage == STAGES.size())
	{
		p_ddraw->DrawText(L"Thank you for playing!", RectF(120.0f, 250.0f, (float)p_window->GetWidth(), (float)p_window->GetHeight()));
		if (cooldown == 0)
			return 1;
		else
			cooldown -= 1;
	}
	// In game
	else 
	{
		if (card_manager.AllClear())
		{
			if (cooldown > 0)
			{
				p_ddraw->DrawText(L"All Clear!", Utility::GetRectF(0, 0, p_window->GetWidth(), p_window->GetHeight()));
				cooldown -= 1;
			}
			else
			{
				stage += 1;
				if (stage != STAGES.size()) // next stage init
				{
					LoadStage(stage);
					cooldown = stage == STAGES.size() ? 600 : 240;
				}
				else // All-clear screen init
				{
					p_ddraw->SetBrushColor(ColorF::White);
					p_ddraw->FormatText(L"", nullptr, 56.0f, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL);
					cooldown = 600;
				}
			}
		}
		else
		{
			this->Work();
			this->Draw();
		}

#ifdef _DEBUG
	// text
	p_ddraw->DrawText(std::to_wstring(ball.GetAngle() / PI * 180.0f).c_str(), Utility::GetRectF(0, 555, p_window->GetWidth(), p_window->GetHeight()));
	// p_ddraw->DrawEllipse(Point2F(ball.GetHitbox().GetPos().x, ball.GetHitbox().GetPos().y), ball.GetRadius(), ball.GetRadius());
		for (auto i = 0; i <= 12; ++i)
		{
			Card temp = card_manager.card_set[i];
			// p_ddraw->DrawText(std::to_wstring(temp.GetRadius()).c_str(), Utility::GetRectF(100, 200, p_window->GetWidth(), p_window->GetHeight()));
			p_ddraw->DrawHitbox(temp);
		}
		card_manager.card_set[1].ManageCollision(player);
		p_ddraw->DrawHitbox(ball);
		for (size_t i = 0; i < bumper_manager.bumper_set.size(); ++i)
			p_ddraw->DrawHitbox(bumper_manager.bumper_set[i]);
#endif // _DEBUG
	}
	return 0;
}

void Game::LoadStage(int stage)
{
	std::ifstream file(L"data/stage/" + STAGES[stage]);
	if (!file)
	{
		throw std::runtime_error("Stage not found");
	}

	// Stage position
	POINTF pos; // top left corner of the region of the manager
	POINTF pos_player; // center position of the player
	POINTF pos_ball; // center position of the ball

	// card section
	// clear the previous stage's card set
	card_manager.card_set.clear();

	file >> pos.x >> pos.y >> pos_player.x >> pos_player.y >> pos_ball.x >> pos_ball.y;
	if (pos_player.x != -1.0f && pos_player.y != -1.0f)
		player.SetCenter(pos_player);
	if (pos_ball.x != -1.0f && pos_ball.y != -1.0f)
		ball.SetCenter(pos_ball);

	int size = 0, x, y, level;
	file >> size;
	card_manager.all_clear = size == 0;
	while (size--)
	{
		file >> x >> y >> level;
		card_manager.protocard.SetCorner({ pos.x + x * card_manager.protocard.GetWidth(), pos.y + y * card_manager.protocard.GetHeight() });
		card_manager.protocard.SetLevelMax(level);
		card_manager.protocard.Activate();
		card_manager.card_set.push_back(card_manager.protocard);
	}

	// bumper section
	// clear the previous stage's card set
	bumper_manager.bumper_set.clear();
	int type, length;
	size = x = y = 0;
	file >> size;
	while (size--)
	{
		file >> type;
		switch (type)
		{
		case 0:
			file >> x >> y;
			bumper_manager.protobumper_circle.SetCenter({ pos.x + x * 60 + 30, pos.y + y * 60 + 30 });
			bumper_manager.bumper_set.push_back(bumper_manager.protobumper_circle);
			break;
		case 1:
			file >> x >> y >> length;
			bumper_manager.protobumper_vertical.SetCenter({ pos.x + x * 60, pos.y + y * 60 });
			bumper_manager.protobumper_vertical.SetLength(length * 60);
			bumper_manager.bumper_set.push_back(bumper_manager.protobumper_vertical);
			break;
		case 2:
			file >> x >> y >> length;
			bumper_manager.protobumper_horizontal.SetCenter({ pos.x + x * 60, pos.y + y * 60 });
			bumper_manager.protobumper_horizontal.SetLength(length * 60);
			bumper_manager.bumper_set.push_back(bumper_manager.protobumper_horizontal);
			break;
		default:
			throw std::runtime_error("Invalid bumper type.");
			break;
		}
	}
}

void Game::Work()
{
	// card
	card_manager.ManageCollision(ball);

	// keyboard input
	player.OnMoveLeft(p_window->keyboard.IsKeyPressed(VK_LEFT));
	player.OnMoveRight(p_window->keyboard.IsKeyPressed(VK_RIGHT));
	player.OnMoveUp(p_window->keyboard.IsKeyPressed(VK_UP));
	player.OnMoveDown(p_window->keyboard.IsKeyPressed(VK_DOWN));

	// player
	if ((player.GetMLeft() || player.GetMRight()) && (player.GetMUp() || player.GetMDown()))
	{
		if (p_window->keyboard.IsKeyPressed(VK_SHIFT))
			player.SetSpeed(fspeed / sqrt(2.0f));
		else if (p_window->keyboard.IsKeyPressed(VK_CONTROL))
			player.SetSpeed(sspeed / sqrt(2.0f));
		else
			player.SetSpeed(uspeed / sqrt(2.0f));
	}
	else
	{
		if (p_window->keyboard.IsKeyPressed(VK_SHIFT))
			player.SetSpeed(fspeed);
		else if (p_window->keyboard.IsKeyPressed(VK_CONTROL))
			player.SetSpeed(sspeed);
		else
			player.SetSpeed(uspeed);
	}
	if (!(player.GetMLeft() || player.GetMRight()))
	{
		player.DefaultDraw();
	}

	// bumper
	for (size_t i = 0; i < bumper_manager.bumper_set.size(); ++i)
	{
		if (Entity::IsCollided(player, bumper_manager.bumper_set[i]))
		{
			if (bumper_manager.bumper_set[i].GetBumperType() == Bumper::Type::CIRCULAR)
			{
				float angle = acos((player.GetHitbox().GetPos().x - bumper_manager.bumper_set[i].GetHitbox().GetPos().x) / player.GetDistance(bumper_manager.bumper_set[i]));
				if (player.GetMLeft() || player.GetMRight())
				{
					if (bumper_manager.bumper_set[i].GetHitbox().GetPos().y < player.GetHitbox().GetPos().y)
						angle = -angle;
					if (angle > 0)
						player.SetMUp(true);
					else if (angle < 0)
						player.SetMDown(true);
				}
				if (player.GetMUp() || player.GetMDown())
				{
					if (angle > PI / 2)
						player.SetMLeft(true);
					else if (angle < PI / 2)
						player.SetMRight(true);
				}
			}
			else
			{
				if (player.GetMLeft() || player.GetMRight())
				{
					bool prevent_brr = Utility::IsInRangeEqual(bumper_manager.bumper_set[i].GetHitbox().GetPosTL().x, player.GetHitbox().GetPos().x, bumper_manager.bumper_set[i].GetHitbox().GetPosBR().x);
					if (Utility::IsInRangeEqual(0.0f, player.GetHitbox().GetPos().x - bumper_manager.bumper_set[i].GetHitbox().GetPosBR().x, player.GetHitbox().GetRadius()))
						player.SetMLeft(false);
					if (Utility::IsInRangeEqual(0.0f, bumper_manager.bumper_set[i].GetHitbox().GetPosTL().x - player.GetHitbox().GetPos().x, player.GetHitbox().GetRadius()))
						player.SetMRight(false);
					if (player.GetHitbox().GetPos().y < bumper_manager.bumper_set[i].GetHitbox().GetPosTL().y && !prevent_brr)
						player.SetMUp(true);
					if (player.GetHitbox().GetPos().y > bumper_manager.bumper_set[i].GetHitbox().GetPosBR().y && !prevent_brr)
						player.SetMDown(true);
				}
				if (player.GetMUp() || player.GetMDown())
				{
					bool prevent_brr = Utility::IsInRangeEqual(bumper_manager.bumper_set[i].GetHitbox().GetPosTL().y, player.GetHitbox().GetPos().y, bumper_manager.bumper_set[i].GetHitbox().GetPosBR().y);
					if (player.GetHitbox().GetPos().x < bumper_manager.bumper_set[i].GetHitbox().GetPosTL().x && !prevent_brr)
						player.SetMLeft(true);
					if (player.GetHitbox().GetPos().x > bumper_manager.bumper_set[i].GetHitbox().GetPosBR().x && !prevent_brr)
						player.SetMRight(true);
					if (Utility::IsInRangeEqual(0.0f, player.GetHitbox().GetPos().y - bumper_manager.bumper_set[i].GetHitbox().GetPosBR().y, player.GetHitbox().GetRadius()))
						player.SetMUp(false);
					if (Utility::IsInRangeEqual(0.0f, bumper_manager.bumper_set[i].GetHitbox().GetPosTL().y - player.GetHitbox().GetPos().y, player.GetHitbox().GetRadius()))
						player.SetMDown(false);
				}
			}
		}
		if (Entity::IsCollided(ball, bumper_manager.bumper_set[i]))
		{
			if (bumper_manager.bumper_set[i].GetBumperType() == Bumper::Type::CIRCULAR)
			{
				ball.SetAngle(acos((ball.GetHitbox().GetPos().x - bumper_manager.bumper_set[i].GetHitbox().GetPos().x) / ball.GetDistance(bumper_manager.bumper_set[i])));
				if (bumper_manager.bumper_set[i].GetHitbox().GetPos().y < ball.GetHitbox().GetPos().y)
					ball.SetAngle(-ball.GetAngle());
			}
			else
			{
				// fuck you physics
				if (Utility::IsInRangeEqual(0.0f, ball.GetHitbox().GetPos().x - bumper_manager.bumper_set[i].GetHitbox().GetPosBR().x, ball.GetHitbox().GetRadius()) ||
					Utility::IsInRangeEqual(0.0f, bumper_manager.bumper_set[i].GetHitbox().GetPosTL().x - ball.GetHitbox().GetPos().x, ball.GetHitbox().GetRadius()))
					ball.BounceVertical();
				if (Utility::IsInRangeEqual(0.0f, ball.GetHitbox().GetPos().y - bumper_manager.bumper_set[i].GetHitbox().GetPosBR().y, ball.GetHitbox().GetRadius()) ||
					Utility::IsInRangeEqual(0.0f, bumper_manager.bumper_set[i].GetHitbox().GetPosTL().y - ball.GetHitbox().GetPos().y, ball.GetHitbox().GetRadius()))
					ball.BounceHorizontal();
			}
		}
	}
	player.Move();

	// ball
	ball.ManageCollision(player);
	ball.Move();
}

void Game::Draw()
{
	// card
	card_manager.Draw();

	// player
	player.Draw();

	// player's hitbox
	if (p_window->keyboard.IsKeyPressed(VK_SHIFT))
	{
		p_ddraw->FillEllipse({ player.GetHitbox().GetPos().x, player.GetHitbox().GetPos().y }, player.GetHitbox().GetRadius(), player.GetHitbox().GetRadius());
		// p_ddraw->DrawRectangle(RectF(player.GetHitbox().GetPosTL().x, player.GetHitbox().GetPosTL().y, player.GetHitbox().GetPosBR().x, player.GetHitbox().GetPosBR().y));
	}

	// ball
	ball.Draw();

	// bumper
	for (size_t i = 0; i < bumper_manager.bumper_set.size(); ++i)
		bumper_manager.bumper_set[i].Draw();
}
