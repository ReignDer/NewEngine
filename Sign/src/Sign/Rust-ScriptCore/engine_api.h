#pragma once
#include <cstdint>
#include "Sign/Math/Vector3D.h"
#include "Sign/Math/Vector2D.h"
#include "Sign/Math/Mat4.h"
#include "Sign/Math/Quaternion.h"

namespace Sign::Internal {

	using EntityUUID = uint64_t;

	struct TransformComponent {
		Vector3D Translation;
		Vector3D Rotation;
		Vector3D Scale;
	};

	enum class BodyType : int32_t
	{ 
		Static = 0, 
		Dynamic = 1, 
		Kinematic = 2 
	};

	struct Box3DCollider {
		Vector3D Offset;
		Vector3D Size;

		float Density;
		float Friction;
		float Restitution;
		float RestitutionThreshold;
	};

	struct SphereCollider
	{
		Vector3D Offset;
		float Radius;

		float Density;
		float Friction;
		float Restitution;
		float RestitutionThreshold;
	};

	struct CapsuleCollider
	{
		Vector3D Offset;
		float Radius;
		float Height;

		float Density;
		float Friction;
		float Restitution;
		float RestitutionThreshold;
	};
	enum class LightType : int32_t
	{ 
		Directional = 0, 
		Spot = 1, 
		Point = 2 
	};
	struct Light
	{	
		LightType Type;

		Vector3D Color;

		float Intensity;

		float Range;

		float InnerConeAngle;
		float OuterConeAngle;
	};

	struct EngineAPI
	{
		void* scene;

		bool (*is_key_pressed)(int32_t keyCode);
		bool (*get_transform)(void* scene, EntityUUID entity, TransformComponent* transform);
		bool (*set_transform)(void* scene, EntityUUID entity, const TransformComponent* transform);
		
	};

	EngineAPI create_engine_api(void* scene);

	extern "C"
	{
		void sign_script_on_update(const Sign::Internal::EngineAPI* api, Sign::Internal::EntityUUID entity, float dt);
	}
}

