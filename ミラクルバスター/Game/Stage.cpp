#include "stdafx.h"
#include "Stage.h"
bool Stage::Start()
{
	//PhysicsWorld::GetInstance()->EnableDrawDebugWireFrame();
	modelRender.Init("Assets/modelData/ground.tkm");

	modelRender.SetPosition({ 0.0f,0.0f,0.0f });
	modelRender.SetScale({ 1.0f,1.0f,1.0f});
	//modelRender.Update();
	pso.CreateFromModel(modelRender.GetModel(), modelRender.GetModel().GetWorldMatrix());

	return true;
}
void Stage :: Render(RenderContext& rc)
{
	modelRender.Draw(rc);
}