#pragma once
class Gameover:public IGameObject
{
public:
	Gameover();
	~Gameover();

	void Update();
	void Render(RenderContext& rc);

private:
	SpriteRender spriterender;
};

