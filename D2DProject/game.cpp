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
	bumper(SpriteSheet(L"data/image/bumper.png", p_window->GetGfx()), Bumper::Type::VERTICAL, 200, 0)
{
	Utility::RNG::Init();
	player.SetBound(RECT{ -1, -1, p_window->GetWidth(), p_window->GetHeight() });
	ball.SetBound(RECT{ -1, -1, p_window->GetWidth(), p_window->GetHeight() });
	ball.SetAngle(Utility::AngleToRad(45.0f));
	p_ddraw->SetBrushColor(ColorF::Lime);
	p_ddraw->FormatText(L"", nullptr, 32.0f, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL);
	card_manager.SetStage(STAGES[stage].c_str());

#ifdef  _DEBUG
	ball.SetSpeed(0.0f);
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
	else if (stage == sizeof(STAGES) / sizeof(STAGES[0]))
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
				if (stage != sizeof(STAGES) / sizeof(STAGES[0])) // next stage init
				{
					card_manager.SetStage(STAGES[stage].c_str());
					cooldown = stage == sizeof(STAGES) / sizeof(STAGES[0]) ? 600 : 240;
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
			// card
			card_manager.ManageCollision(ball);

			// player
			if ((p_window->keyboard.IsKeyPressed(VK_LEFT) || p_window->keyboard.IsKeyPressed(VK_RIGHT)) &&
				(p_window->keyboard.IsKeyPressed(VK_UP) || p_window->keyboard.IsKeyPressed(VK_DOWN)))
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
			// keyboard input
			bool collided = Entity::IsCollided(player, bumper);
			player.ManageCollision(bumper);
			if (p_window->keyboard.IsKeyPressed(VK_LEFT))
			{
				if (!(collided && Utility::IsInbetweenEqual(0.0f, player.GetHitbox().GetPos().x - bumper.GetHitbox().GetPosBR().x, player.GetHitbox().GetRadius())))
				{
					player.MoveLeft();
				}
				if (collided)
				{
					if (player.GetHitbox().GetPos().y < bumper.GetHitbox().GetPosTL().y)
					{
						player.MoveUp();
					}
					else if (player.GetHitbox().GetPos().y > bumper.GetHitbox().GetPosBR().y)
					{
						player.MoveDown();
					}
				}

			}
			else if (p_window->keyboard.IsKeyPressed(VK_RIGHT))
			{
				if (!(collided && Utility::IsInbetweenEqual(0.0f, bumper.GetHitbox().GetPosTL().x - player.GetHitbox().GetPos().x, player.GetHitbox().GetRadius())))
				{
					player.MoveRight();
				}
				if (collided)
				{
					if (player.GetHitbox().GetPos().y < bumper.GetHitbox().GetPosTL().y)
					{
						player.MoveUp();
					}
					else if (player.GetHitbox().GetPos().y > bumper.GetHitbox().GetPosBR().y)
					{
						player.MoveDown();
					}
				}
			}
			else
			{
				player.Move();
			}
			if (p_window->keyboard.IsKeyPressed(VK_UP))
			{
				if (!(collided && Utility::IsInbetweenEqual(0.0f, player.GetHitbox().GetPos().y - bumper.GetHitbox().GetPosBR().y, player.GetHitbox().GetRadius())))
				{
					player.MoveUp();
				}
				if (collided)
				{
					if (player.GetHitbox().GetPos().x < bumper.GetHitbox().GetPosTL().x)
					{
						player.MoveLeft();
					}
					else if (player.GetHitbox().GetPos().x > bumper.GetHitbox().GetPosBR().x)
					{
						player.MoveRight();
					}
				}
			}
			else if (p_window->keyboard.IsKeyPressed(VK_DOWN))
			{
				if (!(collided && Utility::IsInbetweenEqual(0.0f, bumper.GetHitbox().GetPosTL().y - player.GetHitbox().GetPos().y, player.GetHitbox().GetRadius())))
				{
					player.MoveDown();
				}
				if (collided)
				{
					if (player.GetHitbox().GetPos().x < bumper.GetHitbox().GetPosTL().x)
					{
						player.MoveLeft();
					}
					else if (player.GetHitbox().GetPos().x > bumper.GetHitbox().GetPosBR().x)
					{
						player.MoveRight();
					}
				}
			}

			// ball
			ball.ManageCollision(player);
			ball.Move();
		}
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
		bumper.Draw();

#ifdef _DEBUG
	// text
	// p_ddraw->DrawText(std::to_wstring(ball.GetAngle() / PI * 180.0f).c_str(), Utility::GetRectF(100, 100, p_window->GetWidth(), p_window->GetHeight()));
	// p_ddraw->DrawEllipse(Point2F(ball.GetHitbox().GetPos().x, ball.GetHitbox().GetPos().y), ball.GetRadius(), ball.GetRadius());
		for (auto i = 0; i <= 12; ++i)
		{
			Card temp = card_manager.GetCardAt(i);
			// p_ddraw->DrawText(std::to_wstring(temp.GetRadius()).c_str(), Utility::GetRectF(100, 200, p_window->GetWidth(), p_window->GetHeight()));
			p_ddraw->DrawHitbox(temp);
		}
		card_manager.GetCardAt(1).ManageCollision(player);
		p_ddraw->DrawHitbox(ball);
		p_ddraw->DrawHitbox(bumper);
#endif // _DEBUG
	}
	return 0;
}
