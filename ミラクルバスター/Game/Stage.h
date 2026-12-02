#pragma once
class Stage:public IGameObject
{
public:
	Stage() {};
	~Stage() {};

	bool Start()override;
	void Render(RenderContext& rc);

private:
	Vector3 position;
	ModelRender modelRender;
	PhysicsStaticObject pso;
};

