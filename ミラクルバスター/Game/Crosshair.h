#pragma once
class Crosshair:public IGameObject
{
public:
	bool Start();
	void Render(RenderContext& rc);

private:
	SpriteRender m_spriteRender;
};

