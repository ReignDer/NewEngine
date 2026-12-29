#pragma once
#include "Sign/Scene/Scene.h"
#include "Sign/Rust-ScriptCore/engine_api.h"

namespace Sign {

	class ScriptingModule
	{
	public:
		using EntityScriptFn = void (*)(const Sign::Internal::EngineAPI*, Sign::Internal::EntityUUID, float);
		static void Init();
		static void ShutDown();
		static void ReloadIfChanged(Scene* scene);
		static void OnUpdate(const std::string& symbolName, Sign::Internal::EntityUUID uuid, float dt);
	};
}

