#include "signpch.h"
#include "engine_api.h"

#include "Sign/Input.h"
#include "Sign/Scene/Scene.h"
#include "Sign/Scene/EntityEcs.h"

namespace Sign::Internal
{
	static bool api_is_key_pressed(int32_t keyCode)
	{
		return Sign::Input::IsKeyPressed(static_cast<Sign::KeyCode>(keyCode));
	}
	static bool api_get_transform(void* scene, EntityUUID entity, TransformComponent* transform)
	{
		if (scene == nullptr || transform == nullptr)
		{
			return false;
		}
		auto* rScene = static_cast<Sign::Scene*>(scene);
		auto src = rScene->GetEntityWithUUID(entity);

		if (!src)
		{
			return false;
		}

		if (!src.HasComponent<Sign::TransformComponent>())
		{
			return false;
		}

		auto& srcTransform = src.GetComponent<Sign::TransformComponent>();

		transform->Translation = srcTransform.Translation;
		transform->Rotation = srcTransform.Rotation;
		transform->Scale = srcTransform.Scale;
		
		return true;
	}
	static bool api_set_transform(void* scene, EntityUUID entity, const TransformComponent* transform)
	{
		if (scene == nullptr || transform == nullptr)
		{
			return false;
		}
		auto* rScene = static_cast<Sign::Scene*>(scene);
		auto src = rScene->GetEntityWithUUID(entity);

		if (!src)
		{
			return false;
		}

		if (!src.HasComponent<Sign::TransformComponent>())
		{
			return false;
		}

		auto& srcTransform = src.GetComponent<Sign::TransformComponent>();

		srcTransform.Translation = transform->Translation;
		srcTransform.Rotation = transform->Rotation;
		srcTransform.Scale = transform->Scale;

		return true;
	}
	EngineAPI create_engine_api(void* scene)
	{
		return EngineAPI
		{
			.scene = scene,
			.is_key_pressed = &api_is_key_pressed,
			.get_transform = &api_get_transform,
			.set_transform = &api_set_transform
		};
	}
}