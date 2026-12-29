#include "signpch.h"
#include "ScriptingModule.h"

namespace Sign {
	struct ScriptData
	{
		std::filesystem::path m_SourcePath;
		std::filesystem::path m_ActivePath;
		std::filesystem::file_time_type m_LastWriteTime{};

		HMODULE m_RustDLL{};
		Sign::Internal::EngineAPI m_CurrentAPI{};
		std::unordered_map<std::string, ScriptingModule::EntityScriptFn> m_SymbolCache;
		int m_ReloadCounter = 0;
	};
	static ScriptData* s_ScriptData = nullptr;

	static bool LoadRustDLL()
	{
		std::error_code ec;
		auto write_time = std::filesystem::last_write_time(s_ScriptData->m_SourcePath, ec);

		if (ec) return false;

		std::filesystem::path nextActivePath = s_ScriptData->m_SourcePath.parent_path() /
			std::format("{}_hot_{}{}",
				s_ScriptData->m_SourcePath.stem().string(),
				s_ScriptData->m_ReloadCounter++,
				s_ScriptData->m_SourcePath.extension().string());

		std::filesystem::copy_file(
			s_ScriptData->m_SourcePath,
			nextActivePath,
			std::filesystem::copy_options::overwrite_existing,
			ec
		);

		if (ec) {
			std::println("[C++] copy_file failed: {}", ec.message());
			return false;
		}

		HMODULE newDLL = LoadLibraryW(nextActivePath.c_str());

		if (!newDLL) {
			std::println("[C++] LoadLibraryW failed: {}", GetLastError());
			return false;
		}

		s_ScriptData->m_SymbolCache.clear();
		if (s_ScriptData->m_RustDLL)
		{
			FreeLibrary(s_ScriptData->m_RustDLL);
			std::filesystem::remove(s_ScriptData->m_ActivePath, ec);
		}

		s_ScriptData->m_RustDLL = newDLL;
		s_ScriptData->m_ActivePath = nextActivePath;
		s_ScriptData->m_LastWriteTime = write_time;
		return true;
	}

	void ScriptingModule::Init()
	{
		s_ScriptData = new ScriptData();
		std::filesystem::path libPath = SCRIPT_LIB_PATH;
		s_ScriptData->m_SourcePath = libPath;
		s_ScriptData->m_ActivePath = libPath.parent_path() / (libPath.stem().string() + "_hot" + libPath.extension().string());

		if (!LoadRustDLL())
		{
			std::println("Failed to load Rust DLL!");
		}
		std::println("ScriptModule Initialized!");
	}

	void ScriptingModule::ShutDown()
	{
		s_ScriptData->m_SymbolCache.clear();
		FreeLibrary(s_ScriptData->m_RustDLL);
		delete s_ScriptData;
		s_ScriptData = nullptr;
		std::println("ScriptModule Shutdown!");
	}

	void Sign::ScriptingModule::ReloadIfChanged(Scene* scene)
	{
		s_ScriptData->m_CurrentAPI = Sign::Internal::create_engine_api(scene);
		std::error_code ec;
		auto current_time = std::filesystem::last_write_time(s_ScriptData->m_SourcePath, ec);

		if (!ec && current_time > s_ScriptData->m_LastWriteTime)
		{
			if (LoadRustDLL())
			{
				std::println("[C++] Hot-reloaded Rust DLL!");
			}
		}
	}
	void ScriptingModule::OnUpdate(const std::string& symbolName, Sign::Internal::EntityUUID uuid, float dt)
	{
		if (!s_ScriptData || !s_ScriptData->m_RustDLL || symbolName.empty())
			return;

		EntityScriptFn fn = nullptr;

		auto it = s_ScriptData->m_SymbolCache.find(symbolName);
		if (it != s_ScriptData->m_SymbolCache.end())
		{
			fn = it->second;
		}
		else
		{
			fn = reinterpret_cast<EntityScriptFn>(GetProcAddress(s_ScriptData->m_RustDLL, symbolName.c_str()));
			s_ScriptData->m_SymbolCache[symbolName] = fn;
		}

		if (fn)
		{
			fn(&s_ScriptData->m_CurrentAPI, uuid, dt);
		}
	}
}
